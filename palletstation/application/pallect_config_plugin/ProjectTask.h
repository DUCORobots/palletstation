#ifndef PROJECTTASK_H
#define PROJECTTASK_H
#include <string>
#include "task/ShortTask.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/Log.h"
#include "common.h"
#include <vector>

namespace  sapp {

class Task;

/**
 * @brief 创建新工程
 */
class AddProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    AddProjectTask():ShortTask("AddProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<AddProjectTask>(new AddProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

private:
    /**
     * @brief 工程名称
     */
    std::string _projectName = "";
    std::string _description = "";
};
/**
 * @brief 删除工程
 */
class DeleteProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    DeleteProjectTask():ShortTask("DeleteProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<DeleteProjectTask>(new DeleteProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

private:
    /**
     * @brief 工程名称
     */
    std::string _projectName = "";
};
/**
 * @brief 工程重命名
 */
class RenameProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    RenameProjectTask():ShortTask("RenameProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RenameProjectTask>(new RenameProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

private:
    /**
     * @brief 工程名称
     */
    std::string _projectName = "";
    std::string _newProjectName = "";
};
/**
 * @brief 切换工程
 */
class SwitchProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    SwitchProjectTask():ShortTask("SwitchProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SwitchProjectTask>(new SwitchProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

    inline void setTaskData(const std::string& name)
    {
        _projectName = name;
    }

private:
    /**
     * @brief 文件路径
     */
    std::string _projectName;
};
/**
 * @brief 获取工程列表
 */
class GetProjectListTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    GetProjectListTask():ShortTask("GetProjectList"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetProjectListTask>(new GetProjectListTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 数据传送到前端
     * @return
     */
    virtual int handleOutput();

private:
    /**
     * @brief 文件路径
     */
    std::vector<ProjectSetting> _projecList;
};
/**
 * @brief 导出工程
 */
class ExportProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    ExportProjectTask():ShortTask("ExportProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ExportProjectTask>(new ExportProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

private:
    /**
     * @brief 文件路径
     */
    std::string _projectName = "";
    std::string _exportPath = "";
};
/**
 * @brief 导入工程
 */
class ImportProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    ImportProjectTask():ShortTask("ImportProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ImportProjectTask>(new ImportProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleInput();

private:
    /**
     * @brief 文件路径
     */
    std::string _projectPath = "";
    std::string _projectName = "";
};

/**
 * @brief 查找工程
 */
class FindProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    FindProjectTask():ShortTask("FindProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<FindProjectTask>(new FindProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 数据传送到前端
     * @return
     */
    virtual int handleInput();
    /**
     * @brief 前端传递的参数
     * @return
     */
    virtual int handleOutput();

private:
    /**
     * @brief 文件路径
     */
    std::string _projectName = "";
};

/**
 * @brief 保存工程
 */
class SaveProjectTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    SaveProjectTask():ShortTask("SaveProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveProjectTask>(new SaveProjectTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
};

/**
 * @brief 编辑工程描述信息
 */
class EditProjectInfo : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    EditProjectInfo():ShortTask("EditProjectInfo"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<EditProjectInfo>(new EditProjectInfo(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 数据传送到前端
     * @return
     */
    virtual int handleInput();
private:
    std::string _projectName = "";
    std::string _description = "";
};

/**
 * @brief 复制工程
 */
class CopyProject : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    CopyProject():ShortTask("CopyProject"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<CopyProject>(new CopyProject(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 数据传送到前端
     * @return
     */
    virtual int handleInput();
private:
    std::string _projectName = "";
    std::string _targetName = "";
};
}
#endif // PROJECTTASK_H
