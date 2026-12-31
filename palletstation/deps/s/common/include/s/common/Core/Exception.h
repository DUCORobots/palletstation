/** @file Exception.h
 *  @brief std::exception based Exception class
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_EXCEPTION_H
#define S_COMMON_EXCEPTION_H

#include <exception>
#include <iosfwd>
#include <string>

#include "Message.h"

namespace s {
namespace common {

/**
 * @brief 异常
 * 用于异常处理
 */
class Exception: public std::exception
{
public:
    /**
     * @brief 构造函数
     *
     * @param message Message对象
     */
    Exception(const Message& message);

    /**
     * @brief 构造函数
     *
     * @param id 错误代码
     * @param message Message对象
     */
    Exception(int id, const Message& message);

    /**
     * @brief
     *
     */
    virtual ~Exception() noexcept {}

    /**
     * @brief 获取Message
     *
     * @return const Message
     */
    const Message& getMessage() const { return _message; }

    /**
     * @brief 获取错误代码
     *
     * @return int
     */
    int getId() const { return _id; }

    /**
     * @brief 获取char*字符串
     * 重载自std::exception
     * @return const char
     */
    const char* what() const noexcept
    {
        return _whatMsg.c_str();
    }

    static std::string errorCodeToString(int i, int width);

private:
    int _id;
    Message _message;
    std::string _whatMsg;
};

/**
 * @brief 重载<<操作符用
 * 用法std::cout << Exception << std::endl;
 * @param out std::ostream
 * @param exp Exception
 * @return std::ostream &operator
 */
std::ostream& operator<<(std::ostream& out, const Exception& exp);

}}

#endif // S_COMMON_EXCEPTION_H
