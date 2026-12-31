#ifndef SAPP_SERIAL_TASK_H
#define SAPP_SERIAL_TASK_H
#include <vector>
#include "Task.h"
namespace  sapp{

class SerialTask:public Task
{
public:
    SerialTask(const std::string &name);

    void run(void *arg) override;

    void pushTask(std::shared_ptr<Task>task);

protected:

    std::vector<std::shared_ptr<Task> >_task_list;



};











}
#endif
