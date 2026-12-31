#ifndef SAPP_UI_PUSH_H
#define SAPP_UI_PUSH_H
#include <memory>
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include <list>
#include <thread>
#include "websocketpp/server.hpp"
#include "websocketpp/config/asio_no_tls.hpp"
#include "websocket/WebServer.h"

namespace sapp{
class UIPush
{
public:
    struct MessageInfo
    {
        std::shared_ptr<s::common::PropertyBase> data;
        bool detail=false;
    };

    static std::shared_ptr<UIPush> getInstance();

    void pushProperty(std::shared_ptr<s::common::PropertyBase > pro,const bool &detail=false);

    void pushLog(const std::string &mes);

    void pushLogList(const std::vector<std::string> &mes);

    void pushError(const std::string &mes);

    void pushClear();

    void pushBinaryData(std::string &data);


    void run();

    void threadFun();

    void setWebServer(std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>>  hdl_map);

    void setWebServerBinary(std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>> hdl_map);

    void setActiveUUID(const std::string &uuid);

protected:
    static  std::shared_ptr<UIPush> _ui_push;
    std::recursive_mutex _mu;
    std::list<MessageInfo > _message_list;
    std::list<std::string>  _binary_list;
    std::thread *_t;
    bool _stop=false;
    std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>> _hdl;

    std::map<std::string ,std::shared_ptr<WebServer::WebConnectionHdl>> _hdl_binary;

    std::string active_uuid="";


};








































}
#endif
