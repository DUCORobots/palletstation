#ifndef SAPP_PLUGIN_H
#define SAPP_PLUGIN_H
#include <memory>
#include <string>
#include <vector>
#include "s/common/Core/PropertyMap.h"
#include <pluma/Pluma.hpp>

namespace  sapp{

class BlockTask;
class Task;
class FileManagementInterface;
class BlockTaskProvider;
class Plugin:public std::enable_shared_from_this<Plugin>
{
public:
    Plugin();
    Plugin(const std::string &name);

    std::string getName();

    virtual int init()=0;

    virtual int load()=0;

    virtual int unload()=0;

    virtual bool readForUnload();

    virtual int registerHandle()=0;

    virtual int save();

    virtual int readFromFile(){}



    virtual ~Plugin();

    int uninstallPlugin();

    int setPluginMap(std::shared_ptr<s::common::PropertyMap> table);

    std::shared_ptr<s::common::PropertyMap> getPluginMap();



protected:
     std::string _name;

     int registerTask(std::shared_ptr<Task>task);

     int uninstallTask(const std::string &name);

     std::shared_ptr<s::common::PropertyMap> _page_table;

     std::vector<std::shared_ptr<Task> >_task_list;

     //std::vector<std::shared_ptr<BlockTaskProvider> >_algTask_list;

     std::recursive_mutex _mu;

     std::shared_ptr<FileManagementInterface> _file_manage;


};
PLUMA_PROVIDER_HEADER(Plugin);


}

#endif
