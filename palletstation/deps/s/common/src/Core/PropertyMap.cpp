/** @file PropertyMap.cpp
 *  @brief A container for Properties
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/PropertyMap.h"

using namespace s::common;

PropertyMap::PropertyMap() {}

PropertyMap::~PropertyMap()
{
    _properties.clear();
}

PropertyMap::PropertyMap(const PropertyMap& other)
{
    for(MapType::iterator it = other._properties.begin(); it != other._properties.end(); it++)
    {
        const PropertyBase::Ptr base = *it;
        this->insert(std::shared_ptr<PropertyBase>(base->cloneByValue()));
    }
}

bool PropertyMap::add(PropertyBase::Ptr property)
{
    return insert(property);
}

PropertyMap& PropertyMap::operator=(const PropertyMap& other)
{
    if(this != &other)
    {
        PropertyMap copy = other;
        swap(copy);
    }
    return *this;
}

void PropertyMap::swap(PropertyMap& other)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    _properties.swap(other._properties);

    // all properties need to update their actionhandler
    /*  Range r = this->getProperties();
      for(;r.first!=r.second;++r.first){
          (*r.first)->changedEvent().remove( &other );
          (*r.first)->changedEvent().add( boost::bind(&PropertyMap::propertyChangedListener,this,_1), this );
      }

      r = other.getProperties();
      for(;r.first!=r.second;++r.first){
          (*r.first)->changedEvent().remove( this );
          (*r.first)->changedEvent().add( boost::bind(&PropertyMap::propertyChangedListener,&other,_1), &other );
      }*/
}

bool PropertyMap::has(const std::string& name) const
{
    return findPropertyBase(name) != NULL;
}

bool PropertyMap::erase(const std::string& name)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    for(auto it=_properties.begin();it!=_properties.end();++it)
    {
        if((*it)->getName()==name || (*it)->getUUID()==name)
        {
            _properties.erase(it);
            return true;
        }
    }
    return false;
}

void PropertyMap::clear()
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    _properties.clear();
}

size_t PropertyMap::size() const
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return _properties.size();
}

bool PropertyMap::empty() const
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return _properties.empty();
}

bool PropertyMap::insert(PropertyBase::Ptr property)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(_properties.insert(property).second)
    {
        // property->addChangedListener( boost::bind(&PropertyMap::propertyChangedListener,this,_1) );
        return true;
    }
    return false;
}

PropertyBase::Ptr PropertyMap::findPropertyBase(const std::string& name)
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    for(auto it=_properties.begin();it!=_properties.end();++it)
    {
        if((*it)->getName()==name  || (*it)->getUUID()==name)
            return (*it);
    }
    return nullptr;
}

const PropertyBase::Ptr PropertyMap::findPropertyBase(const std::string& name) const
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return const_cast<PropertyMap*>(this)->findPropertyBase(name);
}

std::pair<PropertyMap::iterator, PropertyMap::iterator> PropertyMap::getProperties() const
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return std::make_pair(_properties.begin(), _properties.end());
}

void PropertyMap::notifyListeners(PropertyBase* base)
{
    typedef std::vector<PropertyChangedListener>::iterator I;
    for(I it = _listeners.begin(); it != _listeners.end(); ++it)
    {
        (*it)(this, base);
    }
}

void PropertyMap::addChangedListener(PropertyChangedListener callback)
{
    _listeners.push_back(callback);
}

void PropertyMap::propertyChangedListener(PropertyBase* base)
{
    std::string id = base->getName();
    // std::cout << "PropertyMap: Property Changed Listerner: " << id << std::endl;
    // notify all listeners
    notifyListeners(base);
}

void s::common::PropertyMap::lock()
{
    mutex.lock();
}

bool s::common::PropertyMap::try_lock()
{
    return mutex.try_lock();
}

void s::common::PropertyMap::unlock()
{
    mutex.unlock();
}

PropertyMap *PropertyMap::clone()
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    PropertyMap * m=new PropertyMap(this->getName());
    for(auto it=_properties.begin();it!=_properties.end();++it)
    {
        PropertyBase* pro=(*it)->clone();
        m->add(std::shared_ptr<PropertyBase>(pro));
    }
    return m;
}

PropertyMap *PropertyMap::cloneByValue()
{
    std::lock_guard<std::recursive_mutex> lock(mutex);
    PropertyMap * m=new PropertyMap(this->getName());
    for(auto it=_properties.begin();it!=_properties.end();++it)
    {
        PropertyBase* pro=(*it)->cloneByValue();
        m->add(std::shared_ptr<PropertyBase>(pro));
    }
    return m;
}
