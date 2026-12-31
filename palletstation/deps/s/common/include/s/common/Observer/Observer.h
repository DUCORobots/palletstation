#ifndef S_COMMON_OBSERVER_H
#define S_COMMON_OBSERVER_H
#include <memory>
#include <s/common/Core/PropertyMap.h>

namespace  s{
namespace common {

class Observer
{
public:
    virtual ~Observer() {};
    Observer(std::string name):_name(name)
    {};
    std::string getName();
    virtual void update(std::shared_ptr<void> self,std::shared_ptr<s::common::PropertyMap> params)= 0;
protected:
    std::string _name;

};


















}
}
#endif
