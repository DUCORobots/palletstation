#ifndef SAPP_SERVICECALL_H
#define  SAPP_SERVICECALL_H
#include <memory>
#include "task/Task.h"
namespace  sapp{
class Dispatcher;
class ServiceCall {
public:
    /**
     * @brief Constructor
     *
     */
    ServiceCall();
    /**
     * @brief
     *
     */
    ~ServiceCall();

    static std::shared_ptr<Dispatcher> dispather; /**< event distributor */

    /**
     * @brief register event distributor
     *
     * @param d
     */
    static void registerTaskDispatcher(std::shared_ptr<Dispatcher> d);

    /**
     * @brief Task call interface
     *
     * @param task
     * @param source_from Task source
     * @param device_num  Device number corresponding to the task
     */
    static StateTask call(std::shared_ptr<Task> task, Task::SourceFrom source_from);
private:

};
}

#endif //TASK_H
