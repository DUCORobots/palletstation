#include "ThreadPool.h"
#include "task/Task.h"

using namespace std;
namespace sapp
{
void ThreadPool::addThread(unsigned short size)
{

    for (; _pool.size() < THREADPOOL_MAX_NUM && size > 0; --size)
    {   //增加线程数量,但不超过 预定义数量 THREADPOOL_MAX_NUM
        std::thread *t=new std::thread(std::bind(&ThreadPool::threadFun,this));
        _pool.push_back(t);
        _idlThrNum++;

    }
}

void ThreadPool::threadFun()
{
    while (_run)
    {
        std::shared_ptr<Task> task=nullptr; // 获取一个待执行的 task
        {
            // unique_lock 相比 lock_guard 的好处是：可以随时 unlock() 和 lock()
            unique_lock<mutex> lock{ _lock };
            _task_cv.wait(lock, [this]{
                return !_run || !_tasks.empty();
            }); // wait 直到有 task
            if (!_run && _tasks.empty())
                return;
            task =_tasks.front(); // 按先进先出从队列取一个 task
            _tasks.pop();
        }
        _idlThrNum--;
        if(task)
        {
            task->setTaskState(StateTask::kStRunning);
            try {
                task->run();//执行任务
            }
            catch(...)
            {
                std::string error=(std::string)"task run failed("+task->getName()+")";
                //spdlog::get("user_logger")->error(error);
            }
        }
        _idlThrNum++;
    }
}

ThreadPool::~ThreadPool()
{
    {
        _run=false;
        _task_cv.notify_all(); // 唤醒所有线程执行
        for (std::thread*& thread : _pool) {
            //thread.detach(); // 让线程“自生自灭”
            if(thread->joinable())
                thread->join(); // 等待任务结束， 前提：线程一定会执行完
        }
    }
}

bool ThreadPool::addTask(std::shared_ptr<Task> task)
{
    unique_lock<mutex> lock{ _lock };
    _tasks.push(task);
    _task_cv.notify_one();
    return true;
}

void ThreadPool::stop()
{
    _run=false;
    _task_cv.notify_all(); // 唤醒所有线程执行
}












}
