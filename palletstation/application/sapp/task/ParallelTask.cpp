#include "ParallelTask.h"
#include "ServiceCall.h"
namespace  sapp{

ParalleTask::ParalleTask(const std::string &name):Task(name)
{
    _task_list.clear();
}

void ParalleTask::run(void *arg)
{
    for(int i=0;i<_task_list.size();i++)
    {
        _task_list[i]->setBlock(BlockType::None);
        ServiceCall::call(_task_list[i],SourceFrom::INTERNAL);
    }
    while(1)
    {
        bool end=true;
        for(int i=0;i<_task_list.size();i++)
        {
            if(!_task_list[i]->isEnded())
            {
                end=false;
                break;
            }
        }
        if(end)
            break;
        usleep(20000);
    }
    this->setToEnd(StateTask::kStFinished);
}

void ParalleTask::pushTask(std::shared_ptr<Task> task)
{
    _task_list.push_back(task);
}






}
