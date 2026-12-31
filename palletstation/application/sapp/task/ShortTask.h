#ifndef SAPP_SHORT_TASK_H
#define SAPP_SHORT_TASK_H
#include <vector>
#include "Task.h"
#include <memory>
namespace s {
namespace common {
class PropertyMap;
}
}
namespace  sapp{

class ShortTask:public Task
{
public:
    ShortTask(const std::string &name);

    ShortTask(const ShortTask &short_task);

    virtual ~ShortTask(){}

    void updateInputParam(std::shared_ptr<s::common::PropertyMap> param);

    void updateOutParam(std::shared_ptr<s::common::PropertyMap> param);

    std::shared_ptr<s::common::PropertyMap>getInputList();

    std::shared_ptr<s::common::PropertyMap> getOutputList();

    virtual void fromString(const std::string&data );

    virtual std::string toString();

    virtual int handleInput(){return 0;}

    virtual int handleOutput(){return 0;}

    bool needLog(){return _need_log;}

protected:
    bool _need_log=true;
    std::shared_ptr<s::common::PropertyMap>  _input=nullptr;
    std::shared_ptr<s::common::PropertyMap> _output=nullptr;



};











}
#endif
