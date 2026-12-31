/** @file PropertyBase.cpp
 *  @brief An interface class for Property base
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/PropertyBase.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Observer/ListenerInterface.h"
#include "s/common/Observer/Observer.h"

using namespace s::common;

PropertyBase::PropertyBase(const std::string& name, const std::string& description) :
    _name(name), _description(description)
{
    _meta_table = std::make_shared<PropertyMap>();
    _listeners=std::make_shared<ListenerInterface>();
    ListenerCollector::registerListener(this->getUUID(),_listeners);

}

PropertyBase::PropertyBase(const std::string& name, const std::string& description, const PropertyType& propertyType) :
    _name(name), _description(description), _propertyType(propertyType)
{
    _meta_table = std::make_shared<PropertyMap>();
    _listeners=std::make_shared<ListenerInterface>();
    ListenerCollector::registerListener(this->getUUID(),_listeners);

}

PropertyBase::~PropertyBase() {}

const std::string& PropertyBase::getName() const
{
    return _name;
}

const std::string& PropertyBase::getDescription() const
{
    return _description;
}

const PropertyType& PropertyBase::getType() const
{
    return _propertyType;
}

void PropertyBase::lock()
{
    this->_mu.lock();
}

void PropertyBase::unlock()
{
    this->_mu.unlock();
}

bool PropertyBase::try_lock()
{
    return this->_mu.try_lock();
}

std::shared_ptr<PropertyMap> PropertyBase::getMetaTable()
{
    return _meta_table;
}

void PropertyBase::setMetaTable(std::shared_ptr<PropertyMap> table)
{
    _meta_table=table;
}

void PropertyBase::attach(std::shared_ptr<Observer> observer)
{
    this->_listeners->attach(observer);
}

void PropertyBase::removeObserver(const std::string &name)
{
    this->_listeners->remove(name);
}

void PropertyBase::notify(std::shared_ptr<void> self, std::shared_ptr<PropertyMap> params)
{
    this->_listeners ->notify(self,params);
}
