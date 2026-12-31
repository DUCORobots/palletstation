/** @file Exception.cpp
 *  @brief std::exception based Exception class
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/Exception.h"

using namespace s::common;

Exception::Exception(const Message& message) :
    _id(0),
    _message(message)
{
    std::stringstream sstr;
    sstr << _message.getFullText();
    _whatMsg = sstr.str();    
}
Exception::Exception(int id, const Message& message) :
    _id(id),
    _message(message)
{
    std::stringstream sstr;
    sstr << "[0x"<<errorCodeToString(_id,8)<<"]" << _message.getFullText();
    _whatMsg = sstr.str();
}

std::string Exception::errorCodeToString(int i, int width)
{
    std::stringstream ioss;                     //定义字符串流
    std::string s_temp;                         //存放转化后字符
    ioss << std::hex << i;                      //以十六制形式输出
    ioss >> s_temp;
    std::string s(width - s_temp.size(), '0');  //补0
    s += s_temp;                                //合并
    return s;
}

std::ostream& s::common::operator<<(std::ostream& out, const Exception& exp)
{
    out << exp.getMessage();
    return out;
}

