/** @file Timer.cpp
 *  @brief Timer class for timing and interrupt
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/Timer.h"

#include "s/common/Core/TimerUtil.h"

#include <iostream>
#include <sstream>

using namespace s::common;

Timer::Timer() {}

Timer::Timer(long timems) : _totalTime(timems), _relativeTime(0), _isPaused(true) {}

Timer::Timer(int hh, int mm, int ss, int ms) : _totalTime(((hh * 60 + mm) * 60 + ss) * 1000 + ms), _relativeTime(0), _isPaused(true) {}

Timer::~Timer() {}

bool Timer::isPaused()
{
    return _isPaused;
}

void Timer::reset()
{
    _relativeTime = (long)TimerUtil::currentTimeMs();
    _totalTime    = 0;
    _isPaused     = false;
}

void Timer::resetAndPause()
{
    _totalTime = 0;
    _isPaused  = true;
}

void Timer::resetAndResume()
{
    _totalTime    = 0;
    _relativeTime = (long)TimerUtil::currentTimeMs();
    _isPaused     = false;
}

void Timer::pause()
{
    if(!_isPaused)
    {
        const long now = (long)TimerUtil::currentTimeMs();
        _totalTime += now - _relativeTime;
        _relativeTime = now;
        _isPaused     = true;
    }
}

void Timer::resume()
{
    if(_isPaused)
    {
        _relativeTime = (long)TimerUtil::currentTimeMs();
        _isPaused     = false;
    }
}

double Timer::getTime() const
{
    return getTimeMs() * 0.001;
}

long Timer::getTimeSec() const
{
    return getTimeMs() / 1000;
}

long Timer::getTimeMs() const
{
    if(_isPaused)
        return _totalTime;    // convert to sec
    else
        return _totalTime + (long)TimerUtil::currentTimeMs() - _relativeTime;
}

std::string Timer::toString(const std::string& format)
{
    char line[64];
    long timems = _totalTime;
    if(!_isPaused) timems += (long)TimerUtil::currentTimeMs() - _relativeTime;
    int dd = timems / (1000 * 60 * 60 * 24);
    int hh = timems / (1000 * 60 * 60) - dd * 24;
    int mm = timems / (1000 * 60) - dd * 24 * 60 - hh * 60;
    int ss = timems / 1000 - dd * 24 * 60 * 60 - hh * 60 * 60 - mm * 60;
    int ms = timems - (((dd * 24 + hh) * 60 + mm) * 60 + ss) * 1000;

    std::stringstream sstr(format);
    std::stringstream output;
    while(!sstr.eof())
    {
        sstr.getline(line, 64, ':');
        if(line[0] == 'h')
        {
            if(line[1] == 'h' && hh < 10) output << "0";
            output << hh << ":";
        }
        else if(line[0] == 'm')
        {
            if(line[1] == 'm' && mm < 10) output << "0";
            output << mm << ":";
        }
        else if(line[0] == 's')
        {
            if(line[1] == 's' && ss < 10) output << "0";
            output << ss << ":";
        }
        else if(line[0] == 'z')
        {
            if(line[1] == 'z' && line[2] == 'z' && ms < 100)
            {
                if(ms < 10)
                    output << "00";
                else
                    output << "0";
            }
            output << ms << ":";
        }
        else
        {
        }
    }
    std::string outstr = output.str();
    return outstr.substr(0, outstr.size() - 1);
}
