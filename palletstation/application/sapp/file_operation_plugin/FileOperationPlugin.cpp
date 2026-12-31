#include "FileOperationPlugin.h"

#include "FileOperationTask.h"
#include "ServiceCall.h"
#include "dirent.h"
#include "s/common/Core/Log.h"
#include "s/common/Core/StringUtil.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include "system/System.h"
#include "task/TaskBeanFactory.h"
#include "sapp/Global.h"
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <istream>
#include <iterator>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <ctime>
#include <vector>

#define MKDIR_MODEL (S_IRWXU | S_IRWXG | S_IRWXO)

using namespace std;
using namespace s::common;
namespace sapp {

namespace {

int removeTree(const std::string& path)
{
    if(path.empty() || path == "/" || path == ".")
        return -1;
    struct stat st;
    if(lstat(path.c_str(), &st) != 0)
        return errno == ENOENT ? 0 : -1;
    if(!S_ISDIR(st.st_mode) || S_ISLNK(st.st_mode))
        return remove(path.c_str()) == 0 || errno == ENOENT ? 0 : -1;
    DIR* dir = opendir(path.c_str());
    if(!dir)
        return -1;
    int ret = 0;
    struct dirent* ent = nullptr;
    while((ent = readdir(dir)) != nullptr)
    {
        if(strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;
        if(removeTree(path + "/" + ent->d_name) != 0)
            ret = -1;
    }
    closedir(dir);
    if(rmdir(path.c_str()) != 0)
        ret = -1;
    return ret;
}

int copyTree(const std::string& src, const std::string& dst)
{
    struct stat st;
    if(src.empty() || dst.empty() || lstat(src.c_str(), &st) != 0 || S_ISLNK(st.st_mode))
        return -1;
    if(S_ISDIR(st.st_mode))
    {
        if(mkdir(dst.c_str(), 0755) != 0 && errno != EEXIST)
            return -1;
        DIR* dir = opendir(src.c_str());
        if(!dir)
            return -1;
        int ret = 0;
        struct dirent* ent = nullptr;
        while((ent = readdir(dir)) != nullptr)
        {
            if(strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
                continue;
            if(copyTree(src + "/" + ent->d_name, dst + "/" + ent->d_name) != 0)
                ret = -1;
        }
        closedir(dir);
        return ret;
    }
    if(!S_ISREG(st.st_mode))
        return -1;
    std::ifstream in(src.c_str(), std::ios::binary);
    std::ofstream out(dst.c_str(), std::ios::binary | std::ios::trunc);
    if(!in.is_open() || !out.is_open())
        return -1;
    out << in.rdbuf();
    return (in.good() || in.eof()) ? 0 : -1;
}

int runProcess(const std::vector<std::string>& args)
{
    if(args.empty())
        return -1;
    std::vector<char*> argv;
    argv.reserve(args.size() + 1);
    for(const auto& arg : args)
        argv.push_back(const_cast<char*>(arg.c_str()));
    argv.push_back(nullptr);
    pid_t pid = fork();
    if(pid < 0)
        return -1;
    if(pid == 0)
    {
        execvp(argv[0], argv.data());
        _exit(127);
    }
    int status = 0;
    if(waitpid(pid, &status, 0) < 0)
        return -1;
    return (WIFEXITED(status) && WEXITSTATUS(status) == 0) ? 0 : -1;
}

}    // namespace

FileOperationPlugin::FileOperationPlugin() : Plugin("file_operation") {}

FileOperationPlugin::FileOperationPlugin(const std::string &name) : Plugin(name) {}

int FileOperationPlugin::init()
{
    return 0;
}

int FileOperationPlugin::load()
{
    return 0;
}

void FileOperationPlugin::test()
{
    //    while(1)
    //    {
    //    std::shared_ptr<Task> task=TaskBeanFactory::createTaskByName("ExportDirectory");
    //    ServiceCall::call(task,Task::SourceFrom::UI);
    //    sleep(1);
    //    }
}

int FileOperationPlugin::registerHandle()
{
    this->registerTask(std::make_shared<RequestDirectory>());
    this->registerTask(std::make_shared<CreateDirectory>());
    this->registerTask(std::make_shared<DeleteDirectory>());
    this->registerTask(std::make_shared<RenameDirectory>());
    this->registerTask(std::make_shared<CopyFile>());
    this->registerTask(std::make_shared<DeleteFile>());
    this->registerTask(std::make_shared<WriteFile>());
    this->registerTask(std::make_shared<AppendFile>());
    this->registerTask(std::make_shared<RenameFile>());
    this->registerTask(std::make_shared<ReadFile>());
    this->registerTask(std::make_shared<FileIsExist>());
    this->registerTask(std::make_shared<ExportDirectory>());
    this->registerTask(std::make_shared<ImportCompressedFile>());
    this->registerTask(std::make_shared<RequestDirectoryDetail>());
    return 0;
}

int FileOperationPlugin::requestDirectory(const std::string &path, std::vector<std::string> &folder, std::vector<std::string> &file)
{
    folder.clear();
    file.clear();
    struct dirent **namelist;
    int             n = scandir(path.c_str(), &namelist, 0, alphasort);
    if(n >= 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(namelist[i]->d_type == 4 && static_cast<std::string>(namelist[i]->d_name) != "." &&
                    static_cast<std::string>(namelist[i]->d_name) != "..")
            { folder.push_back(namelist[i]->d_name); }
        }
        for(int i = 0; i < n; i++)
        {
            if(namelist[i]->d_type == 8 && static_cast<std::string>(namelist[i]->d_name) != "." &&
                    static_cast<std::string>(namelist[i]->d_name) != "..")
            { file.push_back(namelist[i]->d_name); }
            free(namelist[i]);
        }
        free(namelist);
    }
    else
    {
        Log::error(USER_LOG, "[FileOperation][0x03020001]Load directory:{} list error", path);
        return -1;
    }
    return 0;
}

int FileOperationPlugin::requestDirectoryDetail(const std::string &path, std::vector<FileStat> &files)
{
    files.clear();
    struct dirent **namelist;
    int             n = scandir(path.c_str(), &namelist, 0, alphasort);
    if(n >= 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(static_cast<std::string>(namelist[i]->d_name) != "." && static_cast<std::string>(namelist[i]->d_name) != "..")
            {
                std::string p = path + "/" + namelist[i]->d_name;
                FileStat    s;
                if(lstat(p.data(), &s.s) == 0)
                {
                    s.file = namelist[i]->d_name;
                    files.push_back(s);
                }
            }
            free(namelist[i]);
        }
        free(namelist);
    }
    return n >= 0 ? 0 : -1;
}

int FileOperationPlugin::getFileDetail(const std::string &path, struct stat &file)
{
    if(0 != lstat(path.data(), &file))
        return -1;
    return 0;
}

int FileOperationPlugin::createDirectory(const std::string &path)
{
    if(0 != mkdir(path.c_str(), 0777))
    {
        Log::error(USER_LOG, "[FileOperation][0x03020002]Create directory error");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::deleteDirectory(const std::string &path)
{
    struct stat sb;
    if((lstat(path.c_str(), &sb) == 0 && S_ISDIR(sb.st_mode) && !S_ISLNK(sb.st_mode)))
    {
        if(0 != removeTree(path))
        {
            Log::error(USER_LOG, "[FileOperation][0x03020003]Delete folder error");
            return -1;
        }
    }
    else
    {
        Log::error(USER_LOG, "[FileOperation][0x03020004]Types do not match");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::renameDirectory(const std::string &path, const std::string &new_path)
{
    struct stat sb;
    if((stat(path.c_str(), &sb) == 0 && S_ISDIR(sb.st_mode)))
    {
        if(0 != rename(path.c_str(), new_path.c_str()))
        {
            Log::error(USER_LOG, "[FileOperation][0x03020005]Rename folder error");
            return -1;
        }
    }
    else
    {
        Log::error(USER_LOG, "[FileOperation][0x03020004]Types do not match");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::copyFile(const std::string &path, const std::string &new_path)
{
    struct stat st;
    if(lstat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode))
    {
        Log::error(USER_LOG, "[FileOperation][0x03020006]Copy file error");
        return -1;
    }
    if(0 != copyTree(path, new_path))
    {
        Log::error(USER_LOG, "[FileOperation][0x03020006]Copy file error");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::copyDirectory(const std::string &path, const std::string &new_path)
{
    struct stat st;
    if(lstat(path.c_str(), &st) != 0 || !S_ISDIR(st.st_mode))
    {
        Log::error(USER_LOG, "[FileOperation][0x03020007]Copy directory error");
        return -1;
    }
    if(0 != copyTree(path, new_path))
    {
        Log::error(USER_LOG, "[FileOperation][0x03020007]Copy directory error");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::deleteFile(const std::string &path)
{
    if(0 != remove(path.c_str()))
    {
        Log::warn(USER_LOG, "[FileOperation][0x03020008]Delete file error");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::writeFile(const std::string &path, const std::string &text)
{
    std::ofstream file;
    file.open(path.c_str(), std::ios::trunc);    // clear the file before open it
    if(!file.is_open())
    {
        Log::error(USER_LOG, "[FileOperation][0x03020009]Save file error");
        return -1;
    }
    file << text.c_str();
    file.flush();
    file.close();
    sync();
    return 0;
}

int FileOperationPlugin::appendFile(const std::string &path, const std::string &text)
{
    std::ofstream file;
    file.open(path.c_str(), std::ios::app);    // clear the file before open it
    if(!file.is_open())
    {
        Log::error(USER_LOG, "[FileOperation][0x0302000A]append file error");
        return -1;
    }
    file << text.c_str();
    file.flush();
    file.close();
    sync();
    return 0;
}

int FileOperationPlugin::renameFile(const std::string &path, const std::string &new_path)
{
    if(0 != rename(path.c_str(), new_path.c_str()))
    {
        Log::error(USER_LOG, "[FileOperation][0x0302000B]Rename file error");
        return -1;
    }
    sync();
    return 0;
}

int FileOperationPlugin::readFile(const std::string &path, std::string &text)
{
    std::ifstream infile(path.c_str(), std::ios::binary);
    if(!infile.is_open())
    {
        Log::error(USER_LOG, "[FileOperation][0x0302000C]Load file error");
        return -1;
    }
    std::string tmp((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    text.swap(tmp);
    infile.close();
    return 0;
}

int FileOperationPlugin::fileIsExist(const std::string &path)
{
    return access(path.data(), F_OK);
}

int FileOperationPlugin::exportDirectory(const std::string &path, const std::string &target)
{
    std::vector<std::string> s_path   = StringUtil::split(path, "/");
    std::vector<std::string> s_target = StringUtil::split(target, "/");
    if(s_path.size() < 2 || s_target.size() < 2) return -1;
    if(path.find("..") != std::string::npos || target.find("..") != std::string::npos)
        return -1;
    std::string path_name      = s_path[s_path.size() - 1];
    std::string target_name    = s_target[s_target.size() - 1];
    std::string tempDir        = System::getInstance()->getRootPath() + "/.temp";
    if(mkdir(tempDir.c_str(), 0755) != 0 && errno != EEXIST)
        return -1;
    std::string tar_target_tmp = tempDir + "/" + target_name;
    if(0 != runProcess({"tar", "-czf", tar_target_tmp, "-C", path, "."}))
    {
        remove(tar_target_tmp.c_str());
        return -1;
    }
    int ret = copyTree(tar_target_tmp, target);
    remove(tar_target_tmp.c_str());
    sync();
    return ret;
}

int FileOperationPlugin::importCompressedFile(const std::string &path, const std::string &target)
{
    std::vector<std::string> sp   = StringUtil::split(path, "/");
    std::string              name = "";
    if(sp.size() > 1) { name = sp[sp.size() - 1]; }
    if(name.empty() || name == "." || name == ".." || name.find('\\') != std::string::npos)
        return -1;
    std::string tempDir = System::getInstance()->getRootPath() + "/.temp";
    if(mkdir(tempDir.c_str(), 0755) != 0 && errno != EEXIST)
        return -1;
    std::string tmp_source = tempDir + "/" + name;
    if(0 == FileOperationPlugin::fileIsExist(target))
        return -1;
    if(0 == copyTree(path, tmp_source))
    {
        if(0 != mkdir(target.c_str(), 0755))
        {
            remove(tmp_source.c_str());
            return -1;
        }
        int ret = runProcess({"tar", "-xf", tmp_source, "-C", target});
        remove(tmp_source.c_str());
        if(ret != 0)
            removeTree(target);
        sync();
        return ret;
    }
    return -1;
}

int FileOperationPlugin::getFileLine(const std::string &path)
{
    int      nLines = 0;
    ifstream read_file;
    int      n = 0;
    string   tmp;
    read_file.open(path, ios::in);    // ios::in 表示以只读的方式读取文件
    if(read_file.fail())
        return 0;
    else    //文件存在
    {
        while(getline(read_file, tmp))
        {
            n++;
        }
    }
    read_file.close();
    return n;
}

/**
 * @brief FileOperationPlugin::updateFileModifyTime
 *        修改系统文件的最后修改时间
 * @param path
 */
void FileOperationPlugin::updateFileModifyTime(const string &path) {
    if(path.empty()) {
        return ;
    }
    if(0 != access(path.c_str(), F_OK)) {
        Log::warn(USER_LOG, "[FileOperation]updateFileModifyTime file not exist: {}", path);
        return ;
    }

    struct timespec times[2];
    times[0].tv_sec = times[1].tv_sec = time(nullptr);
    times[0].tv_nsec = times[1].tv_nsec = 0;
    if(0 != utimensat(AT_FDCWD, path.c_str(), times, 0))
        Log::warn(USER_LOG, "[FileOperation]updateFileModifyTime failed: {}", path);
    sync();
}

/**
 * @brief FileOperationPlugin::checkTimeFile
 *        检查工程更新和修改时间的文件是否存在, 不存在则直接创建
 * @param path -- 工程时间的time.json文件
 * @return
 */
int FileOperationPlugin::checkTimeFile(const string &path) {
    //Log::debug(USER_LOG, "[Project]project time file path: {}", path);
    if(0 != access(path.c_str(), F_OK)) {
        // json文件不存在

        struct timeval tv;
        gettimeofday(&tv, NULL);
        //printf("second: %ld\n", tv.tv_sec); // 秒
        //printf("millisecond: %ld\n", tv.tv_sec * 1000 + tv.tv_usec / 1000); // 毫秒
        //printf("microsecond: %ld\n", tv.tv_sec * 1000000 + tv.tv_usec); // 徽秒

        rapidjson::Document                 jsonDoc;    //生成一个dom元素Document
        rapidjson::Document::AllocatorType &allocator = jsonDoc.GetAllocator();
        jsonDoc.SetObject();
        rapidjson::Value timeObj(rapidjson::kObjectType);
        timeObj.AddMember("cTime", tv.tv_sec, allocator);
        timeObj.AddMember("mTime", tv.tv_sec, allocator);

        jsonDoc.AddMember("time", timeObj, allocator);
        /// 保存time.json
        rapidjson::StringBuffer                    buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        jsonDoc.Accept(writer);

        //写到文件
        FILE *myFile = fopen(path.c_str(), "w");
        if(myFile)
        {
            fputs(buffer.GetString(), myFile);
            fclose(myFile);
        }
        else
        {
            Log::warn(USER_LOG, "[Project]save time.json failed, file open failed");
            return -1;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::readProjectTime
 *        读取当前工程的创建时间和最后修改时间
 * @param path  time.json文件绝对路径
 * @param ctime 创建时间
 * @param mtime 修改时间
 * @return
 */
int FileOperationPlugin::readProjectTime(const string &path, int &ctime, int &mtime) {
    if(path.empty()) {
        Log::warn(USER_LOG, "[Project]readProjectTime file is empty");
        return -1;
    }
    if(0 == checkTimeFile(path)) {
        // 存在json文件, 当打开或读取文件失败时, 使用当前时间
        struct timeval tv;
        gettimeofday(&tv, NULL);

        rapidjson::Document dom;
        rapidjson::Document::AllocatorType &allocator = dom.GetAllocator();
        dom.SetObject();
        std::ifstream in(path.data());
        if(!in.is_open()) {
            Log::debug(USER_LOG, "[Project]checkTimeFile  open time.json file failed");
            return -1;
        }
        std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

        if(dom.Parse(json_content.c_str()).HasParseError())
        {
            Log::debug(USER_LOG, "[Project]checkTimeFile  Parse json failed !!!");
            return -1;
        }
        if(!dom.HasMember("time"))
        {
            Log::debug(USER_LOG, "[Project]checkTimeFile Parse json  don't have time");
            return -1;
        }

        rapidjson::Value timeC;
        rapidjson::Value timeM;

        if(dom["time"].HasMember("cTime")) {
            timeC = dom["time"]["cTime"];
            ctime = timeC.GetInt();
        }
        else {
            dom["time"].AddMember("cTime", tv.tv_sec, allocator);
            ctime = tv.tv_sec;
        }
        if(dom["time"].HasMember("mTime")) {
            timeM = dom["time"]["mTime"];
            mtime = timeM.GetInt();
        }
        else {
            dom["time"].AddMember("mTime", tv.tv_sec, allocator);
            mtime = tv.tv_sec;
        }
    }
    else {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        ctime = tv.tv_sec;
        mtime = tv.tv_sec;
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::writeProjectMtime
 *        写入当前工程的修改时间
 * @param path
 * @return
 */
int FileOperationPlugin::writeProjectMtime(const string &path) {
    if(path.empty()) {
        Log::warn(USER_LOG, "[Project]readProjectTime file is empty");
        return -1;
    }
    if(0 == checkTimeFile(path)) {
        // 存在json文件, 当打开或读取文件失败时, 使用当前时间
        struct timeval tv;
        gettimeofday(&tv, NULL);

        rapidjson::Document dom;
        rapidjson::Document::AllocatorType &allocator = dom.GetAllocator();
        dom.SetObject();
        std::ifstream in(path.data());
        if(!in.is_open()) {
            Log::debug(USER_LOG, "[Project]checkTimeFile  open time.json file failed");
            return -1;
        }
        std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

        if(dom.Parse(json_content.c_str()).HasParseError())
        {
            Log::debug(USER_LOG, "[Project]checkTimeFile  Parse json failed !!!");
            return -1;
        }
        if(!dom.HasMember("time"))
        {
            Log::debug(USER_LOG, "[Project]checkTimeFile Parse json  don't have time");
            return -1;
        }

        if(!dom["time"].HasMember("cTime")) {
            dom["time"].AddMember("cTime", tv.tv_sec, allocator);
        }

        if(!dom["time"].HasMember("mTime")) {
            dom["time"].AddMember("mTime", tv.tv_sec, allocator);
        }
        else {
            dom["time"]["mTime"] = tv.tv_sec;
        }
        /// 保存time.json
        rapidjson::StringBuffer                    buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        dom.Accept(writer);

        //写到文件
        FILE *myFile = fopen(path.c_str(), "w");
        if(myFile)
        {
            fputs(buffer.GetString(), myFile);
            fclose(myFile);
        }
        else
        {
            Log::warn(USER_LOG, "[Project]writeProjectMtime save time.json failed, file open failed");
            return -1;
        }
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::checkProjectVersion
 *        检查工程中的版本号projectSetting.json文件是否存在, 刷新工程列表时调用
 * @retval 返回0是表示存在工程版本号相关的json文件存在, 1表示不存在且新建成功，－１表示失败
 */
int FileOperationPlugin::checkProjectVersion(const string &path) {
    if(path.empty()) {
        Log::warn(USER_LOG, "[Project]checkProjectVersion file path is empty");
        return -1;
    }
    if(0 != access(path.c_str(), F_OK)) {
        // projectSetting.json文件不存在
        rapidjson::Document                 jsonDoc;    //生成一个dom元素Document
        rapidjson::Document::AllocatorType &allocator = jsonDoc.GetAllocator();
        jsonDoc.SetObject();
        rapidjson::Value verObj(rapidjson::kObjectType);
        verObj.AddMember("project_soft_version", rapidjson::StringRef(GlobalValue::version.c_str()), allocator);
        verObj.AddMember("project_build",        rapidjson::StringRef(GlobalValue::build.c_str()), allocator);
        verObj.AddMember("project_file_version", rapidjson::StringRef(GlobalValue::file_version.c_str()), allocator);
        jsonDoc.AddMember("version", verObj, allocator);
        /// 保存json
        rapidjson::StringBuffer                    buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        jsonDoc.Accept(writer);

        //写到文件
        FILE *myFile = fopen(path.c_str(), "w");
        if(myFile)
        {
            fputs(buffer.GetString(), myFile);
            fclose(myFile);
        }
        else
        {
            Log::warn(USER_LOG, "[Project]save time.json failed, file open failed");
            return -1;
        }
        return 1;
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::writeProjectVersion
 *        检查工程中的版本号projectSetting.json文件是否存在并写入, 仅在新建工程时调用
 * @retval 返回0是表示存在工程版本号相关的json文件存在, 1表示不存在且新建成功，－１表示失败
 */
int FileOperationPlugin::writeProjectVersion(const std::string &path) {
    if(path.empty()) {
        Log::warn(USER_LOG, "[Project]writeProjectVersion file path is empty");
        return -1;
    }

    if(0 == checkProjectVersion(path)) {
        rapidjson::Document dom;
        rapidjson::Document::AllocatorType &allocator = dom.GetAllocator();
        dom.SetObject();
        std::ifstream in(path.data());
        if(!in.is_open()) {
            Log::debug(USER_LOG, "[Project]writeProjectVersion  open json file failed");
            return -1;
        }
        std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

        // 当文件内容为空时
        if(json_content.empty() || dom.Parse(json_content.c_str()).HasParseError()) {
            rapidjson::Value verObj(rapidjson::kObjectType);
            verObj.AddMember("project_soft_version", rapidjson::StringRef(GlobalValue::version.c_str()), allocator);
            verObj.AddMember("project_build",        rapidjson::StringRef(GlobalValue::build.c_str()), allocator);
            verObj.AddMember("project_file_version", rapidjson::StringRef(GlobalValue::file_version.c_str()), allocator);
            dom.AddMember("version", verObj, allocator);
            /// 保存json
            rapidjson::StringBuffer                    buffer;
            rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
            dom.Accept(writer);

            //写到文件
            FILE *myFile = fopen(path.c_str(), "w");
            if(myFile) {
                fputs(buffer.GetString(), myFile);
                fclose(myFile);
            }
            else {
                Log::warn(USER_LOG, "[Project]writeProjectVersion save time.json failed, file open failed");
                return -1;
            }
        }
        else {
            if(dom.Parse(json_content.c_str()).HasParseError()) {
                Log::debug(USER_LOG, "[Project]writeProjectVersion  Parse json failed !!!");
                return -1;
            }
            if(!dom.HasMember("version")) {
                rapidjson::Value verObj(rapidjson::kObjectType);
                verObj.AddMember("project_soft_version", rapidjson::StringRef(GlobalValue::version.c_str()), allocator);
                verObj.AddMember("project_build",        rapidjson::StringRef(GlobalValue::build.c_str()), allocator);
                verObj.AddMember("project_file_version", rapidjson::StringRef(GlobalValue::file_version.c_str()), allocator);
                dom.AddMember("version", verObj, allocator);
                /// 保存json
                rapidjson::StringBuffer                    buffer;
                rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
                dom.Accept(writer);

                //写到文件
                FILE *myFile = fopen(path.c_str(), "w");
                if(myFile)
                {
                    fputs(buffer.GetString(), myFile);
                    fclose(myFile);
                }
                else
                {
                    Log::warn(USER_LOG, "[Project]save ProjectVersion failed, file open failed");
                    return -1;
                }
            }
            else {
                bool shouldWrite = false;
                if(!dom["version"].HasMember("project_soft_version")) {
                    dom["version"].AddMember("project_soft_version", rapidjson::StringRef(GlobalValue::version.c_str()), allocator);
                    shouldWrite = true;
                }
                if(!dom["version"].HasMember("project_build")) {
                    dom["version"].AddMember("project_build", rapidjson::StringRef(GlobalValue::build.c_str()), allocator);
                    shouldWrite = true;
                }
                if(!dom["version"].HasMember("project_file_version")) {
                    dom["version"].AddMember("project_file_version", rapidjson::StringRef(GlobalValue::file_version.c_str()), allocator);
                    shouldWrite = true;
                }
                if(shouldWrite) {
                    /// 保存json
                    rapidjson::StringBuffer                    buffer;
                    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
                    dom.Accept(writer);

                    //写到文件
                    FILE *myFile = fopen(path.c_str(), "w");
                    if(myFile)
                    {
                        fputs(buffer.GetString(), myFile);
                        fclose(myFile);
                    }
                    else
                    {
                        Log::warn(USER_LOG, "[Project]save ProjectVersion failed, file open failed");
                        return -1;
                    }
                }
            }
        }
        if(in.is_open()) {
            in.close();
        }
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::readProjectVersion
 *       　读取当前工程版本号
 * @param path     工程json文件路径
 * @param version　读取后的工程版本号
 * @return 0表示读取成功, 其他为失败
 */
int FileOperationPlugin::readProjectVersion(const string &path, string &version) {
    if(path.empty()) {
        Log::warn(USER_LOG, "[Project]readProjectVersion file path is empty");
        return -1;
    }
    rapidjson::Document dom;
    rapidjson::Document::AllocatorType &allocator = dom.GetAllocator();
    dom.SetObject();
    std::ifstream in(path.data());
    if(!in.is_open()) {
        Log::debug(USER_LOG, "[Project]readProjectVersion  open json file failed");
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    if(dom.Parse(json_content.c_str()).HasParseError())
    {
        Log::debug(USER_LOG, "[Project]readProjectVersion  Parse json failed !!!");
        return -1;
    }
    if(!dom.HasMember("version"))
    {
        Log::debug(USER_LOG, "[Project]readProjectVersion Parse json  don't version");
        return -1;
    }

    rapidjson::Value projectVersion;

    if(dom["version"].HasMember("project_soft_version")) {
        projectVersion = dom["version"]["project_soft_version"];
        version = projectVersion.GetString();
    }
    else {
        dom["version"].AddMember("project_soft_version", rapidjson::StringRef(GlobalValue::version.c_str()), allocator);
        version = GlobalValue::version;
    }

    if(!dom["version"].HasMember("project_build")) {
        dom["version"].AddMember("project_build", rapidjson::StringRef(GlobalValue::build.c_str()), allocator);
    }
    if(!dom["version"].HasMember("project_file_version")) {
        dom["version"].AddMember("project_file_version", rapidjson::StringRef(GlobalValue::file_version.c_str()), allocator);
    }

    if(in.is_open()) {
        in.close();
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::checkVirtualKeyFile
 *        检查虚拟键盘开关json文件是否存在
 * @return
 */
int FileOperationPlugin::checkVirtualKeyFile(int enable) {
    std::string filePath = System::getInstance()->getRootPath() + "/.settings.json";
    if(0 != access(filePath.c_str(), F_OK)) {
        // .settings.json文件不存在
        rapidjson::Document                 jsonDoc;    //生成一个dom元素Document
        rapidjson::Document::AllocatorType &allocator = jsonDoc.GetAllocator();
        jsonDoc.SetObject();
        rapidjson::Value verObj(rapidjson::kObjectType);
        verObj.AddMember("enable", enable, allocator);
        jsonDoc.AddMember("virtualKeyBoard", verObj, allocator);
        /// 保存json
        rapidjson::StringBuffer                    buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        jsonDoc.Accept(writer);

        //写到文件
        FILE *myFile = fopen(filePath.c_str(), "w");
        if(myFile)
        {
            fputs(buffer.GetString(), myFile);
            fclose(myFile);
        }
        else
        {
            Log::warn(USER_LOG, "[System]writeVirtualKeyEnable save json failed, file open failed");
            return -1;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::writeVirtualKeyEnable
 *        向文件中写入虚拟键盘开关参数
 * @param enable
 * @return
 */
int FileOperationPlugin::writeVirtualKeyEnable(int enable) {
    std::string filePath = System::getInstance()->getRootPath() + "/.settings.json";
    // 先检查虚拟键盘配置文件是否存在, 不存在则创建
    if(1 == checkVirtualKeyFile(enable)) {
        return 0;
    }
    // 此时虚拟键盘配置文件存在, 直接更改参数即可
    rapidjson::Document dom;
    rapidjson::Document::AllocatorType &allocator = dom.GetAllocator();
    dom.SetObject();
    std::ifstream in(filePath.data());
    if(!in.is_open()) {
        Log::debug(USER_LOG, "[System]writeVirtualKeyEnable  open json file failed");
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    // 当文件内容为空或者文件内容不是json格式时
    if(json_content.empty() || dom.Parse(json_content.c_str()).HasParseError()) {
        rapidjson::Value verObj(rapidjson::kObjectType);
        verObj.AddMember("enable", enable, allocator);
        dom.AddMember("virtualKeyBoard", verObj, allocator);
        /// 保存json
        rapidjson::StringBuffer                    buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        dom.Accept(writer);

        //写到文件
        FILE *myFile = fopen(filePath.c_str(), "w");
        if(myFile) {
            fputs(buffer.GetString(), myFile);
            fclose(myFile);
        }
        else {
            Log::warn(USER_LOG, "[System]writeVirtualKeyEnable save time.json failed, file open failed");
            return -1;
        }
    }
    else {
        if(dom.Parse(json_content.c_str()).HasParseError()) {
            Log::debug(USER_LOG, "[System]writeVirtualKeyEnable  Parse json failed !!!");
            return -1;
        }
        if(!dom.HasMember("virtualKeyBoard")) { // json中不存在virtualKeyBoard字段
            rapidjson::Value verObj(rapidjson::kObjectType);
            verObj.AddMember("enable", enable, allocator);
            dom.AddMember("virtualKeyBoard", verObj, allocator);
            /// 保存json
            rapidjson::StringBuffer                    buffer;
            rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
            dom.Accept(writer);

            //写到文件
            FILE *myFile = fopen(filePath.c_str(), "w");
            if(myFile)
            {
                fputs(buffer.GetString(), myFile);
                fclose(myFile);
            }
            else
            {
                Log::warn(USER_LOG, "[System]save ProjectVersion failed, file open failed");
                return -1;
            }
        }
        else {
            if(!dom["virtualKeyBoard"].HasMember("enable")) { // json中不存在virtualKeyBoard/enable字段
                dom["virtualKeyBoard"].AddMember("enable", enable, allocator);
            }
            else {
                dom["virtualKeyBoard"]["enable"].Set(enable, allocator);
            }
            /// 保存json
            rapidjson::StringBuffer                    buffer;
            rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
            dom.Accept(writer);

            //写到文件
            FILE *myFile = fopen(filePath.c_str(), "w");
            if(myFile) {
                fputs(buffer.GetString(), myFile);
                fclose(myFile);
            }
            else {
                Log::warn(USER_LOG, "[System] writeVirtualKeyEnable failed, file open failed");
                return -1;
            }
        }
    }
    if(in.is_open()) {
        in.close();
    }

    return 0;
}

/**
 * @brief FileOperationPlugin::readVVirtualKeyEnable
 *        读取文件中的虚拟键盘开关参数
 * @param enable 读取后的开关参数, 0为关,1为开
 * @return
 */
int FileOperationPlugin::readVirtualKeyEnable(int &enable) {
    std::string path = System::getInstance()->getRootPath() + "/.settings.json";
    if(path.empty()) {
        enable = 0;
        Log::warn(USER_LOG, "[System]readVirtualKeyEnable file path is empty");
        return -1;
    }
    rapidjson::Document dom;
    dom.SetObject();
    std::ifstream in(path.data());
    if(!in.is_open()) {
        enable = 0;
        Log::debug(USER_LOG, "[System]readVirtualKeyEnable  open json file failed");
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    if(dom.Parse(json_content.c_str()).HasParseError())
    {
        enable = 0;
        Log::debug(USER_LOG, "[System]readVirtualKeyEnable  Parse json failed !!!");
        return -1;
    }
    if(!dom.HasMember("virtualKeyBoard"))
    {
        enable = 0;
        Log::debug(USER_LOG, "[System]readVirtualKeyEnable Parse json  don't version");
        return -1;
    }

    rapidjson::Value enableValue;
    if(dom["virtualKeyBoard"].HasMember("enable")) {
        enableValue = dom["virtualKeyBoard"]["enable"];
        enable = enableValue.GetInt();
    }

    if(in.is_open()) {
        in.close();
    }

    return 0;
}

int FileOperationPlugin::directoryIsExist(const string &path)
{
    struct stat st;
    if(stat(path.c_str(), &st) == 0)
    {
        if(S_ISDIR(st.st_mode))
            return 0;
        else
            return -1;
    }

    return -2;
}

int FileOperationPlugin::getProjectList(std::vector<std::string> &result)
{
    std::string source = System::getInstance()->getProjectPath();
    DIR *dir;

    if ((dir = opendir (source.c_str())) != nullptr) {
        /* print all the files and directories within directory */
        struct dirent *ent;
        while ((ent = readdir (dir)) != nullptr) {
            if(static_cast<std::string>(ent->d_name) != "." && static_cast<std::string>(ent->d_name) != ".."){
                if(ent->d_type == 4){
                    //8: file, 4: folder
                    result.push_back(ent->d_name);
                }
            }
        }

        closedir (dir);
    }else {
        Log::error(USER_LOG, "[FileOperation][0x0302000D] Get projetct list error");
        return -1;
    }
    return 0;
}

int FileOperationPlugin::readJsonFromFile(rapidjson::Document &dom, const std::string &path)
{
    Log::debug(USER_LOG, "[System]start read {}", path);
    dom.SetObject();
    std::ifstream in(path.data());
    if(!in.is_open())
    {
        Log::error(USER_LOG, "[System] read {} failed, open file failed", path);
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if(dom.Parse(json_content.c_str()).HasParseError())
    {
        in.close();
        Log::error(USER_LOG, "[System] read {} failed, json parse failed", path);
        return -1;
    }

    in.close();
    return 0;
}

int FileOperationPlugin::createFile(const string path)
{
    std::ofstream file(path);
    if (file.is_open())
    {
        file.close();
        return 0;
    }
    else
    {
        return -1;
    }
}

bool FileOperationPlugin::isFileType(const std::string& filename, const std::string& extension)
{
    // 检查文件扩展名
    size_t pos = filename.find_last_of(".");
    if (pos == std::string::npos || pos == filename.size() - 1) {
        // 没有扩展名或扩展名为空
        return false;
    }
    std::string fileExtension = filename.substr(pos + 1);
    return fileExtension == extension;
}

std::vector<std::string> FileOperationPlugin::getFilesOfType(const std::string& directory, const std::string& extension)
{
    std::vector<std::string> filenames;
    DIR* dir = opendir(directory.c_str());
    if (!dir) {
        return filenames; // 返回空vector
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename(entry->d_name);
        if (isFileType(filename, extension)) {
            filenames.push_back(filename);
        }
    }

    closedir(dir);
    return filenames;
}

}    // namespace sapp
