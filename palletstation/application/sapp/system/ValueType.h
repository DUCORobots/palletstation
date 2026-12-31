#ifndef SYSTEM_VALUETYPEPARSESELF_H
#define SYSTEM_VALUETYPEPARSESELF_H
#include <memory>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include "common/SettingType.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/ValueTypeParse.h"
#include <Eigen/Geometry>
#include "s/common/Core/ParamManager.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/PropertyList.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/PropertyType.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Math/RPY.h"
#include "s/common/Math/Pose2D.h"
#include "s/common/Math/Pose3D.h"
#include "pallect_config_plugin/common.h"

namespace sapp {

using namespace s::common;

class PropertyMapTypeParse            :public ValueTypeHelp<s::common::PropertyMap>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class PropertyListTypeParse            :public ValueTypeHelp<s::common::PropertyList>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};





class StringTypeParse                 :public ValueTypeHelp<std::string>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

class StringListTypeParse             :public ValueTypeHelp<std::vector<std::string>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );


    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class DoubleTypeParse                 :public ValueTypeHelp<double>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class DoubleListTypeParse             :public ValueTypeHelp<std::vector<double>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class IntTypeParse                    :public ValueTypeHelp<int>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};


class IntListTypeParse                :public ValueTypeHelp<std::vector<int>>
{

public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

class BoolTypeParse                   :public ValueTypeHelp<bool>
{
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class BoolListTypeParse               :public ValueTypeHelp<std::vector<bool>>
{
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class PropertyTypeTypeParse               :public ValueTypeHelp<PropertyType>
{
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};
class PropertyTypeListTypeParse               :public ValueTypeHelp<std::vector<PropertyType>>
{
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class PDoubleTypeParse                 :public ValueTypeHelp<PDouble>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};
class PIntTypeParse                    :public ValueTypeHelp<PInt>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};

class PComboStringTypeParse                    :public ValueTypeHelp<PComboString>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};
class PButtonTypeParse                    :public ValueTypeHelp<PButton>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};
class PButtonToolTypeParse                    :public ValueTypeHelp<PButtonTool>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class Vector3DTypeParse                    :public ValueTypeHelp<Vector3D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Pose2DTypeParse                    :public ValueTypeHelp<Pose2D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Pose2DListTypeParse                    :public ValueTypeHelp<std::vector<Pose2D>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Pose3DTypeParse                    :public ValueTypeHelp<Pose3D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Pose3DListTypeParse                    :public ValueTypeHelp<std::vector<Pose3D>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};


class ReactListTypeParse                    :public ValueTypeHelp<std::vector<React::Ptr>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class PBoolTypeParse                 :public ValueTypeHelp<PBool>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class PStringTypeParse                 :public ValueTypeHelp<PString>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};

class PIntRangeTypeParse                 :public ValueTypeHelp<PIntRange>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class PDoubleRangeTypeParse                 :public ValueTypeHelp<PDoubleRange>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};
class PTextTypeParse                 :public ValueTypeHelp<PText>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};

class PButtonPathTypeParse                 :public ValueTypeHelp<PButtonPath>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class Vector2DTypeParse                 :public ValueTypeHelp<Vector2D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Vector2DListTypeParse                 :public ValueTypeHelp<std::vector<Vector2D>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Vector4DTypeParse                 :public ValueTypeHelp<s::common::Vector4D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Rotation3DTypeParse                 :public ValueTypeHelp<s::common::Rotation3D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class Transform3DTypeParse                 :public ValueTypeHelp<s::common::Transform3D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class RPYTypeParse                 :public ValueTypeHelp<s::common::RPY>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);


};

class PPose2DTypeParse                 :public ValueTypeHelp<PPose2D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};

class PRpyTypeParse                 :public ValueTypeHelp<PRpy>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class PPose3DTypeParse                 :public ValueTypeHelp<PPose3D>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};

class PCodeTypeParse                 :public ValueTypeHelp<PCode>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
};


class PButtonColorRangeTypeParse : public ValueTypeHelp<PButtonColorRange>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
};

class Vector3DListTypeParse                 :public ValueTypeHelp<std::vector<Vector3D>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class Vector4DListTypeParse                 :public ValueTypeHelp<std::vector<Vector4D>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

#if 0
class BoxInfoTypeParse                 :public ValueTypeHelp<sapp::BoxInfo>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

class BoxInfoListTypeParse                 :public ValueTypeHelp<std::vector<BoxInfo>>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);

};

class StationInfoTypeParse : public ValueTypeHelp<sapp::StationInfo>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};

class BoxConfigTypeParse : public ValueTypeHelp<sapp::BoxConfig>
{
public:
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object,const bool& by_value);
    std::shared_ptr<s::common::PropertyBase> createObject();
    void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );

    virtual int toLuaMemory(void* state, s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state, int index);
};
#endif

}





#endif // VALUETYPEPARSE_H
