/** @file Property.h
 *  @brief An attribute class that wraps a value of type T
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_PROPERTY_H
#define S_COMMON_PROPERTY_H

#include "s/common/Core/PropertyBase.h"

namespace s {
namespace common {

/**
 * @brief 属性
 */
template <class T>
class Property : public PropertyBase
{
public:
    typedef std::shared_ptr<Property> Ptr;
    /**
     * @brief 构造函数
     */
    Property(
        const std::string& name, const std::string& description, std::shared_ptr<T> value = std::make_shared<T>()) :
        PropertyBase(name, description, PropertyType::getType(value)),
        _value(value)
    {
    }

    Property(const std::string& name, const std::string& description, const T& value) :
        PropertyBase(name, description, PropertyType::getType(value)), _value(std::make_shared<T>(value))
    {
    }
    /**
     * @brief 构造函数
     */
    Property(
        const std::string& name, const std::string& description, const PropertyType& type,
        std::shared_ptr<T> value = std::make_shared<T>()) :
        PropertyBase(name, description, type),
        _value(value)
    {
    }

    Property(const std::string& name, const std::string& description, const PropertyType& type, const T& value) :
        PropertyBase(name, description, type), _value(std::make_shared<T>(value))
    {
    }
    /**
     * @brief 析构函数
     */
    virtual ~Property() {}
    /**
     * @brief 获取值
     */
    T& getValue()
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        return *_value;
    }
    /**
     * @brief 获取值
     */
    const T&  getValue() const
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        return *_value;
    }
    /**
     * @brief 设置值
     */
    void setValue(const T& value)
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        *_value = value;
        this->notify(shared_from_this(),nullptr);
    }

    /**
     * @brief 设置值
     */
    void setValue(std::shared_ptr<T> ptr)
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        _value = ptr;
        this->notify(shared_from_this(),nullptr);

    }

    std::shared_ptr<T> getPtr()
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        return _value;
    }

    void setPtr(std::shared_ptr<T> ptr)
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        _value = ptr;
        this->notify(shared_from_this(),nullptr);
    }
    /**
     * @brief 克隆属性
     */
    Property<T>* clone()
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        Property<T> *ret= new Property<T>(this->getName(), this->getDescription(), this->getType(), this->_value);
        PropertyMap* m=this->getMetaTable()->cloneByValue();
        ret->setMetaTable(std::shared_ptr<PropertyMap>(m));
        return ret;

    }

    virtual PropertyBase* cloneByValue()
    {
        std::lock_guard<std::recursive_mutex> lock(_mu);
        Property<T> *ret= new Property<T>(this->getName(), this->getDescription(), this->getType(), *(this->_value));
        PropertyMap* m=this->getMetaTable()->cloneByValue();
        ret->setMetaTable(std::shared_ptr<PropertyMap>(m));
        return ret;
    }




private:
    std::shared_ptr<T> _value;
};

template <class T>
std::shared_ptr<Property<T>> toProperty(PropertyBase::Ptr base)
{
    std::shared_ptr<Property<T>> p = std::dynamic_pointer_cast<Property<T>>(base);
    return p;
}

// template <class T>
// Property<T>* toProperty(PropertyBase* base)
//{
//    Property<T>* p = dynamic_cast<Property<T>* >(base);
//    return p;
//}

}    // namespace common
}    // namespace s

#endif    // S_COMMON_PROPERTY_H
