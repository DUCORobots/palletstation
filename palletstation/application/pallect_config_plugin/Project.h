#ifndef PROJECT_H
#define PROJECT_H
#include <string>
#include "task/ShortTask.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/Log.h"
#include "common.h"
#include "SerializeInterface/SerializeInterface.h"

namespace  sapp {

class Project
{
public:
    /**
     * @brief 构造函数
     */
    Project();
    /**
     * @brief 全局唯一对象
     * @return
     */
    static std::shared_ptr<Project> getInstance();
    /**
     * @brief 获取工程列表
     * @return
     */
    std::vector<ProjectSetting>& getProjectSetting();
    /**
     * @brief 重新扫描工程目录并刷新缓存
     */
    void refreshProjectSetting();
    /**
     * @brief 设置工程列表
     * @param value
     */
    void setProjectSetting(std::vector<ProjectSetting> &value);
    /**
     * @brief add project
     *
     * @param template_name project template name
     * @param name project name
     * @return int 0:success not 0:error id
     */
    int addProject(const std::string &name, const std::string &description, bool newProject = true);
    /**
     * @brief delete project
     *
     * @param name project name
     * @return int 0:success not 0:error id
     */
    int deleteProject(const std::string &name);
    /**
     * @brief rename project
     *
     * @param name project name
     * @param new_name new project name
     * @return int 0:success not 0:error id
     */
    int renameProject(const std::string &name, const std::string &new_name);
    /**
     * @brief find project
     *
     * @param name project name
     * @return bool
     */
    bool findProject(const std::string &name);
    /**
     * @brief readSystemSetting
     * @param path
     */
    void readSystemSetting(const std::string &path);
    /**
     * @brief saveSystemSetting
     * @param path
     */
    void saveSystemSetting(const std::string &path);
    /**
     * @brief editProjectSetting
     * @param name
     * @param info
     * @return
     */
    int editProjectSetting(std::string name, std::string info);
    /**
     * @brief saveProjectSetting
     * @param path
     * @return
     */
    void saveProjectSetting(const std::string &path, const ProjectSetting &project);
    /**
     * @brief readProjectSetting
     * @param path
     */
    int readProjectSetting(const std::string &path, ProjectSetting &params);
    /**
     * @brief copyProject
     * @param name
     * @param target
     * @return
     */
    int copyProject(const std::string &name, const std::string &target);


private:
    bool _projectLoaded = false;
    std::vector<ProjectSetting> _projectInfo;
    static std::shared_ptr<Project> _project;
};
}
#endif // PROJECT_H
