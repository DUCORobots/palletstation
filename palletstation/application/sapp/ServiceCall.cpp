#include "ServiceCall.h"
#include "Dispatcher.h"
#include "s/common/Core/Log.h"
using namespace s::common;
namespace  sapp{

std::shared_ptr<Dispatcher> ServiceCall::dispather;

void ServiceCall::registerTaskDispatcher(std::shared_ptr<Dispatcher> d)
{
    dispather = d;
}
StateTask ServiceCall::call(std::shared_ptr<Task> task, Task::SourceFrom source_from)
{
    task->setSourceFrom(source_from);
    if(!task->checkValid())
    {
        Log::error(USER_LOG,"[System][0x03010006]task params illegal");
        task->setToEnd(Task::StateTask::kStParameterMismatch);
        return Task::StateTask::kStParameterMismatch;
    }
    dispather->addTask(task);
    if(task->getBlockType()==Task::BlockType::Block)
        return task->waitForEnd();
    return StateTask::kStIdle;
}


}
