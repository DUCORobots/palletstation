#include "Globalization.h"
using namespace rapidjson;
#include <iostream>

namespace  sapp {
std::map<std::string,std::string> Globalization::s_language_map;
std::string Globalization::default_string="";

void Globalization::toDom(rapidjson::Document &dom)
{

}

void Globalization::fromDom(rapidjson::Document &e)
{
    for (rapidjson::Value::ConstMemberIterator itr = e.MemberBegin(); itr != e.MemberEnd(); itr++)
    {
        Value jKey;
        Value jValue;
        Document::AllocatorType allocator;
        jKey.CopyFrom(itr->name, allocator);
        jValue.CopyFrom(itr->value, allocator);
        if (jKey.IsString() && jValue.IsString())
        {
            s_language_map[jKey.GetString()]=jValue.GetString();
        }
    }
}

std::string &Globalization::operator()(const std::string &content)
{
    if(s_language_map.find(content)!=s_language_map.end())
    {
        return s_language_map[content];
    }
    return default_string;
}

void Globalization::clearLanguageMap()
{
    s_language_map.clear();
}

std::string Globalization::T(const std::string &content)
{
    if(s_language_map.find(content)!=s_language_map.end())
    {
        return s_language_map[content];
    }
    return content;
}

}
