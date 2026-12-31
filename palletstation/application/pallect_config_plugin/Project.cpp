#include "Project.h"
#include "s/common/Core/Log.h"
#include "sapp/system/System.h"
#include "sapp/file_operation_plugin/FileOperationPlugin.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include "Globalization.h"
#include "s/common/Core/StringUtil.h"
#include "FileUtil.h"
#include <algorithm>
#include <ctime>

using namespace s::common;
using namespace std;

namespace sapp {
std::shared_ptr<Project> Project::_project;

Project::Project()
{

}

std::shared_ptr<Project> Project::getInstance()
{
    if(_project)
        return _project;

    if(!_project)
        _project = std::make_shared<Project>();

    return _project;
}

std::vector<ProjectSetting>& Project::getProjectSetting()
{
    if(!_projectLoaded)
        refreshProjectSetting();
    return _projectInfo;
}

void Project::refreshProjectSetting()
{
    vector<string> nameList;
    string folderPath = System::getInstance()->getProjectPath();
    FileOperationPlugin::getProjectList(nameList);
    std::sort(nameList.begin(), nameList.end());
    _projectInfo.clear();
    for (const auto& name : nameList) {
        if(name != "template" && isSafeFileName(name))
        {
            ProjectSetting tmp;
            string projectPath = folderPath + name + "/projectSetting.json";
            readProjectSetting(projectPath, tmp);
            tmp.name = name;
            _projectInfo.push_back(tmp);
        }
    }
    _projectLoaded = true;
}

void Project::setProjectSetting(std::vector<ProjectSetting> &value)
{
    _projectInfo = value;
    _projectLoaded = true;
}

int Project::addProject(const std::string &name, const std::string &description, bool newProject)
{
    if(!isSafeFileName(name) || name == "template")
        return -1;
    string tmp_path = System::getInstance()->getProjectPath() + "template";
    string new_path = System::getInstance()->getProjectPath() + name;
    if(newProject)
    {
        if(!copyPathRecursive(tmp_path, new_path))
        {
            return -1;
        }
    }

    time_t _time;
    time(&_time);
    ProjectSetting project;
    project.name = name;
    project.description = description;
    project.creationTime = _time;
    project.modifiedTime = _time;
    _projectInfo.push_back(project);
    std::string settingFile = new_path + "/projectSetting.json";
    saveProjectSetting(settingFile, project);
    return 0;
}

int Project::deleteProject(const string &name)
{
    if(!isSafeFileName(name) || name == "template")
        return -1;
    string project_path = System::getInstance()->getProjectPath() + name;
    if(FileOperationPlugin::directoryIsExist(project_path) == 0)
    {
        if(FileOperationPlugin::deleteDirectory(project_path) == 0)
        {
            auto itr = _projectInfo.begin();
            for (;itr != _projectInfo.end(); itr++) {
                if(itr->name == name)
                {
                    _projectInfo.erase(itr);
                    return 0;
                }
            }
        }
    }

    return -1;
}

int Project::renameProject(const string &name, const string &new_name)
{
    if(!isSafeFileName(name) || !isSafeFileName(new_name) || name == "template" || new_name == "template")
        return -1;
    auto itr = _projectInfo.begin();
    for (;itr != _projectInfo.end(); itr++) {
        if(itr->name == name)
        {
            string new_path = System::getInstance()->getProjectPath() + new_name;
            string old_path = System::getInstance()->getProjectPath() + name;
            if(FileOperationPlugin::renameDirectory(old_path, new_path) == 0)
            {
                itr->name = new_name;
                time_t _time;
                time(&_time);
                itr->modifiedTime = _time;
                std::string settingFile = new_path + "/projectSetting.json";
                saveProjectSetting(settingFile, *itr);
                return 0;
            }
            else
            {
                return -1;
            }
        }
    }

    return -1;
}

void Project::readSystemSetting(const string &path)
{
    // 判断文件夹是否存在
    if(0 == FileOperationPlugin::directoryIsExist(System::getInstance()->getProjectPath()))
    {
        rapidjson::Document dom;
        if(0 == FileOperationPlugin::fileIsExist(path))
        {
            if(0 == FileOperationPlugin::readJsonFromFile(dom, path))
            {
                if(dom.HasMember("project"))
                {
                    std::shared_ptr<PropertyBase> p_base =
                        ValueFactory::getValueTypeParse("String")->propertyFromDom("project", dom["project"]);
                    std::shared_ptr<Property<std::string>> params = static_pointer_cast<Property<std::string>>(p_base);
                }
                else
                {
                    Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), "projectInfo.json");
                }
            }
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), "projectInfo.json");
        }
    }
}

void Project::saveSystemSetting(const string &path)
{
    // 保存
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<SystemSetting>> systemSetting = std::make_shared<Property<SystemSetting>>("system", "", g_system_setting);
    ValueFactory::getValueTypeParse("SystemSetting")->propertyToDom(systemSetting, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("Failed to save file"), "systemSetting.json");
        return;
    }
}

int Project::editProjectSetting(string name, string info)
{
    auto itr = _projectInfo.begin();
    for (;itr != _projectInfo.end(); itr++) {
        if(itr->name == name)
        {
            itr->description = info;
            time_t _time;
            time(&_time);
            itr->modifiedTime = _time;
            string path = System::getInstance()->getProjectPath() + name;
            std::string settingFile = path + "/projectSetting.json";
            saveProjectSetting(settingFile, *itr);
            return 0;
        }
    }

    return -1;
}

void Project::saveProjectSetting(const string &path, const ProjectSetting &project)
{
    // 保存
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<ProjectSetting>> projectSetting = std::make_shared<Property<ProjectSetting>>("project", "", project);
    ValueFactory::getValueTypeParse("ProjectSetting")->propertyToDom(projectSetting, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("Failed to save file"), "projectSetting.json");
        return;
    }
}

int Project::readProjectSetting(const string &path, ProjectSetting &params)
{
    // 判断文件是否存在
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == FileOperationPlugin::readJsonFromFile(dom, path))
        {
            if(dom.HasMember("project"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("ProjectSetting")->propertyFromDom("project", dom["project"]);
                std::shared_ptr<Property<ProjectSetting>> param = static_pointer_cast<Property<ProjectSetting>>(p_base);
                params = *(param->getPtr().get());
                return 0;
            }
            else
            {
                Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), "projectSetting.json");
            }
        }
    }
    else
    {
        std::vector<std::string> sp = StringUtil::split(path, "/");
        time_t _time;
        time(&_time);
        params.name = sp[sp.size()-2];
        params.description = "";
        params.creationTime = _time;
        params.modifiedTime = _time;
        std::string settingFile = System::getInstance()->getProjectPath() + params.name + "/projectSetting.json";
        saveProjectSetting(settingFile, params);
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), "projectSetting.json");
    }

    return -1;
}

int Project::copyProject(const string &name, const string &target)
{
    string tmp_path = System::getInstance()->getProjectPath() + name;
    string new_path = System::getInstance()->getProjectPath() + target;
    if(FileOperationPlugin::directoryIsExist(tmp_path) != 0)
    {
        return -1;
    }

    if(FileOperationPlugin::directoryIsExist(new_path) == 0)
    {
        return -1;
    }

    if(FileOperationPlugin::copyDirectory(tmp_path, new_path) != 0)
    {
        return -1;
    }

    std::string settingFile = new_path + "/projectSetting.json";
    ProjectSetting project;
    readProjectSetting(settingFile, project);
    time_t _time;
    time(&_time);
    project.name = target;
    project.description = project.description;
    project.creationTime = _time;
    project.modifiedTime = _time;
    _projectInfo.push_back(project);
    saveProjectSetting(settingFile, project);
    return 0;
}



}

