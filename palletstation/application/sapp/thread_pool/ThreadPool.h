#ifndef SAPP_THREAD_POOL_H
#define SAPP_THREAD_POOL_H

#include <vector>
#include <queue>
#include <atomic>
#include <future>
#include <condition_variable>
#include <thread>
#include <functional>
#include <stdexcept>
#include <memory>



namespace sapp
{
class Task;
//线程池最大容量,应尽量设小一点
#define  THREADPOOL_MAX_NUM 16
//#define  THREADPOOL_AUTO_GROW

//线程池,可以提交变参函数或拉姆达表达式的匿名函数执行,可以获取执行返回值
//不直接支持类成员函数, 支持类静态成员函数或全局函数,Opteron()函数等
class ThreadPool
{
    std::vector<std::thread*> _pool;     //线程池
    std::queue<std::shared_ptr<Task> > _tasks;            //任务队列
    std::mutex _lock;                   //同步
    std::condition_variable _task_cv;   //条件阻塞
    std::atomic<bool> _run{ true };     //线程池是否执行
    std::atomic<int>  _idlThrNum{ 0 };  //空闲线程数量

public:
    inline ThreadPool(unsigned short size = 4) { addThread(size); }
    ~ThreadPool();


public:
    bool addTask(std::shared_ptr<Task> task);
    void stop();

    //空闲线程数量
    int idlCount() { return _idlThrNum; }
    //线程数量
    int thrCount() { return _pool.size(); }

    void addThread(unsigned short size);

private:
    void threadFun();
};

}
#endif

