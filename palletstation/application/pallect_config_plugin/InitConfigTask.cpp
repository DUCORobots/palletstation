#include "InitConfigTask.h"
#include "InitConfig.h"
#include "PallectConfigPlugin.h"
#include "FileUtil.h"
#include <sys/stat.h>
#include "sapp/system/System.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include <fstream>
#include <istream>
#include <iostream>
#include <regex>
#include <sys/types.h>
#include <dirent.h>
#include "s/common/Core/StringUtil.h"

using namespace s::common;
using namespace std;
namespace  sapp {

static std::vector<std::string> special_files = {"PalletStudio-V1.json", "PalletStudio-V2.json", "PalletStudio-VA.json", "PalletStudio-VB.json"};

// 自定义排序函数，将特定文件排在前面
bool customSort(const std::string& a, const std::string& b) {

    auto a_it = std::find(special_files.begin(), special_files.end(), a);
    auto b_it = std::find(special_files.begin(), special_files.end(), b);

    // 如果两个文件都是特殊文件，则按它们在special_files中的顺序排序
    if (a_it != special_files.end() && b_it != special_files.end()) {
        return a_it < b_it;
    }
    // 如果a是特殊文件而b不是，则a排在前面
    if (a_it != special_files.end()) {
        return true;
    }
    // 如果b是特殊文件而a不是，则b排在前面（这里通过返回false实现）
    if (b_it != special_files.end()) {
        return false;
    }
    // 如果两个文件都不是特殊文件，则按字典顺序排序
    return a < b;
}

int getConfigList(std::vector<std::string>& file_list)
{
    // 文件夹路径
    std::string path = System::getInstance()->getRootPath() + "/config/initConfig/";
    DIR* dir = opendir(path.c_str());
    if (!dir)
        return -1;

    struct dirent* entry;

    // 遍历文件夹并收集文件名
    while ((entry = readdir(dir)) != nullptr) {
        // 忽略"."和".."目录
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        file_list.push_back(entry->d_name);
    }

    closedir(dir);

    // 对文件列表进行排序
    std::sort(file_list.begin(), file_list.end(), customSort);
    return 0;
}

std::string AddConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "AddConfigTask: name: {}", _name);
    return fmt::to_string(des);
}

void AddConfigTask::run(void *arg)
{
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug->getStationConfigPtr()->createStationProject(_name) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int AddConfigTask::handleInput()
{
    _name = this->getInputList()->get<string>("name");
    return 0;
}

string DeleteConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "DeleteConfigTask: name: {}", _name);
    return fmt::to_string(des);
}

void DeleteConfigTask::run(void *arg)
{
    if(!isSafeFileName(_name))
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    string path = System::getInstance()->getRootPath() + "/config/initConfig/" + _name + ".json";
    if(FileOperationPlugin::deleteFile(path) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int DeleteConfigTask::handleInput()
{
    _name = this->getInputList()->get<string>("name");
    return 0;
}

string RenameConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "RenameConfigTask: newName: {}", _newName);
    return fmt::to_string(des);
}

void RenameConfigTask::run(void *arg)
{
    if(!isSafeFileName(_name) || !isSafeFileName(_newName))
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    string name = System::getInstance()->getRootPath() + "/config/initConfig/" + _name + ".json";
    string newName = System::getInstance()->getRootPath() + "/config/initConfig/" + _newName + ".json";

    if(FileOperationPlugin::renameFile(name, newName) == 0)
    {
        std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
        if(plug && plug->getStationConfigPtr()->getStationProject().projectName == _name)
        {
            plug->getStationConfigPtr()->getStationProject().projectName = _newName;
            plug->getStationConfigPtr()->writeStationProject();
        }
        this->setToEnd(StateTask::kStFinished);
    }
    else
    {
        this->setToEnd(StateTask::kStError);
    }
}

int RenameConfigTask::handleInput()
{
    _name = this->getInputList()->get<string>("name");
    _newName = this->getInputList()->get<string>("newName");
    return 0;
}

string SwitchConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "SwitchConfigTask: name: {}", _name);
    return fmt::to_string(des);
}

void SwitchConfigTask::run(void *arg)
{
    if(!isSafeFileName(_name))
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    string path = System::getInstance()->getRootPath() + "/config/initConfig/" + _name + ".json";
    if(0 != FileOperationPlugin::fileIsExist(path))
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->stopRunningThread();
    plug->getStationConfigPtr()->getStationProject().projectName = _name;
    plug->getStationConfigPtr()->writeStationProject();
    plug->getStationConfigPtr()->readStationConfig();
    plug->getStationConfigPtr()->readGripperConfig(plug->getStationConfigPtr()->getStationInitConfig().gripper, g_sucker_info);
    plug->load();
    plug->refreshWorkpieceFrames();
    this->setToEnd(StateTask::kStFinished);
}

int SwitchConfigTask::handleInput()
{
    _name = this->getInputList()->get<string>("name");
    return 0;
}

string GetStationConfigListTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "GetConfigListTask");
    return fmt::to_string(des);
}

void GetStationConfigListTask::run(void *arg)
{
    vector<string> list;
    int rlt = getConfigList(list);
    if(rlt != 0)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    _list.clear();
    _custom.clear();

    for (uint i = 0; i < list.size(); i++)
    {
        if(std::find(special_files.begin(), special_files.end(), list[i]) != special_files.end())
            _custom.push_back(false);
        else
            _custom.push_back(true);

        _list.push_back(StringUtil::split(list[i], ".")[0]);
    }

    this->setToEnd(StateTask::kStFinished);
}

int GetStationConfigListTask::handleOutput()
{
    this->getOutputList()->add("name", "", _list);
    this->getOutputList()->add("custom", "", _custom);
    return 0;
}

string ExportStationConfig::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "ExportStationConfig: name: {}", _name);
    return fmt::to_string(des);
}

void ExportStationConfig::run(void *arg)
{
    if(!isSafeFileName(_name) || _exportPath.empty() || _exportPath.find("..") != std::string::npos)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    std::string file_path = System::getInstance()->getRootPath() + "/config/initConfig/" + _name + ".json";
    if(FileOperationPlugin::copyFile(file_path,_exportPath) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int ExportStationConfig::handleInput()
{
    _name = this->getInputList()->get<string>("name");
    _exportPath = this->getInputList()->get<string>("path");
    return 0;
}

string ImportStationConfig::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "ImportStationConfig: path: {}, name: {}", _path, _name);
    return fmt::to_string(des);
}

void ImportStationConfig::run(void *arg)
{
    if(_name != "" && !isSafeFileName(_name))
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    std::string project_path = System::getInstance()->getRootPath() + "/config/initConfig/";
    if(_name != "")
        project_path += _name + ".json";

    if(FileOperationPlugin::copyFile(_path, project_path) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int ImportStationConfig::handleInput()
{
    _path = this->getInputList()->get<string>("path");
    _name = this->getInputList()->get<string>("name");
    return 0;
}

string SaveConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "SaveConfigTask");
    return fmt::to_string(des);
}

void SaveConfigTask::run(void *arg)
{
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    plug->getStationConfigPtr()->writeStationProject();
    plug->getStationConfigPtr()->writeStationConfig();
    plug->getStationConfigPtr()->writeGripperConfig();
    this->setToEnd(StateTask::kStFinished);
}

string ResetStationConfigTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "ResetStationConfigTask");
    return fmt::to_string(des);
}

void ResetStationConfigTask::run(void *arg)
{
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    InitConfig tmp;
    plug->getStationConfigPtr()->getStationInitConfig() = tmp;
    plug->getStationConfigPtr()->writeStationConfig();
    g_sucker_info.xRange = {50, 100, 200, 300};
    g_sucker_info.yRange = {50, 100, 200, 300};
    g_sucker_info.payLoad = {1, 0, 0, 170};
    g_sucker_info.tcpOffset = {0.0, 0.0,175.0,0.0,0.0,0.0};
    g_sucker_info.inputSignal = {true, false, false, false};
    g_sucker_info.outputSignal = {true, false, false, false};
    plug->getStationConfigPtr()->writeGripperConfig();
    this->setToEnd(StateTask::kStFinished);
}

}
