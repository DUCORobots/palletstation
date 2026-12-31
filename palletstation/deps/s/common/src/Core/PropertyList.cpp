/** @file PropertyList.cpp
 *  @brief A container for Properties
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/PropertyList.h"

using namespace s::common;

PropertyList::PropertyList() {}

PropertyList::~PropertyList()
{
    _properties.clear();
}

PropertyList::PropertyList(const PropertyList& other)
{
    for(MapType::const_iterator it = other._properties.begin(); it != other._properties.end(); it++)
    {
        const PropertyBase::Ptr base = *it;
        this->insert(std::shared_ptr<PropertyBase>(base->clone()));
    }
}

bool PropertyList::add(PropertyBase::Ptr property)
{
    return insert(property);
}

PropertyList& PropertyList::operator=(const PropertyList& other)
{
    if(this != &other)
    {
        PropertyList copy = other;
        swap(copy);
    }
    return *this;
}

void PropertyList::swap(PropertyList& other)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    _properties.swap(other._properties);


}

bool PropertyList::has(const std::string& name) const
{
    return findPropertyBase(name) != NULL;
}

bool PropertyList::erase(const std::string& name)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    for(auto it= _properties.begin();it!=_properties.end();++it)
    {
        if((*it)->getName()==name || (*it)->getUUID()==name)
        {
             _properties.erase(it);
             return true;
        }
    }
    return false;
}

void PropertyList::clear()
{
    _properties.clear();
}

size_t PropertyList::size() const
{
    return _properties.size();
}

bool PropertyList::empty() const
{
    return _properties.empty();
}

bool PropertyList::insert(PropertyBase::Ptr property)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    _properties.push_back(property);
    return true;
}

PropertyBase::Ptr PropertyList::findPropertyBase(const std::string& name)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    for(auto it= _properties.begin();it!=_properties.end();++it)
    {
        if((*it)->getName()==name || (*it)->getUUID()==name)
            return (*it);
    }
    return nullptr;
}

const PropertyBase::Ptr PropertyList::findPropertyBase(const std::string& name) const
{
    return const_cast<PropertyList*>(this)->findPropertyBase(name);
}

std::pair<PropertyList::iterator, PropertyList::iterator> PropertyList::getProperties() const
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return std::make_pair(_properties.begin(), _properties.end());
}

void PropertyList::notifyListeners(PropertyBase* base)
{
    typedef std::vector<PropertyChangedListener>::iterator I;
    for(I it = _listeners.begin(); it != _listeners.end(); ++it)
    {
        (*it)(this, base);
    }
}

void PropertyList::addChangedListener(PropertyChangedListener callback)
{
    _listeners.push_back(callback);
}

void PropertyList::propertyChangedListener(PropertyBase* base)
{
    std::string id = base->getName();
    // std::cout << "PropertyList: Property Changed Listerner: " << id << std::endl;
    // notify all listeners
    notifyListeners(base);
}

void PropertyList::lock()
{
    mutex.lock();
}

bool PropertyList::try_lock()
{
    return mutex.try_lock();
}

void PropertyList::unlock()
{
    mutex.unlock();
}

const PropertyBase::Ptr PropertyList::operator [](int index) const {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return _properties[index];
}

PropertyBase::Ptr &PropertyList::operator [](int index) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return _properties[index];
}
