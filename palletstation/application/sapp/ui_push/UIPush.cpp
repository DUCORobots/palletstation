#include "UIPush.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
using namespace std;
using namespace s::common;
using namespace rapidjson;
namespace  sapp{
std::shared_ptr<UIPush> UIPush::_ui_push;

std::shared_ptr<UIPush> UIPush::getInstance()
{
    if(_ui_push)
        return _ui_push;
    if(!_ui_push)
        _ui_push=std::make_shared<UIPush>();
    return _ui_push;
}

void UIPush::pushProperty(std::shared_ptr<s::common::PropertyBase> pro,const bool &detail)
{
    //clone一个新的property，让uuid相同给前端识别，此property用于处理质量百分比

    std::shared_ptr<PropertyBase> copy(pro->clone());

    copy->setUUID(pro->getUUID(),false);
    std::lock_guard<std::recursive_mutex> lock(_mu);

    MessageInfo info;
    info.data=copy;
    info.detail=detail;
    _message_list.push_back(info);

}

void UIPush::pushLog(const std::string &mes)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase> message=std::make_shared<Property<string>>("log","",mes);
    MessageInfo info;
    info.data=message;
    info.detail=true;
    _message_list.push_back(info);
}

void UIPush::pushLogList(const std::vector<string> &mes) {
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase> message = std::make_shared<Property<std::vector<string>> >("log","",mes);
    MessageInfo info;
    info.data=message;
    info.detail=true;
    _message_list.push_back(info);
}

void UIPush::pushError(const std::string &mes)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase> message=std::make_shared<Property<string>>("error","",mes);
    MessageInfo info;
    info.data=message;
    info.detail=true;
    _message_list.push_back(info);
}

void UIPush::pushClear()
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase> message=std::make_shared<Property<string>>("clear","","");
    MessageInfo info;
    info.data=message;
    info.detail=true;
    _message_list.push_back(info);
}

void UIPush::pushBinaryData( string &data)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _binary_list.push_back(std::move(data));
}

void UIPush::run()
{
    this->_t = new std::thread(std::bind(&UIPush::threadFun,this));
}

void UIPush::threadFun()
{
    while(!_stop)
    {
        {
            std::shared_ptr<PropertyBase> pro=nullptr;
            bool detail=false;

            {
                std::lock_guard<std::recursive_mutex> lock(_mu);
                if(!_message_list.empty() && _hdl.size()>0)
                {
                    MessageInfo info=_message_list.front();
                    pro =info.data;
                    _message_list.pop_front();
                    detail=info.detail;
                }
            }
            if(pro)
            {
                rapidjson::StringBuffer strBuf;
                rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
                //writer.StartObject();
                //if(pro->try_lock())
                {

                    ValueFactory::getValueTypeParse(pro->getType().getTypeName())->propertyToDom(pro,writer,false,detail);
                    //writer.EndObject();
                    //std::cout<<strBuf.GetString()<<std::endl;
                    std::string result=std::move(strBuf.GetString());

                    std::lock_guard<std::recursive_mutex> lock(_mu);
                    for(auto it=_hdl.begin();it!=_hdl.end();++it)
                    {
                        try {
                            if(it->second->s )
                            {
                                it->second->s->send(it->second->hdl, result.c_str(), result.size(), websocketpp::frame::opcode::value::TEXT);
                            }
                        } catch (...) {
                            //pro->unlock();
                        }
                    }
                }
            }

            std::lock_guard<std::recursive_mutex> lock(_mu);
            if(!_binary_list.empty())
            {
                std::string data=_binary_list.front();
                _binary_list.pop_front();
                for(auto it=_hdl_binary.begin();it!=_hdl_binary.end();++it)
                {
                    if(it->first==this->active_uuid)
                    {
                        try {
                            if(it->second->s )
                            {
                                it->second->s->send(it->second->hdl, data.c_str(),data.size(), websocketpp::frame::opcode::value::BINARY);
                            }
                        } catch (...) {}
                        break;
                    }
                }
            }


        }
        usleep(10000);
    }
}

void UIPush::setWebServer(std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>>  hdl_map)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _hdl=hdl_map;
}

void UIPush::setWebServerBinary(std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>> hdl_map)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _hdl_binary=hdl_map;
}

void UIPush::setActiveUUID(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    this->active_uuid=uuid;
}

































}
