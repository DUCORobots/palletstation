#include "TaskBeanFactory.h"
#include <exception>
#include <rapidjson/document.h>
#include "task/Task.h"
namespace  sapp{
std::recursive_mutex TaskBeanFactory::s_mu;
std::map<std::string, std::shared_ptr<Task> > TaskBeanFactory::s_task_map;

int TaskBeanFactory::registerTask(const std::string &name, std::shared_ptr<Task> task)
{
    std::lock_guard<std::recursive_mutex> lock(s_mu);
    s_task_map[name]=task;
    return 0;
}

int TaskBeanFactory::uninstallTask(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(s_mu);
    s_task_map.erase(s_task_map.find(name));
    return 0;
}



std::shared_ptr<Task> TaskBeanFactory::createTaskByName(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(s_mu);
    if(s_task_map.find(name)==s_task_map.end())
    {
        return nullptr;
    }
    return s_task_map[name]->copy();
}


}
