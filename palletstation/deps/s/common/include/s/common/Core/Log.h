/** @file Log.h
 *  @brief Logger based on spflog
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_LOG_H
#define S_COMMON_LOG_H

#include <memory>

#include "spdlog/spdlog.h"
#include "spdlog/async.h"
#include <spdlog/fmt/fmt.h>
#include "spdlog/sinks/base_sink.h"
#include "Message.h"

#define USER_LOG "user"
#define DIAGNOSIS_LOG "diagnosis"
namespace s {

namespace common {
/**
 * @brief 日志
 *
 */

class Log
{
public:
    typedef std::shared_ptr<Log> Ptr;
    template<typename... Args>
    inline static void trace(const char* log_name, const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->trace(fmt_s,args...);
    }

    template<typename... Args>
    inline static void debug(const char* log_name,const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->debug(fmt_s,args...);
    }

    template<typename... Args>
    inline static void info(const char* log_name,const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->info(fmt_s,args...);
    }

    template<typename... Args>
    inline static void warn(const char* log_name,const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->warn(fmt_s,args...);
    }

    template<typename... Args>
    inline static void error(const char* log_name,const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->error(fmt_s,args...);
    }

    template<typename... Args>
    inline static void critical(const char* log_name,const char *fmt, const Args &... args)
    {
        std::string fmt_s="["+current_project+"]"+fmt;
        spdlog::get(log_name)->critical(fmt_s,args...);
    }

    static std::string current_project;

};

}}

#endif  // S_COMMON_LOG_H
