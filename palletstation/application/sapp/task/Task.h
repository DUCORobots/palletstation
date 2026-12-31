
#ifndef SAPP_TASK_H
#define SAPP_TASK_H

#include <atomic>
#include <boost/variant.hpp>
#include <condition_variable>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <time.h>
namespace sapp {
class Plugin;

#define GENERALPARSEFROMSTRING                                           \
    do                                                                   \
    {                                                                    \
        setName(doc["task"].GetString());                                \
        setTaskId(doc["id"].GetInt());                                   \
        if(doc["block"].GetBool()) { setBlock(Task::BlockType::Block); } \
    } while(0)

#define GENERALPARSETOSTRING                                       \
    do                                                             \
    {                                                              \
        writer.StartObject();                                      \
        writer.Key("id");                                          \
        writer.Int(getTaskId());                                   \
        writer.Key("task");                                        \
        writer.String(getName().c_str());                          \
        writer.Key("res");                                         \
        writer.StartObject();                                      \
        bool is_finish = getTaskState() == StateTask::kStFinished; \
        writer.Key("success");                                     \
        writer.Bool(is_finish);                                    \
        writer.Key("error");                                       \
        writer.String(getErrorCode().c_str());                     \
    } while(0)

#define TASKTIMEOUT 5

class Task
{
    using TaskList = std::list<std::shared_ptr<Task>>;

    //! @brief 锁机制，用于通过条件变量实现任务结束的等待和通知
    class Wait
    {
    public:
        Wait();

        void wait();

        void notify();

    private:
        mutable std::mutex      _mutex;
        std::condition_variable _condition;
        bool                    _flag;
    };

public:
    enum StateTask
    {
        kStIdle = 0,
        kStRunning,
        kStPaused,
        kStStopped,
        kStFinished,
        kInterrupt,
        kStError,
        kStIllegal,
        kStParameterMismatch,
        kStTimeOut
    };

    enum BlockType
    {
        None,
        Block,
        BlockDelay
    };
    enum SourceFrom
    {
        Any = -1,
        UI,
        LUA,
        PORT,
        MODEBUS,
        PROFINET,
        INTERNAL,
        RPC,
        TeachPdButton,
        PowerSupplyBoard,
        SEvent,
        Remote
    };
    enum TaskStateCommand
    {
        kTRun = 1,
        kTPause,
        kTResume,
        kTStop,
    };
    Task() {}
    Task(const std::string &name);
    Task(const Task &task);

    virtual void init();
    virtual ~Task() {}

    /**
     * @brief 得到主任务类型
     * @return 任务的主任务类型
     */
    /**
     * @brief 设置任务为结束
     */
    void setToEnd(StateTask task_state);
    /**
     * @brief 判断任务是否结束
     * @return 结束为true,未结束为false
     */
    bool isEnded();
    /**
     * @brief 等待任务结束
     * @return 返回任务状态
     */
    StateTask waitForEnd();
    /**
     * @brief 通知任务已结束
     */
    void notifyTaskEnd();
    /**
     * @brief 设置任务状态指令
     * @param task_state_command 设置的任务状态指令
     */
    void setTaskStateCommand(TaskStateCommand);
    /**
     * @brief 得到任务状态指令
     * @return 现在的任务状态指令
     */
    TaskStateCommand getTaskStateCommand();
    /**
     * @brief 设置任务状态
     * @param task_state 设置的任务状态
     */
    void setTaskState(StateTask);
    /**
     * @brief 得到任务状态
     * @return 现在的任务状态
     */
    StateTask getTaskState();

    /**
     * @brief 设置任务是否为阻塞
     * @param b 阻塞为true,不阻塞为false
     */
    void setBlock(BlockType b)
    {
        _block = b;
    }

    /**
     * @brief 询问任务是否阻塞
     * @return 阻塞为true,不阻塞为false
     */
    BlockType getBlockType()
    {
        return _block;
    }

    void setTaskDeviceNum(int num)
    {
        _device_num = num;
    }

    int getTaskDeviceNum()
    {
        return _device_num;
    }

    void setSourceFrom(SourceFrom source)
    {
        _source_from = source;
    }

    int getSourceFrom()
    {
        return _source_from;
    }

    std::string getErrorCode() const;
    void        setErrorCode(const std::string &error_code);

    int  getErrorId() const;
    void setErrorId(const int error_id);

    int  getTaskId() const;
    void setTaskId(int id);

    virtual std::shared_ptr<Task> copy() = 0;

    std::string getName() const;
    void        setName(const std::string &name);

    void setFinishCallBack(std::function<void(std::shared_ptr<Task>)> fun)
    {
        _fun = fun;
    }
    std::function<void(std::shared_ptr<Task>)> &getFinishCallBack()
    {
        return _fun;
    }

    void setId(const unsigned int &id);

    unsigned int getId();
    virtual void fromString(const std::string &data);

    virtual std::string toString();

    virtual void run(void *arg = nullptr);

    void setSync(bool need_sync);

    bool needSync();

    virtual bool checkValid();

    void startRunTime();

    long getRunTimeMS();

    void setTimeOut(const long time);

    long calculateRunTime();

    long getTimeOut();

    void setTimeOutTag(const bool &tag);

    bool isTimeOut();

    void setPlugin(std::shared_ptr<Plugin> plugin);

    std::shared_ptr<Plugin> getPlugin();

    std::string getName()
    {
        return _name;
    }

    std::string active_web_uuid="___none";

protected:
    BlockType                                  _block    = BlockType::None;
    bool                                       _is_ended = true;
    unsigned int                               _id;
    std::shared_ptr<Wait>                      _wait;
    TaskStateCommand                           _task_state_command;
    StateTask                                  _task_state;
    std::string                                _describe;
    SourceFrom                                 _source_from;
    int                                        _device_num = 0;
    std::string                                _error_code = "";
    int                                        _error_id   = 0;
    int                                        _task_id    = 0;
    std::string                                _name;
    std::function<void(std::shared_ptr<Task>)> _fun       = nullptr;
    bool                                       _need_sync = false;
    static std::atomic_uint                    _task_self_increase_id;
    long                                       _time_out = -1;
    struct timespec                            _start;
    bool                                       _time_out_tag = false;
    long                                       _time_long    = -1;
    std::weak_ptr<Plugin>                      _plugin;
};

typedef Task::StateTask  StateTask;
typedef Task::BlockType  BlockType;
typedef Task::SourceFrom SourceFrom;

}    // namespace sapp

#endif    // TASK_H
