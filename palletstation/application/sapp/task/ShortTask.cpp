#include "ShortTask.h"

#include "rapidjson/document.h"
#include "rapidjson/rapidjson.h"
#include "rapidjson/writer.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"

using namespace s::common;
namespace sapp {

ShortTask::ShortTask(const std::string &name) : Task(name)
{
    _input.reset(new s::common::PropertyMap("property_in"));
    _output.reset(new s::common::PropertyMap("property_out"));
}

ShortTask::ShortTask(const ShortTask &short_task) : Task(short_task)
{
    _input.reset(new s::common::PropertyMap("property_in"));
    _output.reset(new s::common::PropertyMap("property_out"));
    this->_need_log=short_task._need_log;
}

void ShortTask::updateInputParam(std::shared_ptr<s::common::PropertyMap> param)
{
    this->_input = param;
}

void ShortTask::updateOutParam(std::shared_ptr<s::common::PropertyMap> param)
{
    _output = param;
}

std::shared_ptr<s::common::PropertyMap> ShortTask::getInputList()
{
    return this->_input;
}

std::shared_ptr<s::common::PropertyMap> ShortTask::getOutputList()
{
    return this->_output;
}

void ShortTask::fromString(const std::string &data)
{
    rapidjson::Document doc;
    doc.Parse(data.c_str());
    setTaskId(doc["id"].GetInt());
    if(doc["block"].GetBool()) { setBlock(Task::BlockType::Block); }

    std::shared_ptr<Property<PropertyMap>> pro = std::static_pointer_cast<Property<PropertyMap>>(
        ValueFactory::getValueTypeParse("PropertyMap")->propertyFromDom("property_in", doc["req"]["property_in"]));
    _input = pro->getPtr();
    this->handleInput();
}

std::string ShortTask::toString()
{
    this->handleOutput();
    rapidjson::StringBuffer                    strBuf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
    writer.StartObject();
    writer.Key("id");
    writer.Int(getTaskId());
    writer.Key("task");
    writer.String(getName().c_str());
    writer.Key("res");
    writer.StartObject();
    bool is_finish = getTaskState() == StateTask::kStFinished;
    writer.Key("success");
    writer.Bool(is_finish);
    writer.Key("error");
    writer.String(getErrorCode().c_str());

    std::shared_ptr<Property<PropertyMap>> pro = std::make_shared<Property<PropertyMap>>("property_out", "", _output);
    ValueFactory::getValueTypeParse("PropertyMap")->propertyToDom(pro, writer,true,true);
    writer.EndObject();

    writer.EndObject();
    // std::cout<<strBuf.GetString()<<std::endl;
    return strBuf.GetString();
}

}    // namespace sapp
