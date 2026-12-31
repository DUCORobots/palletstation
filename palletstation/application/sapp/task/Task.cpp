#include "Task.h"

#include <iostream>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

namespace sapp {

std::atomic_uint Task::_task_self_increase_id(16);
Task::Wait::Wait() : _flag(true) {}

void Task::Wait::wait()
{
    std::unique_lock<std::mutex> lock(_mutex);
    while(_flag)
    {
        _condition.wait(lock);
    }
}

void Task::Wait::notify()
{
    std::unique_lock<std::mutex> lock(_mutex);
    if(_flag)
    {
        _flag = false;
        _condition.notify_all();
    }
}

Task::Task(const std::string &name) :
    _name(name), _is_ended(false), _wait(std::make_shared<Wait>()), _task_state_command((TaskStateCommand)0), _task_state(StateTask::kStIdle),
    _source_from(SourceFrom::Any), _device_num(-1)
{
    this->setId(_task_self_increase_id.fetch_add(1));
}

Task::Task(const Task &task)
{
    _wait               = std::make_shared<Wait>();
    _is_ended           = task._is_ended;
    _block              = task._block;
    _task_state_command = task._task_state_command;
    _task_state         = task._task_state;
    _describe           = task._describe;
    _source_from        = task._source_from;
    _device_num         = task._device_num;
    _error_id           = task._error_id;
    _task_id            = task._task_id;
    _name               = task._name;
    this->setId(_task_self_increase_id.fetch_add(1));
    this->_plugin = task._plugin;
}

void Task::init()
{
    this->_is_ended   = false;
    this->_task_state = StateTask::kStIdle;
}

void Task::setToEnd(StateTask task_state)
{
    this->setTaskState(task_state);
    _is_ended = true;
}

bool Task::isEnded()
{
    return _is_ended;
}

void Task::notifyTaskEnd()
{
    _wait->notify();
}

void Task::setTaskStateCommand(TaskStateCommand task_command)
{
    _task_state_command = task_command;
}

Task::TaskStateCommand Task::getTaskStateCommand()
{
    return _task_state_command;
}

void Task::setTaskState(StateTask task_state)
{
    _task_state = task_state;
}
StateTask Task::getTaskState()
{
    return _task_state;
}

std::string Task::getErrorCode() const
{
    return _error_code;
}

void Task::setErrorCode(const std::string &error_code)
{
    _error_code = error_code;
}

int Task::getErrorId() const
{
    return _error_id;
}

void Task::setErrorId(const int error_id)
{
    _error_id = error_id;
}

int Task::getTaskId() const
{
    return _task_id;
}

void Task::setTaskId(int id)
{
    _task_id = id;
}

std::string Task::getName() const
{
    return _name;
}

void Task::setName(const std::string &name)
{
    _name = name;
}

void Task::setId(const unsigned int &id)
{
    this->_id = id;
}

unsigned int Task::getId()
{
    return _id;
}

void Task::fromString(const std::string &data) {}

std::string Task::toString()
{
    return "";
}

void Task::run(void *arg) {}

void Task::setSync(bool need_sync)
{
    this->_need_sync = need_sync;
}

bool Task::needSync()
{
    return _need_sync;
}

bool Task::checkValid()
{
    return true;
}

void Task::startRunTime()
{
    clock_gettime(CLOCK_MONOTONIC, &_start);
    _time_long = 0;
}

StateTask Task::waitForEnd()
{
    _wait->wait();
    return _task_state;
}

long Task::getRunTimeMS()
{
    return _time_long;
}

void Task::setTimeOut(const long time)
{
    _time_out = time;
}

long Task::calculateRunTime()
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    _time_long = ((now.tv_sec - _start.tv_sec) * 1000000000 + (now.tv_nsec - _start.tv_nsec)) / 1000000;
    return _time_long;
}

long Task::getTimeOut()
{
    return _time_out;
}

void Task::setTimeOutTag(const bool &tag)
{
    _time_out_tag = tag;
}

bool Task::isTimeOut()
{
    return _time_out_tag;
}

void Task::setPlugin(std::shared_ptr<Plugin> plugin)
{
    _plugin = plugin;
}

std::shared_ptr<Plugin> Task::getPlugin()
{
    return _plugin.lock();
}

}    // namespace sapp
