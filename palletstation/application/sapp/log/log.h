#ifndef SAPP_LOG_H
#define SAPP_LOG_H
#include <string>
#include <memory>
#include "task/Task.h"
#include "spdlog/logger.h"
#include "spdlog/sinks/base_sink.h"
#include "spdlog/sinks/daily_file_sink.h"
#include "spdlog/sinks/stdout_sinks.h"

namespace  sapp{

class UISink:public spdlog::sinks::base_sink<std::mutex>
{
protected:
    void sink_it_(const spdlog::details::log_msg& msg) override;

    void flush_() override;

public:

};




}


















#endif



