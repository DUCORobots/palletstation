#ifndef PALLECT_VALUETYPEPARSESELF_H
#define PALLECT_VALUETYPEPARSESELF_H
#include <memory>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include "common/SettingType.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/ValueTypeParse.h"
#include "s/common/Core/ValueFactory.h"
#include "pallect_config_plugin/common.h"

namespace  sapp {
/**
 * @brief 垛型中箱子参数解析和保存
 */
class BoxInfoTypeParse :public ValueTypeHelp<sapp::BoxInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 箱子列表参数解析和保存
 */
class BoxInfoListTypeParse :public ValueTypeHelp<std::vector<BoxInfo>>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};
/**
 * @brief 工作站出厂配置参数解析和保存
 */
class StationInfoTypeParse : public ValueTypeHelp<sapp::StationInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 箱子自身参数解析和保存
 */
class BoxConfigTypeParse : public ValueTypeHelp<sapp::BoxConfig>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 吸盘配置参数解析和保存
 */
class SuckerInfoTypeParse : public ValueTypeHelp<sapp::SuckerInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 过渡点参数解析和保存
 */
class WayPointInfoTypeParse : public ValueTypeHelp<sapp::WayPointInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    //virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    //virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 跟随工作站可配置的参数解析和保存
 */
class UserStationInfoTypeParse : public ValueTypeHelp<sapp::UserStationInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 出厂配置选项参数解析和保存
 */
class StationInitConfigParse : public ValueTypeHelp<sapp::InitConfig>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 出厂配置选项工程解析和保存
 */
class StationProjectParse : public ValueTypeHelp<sapp::StationProject>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 机器人参数解析和保存
 */
class RobotInfoTypeParse : public ValueTypeHelp<sapp::RobotInfo>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 升降柱参数解析和保存
 */
class LiftingColumnInfoTypeParse : public ValueTypeHelp<sapp::EAxisConfig>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 安全传感器参数解析和保存
 */
class SafetySensorInfoTypeParse : public ValueTypeHelp<sapp::LaserConfig>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
/**
 * @brief 工程设置文件解析和保存
 */
class ProjectSettingTypeParse : public ValueTypeHelp<sapp::ProjectSetting>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

/**
 * @brief 系统文件解析和保存
 */
class SystemSettingTypeParse : public ValueTypeHelp<SystemSetting>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

/**
 * @brief 工程文件解析和保存
 */
class ProjectListTypeParse : public ValueTypeHelp<std::vector<sapp::ProjectSetting>>
{
public:
    /**
     * @brief 解析文件
     * @param name 节点名称
     * @param e    文件内容
     * @return
     */
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    /**
     * @brief 保存为JSON格式数据
     * @param pro        数据列表对象
     * @param writer     JSON对象
     * @param by_object
     * @param by_value
     */
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

} // namespace sapp

#endif
