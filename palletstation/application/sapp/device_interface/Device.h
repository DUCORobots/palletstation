/** @file Sensor.h
 *  @brief Sensor interface for wrapping different kinds of sensors
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef SAPP_DEVICE_H
#define SAPP_DEVICE_H

#include <string>
#include <s/common/Core/PropertyMap.h>
#include <s/common/Core/UUID.h>
#include "s/common/Observer/ListenerInterface.h"
#include <memory>
namespace s {
/**
 * @brief device
 *
 */
namespace device {

/**
     * @brief a generel hardware sensor interface. The sensor should interface
     * to a statefull instance of either a real world sensor or a simulated
     * sensor. The sensor interface acts as a realistic handle to controlling
     * some specific instance of a sensor.
     */
class Device:public s::common::UUID,public std::enable_shared_from_this<Device>
{
public:
    enum DeviceType
    {
        kDeviceLight,
        kDeviceCamera,
        kDeviceRobot,
        kDeviceCommunication
    };
public:

    //! destructor
    virtual ~Device(){}

    /**
         * @brief constructor
         * @param name [in] the name of this sensor
         */
    Device(const std::string& name);

    /**
         * @brief constructor
         * @param name [in] the name of this sensor
         * @param description [in] description of the sensor
         */
    Device(const std::string& name, const std::string& description);

    /**
         * @brief sets the name of this sensor
         * @param name [in] name of this sensor
         */
    void setName(const std::string& name) { _name = name; }

    std::string getName()
    {
        return _name;
    }



    /**
         * @brief sets the description of this sensor
         * @param description [in] description of this sensor
         */
    void setDescription(const std::string& description)
    { _description = description; }



public:

    //! smart pointer type
    typedef std::shared_ptr<Device> Ptr;


    /**
         * @brief returns the name of this sensor
         * @return name of sensor
         */
    std::string getName() const { return _name; }

    /**
         * @brief returns a description of this sensor
         * @return reference to this sensors description
         */
    const std::string& getDescription() const { return _description; }

    /**
         * @brief gets the propertymap of this sensor
         */
    s::common::PropertyMap& getPropertyMap(){ return _propertyMap; }

    /**
         * @brief gets the propertymap of this sensor
         */
    const s::common::PropertyMap& getPropertyMap() const { return _propertyMap; }


    DeviceType _type;

    virtual int connect()=0;

    virtual int disconnect()=0;

    virtual int reconnect()=0;

    virtual int close()=0;

    virtual bool isConnected();

    std::shared_ptr<s::common::ListenerInterface> listener;

    void setAutoConnect(const bool &auto_connect)
    {
        this->_auto_connect=auto_connect;
    }

    bool autoConnect()
    {
        return _auto_connect;
    }
protected:
    Device(){};
    std::string _name;
    std::string _description;
    s::common::PropertyMap _propertyMap;
    bool _is_connected=false;
    bool _auto_connect = false;
};

}}

#endif // S_SENSOR_SENSOR_H
