/** @file Message.cpp
 *  @brief Message class for exception and formating
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/Message.h"

using namespace s::common;

Message::Message(const std::string& message):
    _message(message)
{
}

std::ostream& s::common::operator<<(std::ostream& out, const Message& msg)
{
    out << msg.getText() << std::endl;
    return out;
}
