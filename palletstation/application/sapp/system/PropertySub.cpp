#include "PropertySub.h"
#include "system/System.h"
#include "ui_push/UIPush.h"
using namespace s::common;
using namespace std;
namespace sapp {
std::shared_ptr<PropertySub> PropertySub::_self;

PropertySub::PropertySub(const std::string &name):Observer(name)
{


}

std::shared_ptr<PropertySub> PropertySub::getInstance()
{
    if(_self) return _self;
    if(!_self) _self = std::make_shared<PropertySub>("property_sub");
    return _self;
}

void PropertySub::update(std::shared_ptr<void> self, std::shared_ptr<PropertyMap> params)
{
    PropertyBase::Ptr pro=std::static_pointer_cast<PropertyBase>(self);
    UIPush::getInstance()->pushProperty(pro);
}

void PropertySub::subProperty(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(_property_sub.find(uuid)==_property_sub.end())
    {
        PropertyBase::Ptr pro=System::getInstance()->findPropertyByUUID(uuid);
        if(pro)
        {
            pro->attach(PropertySub::getInstance());
            _property_sub.insert(uuid);
        }
    }
    else {
        std::cout <<  "PropertySub is already in map:" << uuid << std::endl;

        PropertyBase::Ptr pro=System::getInstance()->findPropertyByUUID(uuid);
        if(pro)
            pro->attach(PropertySub::getInstance());
        //_property_sub.erase(uuid);
    }
}

void PropertySub::unsubProperty(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(_property_sub.find(uuid)!=_property_sub.end())
    {
        PropertyBase::Ptr pro=System::getInstance()->findPropertyByUUID(uuid);
        if(pro)
            pro->removeObserver("property_sub");
        _property_sub.erase(uuid);

    }
}

std::set<string> PropertySub::getPropertySub()
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    return this->_property_sub;
}































}
