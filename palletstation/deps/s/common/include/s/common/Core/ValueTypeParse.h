#ifndef VALUETYPEPARSE_H
#define VALUETYPEPARSE_H
#include <memory>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/Property.h"

namespace sapp {
class ValueTypeParseBase
{
public:
    enum BinaryType
    {
        BinaryPointCloud=1,
        BinaryPointCloudNormal,
        BinaryImageGray,
        BinaryImageColor
    };
    virtual std::shared_ptr<s::common::PropertyBase> propertyFromDom(const std::string &name,const rapidjson::GenericValue<rapidjson::UTF8<> > &e);
    virtual void propertyToDom(std::shared_ptr<s::common::PropertyBase> pro,rapidjson::Writer<rapidjson::StringBuffer> &writer ,const bool& by_object=true ,const bool&by_value=false);
    int propertyToHead(std::shared_ptr<s::common::PropertyBase>pro,  rapidjson::Writer<rapidjson::StringBuffer> &writer,const bool& by_object=true);
    void  handleMetaTable(std::shared_ptr<s::common::PropertyBase>pro,  rapidjson::Writer<rapidjson::StringBuffer> &writer);
    virtual std::shared_ptr<s::common::PropertyBase> createObject();
    virtual void moveValue(std::shared_ptr<s::common::PropertyBase> left,std::shared_ptr<s::common::PropertyBase> right );
    void parseMetaAndUUID(const std::shared_ptr<s::common::PropertyBase> & pro, const rapidjson::GenericValue<rapidjson::UTF8<>> &e);
    virtual std::string toBinary(std::shared_ptr<s::common::PropertyBase> pro, std::string &uuid);
    virtual std::vector<std::string> toBinaryList(std::shared_ptr<s::common::PropertyBase> pro, std::vector<std::string> &uuid);


    virtual int toLuaMemory(void* state,s::common::PropertyBase::Ptr type);
    virtual s::common::PropertyBase::Ptr fromLuaMemory(void* state,int index);

    virtual int size(std::shared_ptr<s::common::PropertyBase> pro)=0;
    virtual std::shared_ptr<s::common::PropertyBase> getFromList(std::shared_ptr<s::common::PropertyBase> pro,const int& index)=0;

};

template<class T>
class ValueTypeHelp:public ValueTypeParseBase
{
public:
    virtual int size(std::shared_ptr<s::common::PropertyBase> pro)
    {
        return 1;
    }
    virtual std::shared_ptr<s::common::PropertyBase> getFromList(std::shared_ptr<s::common::PropertyBase> pro,const int& index)
    {
        return nullptr;
    }

};

template<class T>
class ValueTypeHelp<std::vector<T>>:public ValueTypeParseBase
{
public:
    virtual int size(std::shared_ptr<s::common::PropertyBase> pro)
    {
        if(!pro)
            return 0;
        std::shared_ptr<s::common::Property<std::vector<T>>> tmp=std::static_pointer_cast<s::common::Property<std::vector<T>>>(pro);
        return tmp->getPtr()->size();
    }


    virtual std::shared_ptr<s::common::PropertyBase> getFromList(std::shared_ptr<s::common::PropertyBase> pro,const int& index)
    {
        if(!pro)
            return nullptr;
        std::shared_ptr<s::common::Property<std::vector<T>>> tmp=std::static_pointer_cast<s::common::Property<std::vector<T>>>(pro);
        int size=tmp->getPtr()->size();
        if(index<=0 || index>size)
            return nullptr;
        return createObj(tmp,index);
    }
private:
    template<class K>
    std::shared_ptr<s::common::PropertyBase> createObj(std::shared_ptr<s::common::Property<std::vector<K>>> p,int index)
    {
        std::shared_ptr<K> t=std::make_shared<K>(p->getValue()[index-1]);
        std::shared_ptr<s::common::Property<K>> pro=std::make_shared<s::common::Property<K>>("","",t);
        return pro;

    }

    template<class K>
    std::shared_ptr<s::common::PropertyBase> createObj(std::shared_ptr<s::common::Property<std::vector<std::shared_ptr<K>>>> & p,int index)
    {
        std::shared_ptr<K> t=p->getValue()[index-1];
        std::shared_ptr<s::common::Property<K>> pro=std::make_shared<s::common::Property<K>>("","",t);
        return pro;
    }


};

}





#endif // VALUETYPEPARSE_H
