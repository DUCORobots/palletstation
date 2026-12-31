#include "Plugin.h"
#include "task/TaskBeanFactory.h"
#include "task/Task.h"

namespace sapp {

Plugin::Plugin() {}

Plugin::Plugin(const std::string &name) : _name(name) {}

std::string Plugin::getName()
{
    return _name;
}

bool Plugin::readForUnload()
{
    return true;
}

int Plugin::save()
{
    return 0;
}

Plugin::~Plugin()
{
    uninstallPlugin();
}

int Plugin::registerTask(std::shared_ptr<Task> task)
{
    TaskBeanFactory::registerTask(task->getName(),task);
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _task_list.push_back(task);
    task->setPlugin(shared_from_this());
    return 0;
}

int Plugin::uninstallTask(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    TaskBeanFactory::uninstallTask(name);
    return 0;
}

int Plugin::uninstallPlugin()
{
    for(int i = 0; i < _task_list.size(); i++)
        this->uninstallTask(_task_list[i]->getName());
//    for(int i = 0; i < _algTask_list.size(); i++)
//        this->uninstallTask(_algTask_list[i]->getSubName());
    _page_table->clear();
    return 0;
}

int Plugin::setPluginMap(std::shared_ptr<s::common::PropertyMap> table)
{
    this->_page_table = table;
    return 0;
}

std::shared_ptr<s::common::PropertyMap> Plugin::getPluginMap()
{
    return _page_table;
}

PLUMA_PROVIDER_SOURCE(Plugin, 1, 1);

}    // namespace sapp
