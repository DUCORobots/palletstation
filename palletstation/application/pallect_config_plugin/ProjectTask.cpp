#include "ProjectTask.h"
#include "PallectConfigPlugin.h"
#include <sys/stat.h>
#include "sapp/system/System.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include "Project.h"
#include "FileUtil.h"
#include <fstream>
#include <istream>
#include <iostream>
#include <regex>
#include "s/common/Core/StringUtil.h"

#define MKDIR_MODEL (S_IRWXU | S_IRWXG | S_IRWXO)

using namespace s::common;
using namespace std;
using namespace sapp;


std::string AddProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "AddProjectTask: name: {}", _projectName);
    return fmt::to_string(des);
}

void AddProjectTask::run(void *arg)
{
    if(Project::getInstance()->addProject(_projectName, _description) == 0)
    {
        this->setToEnd(StateTask::kStFinished);
    }
    else
    {
        this->setToEnd(StateTask::kStError);
    }
}

int AddProjectTask::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    _description = this->getInputList()->get<string>("description");
    return 0;
}

string DeleteProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "DeleteProjectTask: name: {}", _projectName);
    return fmt::to_string(des);
}

void DeleteProjectTask::run(void *arg)
{
    if(Project::getInstance()->deleteProject(_projectName) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int DeleteProjectTask::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    return 0;
}

string RenameProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "RenameProjectTask: newName: {}", _newProjectName);
    return fmt::to_string(des);
}

void RenameProjectTask::run(void *arg)
{
    if(Project::getInstance()->renameProject(_projectName, _newProjectName) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int RenameProjectTask::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    _newProjectName = this->getInputList()->get<string>("newName");
    return 0;
}

string SwitchProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "RenameProjectTask: name: {}", _projectName);
    return fmt::to_string(des);
}

void SwitchProjectTask::run(void *arg)
{
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug->switchProject(_projectName) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int SwitchProjectTask::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    return 0;
}

string GetProjectListTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "GetProjectListTask");
    return fmt::to_string(des);
}

void GetProjectListTask::run(void *arg)
{
    // 每次前端拉取工程列表时重新扫描工程目录，避免 U 盘导入/外部拷贝后列表缓存过期
    Project::getInstance()->refreshProjectSetting();
    _projecList = Project::getInstance()->getProjectSetting();
    this->setToEnd(StateTask::kStFinished);
}

int GetProjectListTask::handleOutput()
{
    this->getOutputList()->add("list", "", _projecList);
    return 0;
}


string ExportProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "ExportProjectTask: name: {}", _projectName);
    return fmt::to_string(des);
}

void ExportProjectTask::run(void *arg)
{
    std::string folder_path = System::getInstance()->getProjectPath() + _projectName;
    if(FileOperationPlugin::exportDirectory(folder_path, _exportPath) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int ExportProjectTask::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    _exportPath = this->getInputList()->get<string>("path");
    return 0;
}

string ImportProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "ImportProjectTask: path: {}, name: {}", _projectPath, _projectName);
    return fmt::to_string(des);
}

void ImportProjectTask::run(void *arg)
{
    std::string project_path = "";
    std::string name;
    if(_projectName == "")
    {
        std::vector<std::string> sp = StringUtil::split(_projectPath, "/");
        if(sp.empty())
        {
            this->setToEnd(StateTask::kStError);
            return;
        }
        auto index = sp[sp.size() - 1].find_last_of(".");
        if(index == string::npos)
        {
            Log::error(USER_LOG, "[Project] Invalid import archive name:{}", _projectPath);
            this->setToEnd(StateTask::kStError);
            return;
        }
        // 兼容 .tar.gz / .tgz / .tar 等压缩包后缀
        const std::string archiveName = sp[sp.size() - 1];
        if(archiveName.size() >= 7 && archiveName.compare(archiveName.size() - 7, 7, ".tar.gz") == 0)
            index = archiveName.size() - 7;
        else if(archiveName.size() >= 4 && archiveName.compare(archiveName.size() - 4, 4, ".tgz") == 0)
            index = archiveName.size() - 4;
        else if(archiveName.size() >= 4 && archiveName.compare(archiveName.size() - 4, 4, ".tar") == 0)
            index = archiveName.size() - 4;

        name = archiveName.substr(0, index);
        project_path = System::getInstance()->getProjectPath() + name;
    }
    else
    {
        name = _projectName;
        project_path = System::getInstance()->getProjectPath() + name;
    }

    if(!isSafeFileName(name) || name == "template")
    {
        Log::error(USER_LOG, "[Project] Invalid project name when importing:{}", name);
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(0 == FileOperationPlugin::fileIsExist(project_path))
    {
        Log::error(USER_LOG, "[Project] Project already exists:{}", project_path);
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(0 != FileOperationPlugin::importCompressedFile(_projectPath, project_path))
    {
        Log::error(USER_LOG, "[Project] Import project failed:{} -> {}", _projectPath, project_path);
        this->setToEnd(StateTask::kStError);
        return;
    }

    // 导入完成后重新扫描工程目录，确保前端工程列表立即看到新工程
    Project::getInstance()->refreshProjectSetting();
    this->setToEnd(StateTask::kStFinished);
}

int ImportProjectTask::handleInput()
{
    _projectPath = this->getInputList()->get<string>("path");
    _projectName = this->getInputList()->get<string>("name");
    return 0;
}

string SaveProjectTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "SaveProjectTask");
    return fmt::to_string(des);
}

void SaveProjectTask::run(void *arg)
{
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    plug->save();
    this->setToEnd(StateTask::kStFinished);
}

string EditProjectInfo::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "EditProjectInfo:");
    return fmt::to_string(des);
}

void EditProjectInfo::run(void *arg)
{
    int result = Project::getInstance()->editProjectSetting(_projectName, _description);
    if(result == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int EditProjectInfo::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    _description = this->getInputList()->get<string>("description");
    return 0;
}

string CopyProject::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "CopyProject: name {}, target {}", _projectName, _targetName);
    return fmt::to_string(des);
}

void CopyProject::run(void *arg)
{
    int result = Project::getInstance()->copyProject(_projectName, _targetName);
    if(result == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int CopyProject::handleInput()
{
    _projectName = this->getInputList()->get<string>("name");
    _targetName = this->getInputList()->get<string>("target");
    return 0;
}
