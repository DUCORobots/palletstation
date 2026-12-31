#include "StartControl.h"
#include "sapp/file_operation_plugin/FileOperationPlugin.h"
#include "sapp/system/System.h"
#include "s/common/Core/Log.h"
#include "pallect_config_plugin/PallectConfigPlugin.h"
#include "sapp/device_interface/Device.h"
#include "pallect_config_plugin/WebServerMES.h"
#include <dirent.h>
#include <fcntl.h>
#include <functional>
#include <iostream>
#include <sys/stat.h>
#include <thread>
#include <unistd.h>


using namespace s::common;
using namespace s::device;
using namespace std;

namespace sapp {

void StartControl::init()
{
    sapp::System::getInstance()->init();
}

void StartControl::load() {}

void StartControl::run(int nArgc, char *ppArgv[])
{
    std::string path;
    if(nArgc > 1) {
        path = ppArgv[1];
    }
    else {
        std::cout << "运行配置中没有设置文件系统的目录, 请设置文件系统的目录后再运行" << std::endl;
        return;
    }
    path = path + "/DMPallectFileSystem";
    sapp::System::getInstance()->setRootPath(path);
    sapp::System::getInstance()->userLogInit();
    sapp::System::getInstance()->initPushToUiData();
    Log::debug(USER_LOG, "[System]Add file plugin");
    std::shared_ptr<FileOperationPlugin> file_plugin = std::make_shared<FileOperationPlugin>("file_plugin");
    sapp::System::getInstance()->addPlugin(file_plugin);

    Log::debug(USER_LOG, "[System]Add Pallect Config Plugin");
    std::shared_ptr<PallectConfigPlugin> pallect_cnf_plugin = std::make_shared<PallectConfigPlugin>("pallect_config_plugin");
    sapp::System::getInstance()->addPlugin(pallect_cnf_plugin);
    pallect_cnf_plugin->setDefaultState();

    if(-1 == sapp::System::getInstance()->run(nArgc, ppArgv))
        return;

    std::shared_ptr<WebServerMES> webServerMes = std::make_shared<WebServerMES>(WEBPORT_RECV_TASK_MES);
    webServerMes->run();

    while(1)
    {
        logClear();
        sleep(43200);
    }
}

void StartControl::logClear()
{
    Log::debug(USER_LOG, "[System]start logClear ...");
    time_t     timer = time(NULL);
    struct tm *localtm;
    localtm = localtime(&timer);
    char time[50];
    memset(time, 0, 50);
    strftime(time, 50, "%Y-%m-%d", localtm);

    struct dirent **namelist;
    std::string path=System::getInstance()->getRootPath()+"/logs";
    int n = scandir(path.c_str(), &namelist, 0, alphasort);
    std::vector<std::string> user_log;
    std::string              log;
    if(n >= 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(namelist[i]->d_type == 8 &&  static_cast<std::string>(namelist[i]->d_name) != "." && static_cast<std::string>(namelist[i]->d_name) != ".."){
                log=namelist[i]->d_name;
                if(log.find("user")!=log.npos)
                {
                    user_log.push_back(log);
                }
            }
            free(namelist[i]);
        }
    }

    std::string now_user_log = (std::string) "user_" + time;
    user_log.erase(std::find(user_log.begin(), user_log.end(), now_user_log), user_log.end());
    int log_days = 30;
    if(user_log.size() > log_days)
    {
        for(int i = 0; i <= user_log.size() - log_days; i++)
        {
            std::string del_name = System::getInstance()->getRootPath() + "/logs/" + user_log[i];
            FileOperationPlugin::deleteFile(del_name.c_str());
        }
    }
}

}    // namespace sapp
