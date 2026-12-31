#ifndef SAPP_SYSTEM_PAGE_H
#define SAPP_SYSTEM_PAGE_H
#include "s/common/Core/PropertyBase.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/PropertyList.h"

#include <boost/mpl/clear.hpp>
#include <memory>
#include <string>
#include <thread>

namespace sapp {
class BlockTask;
class Plugin;
class Dispatcher;
class ThreadPool;
class APIVisionServer;
class WebServer;
class ProgramPlugin;
class ProgramPluginSerialize;
class DevicePluginSerialize;
class System
{
public:
    enum ProjectState
    {
        ProjectRunning,
        ProjectStopping,
        ProjectStopped,
    };

    static std::shared_ptr<System> getInstance();

    s::common::PropertyBase::Ptr findProperty(const std::string &name);

    s::common::PropertyBase::Ptr findPropertyByUUID(const std::string & uuid);


    int initProperty();
    int init();

    int addPlugin(std::shared_ptr<Plugin> plugin);

    std::shared_ptr<Plugin> getPlugin(const std::string &name);

    int uninstallPlugin(const std::string &plugin_name);

    int run(int nArgc, char *ppArgv[]);

    std::shared_ptr<s::common::PropertyMap> getMap(const std::string &name);

    void setRootPath(const std::string &path);

    std::string getRootPath();

    void setCurrentProject(std::string project);

    std::string getCurrentProject();

    std::string getProjectPath();

    std::string getCurrentProjectPath();
    std::shared_ptr<ProgramPluginSerialize> _program_plugin_serialize;
    std::shared_ptr<DevicePluginSerialize>  _device_plugin_serialize;

    void userLogInit();

    void systemThreadFun();

    bool system_thread_stop=false;

    std::vector<std::shared_ptr<Plugin>> getPluginList();

    void writeVersion();

    void checkManager();

    ProjectState project_state;

    static pid_t getProcessPidByName(const char *proc_name);

    void initPushToUiData();

    void updateSystemMap();

    void startThread();

    std::shared_ptr<s::common::PropertyMap> getSystemMap() {
        return _system_p_map;
    }

    /// 设置参数, 如果该参数存在则设置参数值为新值，不存在则添加
    template<typename T>
    void setSystemMap(const std::string &name, const T &value) {
        if(name.empty() || " " == name) {
            return ;
        }
        if(nullptr == _system_p_map) {
            _system_p_map = std::make_shared<s::common::PropertyMap>();
        }
        if(_system_p_map->has(name)) {
            _system_p_map->set(name, value);
        }
        else {
            _system_p_map->add(name, "", value);
        }
    }

    std::string update_path;

    std::vector<std::string> errorLogList;        // 故障信息列表 在待机状态清除
    int                      flush_time_ms = 200; // 推送时间(ms)
    static std::mutex s_mutex;

protected:
    s::common::PropertyBase::Ptr findProperty(std::shared_ptr<s::common::PropertyMap> pro, std::vector<std::string> &v_name);
    s::common::PropertyBase::Ptr findProperty(std::shared_ptr<s::common::PropertyList> pro, std::vector<std::string> &v_name);

    s::common::PropertyBase::Ptr findPropertyByUUID(std::shared_ptr<s::common::PropertyMap> pro,const std::string &uuid);
    s::common::PropertyBase::Ptr findPropertyByUUID(std::shared_ptr<s::common::PropertyList> pro,const std::string &uuid);



    std::shared_ptr<s::common::PropertyMap> _root_map;

    std::shared_ptr<s::common::PropertyMap>              _system_p_map;    // 推送给前端的数据
    std::vector<std::shared_ptr<s::common::PropertyMap>> _plugin_p_map;
    std::vector<std::shared_ptr<Plugin>>       _plugin_table;

    std::recursive_mutex _mu;

    std::shared_ptr<ThreadPool> _thread_pool;
    std::shared_ptr<Dispatcher> _dispatcher;

    static std::shared_ptr<System> _system;

    std::shared_ptr<ProgramPlugin> program_plugin;

    std::string _root_path;


    std::thread *_th;

    std::shared_ptr<APIVisionServer> _api_rpc_server;
    std::shared_ptr<WebServer> _web_server;
    std::shared_ptr<WebServer> _web_server2;
    std::string _current_project;
    std::shared_ptr<s::common::Property<s::common::PropertyMap> > _pushPro = nullptr;


};

}    // namespace sapp
#endif
