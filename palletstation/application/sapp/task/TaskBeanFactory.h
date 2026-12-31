/** @file TaskBeanFactory.h
 *  @brief task factory
 *  @author hansonglin
 *  @date 2019
 *  @version 0.1.0
 *  @copyright Copyright(C)2019,SIASUN CO.,LTD.
 */
#ifndef SAPP_TASKBEANFACTORY_H
#define SAPP_TASKBEANFACTORY_H

#include <mutex>
#include <map>
#include <memory>
namespace  sapp{

class Task;
class BlockTask;
/**
 * @brief task factory
 * you can generate a task from factory(using a string name)
 *
 */
class TaskBeanFactory
{
public:
    /**
     * @brief register task(binging a name with a task)
     *
     * @param name task name
     */
    static int registerTask(const std::string &name,std::shared_ptr<Task> task);

    static  int uninstallTask(const std::string & name);


    /**
     * @brief generate a task from factory by name
     *
     * @param name
     * @return std::shared_ptr<Task>
     */
    static std::shared_ptr<Task> createTaskByName(const std::string& name);


private:

    static std::map<std::string, std::shared_ptr<Task> >s_task_map; /**< task list*/
    static std::recursive_mutex s_mu;



};


}


#endif // AUXILIARYSERIALIZE_H
