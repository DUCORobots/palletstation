/** @file　Dispatcher.h
 *  @brief Distribute tasks to corresponding handlers and manage task lists
 *  @author hansonglin
 *  @date 2019
 *  @version 0.1.0
 *  @copyright Copyright(C)2019,SIASUN CO.,LTD.
 */
#ifndef TASK_DISPATCHER_H
#define TASK_DISPATCHER_H

#include <set>
#include <forward_list>
#include <unordered_map>
#include <map>
#include <queue>
#include <memory>
#include <thread>
#include <mutex>
#include <list>
#include "task/Task.h"
namespace  sapp {
class ThreadPool;

//! @brief 任务分发器
class Dispatcher : public std::enable_shared_from_this<Dispatcher> {

public:
    using ActiveTaskList = std::list<std::shared_ptr<Task>>;
    Dispatcher(std::shared_ptr<ThreadPool> pool);
    ~Dispatcher();
    Dispatcher(const Dispatcher &) = delete;
    //  Dispatcher(Dispatcher &&);
    Dispatcher & operator=(const Dispatcher &) = delete;
    //  Dispatcher &operator=(Dispatcher &&);
    /**
     * @brief 增加任务至激活列表
     * @param[in] task 将要执行的任务
     * @return 成功为true,否则为false
     */
    bool addTask(std::shared_ptr<Task>) ;

    /**
     * @brief 清除激活和非激活列表
     * @return 成功为true,否则为false
     */
    bool clean() ;

    /**
     * @brief 激活分发器用来接收和分发任务
     * @return 成功为true,否则为false
     */
    bool activate() ;

    /**
     * @brief 使分发器处于非激活状态
     * @return 成功为true,否则为false
     */
    bool deactivate() ;




    std::recursive_mutex& getActiveMutex(){return _active_task_mutex;}
    /**
     * @brief 得到此分发器的任务列表
     * @return 得到的任务列表
     */
    const ActiveTaskList& getActiveList();
    /**
     * @brief 激活列表中是否有运动任务
     * @return 有为true,否则为false
     */

    void addNoneBlockTaskToQueue(std::shared_ptr<Task>task);

    std::shared_ptr<Task> getNoneBlockTask(unsigned int id);

    static const int MAXNONEBLOCKTASKQUEUE=500;


private:
    void postProcessingFun();
    std::thread _post_processing_thread;
    std::list<std::shared_ptr<Task> >  _post_processing_list;

    std::thread _active_task_list_thread;

    /**
     * @brief 删除激活列表里结束的任务
     */
    void manageActiveTaskList();

    /**
     * @brief find certain task by it's type
     */
    std::shared_ptr<Task> findCertainTask(const std::string& name);

    bool _active;
    //bool _has_move_task_in_active_list;
    std::recursive_mutex _active_task_mutex;
    ActiveTaskList _active_task_list;
    std::map<int,std::shared_ptr<Task> > _waitfor_inquire_task_queue;
    std::shared_ptr<ThreadPool> _thread_pool;
};

}

#endif // TASK_DISPATCHER_H
