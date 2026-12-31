/** @file TimerUtil.h
 *  @brief Utility class for Timer
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_TIMERUTIL_HPP
#define S_COMMON_TIMERUTIL_HPP

namespace s{
namespace common {
/**
 * @brief 时间工具
 */
class TimerUtil
{
public:

    static long long currentTimeMs();

    static long long currentTimeUs();

    static double currentTime();

    static void sleepMs(int period);

    static void sleepUs(int period);

};
}}

#endif // S_COMMON_TIMERUTIL_HPP
