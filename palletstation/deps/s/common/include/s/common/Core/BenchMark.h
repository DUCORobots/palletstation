#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "s/common/Core/Timer.h"

namespace s {
namespace common {

class BenchMark
{
public:
    BenchMark();

    void tick(std::string msg);

    void tock(std::string msg);

    void tickAvg(std::string msg);

    void tockAvg(std::string msg);

    void tockAvgFinal(std::string msg);

private:
    std::map<std::string, long long>              _map;
    std::map<std::string, std::vector<long long>> _map_avg;
};

}    // namespace common
}    // namespace s

#endif    // BENCHMARK_H
