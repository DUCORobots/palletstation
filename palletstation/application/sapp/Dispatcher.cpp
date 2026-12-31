// ------------------------------------------------------------
// Copyright(C)2019,SIASUN CO.,LTD.
// File Name:   task_dispatcher.cc
// Description: Dispatch corresponding tasks to corresponding
//              handles and manage task lists,
//              including active list
// Version: 0.1.0          Author:             Data:2019.7.2
// ------------------------------------------------------------

#include "Dispatcher.h"
#include <thread>
#include <mutex>
#include <iostream>
#include <iterator>
//#include <functional>
#include "thread_pool/ThreadPool.h"
#include "spdlog/spdlog.h"
#include "s/common/Core/Log.h"
using namespace std;
using namespace s::common;
namespace  sapp{

Dispatcher::Dispatcher(std::shared_ptr<ThreadPool> pool)
    : _active_task_list_thread(),
      _active(false),_thread_pool(pool)
{}

Dispatcher::~Dispatcher()
{
    clean();
    deactivate();
}




bool Dispatcher::addTask(std::shared_ptr<Task> task)
{
    if (_active) {
        std::lock_guard<std::recursive_mutex> lock(_active_task_mutex);
        addNoneBlockTaskToQueue(task);
        if (task) {
            if(_thread_pool && _thread_pool->addTask(task))
            {
                _active_task_list.push_back(task);
                //Log::debug(USER_LOG,"[System]add task:{}",task->getName());
                return true;
            }
            else
            {
                Log::error(USER_LOG,"[System][0x03010004]Unregistered task or queue is full");
                return false;
            }
        }
    } else {
        task->setToEnd(StateTask::kStIllegal);
        task->notifyTaskEnd();
        return false;
    }
}

bool Dispatcher::clean()
{
    std::lock_guard<std::recursive_mutex> lock(_active_task_mutex);
    _active_task_list.clear();
    return true;
}

bool Dispatcher::activate() {
    _active = true;
    _post_processing_thread=std::thread(&Dispatcher::postProcessingFun, this);
    if(_active_task_list_thread.get_id() == std::thread::id() ) {
        _active_task_list_thread = std::thread(&Dispatcher::manageActiveTaskList, this);
    } else {
        // TODO: Some thread exist
        ;
    }
    return true;
}

bool Dispatcher::deactivate() {
    _active = false;
    if(_active_task_list_thread.joinable()) {
        _active_task_list_thread.join();
    } else {

    }
    return true;
}



const Dispatcher::ActiveTaskList &Dispatcher::getActiveList()
{
    std::lock_guard<std::recursive_mutex> lock_active(_active_task_mutex);
    return _active_task_list;
}


void Dispatcher::addNoneBlockTaskToQueue(std::shared_ptr<Task> task)
{
    std::lock_guard<std::recursive_mutex> lock(_active_task_mutex);
    if(task->getSourceFrom()!=SourceFrom::UI && task->getBlockType()==BlockType::None)
    {
        _waitfor_inquire_task_queue[task->getId()]=task;
    }
    while(_waitfor_inquire_task_queue.size()>MAXNONEBLOCKTASKQUEUE)
        _waitfor_inquire_task_queue.erase(_waitfor_inquire_task_queue.begin());
}

std::shared_ptr<Task> Dispatcher::getNoneBlockTask(unsigned int id)
{
    std::lock_guard<std::recursive_mutex> lock(_active_task_mutex);
    if(_waitfor_inquire_task_queue.find(id)!=_waitfor_inquire_task_queue.end())
        return _waitfor_inquire_task_queue[id];
    return nullptr;
}

void Dispatcher::postProcessingFun()
{
    while(_active) {
        std::shared_ptr<Task> task=nullptr;
        {
            std::lock_guard<std::recursive_mutex> lock_active(_active_task_mutex);
            if(!_post_processing_list.empty())
            {
                task=_post_processing_list.front();
                _post_processing_list.pop_front();
            }
        }
        if(task)
            task->getFinishCallBack()(task);
        usleep(10000);
    }
}


void Dispatcher::manageActiveTaskList() {
    while(_active) {
        {
            std::lock_guard<std::recursive_mutex> lock_active(_active_task_mutex);
            if (!_active_task_list.empty()) {
                for (auto it =_active_task_list.begin();it!=_active_task_list.end();) {
                    //std::cout<<(*it)->getTaskState()<<(*it)->getName()<<std::endl;
                    long time_out=(*it)->getTimeOut();
                    long run_time=(*it)->calculateRunTime();
                    if(time_out>0 && run_time>time_out*1000)
                    {
                        (*it)->setTimeOutTag(true);
                        (*it)->setToEnd(StateTask::kStTimeOut);
                    }
                    if ((*it)->isEnded()) {
                        //Log::debug(USER_LOG,"[System]finish task:{},state{}",(*it)->getName(),(*it)->getTaskState());
                        (*it)->notifyTaskEnd();
                        if((*it)->getFinishCallBack())
                        {
                            _post_processing_list.push_back(*it);
                        }
                        if((*it)->needSync())
                            sync();
                        it=_active_task_list.erase(it);
                    } else {
                        ++it;
                    }

                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

std::shared_ptr<Task> Dispatcher::findCertainTask(const std::string& name)
{
    std::lock_guard<std::recursive_mutex> lock_active(_active_task_mutex);
    for (auto it =_active_task_list.begin();it!=_active_task_list.end();) {
       if((*it)->getName()==name)
           return (*it);
    }
    return nullptr;
}



}
