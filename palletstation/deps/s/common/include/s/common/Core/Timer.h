/** @file Timer.h
 *  @brief Timer class for timing and interrupt
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_TIMER_HPP
#define S_COMMON_TIMER_HPP

#include "TimerUtil.h"

#include <map>
#include <string>
#include <vector>

namespace s {
namespace common {
/**
 * @brief 计时器
 */
class Timer
{
public:
    /**
     * @brief 构造函数
     */
    Timer();
    /**
     * @brief 构造函数
     */
    Timer(long timems);
    /**
     * @brief 构造函数
     */
    Timer(int hh, int mm, int ss = 0, int ms = 0);
    /**
     * @brief 析构函数
     */
    virtual ~Timer();
    /**
     * @brief 是否暂停
     */
    bool isPaused();
    /**
     * @brief 重置
     */
    void reset();
    /**
     * @brief 重置并暂停
     */
    void resetAndPause();
    /**
     * @brief 重置并回复
     */
    void resetAndResume();
    /**
     * @brief 暂停
     */
    void pause();
    /**
     * @brief 恢复
     */
    void resume();
    /**
     * @brief 获取计时时间
     */
    double getTime() const;
    /**
     * @brief 获取秒
     */
    long getTimeSec() const;
    /**
     * @brief 获取毫秒
     */
    long getTimeMs() const;
    /**
     * @brief 转字符串
     */
    std::string toString(const std::string& format = "hh:mm:ss");
    /**
     * @brief 现在的时间s
     */
    static long currentTimeSec()
    {
        return (long)(TimerUtil::currentTimeMs() / 1000);
    }
    /**
     * @brief 现在的时间ms
     */
    static long currentTimeMs()
    {
        return (long)TimerUtil::currentTimeMs();
    }
    /**
     * @brief 现在的时间us
     */
    static long currentTimeUs()
    {
        return (long)TimerUtil::currentTimeUs();
    }
    /**
     * @brief 系统时间s
     */
    static double currentTime()
    {
        return TimerUtil::currentTime();
    }
    /**
     * @brief 等待ms
     */
    static void sleepMs(int period)
    {
        TimerUtil::sleepMs(period);
    }
    /**
     * @brief 等待us
     */
    static void sleepUs(int period)
    {
        TimerUtil::sleepUs(period);
    }

private:
    long _totalTime;
    long _relativeTime;
    bool _isPaused;
};
}    // namespace common
}    // namespace s

#endif    // S_COMMON_TIMER_HPP
