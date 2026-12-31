#ifndef SAPP_PARALLER_TASK_H
#define SAPP_PARALLER_TASK_H
#include <vector>
#include "Task.h"
namespace  sapp{


class ParalleTask:public Task
{
public:
    ParalleTask(const std::string &name);

    void run(void *arg) override;

    void pushTask(std::shared_ptr<Task>task);

protected:

    std::vector<std::shared_ptr<Task> >_task_list;



};













































}
#endif
