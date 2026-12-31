#ifndef SAPP_FILE_OPERATION_PLUGIN_H
#define SAPP_FILE_OPERATION_PLUGIN_H
#include <string>
#include "plugin/Plugin.h"
#include <sys/types.h>
#include <rapidjson/document.h>
#include <sys/stat.h>
namespace  sapp{
class FileOperationPlugin:public Plugin
{
public:
    FileOperationPlugin();

    struct FileStat
    {
       struct stat s;
       std::string file;
    };
    FileOperationPlugin(const std::string &name);
    virtual int init();
    virtual int load();
    virtual int unload(){}
    virtual void test();
    virtual int registerHandle();
    static int requestDirectory(const std::string &path, std::vector<std::string> &folder, std::vector<std::string> &file);

    static int requestDirectoryDetail(const std::string &path, std::vector<FileStat> &files);

    static int getFileDetail(const std::string &path, struct stat &file);

    static int createDirectory(const std::string &path);

    static int deleteDirectory(const std::string &path);

    static int renameDirectory(const std::string &path,const std::string &new_path);

    static int copyFile(const std::string &path,const  std::string &new_path);

    static int copyDirectory(const std::string &path,const  std::string &new_path);

    static int deleteFile(const std::string &path);

    static int writeFile(const std::string &path, const std::string &text);

    static int appendFile(const std::string &path, const std::string &text);

    static int renameFile(const std::string &path, const std::string &new_path);

    static int readFile(const std::string &path, std::string &text);

    static int fileIsExist(const std::string &path);

    static int exportDirectory(const std::string &path,const std::string &target);

    static int importCompressedFile(const std::string &path,const std::string &target);

    static int getFileLine(const std::string &path);

    static void updateFileModifyTime(const std::string &path);

    static int  checkTimeFile(const std::string &path);

    static int  readProjectTime(const std::string &path, int &ctime, int &mtime);

    static int  writeProjectMtime(const std::string &path);

    static int  checkProjectVersion(const std::string &path);

    static int  writeProjectVersion(const std::string &path);

    static int  readProjectVersion(const std::string &path, std::string &version);

    static int  checkVirtualKeyFile(int enable = 0);

    static int  writeVirtualKeyEnable(int enable);

    static int  readVirtualKeyEnable(int &enable);
    /**
     * @brief 判断文件夹是否存在
     * @param path 文件夹路径
     * @return 0:文件夹存在  -1:路径存在,但不是文件夹  -2:路径不存在
     */
    static int directoryIsExist(const std::string &path);
    /**
     * @brief 获取工程列表
     * @param result 工程列表
     * @return
     */
    static int getProjectList(std::vector<std::string> &result);
    /**
     * @brief readJsonFromFile
     * @param dom
     * @param path
     * @return
     */
    static int readJsonFromFile(rapidjson::Document &dom, const std::string &path);
    /**
     * @brief createFile
     * @param path
     * @return
     */
    static int createFile(const std::string path);
    /**
     * @brief 判断文件是否是指定类型
     * @param filename
     * @param extension
     * @return
     */
    static bool isFileType(const std::string& filename, const std::string& extension);
    /**
     * @brief 获取目录中指定类型的文件名称
     * @param directory
     * @param extension
     * @return
     */
    static std::vector<std::string> getFilesOfType(const std::string& directory, const std::string& extension);
};
PLUMA_INHERIT_PROVIDER(FileOperationPlugin, Plugin);


}

#endif




