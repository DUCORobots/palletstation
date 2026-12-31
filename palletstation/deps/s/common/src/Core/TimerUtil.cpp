/** @file TimerUtil.cpp
 *  @brief Utility class for Timer
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/TimerUtil.h"

#if !(defined __MINGW32__) && !(defined _WIN32)
#include <sys/time.h>
#include <unistd.h>
#endif
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <time.h>

#include <cmath>

using namespace s::common;

double TimerUtil::currentTime()
{
	return static_cast<double>(currentTimeUs()) / static_cast<double>(1e6);
}

void TimerUtil::sleepMs(int period)
{
#ifdef _WIN32
    Sleep(period);
#else
    usleep(1000 * period);
#endif
}

void TimerUtil::sleepUs(int period)
{
#ifdef _WIN32
    // This is the best we can do, I think.
    Sleep(static_cast<int>(ceil(1e-3 * period)));
#else
    usleep(period);
#endif
}

long long TimerUtil::currentTimeMs()
{
#ifdef _WIN32
    return (long long) (clock()*((double)1e3/(double)CLOCKS_PER_SEC));
#else
    timeval current;

    gettimeofday(&current, 0);
    return (long long)current.tv_sec * 1000L + current.tv_usec / 1000L;

#endif
}

long long TimerUtil::currentTimeUs()
{
#ifdef _WIN32
	return (long long) ( clock()*((double)1e6)/((double)CLOCKS_PER_SEC)); 
#else
    timeval current;

    gettimeofday(&current, 0);
    return (long long)current.tv_sec * 1000000L + current.tv_usec;
#endif
}
