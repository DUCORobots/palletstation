/** @file PropertyList.h
 *  @brief A container for Properties
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_PROPERTYLIST_H
#define S_COMMON_PROPERTYLIST_H

#include "s/common/Core/Property.h"
#include "s/common/Core/PropertyBase.h"
#include "s/common/Core/Exception.h"
#include <mutex>
#include <set>

namespace s {
namespace common {
/**
 * @brief 属性表
 */
class PropertyList
{
public:
    typedef std::shared_ptr<PropertyList> Ptr;
    /**
     * @brief 构造函数
     */
    PropertyList();
    /**
     * @brief 构造函数
     */
    PropertyList(std::string name) : _name(name) {}
    /**
     * @brief 析构函数
     */
    ~PropertyList();
    /**
     * @brief 构造函数
     */
    PropertyList(const PropertyList& other);
    /**
     * @brief 赋值函数
     */
    PropertyList& operator=(const PropertyList& other);
    /**
     * @brief 交换属性表
     */
    void swap(PropertyList& other);
    /**
     * @brief 清空
     */
    void clear();
    /**
     * @brief 获取名字
     */
    const std::string& getName()
    {
        return _name;
    }
    /**
     * @brief 设置属性
     */
    template <class T>
    typename Property<T>::Ptr set(const std::string& name, const std::shared_ptr<T>& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(prop)
        {
            prop->setPtr(value);
            return prop;
        }
        return add(name, "", value);
    }

    /**
     * @brief 设置属性
     */
    template <class T>
    typename Property<T>::Ptr set(const std::string& name, const T& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(prop)
        {
            prop->setValue(value);
            return prop;
        }
        return add(name, "", value);
    }
    /**
     * @brief 添加属性
     */
    template <typename T>
    typename Property<T>::Ptr
    add(const std::string& name, const std::string& description, const std::shared_ptr<T>& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(!prop)
        {
            typename Property<T>::Ptr property =
                std::shared_ptr<Property<T>>(new Property<T>(name, description, value));

            const bool ok = insert(property);
            if(ok)
                return property;
            else
                return NULL;
        }
        return prop;
    }

    /**
     * @brief 添加属性
     */
    template <typename T>
    typename Property<T>::Ptr add(const std::string& name, const std::string& description, const T& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(!prop)
        {
            typename Property<T>::Ptr property =
                std::shared_ptr<Property<T>>(new Property<T>(name, description, std::make_shared<T>(value)));

            const bool ok = insert(property);
            if(ok)
                return property;
            else
                return NULL;
        }
        return prop;
    }
    /**
     * @brief 强制添加
     */
    template <typename T>
    typename Property<T>::Ptr
    addForce(const std::string& name, const std::string& description, const std::shared_ptr<T>& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(!prop)
        {
            typename Property<T>::Ptr property =
                std::shared_ptr<Property<T>>(new Property<T>(name, description, value));
            const bool ok = insert(property);
            if(ok)
                return property;
            else
                return NULL;
        }
        prop->setPtr(value);
        prop->setDescription(description);
        return prop;
    }

    template <typename T>
    typename Property<T>::Ptr addForce(const std::string& name, const std::string& description, const T& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        typename Property<T>::Ptr             prop = findProperty<T>(name);
        if(!prop)
        {
            typename Property<T>::Ptr property =
                std::shared_ptr<Property<T>>(new Property<T>(name, description, std::make_shared<T>(value)));
            const bool ok = insert(property);
            if(ok)
                return property;
            else
                return NULL;
        }
        prop->setValue(value);
        prop->setDescription(description);
        return prop;
    }
    /**
     * @brief 添加属性
     */
    bool add(PropertyBase::Ptr property);
    /**
     * @brief 获取指针
     */
    template <class T>
    std::shared_ptr<T> getPtr(const std::string& name)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        std::shared_ptr<Property<T>>          prop = findProperty<T>(name);
        if(prop)
            return prop->getPtr();
        else
            return nullptr;
    }

    /**
     * @brief 更改指针
     */
    template <class T>
    bool changePtr(const std::string& name,const T& value)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        std::shared_ptr<Property<T>>          prop = findProperty<T>(name);
        if(prop)
        {
            prop->setValue(value);
            return true;
        }
        else
        {
            return false;
        }
    }
    //    /**
    //     * @brief 获取指针
    //     */
    //    template<class T>
    //    const T* getPtr(const std::string& name) const
    //    {
    //        return const_cast<PropertyList*>(this)->getPtr<T>(name);
    //    }
    /**
     * @brief 获取值
     */
    template <class T>
    T& get(const std::string& name)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        std::shared_ptr<T>                    p = getPtr<T>(name);
        if(!p)
        {
            std::string exp=(std::string)"Property " + "'" + name + "'" + " could not be found";
            throw s::common::Exception(exp.data());
        }
        return *p;
    }
    /**
     * @brief 获取值
     */
    template <class T>
    const T& get(const std::string& name) const
    {
        return const_cast<PropertyList*>(this)->get<T>(name);
    }
    /**
     * @brief 获取值
     */
    template <class T>
    T& get(const std::string& name, const T& defval)
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        std::shared_ptr<T>                    p = getPtr<T>(name);
        if(!p)
        {
            set<T>(name, defval);
            return *getPtr<T>(name);
        }
        return *p;
    }
    /**
     * @brief 获取值
     */
    template <class T>
    const T& get(const std::string& name, const T& defval) const
    {
        std::shared_ptr<T> p = getPtr<T>(name);
        if(!p) { return defval; }
        return *p;
    }

    /**
     * @brief 更改值
     */
    template <class T>
    bool setValue(const std::string& name, const T& defval)
    {
        auto  p = changePtr<T>(name,defval);
        if(!p) { return false; }
        return true;
    }
    /**
     * @brief 查询是否存在属性
     */
    bool has(const std::string& name) const;
    /**
     * @brief 获取大小
     */
    size_t size() const;
    /**
     * @brief 是否为空
     */
    bool empty() const;
    /**
     * @brief 删除属性
     */
    bool erase(const std::string& name);
    /**
     * @brief 查找属性
     */
    template <class T>
    std::shared_ptr<Property<T>> findProperty(const std::string& name) const
    {
        return std::dynamic_pointer_cast<Property<T>>(findPropertyBase(name));
    }
    /**
     * @brief 查找属性
     */
    PropertyBase::Ptr findPropertyBase(const std::string& name);
    /**
     * @brief 查找属性
     */
    const PropertyBase::Ptr findPropertyBase(const std::string& name) const;

    typedef std::function<void(PropertyList*, PropertyBase*)> PropertyChangedListener;

    void addChangedListener(PropertyChangedListener callback);

    void clearChangedListeners();

    void notifyListeners(PropertyBase* base = NULL);

    void propertyChangedListener(PropertyBase* base);

    void lock();

    bool try_lock();

    void unlock();

    const PropertyBase::Ptr operator [] (int index) const ;

    PropertyBase::Ptr &operator [] (int index) ;
private:
    struct CmpPropertyBase
    {
        bool operator()(const PropertyBase::Ptr a, const PropertyBase::Ptr b) const
        {
            return a->getName() < b->getName();
        }
    };

    typedef std::vector<PropertyBase::Ptr> MapType;

public:
    typedef MapType::const_iterator iterator;

    typedef std::pair<iterator, iterator> Range;

    Range getProperties() const;

private:
    bool insert(PropertyBase::Ptr property);

private:
    MapType                              _properties;
    std::string                          _name;
    mutable std::recursive_mutex                 mutex;
    std::vector<PropertyChangedListener> _listeners;
};

}    // namespace common
}    // namespace s

#endif    // S_COMMON_PropertyList_H
