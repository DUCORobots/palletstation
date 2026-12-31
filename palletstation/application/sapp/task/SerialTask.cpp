#include "SerialTask.h"
#include "ServiceCall.h"

namespace  sapp{

SerialTask::SerialTask(const std::string &name):Task(name)
{
    _task_list.clear();
}

void SerialTask::run(void*arg)
{
    for(int i=0;i<_task_list.size();i++)
    {
        _task_list[i]->setBlock(BlockType::Block);
        ServiceCall::call(_task_list[i],SourceFrom::INTERNAL);
        if(_task_list[i]->getTaskState()!=StateTask::kStFinished)
            this->setToEnd(StateTask::kStError);
    }
    this->setToEnd(StateTask::kStFinished);
}

void SerialTask::pushTask(std::shared_ptr<Task> task)
{
    _task_list.push_back(task);
}































}
