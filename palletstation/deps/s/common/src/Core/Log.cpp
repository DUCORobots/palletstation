/** @file Log.cpp
 *  @brief Logger based on spflog
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/Log.h"

#include <unistd.h>
#include <sys/stat.h>
#include <mutex>

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/daily_file_sink.h>

using namespace s::common;
std::string Log::current_project="";

