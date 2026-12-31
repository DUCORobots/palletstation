#include "ValueType.h"
#include "common/SettingType.h"
#include "system/System.h"
#include "ui_push/UIPush.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include "system/PropertySub.h"

extern "C"
{
#include "lua5.3/lua.h"
#include "lua5.3/lualib.h"
#include "lua5.3/lauxlib.h"
}

using namespace rapidjson;
using namespace std;
using namespace s::common;

namespace sapp {

std::shared_ptr<PropertyBase> PropertyMapTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PropertyMap>> pro =
            std::make_shared<Property<PropertyMap>>(name, e["description"].GetString(), std::make_shared<PropertyMap>(name));
    parseMetaAndUUID(pro, e);

    if(e.HasMember("value") && e["value"].IsObject())
    {
        for(rapidjson::Value::ConstMemberIterator itr = e["value"].MemberBegin(); itr != e["value"].MemberEnd(); itr++)
        {
            Value                   jKey;
            Value                   jValue;
            Document::AllocatorType allocator;
            jKey.CopyFrom(itr->name, allocator);
            jValue.CopyFrom(itr->value, allocator);
            if(jKey.IsString() && jValue.IsObject())
            {
                std::string                         type  = jValue["type"].GetString();
                std::shared_ptr<ValueTypeParseBase> parse = ValueFactory::getValueTypeParse(type);
                if(parse)
                {
                    std::shared_ptr<PropertyBase> p = parse->propertyFromDom(jKey.GetString(), jValue);
                    if(p) pro->getPtr()->add(p);
                }
            }
        }
        return pro;
    }
    else
    {
        return nullptr;
    }
}
template <class T>
void moveUserData(lua_State *L, PropertyBase::Ptr type_base)
{
    std::shared_ptr<Property<T>> v_p = std::static_pointer_cast<Property<T>>(type_base);
    T *                          value;
    size_t                       iBytes = sizeof(T);
    value                               = (T *)lua_newuserdata(L, iBytes);
    new(value) T(v_p->getValue());
    //设置元表
    luaL_getmetatable(L, traitPropertyType<T>().getTypeName().data());
    lua_setmetatable(L, -2);
}

template <class T>
void moveUserDataList(lua_State *L, PropertyBase::Ptr type_base)
{
    std::shared_ptr<Property<std::vector<T>>> v_p     = std::static_pointer_cast<Property<std::vector<T>>>(type_base);
    std::shared_ptr<std::vector<T>>           v_value = v_p->getPtr();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value->size(); i++)
    {
        lua_pushnumber(L, i + 1);
        T *    value;
        size_t iBytes = sizeof(T);
        value         = (T *)lua_newuserdata(L, iBytes);
        new(value) T((*v_value)[i]);
        //设置元表
        luaL_getmetatable(L, traitPropertyType<T>().getTypeName().data());
        lua_setmetatable(L, -2);
        lua_settable(L, -3);
    }
}

template <class T>
PropertyBase::Ptr fromLuaUserData(lua_State *L, int index)
{
    T *                          v = (T *)luaL_checkudata(L, index, traitPropertyType<T>().getTypeName().data());
    std::shared_ptr<Property<T>> p = std::make_shared<Property<T>>("", "", *v);
    return p;
}

template <class T>
PropertyBase::Ptr fromLuaUserDataList(lua_State *L, int index)
{
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<T> v_value;
    int            size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        T *v = (T *)luaL_checkudata(L, index, traitPropertyType<T>().getTypeName().data());
        v_value.push_back(*v);
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<T>>> p = std::make_shared<Property<vector<T>>>("", "", v_value);
    return p;
}

void PropertyMapTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<PropertyMap>> p = std::static_pointer_cast<Property<PropertyMap>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    p->getPtr()->lock();
    PropertyMap::Range iter = p->getPtr()->getProperties();
    for(auto it = iter.first; it != iter.second; ++it)
    {
        std::shared_ptr<ValueTypeParseBase> parse = ValueFactory::getValueTypeParse((*it)->getType().getTypeName());
        if(parse) { parse->propertyToDom((*it), writer, true, by_value); }
    }
    p->getPtr()->unlock();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PropertyMapTypeParse::createObject()
{
    return std::make_shared<Property<PropertyMap>>("", "");
}

void PropertyMapTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {}

std::shared_ptr<PropertyBase> StringTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::string>> pro =
            std::make_shared<Property<std::string>>(name, e["description"].GetString(), std::make_shared<std::string>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value") && e["value"].IsString())
    {
        pro->setValue((std::string)e["value"].GetString());
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void StringTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<std::string>> p = std::static_pointer_cast<Property<std::string>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.String(p->getValue().data());
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StringTypeParse::createObject()
{
    return std::make_shared<Property<string>>("", "");
}

void StringTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<string>> pro_l = std::static_pointer_cast<Property<string>>(left);
    std::shared_ptr<Property<string>> pro_r = std::static_pointer_cast<Property<string>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StringTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                       L      = (lua_State *)state;
    std::shared_ptr<Property<string>> v_type = std::static_pointer_cast<Property<string>>(type);
    lua_pushstring(L, v_type->getValue().data());
    return 1;
}

PropertyBase::Ptr StringTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TSTRING);
    std::shared_ptr<Property<string>> p = std::make_shared<Property<string>>("", "", lua_tostring(L, index));
    return p;
}

std::shared_ptr<PropertyBase> StringListTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<std::string>>> pro =
            std::make_shared<Property<std::vector<std::string>>>(name, e["description"].GetString(), std::make_shared<std::vector<std::string>>());
    parseMetaAndUUID(pro, e);

    std::vector<std::string> data;
    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            data.push_back(e["value"][i].GetString());
        }
        pro->setValue(data);
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void StringListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<std::string>>> p = std::static_pointer_cast<Property<std::vector<std::string>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    std::vector<std::string> data = p->getValue();
    writer.StartArray();
    for(int i = 0; i < data.size(); ++i)
    {
        writer.String(data[i].data());
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StringListTypeParse::createObject()
{
    return std::make_shared<Property<vector<string>>>("", "");
}

void StringListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<string>>> pro_l = std::static_pointer_cast<Property<vector<string>>>(left);
    std::shared_ptr<Property<vector<string>>> pro_r = std::static_pointer_cast<Property<vector<string>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StringListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                                    L       = (lua_State *)state;
    std::shared_ptr<Property<std::vector<string>>> v_p     = std::static_pointer_cast<Property<std::vector<string>>>(type);
    std::vector<string>                            v_value = v_p->getValue();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value.size(); i++)
    {
        lua_pushnumber(L, i + 1);
        lua_pushstring(L, (v_value)[i].data());
        lua_settable(L, -3);
    }
    return 1;
}

PropertyBase::Ptr StringListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<string> v_value;
    int                 size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        luaL_checktype(L, -1, LUA_TSTRING);
        v_value.push_back(lua_tostring(L, -1));
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<string>>> p = std::make_shared<Property<vector<string>>>("", "", v_value);
    return p;
}

std::shared_ptr<PropertyBase> DoubleTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<double>> pro = std::make_shared<Property<double>>(name, e["description"].GetString(), std::make_shared<double>(0));
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value"))
    {
        pro->setValue(e["value"].GetDouble());
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void DoubleTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<double>> p = std::static_pointer_cast<Property<double>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.Double(p->getValue());
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> DoubleTypeParse::createObject()
{
    return std::make_shared<Property<double>>("", "");
}

void DoubleTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<double>> pro_l = std::static_pointer_cast<Property<double>>(left);
    std::shared_ptr<Property<double>> pro_r = std::static_pointer_cast<Property<double>>(right);
    pro_l->setValue(pro_r->getValue());
}

int DoubleTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                       L      = (lua_State *)state;
    std::shared_ptr<Property<double>> v_type = std::static_pointer_cast<Property<double>>(type);
    lua_pushnumber(L, v_type->getValue());
    return 1;
}

PropertyBase::Ptr DoubleTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TNUMBER);
    std::shared_ptr<Property<double>> p = std::make_shared<Property<double>>("", "", lua_tonumber(L, index));
    return p;
}

std::shared_ptr<PropertyBase> DoubleListTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<double>>> pro =
            std::make_shared<Property<std::vector<double>>>(name, e["description"].GetString(), std::make_shared<std::vector<double>>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    std::vector<double> data;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            data.push_back(e["value"][i].GetDouble());
        }
        pro->setValue(data);
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void DoubleListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<double>>> p = std::static_pointer_cast<Property<std::vector<double>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    std::vector<double> data = p->getValue();
    writer.StartArray();
    for(int i = 0; i < data.size(); ++i)
    {
        writer.Double(data[i]);
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> DoubleListTypeParse::createObject()
{
    return std::make_shared<Property<vector<double>>>("", "");
}

void DoubleListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<double>>> pro_l = std::static_pointer_cast<Property<vector<double>>>(left);
    std::shared_ptr<Property<vector<double>>> pro_r = std::static_pointer_cast<Property<vector<double>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int DoubleListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                                    L       = (lua_State *)state;
    std::shared_ptr<Property<std::vector<double>>> v_p     = std::static_pointer_cast<Property<std::vector<double>>>(type);
    std::vector<double>                            v_value = v_p->getValue();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value.size(); i++)
    {
        lua_pushnumber(L, i + 1);
        lua_pushnumber(L, (v_value)[i]);
        lua_settable(L, -3);
    }
    return 1;
}

PropertyBase::Ptr DoubleListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<double> v_value;
    int                 size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        luaL_checktype(L, -1, LUA_TNUMBER);
        v_value.push_back(lua_tonumber(L, -1));
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<double>>> p = std::make_shared<Property<vector<double>>>("", "", v_value);
    return p;
}

std::shared_ptr<PropertyBase> IntTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<int>> pro = std::make_shared<Property<int>>(name, e["description"].GetString(), std::make_shared<int>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value") && e["value"].IsInt())
    {
        pro->setValue(e["value"].GetInt());
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void IntTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<int>> p = std::static_pointer_cast<Property<int>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.Int(p->getValue());
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> IntTypeParse::createObject()
{
    return std::make_shared<Property<int>>("", "");
}

void IntTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<int>> pro_l = std::static_pointer_cast<Property<int>>(left);
    std::shared_ptr<Property<int>> pro_r = std::static_pointer_cast<Property<int>>(right);
    pro_l->setValue(pro_r->getValue());
}

int IntTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                    L      = (lua_State *)state;
    std::shared_ptr<Property<int>> v_type = std::static_pointer_cast<Property<int>>(type);
    lua_pushinteger(L, v_type->getValue());
    return 1;
}

PropertyBase::Ptr IntTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TNUMBER);
    std::shared_ptr<Property<int>> p = std::make_shared<Property<int>>("", "", (int)lua_tointeger(L, index));
    return p;
}

std::shared_ptr<PropertyBase> IntListTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<int>>> pro = std::make_shared<Property<std::vector<int>>>(name, e["description"].GetString());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    std::vector<int> data;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            data.push_back(e["value"][i].GetInt());
        }
        pro->setValue(data);
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void IntListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<int>>> p = std::static_pointer_cast<Property<std::vector<int>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    std::vector<int> data = p->getValue();
    writer.StartArray();
    for(int i = 0; i < data.size(); ++i)
    {
        writer.Int(data[i]);
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> IntListTypeParse::createObject()
{
    return std::make_shared<Property<vector<int>>>("", "");
}

void IntListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<int>>> pro_l = std::static_pointer_cast<Property<vector<int>>>(left);
    std::shared_ptr<Property<vector<int>>> pro_r = std::static_pointer_cast<Property<vector<int>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int IntListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                                 L       = (lua_State *)state;
    std::shared_ptr<Property<std::vector<int>>> v_p     = std::static_pointer_cast<Property<std::vector<int>>>(type);
    std::vector<int>                            v_value = v_p->getValue();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value.size(); i++)
    {
        lua_pushnumber(L, i + 1);
        lua_pushinteger(L, (v_value)[i]);
        lua_settable(L, -3);
    }
    return 1;
}

PropertyBase::Ptr IntListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<int> v_value;
    int              size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        luaL_checktype(L, -1, LUA_TNUMBER);
        v_value.push_back(lua_tointeger(L, -1));
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<int>>> p = std::make_shared<Property<vector<int>>>("", "", v_value);
    return p;
}

std::shared_ptr<PropertyBase> BoolTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<bool>> pro = std::make_shared<Property<bool>>(name, e["description"].GetString());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value") && e["value"].IsBool())
    {
        pro->setValue(e["value"].GetBool());
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void BoolTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<bool>> p = std::static_pointer_cast<Property<bool>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.Bool(p->getValue());
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoolTypeParse::createObject()
{
    return std::make_shared<Property<bool>>("", "");
}

void BoolTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<bool>> pro_l = std::static_pointer_cast<Property<bool>>(left);
    std::shared_ptr<Property<bool>> pro_r = std::static_pointer_cast<Property<bool>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoolTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{    lua_State *                     L        = (lua_State *)state;
     std::shared_ptr<Property<bool>> int_type = std::static_pointer_cast<Property<bool>>(type);
      lua_pushboolean(L, int_type->getValue());
       return 1;
}

PropertyBase::Ptr BoolTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TBOOLEAN);
    std::shared_ptr<Property<bool>> p = std::make_shared<Property<bool>>("", "", lua_toboolean(L, index));
    return p;
}

std::shared_ptr<PropertyBase> BoolListTypeParse::propertyFromDom(const std::string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<bool>>> pro = std::make_shared<Property<std::vector<bool>>>(name, e["description"].GetString());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    std::vector<bool> data;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            data.push_back(e["value"][i].GetBool());
        }
        pro->setValue(data);
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void BoolListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>               pro,
        rapidjson::Writer<rapidjson::StringBuffer> &writer,
        const bool &                                by_object,
        const bool &                                by_value)
{
    std::shared_ptr<Property<std::vector<bool>>> p = std::static_pointer_cast<Property<std::vector<bool>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    std::vector<bool> data = p->getValue();
    writer.StartArray();
    for(int i = 0; i < data.size(); ++i)
    {
        writer.Bool(data[i]);
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoolListTypeParse::createObject()
{
    return std::make_shared<Property<vector<bool>>>("", "");
}

void BoolListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<bool>>> pro_l = std::static_pointer_cast<Property<vector<bool>>>(left);
    std::shared_ptr<Property<vector<bool>>> pro_r = std::static_pointer_cast<Property<vector<bool>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoolListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *                                  L       = (lua_State *)state;
    std::shared_ptr<Property<std::vector<bool>>> v_p     = std::static_pointer_cast<Property<std::vector<bool>>>(type);
    std::vector<bool>                            v_value = v_p->getValue();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value.size(); i++)
    {
        lua_pushnumber(L, i + 1);
        lua_pushboolean(L, (v_value)[i]);
        lua_settable(L, -3);
    }
    return 1;
}

PropertyBase::Ptr BoolListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<bool> v_value;
    int               size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        luaL_checktype(L, -1, LUA_TBOOLEAN);
        v_value.push_back(lua_toboolean(L, -1));
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<bool>>> p = std::make_shared<Property<vector<bool>>>("", "", v_value);
    return p;
}

std::shared_ptr<PropertyBase> PropertyListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PropertyList>> pro =
            std::make_shared<Property<PropertyList>>(name, e["description"].GetString(), std::make_shared<PropertyList>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].Size(); i++)
        {
            std::string                         type  = e["value"][i]["type"].GetString();
            std::shared_ptr<ValueTypeParseBase> parse = ValueFactory::getValueTypeParse(type);
            if(parse)
            {
                std::shared_ptr<PropertyBase> p = parse->propertyFromDom(e["value"][i]["name"].GetString(), e["value"][i]);
                if(p) pro->getPtr()->add(p);
            }
        }
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void PropertyListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PropertyList>> p = std::static_pointer_cast<Property<PropertyList>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    p->getPtr()->lock();
    PropertyList::Range iter = p->getPtr()->getProperties();
    for(auto it = iter.first; it != iter.second; ++it)
    {
        std::shared_ptr<ValueTypeParseBase> parse = ValueFactory::getValueTypeParse((*it)->getType().getTypeName());
        if(parse) { parse->propertyToDom((*it), writer, false, by_value); }
    }
    p->getPtr()->unlock();
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PropertyListTypeParse::createObject()
{
    return std::make_shared<Property<PropertyList>>("", "");
}

void PropertyListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {}

std::shared_ptr<PropertyBase> PropertyTypeTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PropertyType>> pro =
            std::make_shared<Property<PropertyType>>(name, e["description"].GetString(), std::make_shared<PropertyType>());
    parseMetaAndUUID(pro, e);

    if(e.HasMember("value") && e["value"].IsString())
    {
        int id = traitTypeId(e["value"].GetString());
        pro->getPtr()->setId(id);
        return pro;
    }
    else
    {
        return nullptr;
    }
}

void PropertyTypeTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PropertyType>> p = std::static_pointer_cast<Property<PropertyType>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.String(p->getPtr()->getTypeName().data());
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PropertyTypeTypeParse::createObject()
{
    return std::make_shared<Property<PropertyType>>("", "");
}

void PropertyTypeTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<PropertyType>> pro_l = std::static_pointer_cast<Property<PropertyType>>(left);
    std::shared_ptr<Property<PropertyType>> pro_r = std::static_pointer_cast<Property<PropertyType>>(right);
    pro_l->setValue(pro_r->getValue());
}

std::shared_ptr<PropertyBase> PDoubleTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PDouble>> pro = std::make_shared<Property<PDouble>>(name, e["description"].GetString(), std::make_shared<PDouble>());
    parseMetaAndUUID(pro, e);

    PDouble p;
    if(e.HasMember("value"))
    {
        p.setValue(e["value"]["value"].GetDouble());
        p.setMin(e["value"]["min"].GetDouble());
        p.setMax(e["value"]["max"].GetDouble());
        p.setStep(e["value"]["step"].GetDouble());
        p.setSignificantDigit(e["value"]["sig"].GetDouble());
        p.setRangeMinClosed(e["value"]["min_closed"].GetBool());
        p.setRangeMaxClosed(e["value"]["max_closed"].GetBool());
    }
    pro->setValue(p);
    return pro;
}

void PDoubleTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PDouble>> p = std::static_pointer_cast<Property<PDouble>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.Double(p->getValue().value());
    writer.Key("min");
    writer.Double(p->getValue().min());
    writer.Key("max");
    writer.Double(p->getValue().max());
    writer.Key("step");
    writer.Double(p->getValue().step());
    writer.Key("sig");
    writer.Double(p->getValue().significantDigit());
    writer.Key("min_closed");
    writer.Bool(p->getValue().rangeMinClosed());
    writer.Key("max_closed");
    writer.Bool(p->getValue().rangeMaxClosed());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PIntTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PInt>> pro = std::make_shared<Property<PInt>>(name, e["description"].GetString(), std::make_shared<PInt>());
    parseMetaAndUUID(pro, e);
    PInt p;
    if(e.HasMember("value"))
    {
        p.setValue(e["value"]["value"].GetInt());
        p.setMin(e["value"]["min"].GetInt());
        p.setMax(e["value"]["max"].GetInt());
        p.setStep(e["value"]["step"].GetInt());
        p.setRangeMinClosed(e["value"]["min_closed"].GetBool());
        p.setRangeMaxClosed(e["value"]["max_closed"].GetBool());
    }
    pro->setValue(p);
    return pro;
}

void PIntTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PInt>> p = std::static_pointer_cast<Property<PInt>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.Int(p->getValue().value());
    writer.Key("min");
    writer.Int(p->getValue().min());
    writer.Key("max");
    writer.Int(p->getValue().max());
    writer.Key("step");
    writer.Int(p->getValue().step());
    writer.Key("min_closed");
    writer.Bool(p->getValue().rangeMinClosed());
    writer.Key("max_closed");
    writer.Bool(p->getValue().rangeMaxClosed());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PComboStringTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PComboString>> pro =
            std::make_shared<Property<PComboString>>(name, e["description"].GetString(), std::make_shared<PComboString>());
    parseMetaAndUUID(pro, e);

    PComboString p;
    if(e.HasMember("value") && e["value"]["value"].IsArray())
    {
        std::vector<std::string> v_s;
        for(int i = 0; i < e["value"]["value"].GetArray().Size(); ++i)
        {
            v_s.push_back(e["value"]["value"][i].GetString());
        }
        p.setItems(v_s);
        p.setIndex(e["value"]["index"].GetInt());
    }
    pro->setValue(p);
    return pro;
}

void PComboStringTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PComboString>> p = std::static_pointer_cast<Property<PComboString>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    std::vector<std::string> data = p->getPtr()->getItems();
    writer.StartArray();
    for(int i = 0; i < data.size(); ++i)
    {
        writer.String(data[i].data());
    }
    writer.EndArray();
    writer.Key("index");
    writer.Int(p->getPtr()->getIndex());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PButtonTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PButton>> pro = std::make_shared<Property<PButton>>(name, e["description"].GetString(), std::make_shared<PButton>());
    parseMetaAndUUID(pro, e);

    PButton p;
    if(e.HasMember("value"))
    {
        p.setText(e["value"]["text"].GetString());
        std::string mode = e["value"]["mode"].GetString();
        if(mode == "NORMAL") { p.setTriggerMode(PButton::NORMAL); }
        else if(mode == "CLICKED")
        {
            p.setTriggerMode(PButton::CLICKED);
        }
    }
    pro->setValue(p);
    return pro;
}

void PButtonTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PButton>> p = std::static_pointer_cast<Property<PButton>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("text");
    writer.String(p->getPtr()->getText().data());
    writer.Key("mode");
    if(p->getPtr()->getTriggerMode() == PButton::NORMAL)
        writer.String("NORMAL");
    else if(p->getPtr()->getTriggerMode() == PButton::CLICKED)
        writer.String("CLICKED");
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PButtonToolTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PButtonTool>> pro =
            std::make_shared<Property<PButtonTool>>(name, e["description"].GetString(), std::make_shared<PButtonTool>());
    parseMetaAndUUID(pro, e);

    std::string text = e["value"]["text"].GetString();

    PButtonTool p;
    if(e.HasMember("value"))
    {
        p.setText(e["value"]["text"].GetString());
        std::string mode = e["value"]["mode"].GetString();
        if(mode == "NORMAL") { p.setTriggerMode(PButton::NORMAL); }
        else if(mode == "CLICKED")
        {
            p.setTriggerMode(PButton::CLICKED);
        }
        std::string tool_type = e["value"]["tool_type"].GetString();
    }
    pro->setValue(p);
    return pro;
}

void PButtonToolTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PButtonTool>> p = std::static_pointer_cast<Property<PButtonTool>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("text");
    writer.String(p->getPtr()->getText().data());
    writer.Key("mode");
    if(p->getPtr()->getTriggerMode() == PButton::NORMAL)
        writer.String("NORMAL");
    else if(p->getPtr()->getTriggerMode() == PButton::CLICKED)
        writer.String("CLICKED");
    writer.Key("tool_type");
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PropertyTypeListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<vector<PropertyType>>> pro =
            std::make_shared<Property<vector<PropertyType>>>(name, e["description"].GetString(), std::make_shared<vector<PropertyType>>());
    parseMetaAndUUID(pro, e);

    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); ++i)
        {
            PropertyType property_type;
            int          id = traitTypeId(e["value"][i].GetString());
            property_type.setId(id);
            pro->getPtr()->push_back(property_type);
        }

        return pro;
    }
    else
    {
        return nullptr;
    }
}

void PropertyTypeListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<PropertyType>>> p = std::static_pointer_cast<Property<vector<PropertyType>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.String(p->getValue()[i].getTypeName().data());
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PropertyTypeListTypeParse::createObject()
{
    return std::make_shared<Property<std::vector<PropertyType>>>("", "");
}

void PropertyTypeListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<std::vector<PropertyType>>> pro_l = std::static_pointer_cast<Property<std::vector<PropertyType>>>(left);
    std::shared_ptr<Property<std::vector<PropertyType>>> pro_r = std::static_pointer_cast<Property<std::vector<PropertyType>>>(right);
    pro_l->setValue(pro_r->getValue());
}

std::shared_ptr<PropertyBase> Vector3DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<Vector3D>> pro = std::make_shared<Property<Vector3D>>(name, e["description"].GetString(), std::make_shared<Vector3D>());
    parseMetaAndUUID(pro, e);

    Vector3D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["z"].GetDouble();
    }
    pro->setValue(p);
    return pro;
}

void Vector3DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<Vector3D>> p = std::static_pointer_cast<Property<Vector3D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue()[0]);
    writer.Key("y");
    writer.Double(p->getValue()[1]);
    writer.Key("z");
    writer.Double(p->getValue()[2]);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector3DTypeParse::createObject()
{
    return std::make_shared<Property<Vector3D>>("", "");
}

void Vector3DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<Vector3D>> pro_l = std::static_pointer_cast<Property<Vector3D>>(left);
    std::shared_ptr<Property<Vector3D>> pro_r = std::static_pointer_cast<Property<Vector3D>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector3DTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<Vector3D>(L, type);
    return 1;
}

PropertyBase::Ptr Vector3DTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<Vector3D>(L, index);
}

std::shared_ptr<PropertyBase> Pose2DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<Pose2D>> pro = std::make_shared<Property<Pose2D>>(name, e["description"].GetString(), std::make_shared<Pose2D>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    Pose2D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["theta"].GetDouble();
    }
    pro->setValue(p);
    return pro;
}

void Pose2DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<Pose2D>> p = std::static_pointer_cast<Property<Pose2D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue().x());
    writer.Key("y");
    writer.Double(p->getValue().y());
    writer.Key("theta");
    writer.Double(p->getValue().angle());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Pose2DTypeParse::createObject()
{
    return std::make_shared<Property<Pose2D>>("", "");
}

void Pose2DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<Pose2D>> pro_l = std::static_pointer_cast<Property<Pose2D>>(left);
    std::shared_ptr<Property<Pose2D>> pro_r = std::static_pointer_cast<Property<Pose2D>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Pose2DTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    //moveUserData<Pose2D>(L, type);
    std::shared_ptr<Property<Pose2D>> v_p = std::static_pointer_cast<Property<Pose2D>>(type);
    Pose2D *value;
    size_t iBytes = sizeof(Pose2D);
    value      = (Pose2D *)lua_newuserdata(L, iBytes);
    //new(value) T(v_p->getValue());
    (*value)[0] = v_p->getValue().x();
    (*value)[1] = v_p->getValue().y();
    (*value)[2] = v_p->getValue().angle();
    //设置元表
    luaL_getmetatable(L, "Pose2D");
    lua_setmetatable(L, -2);

    return 1;
}

PropertyBase::Ptr Pose2DTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    //return fromLuaUserData<Pose2D>(L, index);
    Pose2D *v = (Pose2D *)luaL_checkudata(L, index, "Pose2D");
    Pose2D v1;
    v1[0] = v->x();
    v1[1] = v->y();
    v1[2] = v->angle();
    std::shared_ptr<Property<Pose2D>> p = std::make_shared<Property<Pose2D>>("", "", v1);

    return p;
}

std::shared_ptr<PropertyBase> Pose2DListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<Pose2D>>> pro =
            std::make_shared<Property<std::vector<Pose2D>>>(name, e["description"].GetString(), std::make_shared<std::vector<Pose2D>>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    std::vector<Pose2D> p;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            Pose2D p3d;
            p3d[0] = e["value"][i]["x"].GetDouble();
            p3d[1] = e["value"][i]["y"].GetDouble();
            p3d[2] = e["value"][i]["theta"].GetDouble();
            p.push_back(p3d);
        }
    }
    pro->setValue(p);
    return pro;
}

void Pose2DListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<Pose2D>>> p = std::static_pointer_cast<Property<std::vector<Pose2D>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("x");
        writer.Double(p->getValue()[i].x());
        writer.Key("y");
        writer.Double(p->getValue()[i].y());
        writer.Key("theta");
        writer.Double(p->getValue()[i].angle());
        writer.EndObject();
    }
    writer.EndArray();

    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Pose2DListTypeParse::createObject()
{
    return std::make_shared<Property<std::vector<Pose2D>>>("", "");
}

void Pose2DListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<std::vector<Pose2D>>> pro_l = std::static_pointer_cast<Property<std::vector<Pose2D>>>(left);
    std::shared_ptr<Property<std::vector<Pose2D>>> pro_r = std::static_pointer_cast<Property<std::vector<Pose2D>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Pose2DListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    //moveUserDataList<Pose2D>(L, type);
    std::shared_ptr<Property<std::vector<Pose2D>>> v_p     = std::static_pointer_cast<Property<std::vector<Pose2D>>>(type);
    std::shared_ptr<std::vector<Pose2D>>           v_value = v_p->getPtr();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value->size(); i ++) {
        lua_pushnumber(L, i + 1);
        Pose2D *    value;
        size_t iBytes = sizeof(Pose2D);
        value         = (Pose2D *)lua_newuserdata(L, iBytes);
        (*value)[0] = (*(v_value.get()))[i].x();
        (*value)[1] = (*(v_value.get()))[i].y();
        (*value)[2] = (*(v_value.get()))[i].angle();
        //new(value) Pose2D((*v_value)[i]);
        //设置元表
        luaL_getmetatable(L, traitPropertyType<Pose2D>().getTypeName().data());
        lua_setmetatable(L, -2);
        lua_settable(L, -3);
    }
    return 1;
}

PropertyBase::Ptr Pose2DListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    //return fromLuaUserDataList<Pose2D>(L, index);
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<Pose2D> v_value;
    int            size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        Pose2D *v = (Pose2D *)luaL_checkudata(L, index, traitPropertyType<Pose2D>().getTypeName().data());
        Pose2D temp;
        temp[0] = v->x();
        temp[1] = v->y();
        temp[2] = v->angle();
        v_value.push_back(temp);
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<Pose2D>>> p = std::make_shared<Property<vector<Pose2D>>>("", "", v_value);

    return p;
}

std::shared_ptr<PropertyBase> Pose3DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<Pose3D>> pro = std::make_shared<Property<Pose3D>>(name, e["description"].GetString(), std::make_shared<Pose3D>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    Pose3D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["z"].GetDouble();
        p[3] = e["value"]["rx"].GetDouble();
        p[4] = e["value"]["ry"].GetDouble();
        p[5] = e["value"]["rz"].GetDouble();
    }
    pro->setValue(p);
    return pro;
}

void Pose3DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<Pose3D>> p = std::static_pointer_cast<Property<Pose3D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue().x());
    writer.Key("y");
    writer.Double(p->getValue().y());
    writer.Key("z");
    writer.Double(p->getValue().z());
    writer.Key("rx");
    writer.Double(p->getValue().rx());
    writer.Key("ry");
    writer.Double(p->getValue().ry());
    writer.Key("rz");
    writer.Double(p->getValue().rz());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Pose3DTypeParse::createObject()
{
    return std::make_shared<Property<Pose3D>>("", "");
}

void Pose3DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<Pose3D>> pro_l = std::static_pointer_cast<Property<Pose3D>>(left);
    std::shared_ptr<Property<Pose3D>> pro_r = std::static_pointer_cast<Property<Pose3D>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Pose3DTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<Pose3D>(L, type);
    return 1;
}

PropertyBase::Ptr Pose3DTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<Pose3D>(L, index);
}

std::shared_ptr<PropertyBase> Pose3DListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<Pose3D>>> pro =
            std::make_shared<Property<std::vector<Pose3D>>>(name, e["description"].GetString(), std::make_shared<std::vector<Pose3D>>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    std::vector<Pose3D> p;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            Pose3D p3d;
            p3d[0] = e["value"][i]["x"].GetDouble();
            p3d[1] = e["value"][i]["y"].GetDouble();
            p3d[2] = e["value"][i]["z"].GetDouble();
            p3d[3] = e["value"][i]["rx"].GetDouble();
            p3d[4] = e["value"][i]["ry"].GetDouble();
            p3d[5] = e["value"][i]["rz"].GetDouble();
            p.push_back(p3d);
        }
    }
    pro->setValue(p);
    return pro;
}

void Pose3DListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<Pose3D>>> p = std::static_pointer_cast<Property<std::vector<Pose3D>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("x");
        writer.Double(p->getValue()[i].x());
        writer.Key("y");
        writer.Double(p->getValue()[i].y());
        writer.Key("z");
        writer.Double(p->getValue()[i].z());
        writer.Key("rx");
        writer.Double(p->getValue()[i].rx());
        writer.Key("ry");
        writer.Double(p->getValue()[i].ry());
        writer.Key("rz");
        writer.Double(p->getValue()[i].rz());
        writer.EndObject();
    }
    writer.EndArray();

    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Pose3DListTypeParse::createObject()
{
    return std::make_shared<Property<std::vector<Pose3D>>>("", "");
}

void Pose3DListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<std::vector<Pose3D>>> pro_l = std::static_pointer_cast<Property<std::vector<Pose3D>>>(left);
    std::shared_ptr<Property<std::vector<Pose3D>>> pro_r = std::static_pointer_cast<Property<std::vector<Pose3D>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Pose3DListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserDataList<Pose3D>(L, type);
    return 1;
}

PropertyBase::Ptr Pose3DListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserDataList<Pose3D>(L, index);
}

std::shared_ptr<PropertyBase> ReactListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<std::vector<React::Ptr>>> pro =
            std::make_shared<Property<std::vector<React::Ptr>>>(name, e["description"].GetString(), std::make_shared<std::vector<React::Ptr>>());
    parseMetaAndUUID(pro, e);

    std::vector<React::Ptr> p;
    for(int i = 0; i < e["value"].GetArray().Size(); i++)
    {
        React::Ptr react;

        if(e["value"][i]["react_type"] == React::REACT_SELETC)
        {
            react                               = std::make_shared<ReactSelect>((ReactSelect::ReactSelectType)e["value"][i]["select_type"].GetInt());
            std::shared_ptr<ReactSelect> select = std::static_pointer_cast<ReactSelect>(react);
            for(int j = 0; j < e["value"][i]["opt_value"].GetArray().Size(); j++)
            {
                std::string key = e["value"][i]["opt_value"][j]["key"].GetString();
                for(int k = 0; k < e["value"][i]["opt_value"][j]["value"].GetArray().Size(); k++)
                {
                    std::string            name1 = e["value"][i]["opt_value"][j]["value"][k]["name1"].GetString();
                    std::string            name2 = e["value"][i]["opt_value"][j]["value"][k]["name2"].GetString();
                    ReactOpt::OptComponent comp  = (ReactOpt::OptComponent)(e["value"][i]["opt_value"][j]["value"][k]["OptComponent"].GetInt());
                    ReactOpt::OptType      type  = (ReactOpt::OptType)(e["value"][i]["opt_value"][j]["value"][k]["OptType"].GetInt());
                    ReactOpt               opt(type, comp, name1, name2);
                    select->add(key, opt);
                }
            }
            p.push_back(react);
        }
    }
    pro->setValue(p);
    return pro;
}

void ReactListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<std::vector<React::Ptr>>> p = std::static_pointer_cast<Property<std::vector<React::Ptr>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("react_type");
        writer.Int((int)p->getValue()[i]->type);
        if(p->getValue()[i]->type == React::REACT_NONE) {}
        else if(p->getValue()[i]->type == React::REACT_SELETC)
        {
            std::shared_ptr<ReactSelect> select = static_pointer_cast<ReactSelect>(p->getValue()[i]);
            writer.Key("select_type");
            writer.Int((int)select->getType());
            writer.Key("opt_value");
            writer.StartArray();
            std::map<std::string, std::vector<ReactOpt>> m = select->getOpts();
            for(auto it = m.begin(); it != m.end(); ++it)
            {
                writer.StartObject();
                writer.Key("key");
                writer.String(it->first.data());
                writer.Key("value");
                writer.StartArray();
                for(int j = 0; j < it->second.size(); ++j)
                {
                    writer.StartObject();
                    ReactOpt &opt = it->second[j];
                    writer.Key("OptComponent");
                    writer.Int((int)opt.comp);
                    writer.Key("OptType");
                    writer.Int((int)opt.type);
                    writer.Key("name1");
                    writer.String(opt.name1.data());
                    writer.Key("name2");
                    writer.String(opt.name2.data());
                    writer.EndObject();
                }
                writer.EndArray();
                writer.EndObject();
            }
            writer.EndArray();
        }
        else
        {
            writer.String("");
        }
        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> ReactListTypeParse::createObject() {}

void ReactListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {}

std::shared_ptr<PropertyBase> PBoolTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PBool>> pro = std::make_shared<Property<PBool>>(name, e["description"].GetString(), std::make_shared<PBool>());
    parseMetaAndUUID(pro, e);

    PBool p;
    if(e.HasMember("value")) { p.setValue(e["value"]["value"].GetBool()); }
    pro->setValue(p);
    return pro;
}

void PBoolTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PBool>> p = std::static_pointer_cast<Property<PBool>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.Bool(p->getValue().value());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PStringTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PString>> pro = std::make_shared<Property<PString>>(name, e["description"].GetString(), std::make_shared<PString>());
    parseMetaAndUUID(pro, e);

    PString p;
    if(e.HasMember("value")) { p.setValue(e["value"]["value"].GetString()); }
    pro->setValue(p);
    return pro;
}

void PStringTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PString>> p = std::static_pointer_cast<Property<PString>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.String(p->getValue().value().data());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PIntRangeTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PIntRange>> pro =
            std::make_shared<Property<PIntRange>>(name, e["description"].GetString(), std::make_shared<PIntRange>());
    parseMetaAndUUID(pro, e);

    PIntRange p;
    if(e.HasMember("value"))
    {
        p.setValueMin(e["value"]["value_min"].GetInt());
        p.setValueMax(e["value"]["value_max"].GetInt());
        p.setRangeMin(e["value"]["range_min"].GetInt());
        p.setRangeMax(e["value"]["range_max"].GetInt());
        p.setStep(e["value"]["step"].GetInt());
        p.setRangeMinClosed(e["value"]["min_closed"].GetBool());
        p.setRangeMaxClosed(e["value"]["max_closed"].GetBool());
    }
    pro->setValue(p);
    return pro;
}

void PIntRangeTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PIntRange>> p = std::static_pointer_cast<Property<PIntRange>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value_min");
    writer.Int(p->getValue().valueMin());
    writer.Key("value_max");
    writer.Int(p->getValue().valueMax());
    writer.Key("range_min");
    writer.Int(p->getValue().rangeMin());
    writer.Key("range_max");
    writer.Int(p->getValue().rangeMax());
    writer.Key("step");
    writer.Int(p->getValue().step());
    writer.Key("min_closed");
    writer.Bool(p->getValue().rangeMinClosed());
    writer.Key("max_closed");
    writer.Bool(p->getValue().rangeMaxClosed());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PTextTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PString>> pro = std::make_shared<Property<PString>>(name, e["description"].GetString(), std::make_shared<PString>());
    parseMetaAndUUID(pro, e);

    PString p;
    if(e.HasMember("value")) { p.setValue(e["value"]["value"].GetString()); }
    pro->setValue(p);
    return pro;
}

void PTextTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PString>> p = std::static_pointer_cast<Property<PString>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.String(p->getValue().value().data());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PButtonPathTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PButtonPath>> pro =
            std::make_shared<Property<PButtonPath>>(name, e["description"].GetString(), std::make_shared<PButtonPath>());
    parseMetaAndUUID(pro, e);

    PButtonPath p;
    if(e.HasMember("value"))
    {
        p.setMode((PButtonPath::PBPathMode)e["value"]["mode"].GetInt());
        p.setRoot((PButtonPath::PBPathRoot)e["value"]["root"].GetInt());
        p.setPath(e["value"]["path"].GetString());
        vector<PButtonPath::PBPathFilter> v;
        for(int i=0;i<e["value"]["filter"].GetArray().Size();i++)
        {
            v.push_back((PButtonPath::PBPathFilter)e["value"]["filter"][i].GetInt());
            p.setFilter(v);
        }
    }
    pro->setValue(p);
    return pro;
}

void PButtonPathTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PButtonPath>> p = std::static_pointer_cast<Property<PButtonPath>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("mode");
    writer.Int(p->getValue().mode());
    writer.Key("root");
    writer.Int(p->getValue().root());
    writer.Key("path");
    writer.String(p->getValue().path().data());
    writer.Key("filter");
    writer.StartArray();
    for(int i=0;i<p->getValue().filter().size();i++)
    {
        writer.Int(p->getValue().filter()[i]);
    }
    writer.EndArray();
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PDoubleRangeTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PDoubleRange>> pro =
            std::make_shared<Property<PDoubleRange>>(name, e["description"].GetString(), std::make_shared<PDoubleRange>());
    parseMetaAndUUID(pro, e);

    PDoubleRange p;
    if(e.HasMember("value"))
    {
        p.setValueMin(e["value"]["value_min"].GetDouble());
        p.setValueMax(e["value"]["value_max"].GetDouble());
        p.setRangeMin(e["value"]["range_min"].GetDouble());
        p.setRangeMax(e["value"]["range_max"].GetDouble());
        p.setStep(e["value"]["step"].GetDouble());
        p.setRangeMinClosed(e["value"]["min_closed"].GetBool());
        p.setRangeMaxClosed(e["value"]["max_closed"].GetBool());
    }
    pro->setValue(p);
    return pro;
}

void PDoubleRangeTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PDoubleRange>> p = std::static_pointer_cast<Property<PDoubleRange>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value_min");
    writer.Double(p->getValue().valueMin());
    writer.Key("value_max");
    writer.Double(p->getValue().valueMax());
    writer.Key("range_min");
    writer.Double(p->getValue().rangeMin());
    writer.Key("range_max");
    writer.Double(p->getValue().rangeMax());
    writer.Key("step");
    writer.Double(p->getValue().step());
    writer.Key("min_closed");
    writer.Bool(p->getValue().rangeMinClosed());
    writer.Key("max_closed");
    writer.Bool(p->getValue().rangeMaxClosed());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector2DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<Vector2D>> pro = std::make_shared<Property<Vector2D>>(name, e["description"].GetString(), std::make_shared<Vector2D>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    Vector2D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
    }
    pro->setValue(p);
    return pro;
}

void Vector2DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<Vector2D>> p = std::static_pointer_cast<Property<Vector2D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue()[0]);
    writer.Key("y");
    writer.Double(p->getValue()[1]);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector2DTypeParse::createObject()
{
    return std::make_shared<Property<Vector2D>>("", "");
}

void Vector2DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<Vector2D>> pro_l = std::static_pointer_cast<Property<Vector2D>>(left);
    std::shared_ptr<Property<Vector2D>> pro_r = std::static_pointer_cast<Property<Vector2D>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector2DTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    //moveUserData<Vector2D>(L, type);
    std::shared_ptr<Property<Vector2D>> v_p = std::static_pointer_cast<Property<Vector2D>>(type);
    Vector2D *value;
    size_t iBytes = sizeof(Vector2D);
    value      = (Vector2D *)lua_newuserdata(L, iBytes);
    //new(value) T(v_p->getValue());
    (*value)[0] = v_p->getValue().x();
    (*value)[1] = v_p->getValue().y();
    //设置元表
    luaL_getmetatable(L, "Vector2D");
    lua_setmetatable(L, -2);

    return 1;
}

PropertyBase::Ptr Vector2DTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    //return fromLuaUserData<Vector2D>(L, index);
    Vector2D *v = (Vector2D *)luaL_checkudata(L, index, "Vector2D");
    Vector2D v1;
    v1[0] = v->x();
    v1[1] = v->y();
    std::shared_ptr<Property<Vector2D>> p = std::make_shared<Property<Vector2D>>("", "", v1);

    return p;
}

std::shared_ptr<PropertyBase> Vector4DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<Vector4D>> pro = std::make_shared<Property<Vector4D>>(name, e["description"].GetString(), std::make_shared<Vector4D>());
    parseMetaAndUUID(pro, e);

    if(e["value"].IsNull()) { return pro; }
    Vector4D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["z"].GetDouble();
        p[3] = e["value"]["d"].GetDouble();
    }
    pro->setValue(p);
    return pro;
}

void Vector4DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<Vector4D>> p = std::static_pointer_cast<Property<Vector4D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue()[0]);
    writer.Key("y");
    writer.Double(p->getValue()[1]);
    writer.Key("z");
    writer.Double(p->getValue()[2]);
    writer.Key("d");
    writer.Double(p->getValue()[3]);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector4DTypeParse::createObject()
{
    return std::make_shared<Property<Vector4D>>("", "");
}

void Vector4DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<Vector4D>> pro_l = std::static_pointer_cast<Property<Vector4D>>(left);
    std::shared_ptr<Property<Vector4D>> pro_r = std::static_pointer_cast<Property<Vector4D>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector4DTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<Vector4D>(L, type);
    return 1;
}

PropertyBase::Ptr Vector4DTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<Vector4D>(L, index);
}

std::shared_ptr<PropertyBase> Rotation3DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e) {}

void Rotation3DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
}

std::shared_ptr<PropertyBase> Rotation3DTypeParse::createObject() {}

void Rotation3DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {}

std::shared_ptr<PropertyBase> Transform3DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e) {}

void Transform3DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
}

std::shared_ptr<PropertyBase> Transform3DTypeParse::createObject() {}

void Transform3DTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {}

std::shared_ptr<PropertyBase> RPYTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<s::common::RPY>> pro = std::make_shared<Property<RPY>>(name, e["description"].GetString(), std::make_shared<RPY>());
    parseMetaAndUUID(pro, e);

    RPY::ReferenceType r_type;
    RPY::RPYType       type;
    Vector3D           v;
    if(e.HasMember("value"))
    {
        v[0]   = e["value"]["x"].GetDouble();
        v[1]   = e["value"]["y"].GetDouble();
        v[2]   = e["value"]["z"].GetDouble();
        r_type = (RPY::ReferenceType)e["value"]["r_type"].GetInt();
        type   = (RPY::RPYType)e["value"]["type"].GetInt();
    }
    RPY p(type, r_type);
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
    pro->setValue(p);
    return pro;
}

void RPYTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<RPY>> p = std::static_pointer_cast<Property<RPY>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("type");
    writer.Int(p->getValue().getRPYType());
    writer.Key("r_type");
    writer.Int(p->getValue().getReferenceType());

    writer.Key("x");
    writer.Double(p->getValue()[0]);
    writer.Key("y");
    writer.Double(p->getValue()[1]);
    writer.Key("z");
    writer.Double(p->getValue()[2]);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> RPYTypeParse::createObject()
{
    return std::make_shared<Property<RPY>>("", "");
}

void RPYTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<RPY>> pro_l = std::static_pointer_cast<Property<RPY>>(left);
    std::shared_ptr<Property<RPY>> pro_r = std::static_pointer_cast<Property<RPY>>(right);
    pro_l->setValue(pro_r->getValue());
}

int RPYTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<RPY>(L, type);
    return 1;
}

PropertyBase::Ptr RPYTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<RPY>(L, index);
}

std::shared_ptr<PropertyBase> Vector2DListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<vector<Vector2D>>> pro =
            std::make_shared<Property<vector<Vector2D>>>(name, e["description"].GetString(), std::make_shared<vector<Vector2D>>());
    parseMetaAndUUID(pro, e);

    vector<Vector2D> p;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        Vector2D point;
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            point[0] = e["value"][i]["x"].GetDouble();
            point[1] = e["value"][i]["y"].GetDouble();
            p.push_back(point);
        }
    }
    pro->setValue(p);
    return pro;
}

void Vector2DListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<vector<Vector2D>>> p = std::static_pointer_cast<Property<vector<Vector2D>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("x");
        writer.Double(p->getValue()[i][0]);
        writer.Key("y");
        writer.Double(p->getValue()[i][1]);
        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector2DListTypeParse::createObject()
{
    return std::make_shared<Property<vector<Vector2D>>>("", "");
}

void Vector2DListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<Vector2D>>> pro_l = std::static_pointer_cast<Property<vector<Vector2D>>>(left);
    std::shared_ptr<Property<vector<Vector2D>>> pro_r = std::static_pointer_cast<Property<vector<Vector2D>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector2DListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    //moveUserDataList<Vector2D>(L, type);
    std::shared_ptr<Property<std::vector<Vector2D>>> v_p     = std::static_pointer_cast<Property<std::vector<Vector2D>>>(type);
    std::shared_ptr<std::vector<Vector2D>>           v_value = v_p->getPtr();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value->size(); i++)
    {
        lua_pushnumber(L, i + 1);
        Vector2D *    value;
        size_t iBytes = sizeof(Vector2D);
        value         = (Vector2D *)lua_newuserdata(L, iBytes);
        value[0] = (*(v_value.get()))[i].x();
        value[1] = (*(v_value.get()))[i].y();
        //new(value) Vector2D((*v_value)[i]);
        //设置元表
        luaL_getmetatable(L, traitPropertyType<Vector2D>().getTypeName().data());
        lua_setmetatable(L, -2);
        lua_settable(L, -3);
    }

    return 1;
}

PropertyBase::Ptr Vector2DListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    //return fromLuaUserDataList<Vector2D>(L, index);
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<Vector2D> v_value;
    int            size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        Vector2D *v = (Vector2D *)luaL_checkudata(L, index, traitPropertyType<Vector2D>().getTypeName().data());
        Vector2D temp;
        temp[0] = v->x();
        temp[1] = v->y();
        v_value.push_back(temp);
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<Vector2D>>> p = std::make_shared<Property<vector<Vector2D>>>("", "", v_value);

    return p;
}

std::shared_ptr<PropertyBase> PPose2DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PPose2D>> pro = std::make_shared<Property<PPose2D>>(name, e["description"].GetString(), std::make_shared<PPose2D>());
    parseMetaAndUUID(pro, e);

    Pose2D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["theta"].GetDouble();
    }
    pro->setValue(PPose2D(p));
    return pro;
}

void PPose2DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PPose2D>> p = std::static_pointer_cast<Property<PPose2D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue().value().x());
    writer.Key("y");
    writer.Double(p->getValue().value().y());
    writer.Key("theta");
    writer.Double(p->getValue().value().angle());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PRpyTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PRpy>> pro = std::make_shared<Property<PRpy>>(name, e["description"].GetString(), std::make_shared<PRpy>());
    parseMetaAndUUID(pro, e);

    RPY::ReferenceType r_type;
    RPY::RPYType       type;
    Vector3D           v;
    if(e.HasMember("value"))
    {
        v[0]   = e["value"]["rx"].GetDouble();
        v[1]   = e["value"]["ry"].GetDouble();
        v[2]   = e["value"]["rz"].GetDouble();
        r_type = (RPY::ReferenceType)e["value"]["r_type"].GetInt();
        type   = (RPY::RPYType)e["value"]["type"].GetInt();
    }
    RPY p(type, r_type);
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
    pro->setValue(PRpy(p));
    return pro;
}

void PRpyTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PRpy>> p = std::static_pointer_cast<Property<PRpy>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("type");
    writer.Int((int)p->getPtr()->value().getRPYType());
    writer.Key("r_type");
    writer.Int((RPY::ReferenceType)p->getValue().value().getReferenceType());

    writer.Key("rx");
    writer.Double(p->getValue().value()[0]);
    writer.Key("ry");
    writer.Double(p->getValue().value()[1]);
    writer.Key("rz");
    writer.Double(p->getValue().value()[2]);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PPose3DTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PPose3D>> pro = std::make_shared<Property<PPose3D>>(name, e["description"].GetString(), std::make_shared<PPose3D>());
    parseMetaAndUUID(pro, e);

    Pose3D p;
    if(e.HasMember("value"))
    {
        p[0] = e["value"]["x"].GetDouble();
        p[1] = e["value"]["y"].GetDouble();
        p[2] = e["value"]["z"].GetDouble();
        p[3] = e["value"]["rx"].GetDouble();
        p[4] = e["value"]["ry"].GetDouble();
        p[5] = e["value"]["rz"].GetDouble();
    }
    pro->setValue(PPose3D(p));
    return pro;
}

void PPose3DTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PPose3D>> p = std::static_pointer_cast<Property<PPose3D>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("x");
    writer.Double(p->getValue().value().x());
    writer.Key("y");
    writer.Double(p->getValue().value().y());
    writer.Key("z");
    writer.Double(p->getValue().value().z());
    writer.Key("rx");
    writer.Double(p->getValue().value().rx());
    writer.Key("ry");
    writer.Double(p->getValue().value().ry());
    writer.Key("rz");
    writer.Double(p->getValue().value().rz());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PCodeTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PCode>> pro = std::make_shared<Property<PCode>>(name, e["description"].GetString(), std::make_shared<PCode>());
    parseMetaAndUUID(pro, e);

    PCode p;
    if(e.HasMember("value")) { p.data = e["value"]["value"].GetString(); }
    pro->setValue(p);
    return pro;
}

void PCodeTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PCode>> p = std::static_pointer_cast<Property<PCode>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    writer.Key("value");
    writer.String(p->getValue().data.data());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PButtonColorRangeTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<PButtonColorRange>> pro =
            std::make_shared<Property<PButtonColorRange>>(name, e["description"].GetString(), std::make_shared<PButtonColorRange>());
    parseMetaAndUUID(pro, e);

    int h_min = e["value"]["hmin"].GetInt();
    int s_min = e["value"]["smin"].GetInt();
    int v_min = e["value"]["vmin"].GetInt();
    int h_max = e["value"]["hmax"].GetInt();
    int s_max = e["value"]["smax"].GetInt();
    int v_max = e["value"]["vmax"].GetInt();
    bool isReverse = e["value"]["reverse"].GetBool();

    PButtonColorRange pvalue(h_min, s_min, v_min, h_max, s_max, v_max, isReverse);
    pro->setValue(pvalue);

    return pro;
}

void PButtonColorRangeTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<PButtonColorRange>> p = std::static_pointer_cast<Property<PButtonColorRange>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();

    PButtonColorRange pvalue = p->getValue();
    writer.Key("hmin");
    writer.Int(pvalue.getMinValue(PButtonColorRange::HSV_H));
    writer.Key("smin");
    writer.Int(pvalue.getMinValue(PButtonColorRange::HSV_S));
    writer.Key("vmin");
    writer.Int(pvalue.getMinValue(PButtonColorRange::HSV_V));
    writer.Key("hmax");
    writer.Int(pvalue.getMaxValue(PButtonColorRange::HSV_H));
    writer.Key("smax");
    writer.Int(pvalue.getMaxValue(PButtonColorRange::HSV_S));
    writer.Key("vmax");
    writer.Int(pvalue.getMaxValue(PButtonColorRange::HSV_V));
    writer.Key("reverse");
    writer.Bool(pvalue.getReverse());

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> PButtonColorRangeTypeParse::createObject()
{
    return std::make_shared<Property<PButtonColorRange>>("", "");
}

void PButtonColorRangeTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<PButtonColorRange>> pro_l = std::static_pointer_cast<Property<PButtonColorRange>>(left);
    std::shared_ptr<Property<PButtonColorRange>> pro_r = std::static_pointer_cast<Property<PButtonColorRange>>(right);
    pro_l->setValue(pro_r->getValue());
}

std::shared_ptr<PropertyBase> Vector3DListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<vector<Vector3D>>> pro =
            std::make_shared<Property<vector<Vector3D>>>(name, e["description"].GetString(), std::make_shared<vector<Vector3D>>());
    parseMetaAndUUID(pro, e);

    vector<Vector3D> p;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        Vector3D point;
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            point[0] = e["value"][i]["x"].GetDouble();
            point[1] = e["value"][i]["y"].GetDouble();
            point[2] = e["value"][i]["z"].GetDouble();
            p.push_back(point);
        }
    }
    pro->setValue(p);
    return pro;
}

void Vector3DListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<vector<Vector3D>>> p = std::static_pointer_cast<Property<vector<Vector3D>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("x");
        writer.Double(p->getValue()[i][0]);
        writer.Key("y");
        writer.Double(p->getValue()[i][1]);
        writer.Key("z");
        writer.Double(p->getValue()[i][2]);
        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector3DListTypeParse::createObject()
{
    return std::make_shared<Property<vector<Vector3D>>>("", "");
}

void Vector3DListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<Vector3D>>> pro_l = std::static_pointer_cast<Property<vector<Vector3D>>>(left);
    std::shared_ptr<Property<vector<Vector3D>>> pro_r = std::static_pointer_cast<Property<vector<Vector3D>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector3DListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserDataList<Vector3D>(L, type);
    return 1;
}

PropertyBase::Ptr Vector3DListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserDataList<Vector3D>(L, index);
}

std::shared_ptr<PropertyBase> Vector4DListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<>> &e)
{
    std::shared_ptr<Property<vector<Vector4D>>> pro =
            std::make_shared<Property<vector<Vector4D>>>(name, e["description"].GetString(), std::make_shared<vector<Vector4D>>());
    parseMetaAndUUID(pro, e);

    vector<Vector4D> p;
    if(e.HasMember("value") && e["value"].IsArray())
    {
        Vector4D point;
        for(int i = 0; i < e["value"].GetArray().Size(); i++)
        {
            point[0] = e["value"][i]["x"].GetDouble();
            point[1] = e["value"][i]["y"].GetDouble();
            point[2] = e["value"][i]["z"].GetDouble();
            point[3] = e["value"][i]["d"].GetDouble();
            p.push_back(point);
        }
    }
    pro->setValue(p);
    return pro;
}

void Vector4DListTypeParse::propertyToDom(
        std::shared_ptr<PropertyBase>    pro,
        rapidjson::Writer<StringBuffer> &writer,
        const bool &                     by_object,
        const bool &                     by_value)
{
    std::shared_ptr<Property<vector<Vector4D>>> p = std::static_pointer_cast<Property<vector<Vector4D>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();
        writer.Key("x");
        writer.Double(p->getValue()[i][0]);
        writer.Key("y");
        writer.Double(p->getValue()[i][1]);
        writer.Key("z");
        writer.Double(p->getValue()[i][2]);
        writer.Key("d");
        writer.Double(p->getValue()[i][3]);
        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> Vector4DListTypeParse::createObject()
{
    return std::make_shared<Property<vector<Vector4D>>>("", "");
}

void Vector4DListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<vector<Vector4D>>> pro_l = std::static_pointer_cast<Property<vector<Vector4D>>>(left);
    std::shared_ptr<Property<vector<Vector4D>>> pro_r = std::static_pointer_cast<Property<vector<Vector4D>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int Vector4DListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserDataList<Vector4D>(L, type);
    return 1;
}

PropertyBase::Ptr Vector4DListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserDataList<Vector4D>(L, index);
}

#if 0
std::shared_ptr<PropertyBase> BoxInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<BoxInfo>> pro =
            std::make_shared<Property<BoxInfo>>(name, e["description"].GetString(), std::make_shared<BoxInfo>());
    parseMetaAndUUID(pro, e);

    BoxInfo p;
    if(e.HasMember("value"))
    {
        p._uuid   = e["value"]["uuid"].GetString();
        p._xc     = e["value"]["xc"].GetDouble();
        p._yc     = e["value"]["yc"].GetDouble();
        p._width  = e["value"]["width"].GetDouble();
        p._height = e["value"]["height"].GetDouble();
        p._depth  = e["value"]["depth"].GetDouble();
        p._deg    = e["value"]["deg"].GetDouble();
        if(e["value"].HasMember("checkSuccess")) {
            p._checkSuccess = e["value"]["checkSuccess"].GetBool();
        }

        if(e["value"].HasMember("boundingBox") && e["value"]["boundingBox"].IsArray()) {
            if(4 == e["value"]["boundingBox"].GetArray().Size()) {
                p._boundingBox.xmin = e["value"]["boundingBox"][0].GetDouble();
                p._boundingBox.ymin = e["value"]["boundingBox"][1].GetDouble();
                p._boundingBox.xmax = e["value"]["boundingBox"][2].GetDouble();
                p._boundingBox.ymax = e["value"]["boundingBox"][3].GetDouble();
            }
        }

        if(e["value"].HasMember("xp") && e["value"]["xp"].IsArray()) {
            for(int i = 0; i < e["value"]["xp"].GetArray().Size(); i ++) {
                p._xp.push_back(e["value"]["xp"][i].GetString());
            }
        }

        if(e["value"].HasMember("xn") && e["value"]["xn"].IsArray()) {
            for(int i = 0; i < e["value"]["xn"].GetArray().Size(); i ++) {
                p._xn.push_back(e["value"]["xn"][i].GetString());
            }
        }

        if(e["value"].HasMember("yp") && e["value"]["yp"].IsArray()) {
            for(int i = 0; i < e["value"]["yp"].GetArray().Size(); i ++) {
                p._yp.push_back(e["value"]["yp"][i].GetString());
            }
        }

        if(e["value"].HasMember("yn") && e["value"]["yn"].IsArray()) {
            for(int i = 0; i < e["value"]["yn"].GetArray().Size(); i ++) {
                p._yn.push_back(e["value"]["yn"][i].GetString());
            }
        }
    }
    pro->setValue(p);
    return pro;
}

void BoxInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<BoxInfo>> p = std::static_pointer_cast<Property<BoxInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();

    BoxInfo pvalue = p->getValue();
    writer.Key("uuid");
    if(pvalue._uuid.empty()) {
        pvalue._uuid = pvalue.getUUID();
    }
    writer.String(pvalue._uuid.c_str());
    writer.Key("xc");
    writer.Double(pvalue._xc);
    writer.Key("yc");
    writer.Double(pvalue._yc);
    writer.Key("width");
    writer.Double(pvalue._width);
    writer.Key("height");
    writer.Double(pvalue._height);
    writer.Key("depth");
    writer.Double(pvalue._depth);
    writer.Key("deg");
    writer.Double(pvalue._deg);
    writer.Key("checkSuccess");
    writer.Bool(pvalue._checkSuccess);

    writer.Key("boundingBox");
    writer.StartArray();
    writer.Double(pvalue._boundingBox.xmin);
    writer.Double(pvalue._boundingBox.ymin);
    writer.Double(pvalue._boundingBox.xmax);
    writer.Double(pvalue._boundingBox.ymax);
    writer.EndArray();

    writer.Key("xp");
    writer.StartArray();
    for(int i = 0; i < pvalue._xp.size(); i ++) {
        writer.String(pvalue._xp.at(i).data());
    }
    writer.EndArray();

    writer.Key("xn");
    writer.StartArray();
    for(int i = 0; i < pvalue._xn.size(); i ++) {
        writer.String(pvalue._xn.at(i).data());
    }
    writer.EndArray();

    writer.Key("yp");
    writer.StartArray();
    for(int i = 0; i < pvalue._yp.size(); i ++) {
        writer.String(pvalue._yp.at(i).data());
    }
    writer.EndArray();

    writer.Key("yn");
    writer.StartArray();
    for(int i = 0; i < pvalue._yn.size(); i ++) {
        writer.String(pvalue._yn.at(i).data());
    }
    writer.EndArray();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxInfoTypeParse::createObject() {
    return std::make_shared<Property<BoxInfo>>("", "");
}

void BoxInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<BoxInfo>> pro_l = std::static_pointer_cast<Property<BoxInfo>>(left);
    std::shared_ptr<Property<BoxInfo>> pro_r = std::static_pointer_cast<Property<BoxInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserData<BoxInfo>(L, type);
    return 1;
}

PropertyBase::Ptr BoxInfoTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<BoxInfo>(L, index);
}

std::shared_ptr<PropertyBase> BoxInfoListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<vector<BoxInfo>>> pro =
            std::make_shared<Property<vector<BoxInfo>>>(name, e["description"].GetString(), std::make_shared<vector<BoxInfo>>());
    parseMetaAndUUID(pro, e);

    vector<BoxInfo> p;
    if(e.HasMember("value") && e["value"].IsArray()) {
        BoxInfo temp;
        for(int i = 0; i < e["value"].GetArray().Size(); i++) {
            temp._uuid   = e["value"][i]["uuid"].GetString();
            temp._xc     = e["value"][i]["xc"].GetDouble();
            temp._yc     = e["value"][i]["yc"].GetDouble();
            temp._width  = e["value"][i]["width"].GetDouble();
            temp._height = e["value"][i]["height"].GetDouble();
            temp._depth  = e["value"][i]["depth"].GetDouble();
            temp._deg    = e["value"][i]["deg"].GetDouble();

            if(e["value"][i].HasMember("checkSuccess")) {
                temp._checkSuccess = e["value"][i]["checkSuccess"].GetBool();
            }

            if(e["value"][i].HasMember("boundingBox") && e["value"][i]["boundingBox"].IsArray()) {
                temp._boundingBox.xmin = e["value"][i]["boundingBox"][0].GetDouble();
                temp._boundingBox.ymin = e["value"][i]["boundingBox"][1].GetDouble();
                temp._boundingBox.xmax = e["value"][i]["boundingBox"][2].GetDouble();
                temp._boundingBox.ymax = e["value"][i]["boundingBox"][3].GetDouble();
            }

            if(e["value"][i].HasMember("xp") && e["value"][i]["xp"].IsArray()) {
                for(int j = 0; j < e["value"][i]["xp"].GetArray().Size(); i ++) {
                    temp._xp.push_back(e["value"][i]["xp"][j].GetString());
                }
            }

            if(e["value"][i].HasMember("xn") && e["value"][i]["xn"].IsArray()) {
                for(int j = 0; j < e["value"][i]["xn"].GetArray().Size(); i ++) {
                    temp._xn.push_back(e["value"][i]["xn"][j].GetString());
                }
            }

            if(e["value"][i].HasMember("yp") && e["value"][i]["yp"].IsArray()) {
                for(int j = 0; j < e["value"][i]["yp"].GetArray().Size(); i ++) {
                    temp._yp.push_back(e["value"][i]["yp"][j].GetString());
                }
            }

            if(e["value"][i].HasMember("yn") && e["value"][i]["yn"].IsArray()) {
                for(int j = 0; j < e["value"][i]["yn"].GetArray().Size(); i ++) {
                    temp._yn.push_back(e["value"][i]["yn"][j].GetString());
                }
            }
            p.push_back(temp);
        }
    }
    pro->setValue(p);
    return pro;
}

void BoxInfoListTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<vector<BoxInfo>>> p = std::static_pointer_cast<Property<vector<BoxInfo>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();

        BoxInfo pvalue = p->getValue().at(i);
        writer.Key("uuid");
        if(pvalue._uuid.empty()) {
            pvalue._uuid = pvalue.getUUID();
        }
        writer.String(pvalue._uuid.c_str());
        writer.Key("xc");
        writer.Double(pvalue._xc);
        writer.Key("yc");
        writer.Double(pvalue._yc);
        writer.Key("width");
        writer.Double(pvalue._width);
        writer.Key("height");
        writer.Double(pvalue._height);
        writer.Key("depth");
        writer.Double(pvalue._depth);
        writer.Key("deg");
        writer.Double(pvalue._deg);
        writer.Key("checkSuccess");
        writer.Bool(pvalue._checkSuccess);

        writer.Key("boundingBox");
        writer.StartArray();
        writer.Double(pvalue._boundingBox.xmin);
        writer.Double(pvalue._boundingBox.ymin);
        writer.Double(pvalue._boundingBox.xmax);
        writer.Double(pvalue._boundingBox.ymax);
        writer.EndArray();

        writer.Key("xp");
        writer.StartArray();
        for(int i = 0; i < pvalue._xp.size(); i ++) {
            writer.String(pvalue._xp.at(i).data());
        }
        writer.EndArray();

        writer.Key("xn");
        writer.StartArray();
        for(int i = 0; i < pvalue._xn.size(); i ++) {
            writer.String(pvalue._xn.at(i).data());
        }
        writer.EndArray();

        writer.Key("yp");
        writer.StartArray();
        for(int i = 0; i < pvalue._yp.size(); i ++) {
            writer.String(pvalue._yp.at(i).data());
        }
        writer.EndArray();

        writer.Key("yn");
        writer.StartArray();
        for(int i = 0; i < pvalue._yn.size(); i ++) {
            writer.String(pvalue._yn.at(i).data());
        }
        writer.EndArray();

        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxInfoListTypeParse::createObject() {
    return std::make_shared<Property<vector<BoxInfo>>>("", "");
}

void BoxInfoListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<vector<BoxInfo>>> pro_l = std::static_pointer_cast<Property<vector<BoxInfo>>>(left);
    std::shared_ptr<Property<vector<BoxInfo>>> pro_r = std::static_pointer_cast<Property<vector<BoxInfo>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxInfoListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserDataList<BoxInfo>(L, type);
    return 1;
}

PropertyBase::Ptr BoxInfoListTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserDataList<BoxInfo>(L, index);
}

std::shared_ptr<PropertyBase> StationInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<StationInfo>> pro =
            std::make_shared<Property<StationInfo>>(name, e["description"].GetString(), std::make_shared<StationInfo>());
    parseMetaAndUUID(pro, e);

    StationInfo p;
    if(e.HasMember("value"))
    {
        if(e["value"].HasMember("lWorkPiece") && e["value"]["lWorkPiece"].IsArray()) {
            if(6 == e["value"]["lWorkPiece"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    p.lWorkPiece[i] = e["value"]["lWorkPiece"][i].GetDouble();
                }
            }
        }
        if(e["value"].HasMember("rWorkPiece") && e["value"]["rWorkPiece"].IsArray()) {
            if(6 == e["value"]["rWorkPiece"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    p.rWorkPiece[i] = e["value"]["rWorkPiece"][i].GetDouble();
                }
            }
        }

        p.liftingType = e["value"]["liftingType"].GetString();
        p.lSafeDis = e["value"]["lSafeDis"].GetInt();
        p.rSafeDis = e["value"]["rSafeDis"].GetInt();
        p.scaleLimit = e["value"]["scaleLimit"].GetInt();
        p.outSucker  = e["value"]["outSucker"].GetInt();
        p.inSafe1    = e["value"]["inSafe1"].GetInt();
        p.inSafe2    = e["value"]["inSafe2"].GetInt();
        p.inPalletArrive_l = e["value"]["inPalletArrive_l"].GetInt();
        p.inPalletArrive_r = e["value"]["inPalletArrive_r"].GetInt();
        p.outPalletFull_l  = e["value"]["outPalletFull_l"].GetInt();
        p.outPalletFull_r  = e["value"]["outPalletFull_r"].GetInt();
        p.inPalletClear_l  = e["value"]["inPalletClear_l"].GetInt();
        p.inPalletClear_r  = e["value"]["inPalletClear_r"].GetInt();
        p.outLight1 = e["value"]["outLight1"].GetInt();
        p.outLight2 = e["value"]["outLight2"].GetInt();
        p.outLight3 = e["value"]["outLight3"].GetInt();
    }
    pro->setValue(p);
    return pro;
}

void StationInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<StationInfo>> p = std::static_pointer_cast<Property<StationInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();

    StationInfo pvalue = p->getValue();
    writer.Key("lWorkPiece");
    writer.StartArray();
    for(int i = 0;  i< 6; i ++) {
        writer.Double(pvalue.lWorkPiece[i]);
    }
    writer.EndArray();

    writer.Key("rWorkPiece");
    writer.StartArray();
    for(int i = 0;  i< 6; i ++) {
        writer.Double(pvalue.rWorkPiece[i]);
    }
    writer.EndArray();

    writer.Key("liftingType");
    writer.String(pvalue.liftingType.data());
    writer.Key("lSafeDis");
    writer.Int(pvalue.lSafeDis);
    writer.Key("rSafeDis");
    writer.Int(pvalue.rSafeDis);
    writer.Key("scaleLimit");
    writer.Int(pvalue.scaleLimit);
    writer.Key("outSucker");
    writer.Int(pvalue.outSucker);
    writer.Key("inSafe1");
    writer.Int(pvalue.inSafe1);
    writer.Key("inSafe2");
    writer.Int(pvalue.inSafe2);
    writer.Key("inPalletArrive_l");
    writer.Int(pvalue.inPalletArrive_l);
    writer.Key("inPalletArrive_r");
    writer.Int(pvalue.inPalletArrive_r);
    writer.Key("outPalletFull_l");
    writer.Int(pvalue.outPalletFull_l);
    writer.Key("outPalletFull_r");
    writer.Int(pvalue.outPalletFull_r);
    writer.Key("inPalletClear_l");
    writer.Int(pvalue.inPalletClear_l);
    writer.Key("inPalletClear_r");
    writer.Int(pvalue.inPalletClear_r);
    writer.Key("outLight1");
    writer.Int(pvalue.outLight1);
    writer.Key("outLight2");
    writer.Int(pvalue.outLight2);
    writer.Key("outLight3");
    writer.Int(pvalue.outLight3);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StationInfoTypeParse::createObject()
{
    return std::make_shared<Property<StationInfo>>("", "");
}

void StationInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<StationInfo>> pro_l = std::static_pointer_cast<Property<StationInfo>>(left);
    std::shared_ptr<Property<StationInfo>> pro_r = std::static_pointer_cast<Property<StationInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StationInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<StationInfo>(L, type);
    return 1;
}

PropertyBase::Ptr StationInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<StationInfo>(L, index);
}

std::shared_ptr<PropertyBase> BoxConfigTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<BoxConfig>> pro =
            std::make_shared<Property<BoxConfig>>(name, e["description"].GetString(), std::make_shared<BoxConfig>());
    parseMetaAndUUID(pro, e);

    BoxConfig p;
    if(e.HasMember("value"))
    {
        p.l1  = e["value"]["l1"].GetInt();
        p.l2  = e["value"]["l2"].GetInt();
        p.h   = e["value"]["h"].GetInt();
        p.w   = e["value"]["w"].GetInt();
        p.dir = e["value"]["dir"].GetInt();
    }
    pro->setValue(p);
    return pro;
}

void BoxConfigTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<BoxConfig>> p = std::static_pointer_cast<Property<BoxConfig>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    BoxConfig pvalue = p->getValue();
    writer.Key("l1");
    writer.Int(pvalue.l1);
    writer.Key("l2");
    writer.Int(pvalue.l2);
    writer.Key("h");
    writer.Int(pvalue.h);
    writer.Key("w");
    writer.Int(pvalue.w);
    writer.Key("dir");
    writer.Int(pvalue.dir);
    writer.EndObject();

    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxConfigTypeParse::createObject() {
    return std::make_shared<Property<BoxConfig>>("", "");
}

void BoxConfigTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<BoxConfig>> pro_l = std::static_pointer_cast<Property<BoxConfig>>(left);
    std::shared_ptr<Property<BoxConfig>> pro_r = std::static_pointer_cast<Property<BoxConfig>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxConfigTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserData<BoxConfig>(L, type);
    return 1;
}

PropertyBase::Ptr BoxConfigTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<BoxConfig>(L, index);
}
#endif

}    // namespace sapp
