/** @file Message.h
 *  @brief Message class for exception and formating
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_MESSAGE_H
#define S_COMMON_MESSAGE_H

#include <iostream>
#include <string>
#include <sstream>

#include <spdlog/fmt/fmt.h>

namespace s {
namespace common {
/**
 * @brief 消息类
 */
class Message
{
public:
    /**
     * @brief 构造函数
     */
    Message(const std::string& message = "");
    /**
     * @brief 构造函数
     */
    template<typename... Args>
    Message(const char *message, const Args &... args)
    {
        _message = fmt::format(message, args...);
    }
    /**
     * @brief 析构函数
     */
    virtual ~Message() {}
    /**
     * @brief 获取字符
     */
    const std::string& getText() const { return _message; }
    /**
     * @brief 获取全部字符
     */
    std::string getFullText() const {
        std::stringstream sstr;
        sstr<<_message;

        return sstr.str();
    }
    /**
     * @brief 流输入
     */
    template< class T>
    Message& operator<<( T t ){
        std::stringstream tmp;
        tmp << t;
        _message = _message + tmp.str();
        return *this;
    }
private:
    std::string _message;
};

std::ostream& operator<<(std::ostream& out, const Message& msg);

}}

#endif // S_COMMON_MESSAGE_H
