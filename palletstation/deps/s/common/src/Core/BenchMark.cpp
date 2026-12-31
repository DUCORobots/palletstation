#include "s/common/Core/BenchMark.h"

#include <iostream>

using namespace s::common;

BenchMark::BenchMark() {}

void BenchMark::tick(std::string msg)
{
    _map[msg] = TimerUtil::currentTimeUs();
    std::cout << "[Timer]" << msg << ":开始" << std::endl;
}

void BenchMark::tock(std::string msg)
{
    long long time_end = TimerUtil::currentTimeUs();
    if(_map.find(msg) != _map.end())
    {
        long long time = (time_end - _map[msg]) / 1000;
        std::cout << "[Timer]" << msg << ":" << time << "ms" << std::endl;
    }
}

void BenchMark::tickAvg(std::string msg)
{
    if(_map_avg.find(msg) == _map_avg.end()) { _map_avg[msg] = std::vector<long long>(); }
    _map_avg[msg].push_back(TimerUtil::currentTimeUs());
}

void BenchMark::tockAvg(std::string msg)
{
    if(_map_avg.find(msg) != _map_avg.end())
    {
        auto time_end        = TimerUtil::currentTimeUs();
        auto time_start      = _map_avg[msg].back();
        _map_avg[msg].back() = time_end - time_start;
    }
}

void BenchMark::tockAvgFinal(std::string msg)
{
    if(_map_avg.find(msg) != _map_avg.end())
    {
        size_t size = _map_avg[msg].size();
        long   time = 0;
        for(auto t : _map_avg[msg])
        {
            time += t;
        }
        time /= 1000;
        std::cout << "[Timer]" << msg << ":" << time / size << "ms[num:" << size << "]" << std::endl;
    }
}
