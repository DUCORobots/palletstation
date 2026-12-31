/** @file Sensor.cpp
 *  @brief Sensor interface for wrapping different kinds of sensors
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */
#include "Device.h"
#include "s/common/Observer/ListenerInterface.h"
using namespace s::common;

namespace s {
/**
 * @brief device
 *
 */
namespace device {



Device::Device(const std::string& name, const std::string& description)
    :
    _name(name),
    _description(description)
{
    listener=std::make_shared<ListenerInterface>();
    ListenerCollector::registerListener(this->getUUID(),listener);
}

bool Device::isConnected()
{
    return _is_connected;
}

Device::Device(const std::string& name):
    _name(name)
{
    listener=std::make_shared<ListenerInterface>();
    ListenerCollector::registerListener(this->getUUID(),listener);
}

}}
