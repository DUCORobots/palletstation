#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"

#include "s/common/Core/Property.h"
#include "s/common/Core/PropertyType.h"
#include "s/common/Core/PropertyMap.h"

#include <iostream>
#include <vector>

using namespace rapidjson;
using namespace std;
using namespace s::common;


namespace sapp {

std::shared_ptr<PropertyBase> ValueTypeParseBase::propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<int> >pro=std::make_shared<Property<int> >("unknown","unknown",std::make_shared<int>());
    return pro;
}

void ValueTypeParseBase::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool& by_object, const bool &by_value)
{
    propertyToHead(pro,writer);
    writer.Key("value");
    writer.Int(0);
    writer.EndObject();
}

int ValueTypeParseBase::propertyToHead(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<rapidjson::StringBuffer> &writer, const bool &by_object)
{
    if(by_object)
    {
        writer.Key(pro->getName().data());
        writer.StartObject();
    }
    else {
        writer.StartObject();
        writer.Key("name");
        writer.String(pro->getName().data());
    }
    writer.Key("description");
    writer.String(pro->getDescription().data());
    writer.Key("uuid");
    writer.String(pro->getUUID().data());
    writer.Key("type");
    writer.String(pro->getType().getTypeName().data());
    return 0;
}

void ValueTypeParseBase::handleMetaTable(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer)
{
    std::shared_ptr<Property<PropertyMap> >p=std::static_pointer_cast<Property<PropertyMap> >(pro);

    std::shared_ptr<PropertyMap> p_temp=pro->getMetaTable();
    std::shared_ptr<Property<PropertyMap> > meta=std::make_shared<Property<PropertyMap>>("meta","",p_temp);
    std::shared_ptr<ValueTypeParseBase > parse=ValueFactory::getValueTypeParse("PropertyMap");
    if(!meta->getPtr()->empty() && parse)
    {
        parse->propertyToDom(meta,writer,true);
    }
}

std::shared_ptr<PropertyBase> ValueTypeParseBase::createObject()
{
    return nullptr;
}

void ValueTypeParseBase::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{

}

void ValueTypeParseBase::parseMetaAndUUID(const std::shared_ptr<PropertyBase> &pro, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    if(e.HasMember("uuid")) { pro->setUUID(e["uuid"].GetString()); }
    if(e.HasMember("meta"))
    {
        std::shared_ptr<PropertyBase> meta =
                ValueFactory::getValueTypeParse("PropertyMap")->propertyFromDom("meta", e["meta"]);
        std::shared_ptr<Property<PropertyMap>> map_t = std::static_pointer_cast<Property<PropertyMap>>(meta);
        pro->setMetaTable(map_t->getPtr());
    }
}

string ValueTypeParseBase::toBinary(std::shared_ptr<PropertyBase> pro, string &uuid)
{
    return "";
}

std::vector<string> ValueTypeParseBase::toBinaryList(std::shared_ptr<PropertyBase> pro, std::vector<string> &uuid)
{
    return std::vector<string>();
}

int ValueTypeParseBase::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    return 0;
}

PropertyBase::Ptr ValueTypeParseBase::fromLuaMemory(void *state, int index)
{
    return nullptr;
}


}
