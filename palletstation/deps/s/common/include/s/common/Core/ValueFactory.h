#ifndef VALUEFACTORY_H
#define VALUEFACTORY_H
#include <memory>
#include <map>
#include <mutex>
namespace sapp {
class ValueTypeParseBase;
class ValueFactory
{
public:
    static void registerValueTypeParse(const std::string& type, std::shared_ptr<ValueTypeParseBase> parse);
    static std::shared_ptr<ValueTypeParseBase> getValueTypeParse(const std::string& type);
    static std::shared_ptr<ValueTypeParseBase> getValueTypeParse(const int& type);

private:
    static std::map<std::string,std::shared_ptr<ValueTypeParseBase>> _parse_map;
    static std::map<int,std::shared_ptr<ValueTypeParseBase>> _type_map;
    static std::recursive_mutex _mu;
};

}

#endif // VALUEFACTORY_H
