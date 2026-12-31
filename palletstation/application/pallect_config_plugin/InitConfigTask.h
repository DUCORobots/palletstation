#ifndef INITCONFIGTASK_H
#define INITCONFIGTASK_H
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
class AddConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    AddConfigTask():ShortTask("AddStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<AddConfigTask>(new AddConfigTask(*this));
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
    std::string _name = "";
};
/**
 * @brief 删除工程
 */
class DeleteConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    DeleteConfigTask():ShortTask("DeleteStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<DeleteConfigTask>(new DeleteConfigTask(*this));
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
    std::string _name = "";
};
/**
 * @brief 工程重命名
 */
class RenameConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    RenameConfigTask():ShortTask("RenameStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RenameConfigTask>(new RenameConfigTask(*this));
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
    std::string _name = "";
    std::string _newName = "";
};
/**
 * @brief 切换工程
 */
class SwitchConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    SwitchConfigTask():ShortTask("SwitchStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SwitchConfigTask>(new SwitchConfigTask(*this));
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
        _name = name;
    }

private:
    /**
     * @brief 文件路径
     */
    std::string _name;
};
/**
 * @brief 获取工程列表
 */
class GetStationConfigListTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    GetStationConfigListTask():ShortTask("GetStationConfigList"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetStationConfigListTask>(new GetStationConfigListTask(*this));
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
    std::vector<std::string> _list;
    std::vector<bool> _custom;
};
/**
 * @brief 导出工程
 */
class ExportStationConfig : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    ExportStationConfig():ShortTask("ExportStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ExportStationConfig>(new ExportStationConfig(*this));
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
    std::string _name = "";
    std::string _exportPath = "";
};
/**
 * @brief 导入工程
 */
class ImportStationConfig : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    ImportStationConfig():ShortTask("ImportStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ImportStationConfig>(new ImportStationConfig(*this));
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
    std::string _path = "";
    std::string _name = "";
};
/**
 * @brief 保存工程
 */
class SaveConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    SaveConfigTask():ShortTask("SaveStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveConfigTask>(new SaveConfigTask(*this));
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
 * @brief 重置当前工站配置
 */
class ResetStationConfigTask : public ShortTask
{
public:
    /**
     * @brief 构造函数
     */
    ResetStationConfigTask():ShortTask("ResetStationConfig"){}
    /**
     * @brief copy
     * @return
     */
    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ResetStationConfigTask>(new ResetStationConfigTask(*this));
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
}
#endif // INITCONFIGTASK_H

