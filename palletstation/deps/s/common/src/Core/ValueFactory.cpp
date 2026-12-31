#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include <map>
namespace sapp {
std::recursive_mutex ValueFactory::_mu;

std::map<std::string,std::shared_ptr<ValueTypeParseBase> > ValueFactory::_parse_map;
std::map<int,std::shared_ptr<ValueTypeParseBase>> ValueFactory::_type_map;

void ValueFactory::registerValueTypeParse(const std::string& type,std::shared_ptr<ValueTypeParseBase> parse)
{
    static int type_num=0;
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _parse_map[type]=parse;
    _type_map[type_num]=parse;
    type_num++;

}
std::shared_ptr<ValueTypeParseBase> ValueFactory::getValueTypeParse(const std::string& type)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(_parse_map.find(type)!=_parse_map.end())
        return _parse_map[type];
    return nullptr;
}

std::shared_ptr<ValueTypeParseBase> ValueFactory::getValueTypeParse(const int& type)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(_type_map.find(type)!=_type_map.end())
        return _type_map[type];

    return nullptr;
}



}

