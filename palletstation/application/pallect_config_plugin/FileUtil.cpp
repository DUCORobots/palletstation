#include "FileUtil.h"

#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fcntl.h>
#include <fstream>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

namespace sapp {

namespace {
std::atomic<unsigned long> g_tmp_counter{0};
}

bool isSafeFileName(const std::string& name)
{
    if(name.empty() || name == "." || name == "..")
        return false;
    if(name.find('/') != std::string::npos || name.find('\\') != std::string::npos)
        return false;
    for(char c : name)
    {
        if(static_cast<unsigned char>(c) < 0x20 || c == 0x7f)
            return false;
    }
    return true;
}

bool writeFileAtomic(const std::string& path, const std::string& content)
{
    if(path.empty())
        return false;

    char suffix[64] = {0};
    std::snprintf(suffix, sizeof(suffix), ".tmp.%ld.%lu", static_cast<long>(getpid()), g_tmp_counter.fetch_add(1));
    const std::string tmpPath = path + suffix;

    int fd = open(tmpPath.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0644);
    if(fd < 0)
    {
        std::fprintf(stderr, "[FileUtil] open temp file failed: %s (%s)\n", tmpPath.c_str(), std::strerror(errno));
        return false;
    }

    const char* data = content.data();
    size_t remaining = content.size();
    bool ok = true;
    while(remaining > 0)
    {
        ssize_t n = write(fd, data, remaining);
        if(n < 0)
        {
            if(errno == EINTR)
                continue;
            ok = false;
            break;
        }
        data += n;
        remaining -= static_cast<size_t>(n);
    }

    if(ok && fsync(fd) != 0 && errno != EINVAL)
        ok = false;
    if(close(fd) != 0)
        ok = false;

    if(!ok)
    {
        unlink(tmpPath.c_str());
        return false;
    }

    if(rename(tmpPath.c_str(), path.c_str()) != 0)
    {
        unlink(tmpPath.c_str());
        return false;
    }

    return true;
}

bool removeFileQuiet(const std::string& path)
{
    if(path.empty())
        return false;
    return unlink(path.c_str()) == 0 || errno == ENOENT;
}

bool removePathRecursive(const std::string& path)
{
    if(path.empty() || path == "/" || path == ".")
        return false;
    struct stat st;
    if(lstat(path.c_str(), &st) != 0)
        return errno == ENOENT;
    if(!S_ISDIR(st.st_mode) || S_ISLNK(st.st_mode))
        return unlink(path.c_str()) == 0 || errno == ENOENT;

    DIR* dir = opendir(path.c_str());
    if(!dir)
        return false;
    bool ok = true;
    struct dirent* ent = nullptr;
    while((ent = readdir(dir)) != nullptr)
    {
        if(std::strcmp(ent->d_name, ".") == 0 || std::strcmp(ent->d_name, "..") == 0)
            continue;
        const std::string child = path + "/" + ent->d_name;
        if(!removePathRecursive(child))
            ok = false;
    }
    closedir(dir);
    if(rmdir(path.c_str()) != 0)
        ok = false;
    return ok;
}

bool copyPathRecursive(const std::string& src, const std::string& dst)
{
    if(src.empty() || dst.empty())
        return false;
    struct stat st;
    if(lstat(src.c_str(), &st) != 0)
        return false;
    if(S_ISLNK(st.st_mode))
        return false;
    if(S_ISDIR(st.st_mode))
    {
        if(mkdir(dst.c_str(), 0755) != 0 && errno != EEXIST)
            return false;
        DIR* dir = opendir(src.c_str());
        if(!dir)
            return false;
        bool ok = true;
        struct dirent* ent = nullptr;
        while((ent = readdir(dir)) != nullptr)
        {
            if(std::strcmp(ent->d_name, ".") == 0 || std::strcmp(ent->d_name, "..") == 0)
                continue;
            if(!copyPathRecursive(src + "/" + ent->d_name, dst + "/" + ent->d_name))
                ok = false;
        }
        closedir(dir);
        return ok;
    }
    if(!S_ISREG(st.st_mode))
        return false;
    std::ifstream in(src.c_str(), std::ios::binary);
    std::ofstream out(dst.c_str(), std::ios::binary | std::ios::trunc);
    if(!in.is_open() || !out.is_open())
        return false;
    out << in.rdbuf();
    return in.good() || in.eof();
}

bool touchFile(const std::string& path)
{
    if(path.empty())
        return false;
    struct timespec times[2];
    times[0].tv_sec = times[1].tv_sec = time(nullptr);
    times[0].tv_nsec = times[1].tv_nsec = 0;
    return utimensat(AT_FDCWD, path.c_str(), times, 0) == 0;
}

}    // namespace sapp
