#include "WebServer.h"

#include "ServiceCall.h"
#include "s/common/Core/Log.h"
#include "spdlog/spdlog.h"
#include "system/System.h"
#include "task/ShortTask.h"
#include "task/Task.h"
#include "task/TaskBeanFactory.h"
#include "ui_push/UIPush.h"
#include "s/common/Core/StringUtil.h"

#include <fstream>
#include <iostream>
using namespace std;
using namespace rapidjson;
using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using namespace s::common;
namespace sapp {

static clock_t t_start, finish;
static double  total, ave = 0;
static int     num = 0;




unsigned char ToHex(unsigned char x)
{
    return  x > 9 ? x + 55 : x + 48;
}

unsigned char FromHex(unsigned char x)
{
    unsigned char y;
    if (x >= 'A' && x <= 'Z') y = x - 'A' + 10;
    else if (x >= 'a' && x <= 'z') y = x - 'a' + 10;
    else if (x >= '0' && x <= '9') y = x - '0';
    else assert(0);
    return y;
}

std::string UrlEncode(const std::string& str)
{
    std::string strTemp = "";
    size_t length = str.length();
    for (size_t i = 0; i < length; i++)
    {
        if (isalnum((unsigned char)str[i]) ||
                (str[i] == '-') ||
                (str[i] == '_') ||
                (str[i] == '.') ||
                (str[i] == '~'))
            strTemp += str[i];
        else if (str[i] == ' ')
            strTemp += "+";
        else
        {
            strTemp += '%';
            strTemp += ToHex((unsigned char)str[i] >> 4);
            strTemp += ToHex((unsigned char)str[i] % 16);
        }
    }
    return strTemp;
}

std::string UrlDecode(const std::string& str)
{
    std::string strTemp = "";
    size_t length = str.length();
    for (size_t i = 0; i < length; i++)
    {
        if (str[i] == '+') strTemp += ' ';
        else if (str[i] == '%')
        {
            assert(i + 2 < length);
            unsigned char high = FromHex((unsigned char)str[++i]);
            unsigned char low = FromHex((unsigned char)str[++i]);
            strTemp += high*16 + low;
        }
        else strTemp += str[i];
    }
    return strTemp;
}


WebServer::WebServer(uint16_t port) : _port(port)
{
    // feedbackDoc.SetObject();
}

WebServer::~WebServer() {}
std::string WebServer::s_active_uuid="____none";

void WebServer::start()
{
    try
    {
        // Set logging settings
        echo_server.set_access_channels(websocketpp::log::alevel::none);
        echo_server.clear_access_channels(websocketpp::log::alevel::none);
        echo_server.set_open_handshake_timeout(500000);
        echo_server.set_max_http_body_size(1000000000);
        // Initialize ASIO
        echo_server.init_asio();
        echo_server.set_reuse_addr(true);

        // Register our message handler
        echo_server.set_message_handler(bind(&WebServer::on_message, this, &echo_server, ::_1, ::_2));

        echo_server.set_http_handler(bind(&WebServer::on_http, this, &echo_server, ::_1));
        echo_server.set_fail_handler(bind(&WebServer::on_fail, this, &echo_server, ::_1));
        echo_server.set_close_handler(bind(&WebServer::on_close, this, &echo_server,::_1));
        echo_server.set_validate_handler(bind(&WebServer::on_validate, this, &echo_server, ::_1));

        echo_server.listen(websocketpp::lib::asio::ip::tcp::v4(), _port);

        // Start the server accept loop
        echo_server.start_accept();

        // Start the ASIO io_service run loop
        echo_server.run();
    }
    catch(websocketpp::exception const &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(...)
    {
        std::cout << "other exception" << std::endl;
    }
}

void WebServer::run()
{
    _thread = new std::thread(std::bind(&WebServer::start, this));
}

void WebServer::on_close(webServer *s,websocketpp::connection_hdl hdl)
{
    std::cout << "Close handler" << std::endl;
    Log::debug(USER_LOG, "[WebServer]on_close Close handler");
    removeHdl(s, hdl);
}

void WebServer::on_fail(webServer *s, websocketpp::connection_hdl hdl)
{
    webServer::connection_ptr con = s->get_con_from_hdl(hdl);
    //Log::error(USER_LOG, "[WebServer]on_fail :{}, {}", con->get_ec(), con->get_ec().message());
    std::cout << "WebServer::on_fail" << con->get_ec() << ", " << con->get_ec().message();
}

void WebServer::on_http(webServer *s, websocketpp::connection_hdl hdl)
{
    webServer::connection_ptr con = s->get_con_from_hdl(hdl);
    std::string res ;
    res = con->get_request_header("Content-Length");
    res = con->get_request_body();
    res = con->get_resource();
    res = UrlDecode(res);
    res = StringUtil::split(res,"?")[0];

    std::string root  = System::getInstance()->getRootPath();
    std::string index = root + "/dist/index.html";
    std::ifstream ifs(index.data());
    std::string   document((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));

    if(res == "/")
    {
        con->set_body(document);
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else
    {
        if(res[res.size() - 1] == 'g' && res[res.size() - 2] == 'v') con->append_header("Content-Type", "image/svg+xml");
        if(res.find("/temp")==0) con->append_header("Content-Type", "application/octet-stream");
        std::string   root_res = root + "/dist" + res;
        std::ifstream ifs(root_res.data());
        std::string   sendFile((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
        con->set_body(sendFile);
        con->set_status(websocketpp::http::status_code::ok);
    }
}

bool WebServer::on_validate(webServer *, websocketpp::connection_hdl)
{
    return true;
}

void WebServer::setTaskInit(std::function<void(std::shared_ptr<Task>)> task_init)
{
    _fun_task_init = task_init;
}

std::shared_ptr<WebServer::WebConnectionHdl> WebServer::findHdl(webServer *s, websocketpp::connection_hdl hdl)
{
    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
    for(auto it=_hdl_map.begin();it!=_hdl_map.end();++it)
    {
        webServer::connection_ptr con=nullptr;
        websocketpp::lib::error_code ec;
        con = s->get_con_from_hdl(hdl,ec);
        if(con &&  con==it->second->con_ptr)
        {
            return it->second;
        }
    }
    return nullptr;
}

std::shared_ptr<WebServer::WebConnectionHdl> WebServer::findHdl(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
    if(_hdl_map.find(uuid)==_hdl_map.end())
        return nullptr;
    return _hdl_map[uuid];
}

string WebServer::findHdlUUID(webServer *s, websocketpp::connection_hdl hdl)
{
    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
    for(auto it=_hdl_map.begin();it!=_hdl_map.end();++it)
    {
        webServer::connection_ptr con=nullptr;
        websocketpp::lib::error_code ec;
        con = s->get_con_from_hdl(hdl,ec);
        if(con &&  con==it->second->con_ptr)
        {
            return it->first;
        }
    }
    return "";
}

bool WebServer::removeHdl(webServer *s, websocketpp::connection_hdl hdl)
{
    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
    for(auto it=_hdl_map.begin();it!=_hdl_map.end();++it)
    {
        webServer::connection_ptr con=nullptr;
        websocketpp::lib::error_code ec;
        con = s->get_con_from_hdl(hdl,ec);
        if(con &&  con==it->second->con_ptr)
        {
            _hdl_map.erase(it);
            return true;
        }
    }
    return true;
}

void WebServer::on_message(webServer *s, websocketpp::connection_hdl hdl, message_ptr msg)
{
    rapidjson::Document doc;
    try
    {
        _s   = s;
        _hdl = hdl;
        if(WEBPORT_PUSH_LIST == _port) {
            msg->get_payload();
            doc.Parse(msg->get_payload().data());
            if(/*!doc.HasMember("task") ||*/ doc.HasParseError()) {
                Log::warn(USER_LOG, "[WebServer]on_message port {} recv a error format message:{}", _port, msg->get_payload().data());
                return ;
            }
            Log::debug(USER_LOG, "[WebServer]on_message:{} recv:{}", _port, msg->get_payload().data());
            std::string type = doc["task"].GetString();
            if(type == "Handshake") {
                std::string uuid = doc["req"]["uuid"].GetString();
                if(!findHdl(s, hdl)) {
                    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
                    webServer::connection_ptr ptr=nullptr;

                    websocketpp::lib::error_code ec;
                    ptr = s->get_con_from_hdl(hdl,ec);
                    if(ptr) {
                        std::shared_ptr<WebConnectionHdl> h = std::make_shared<WebConnectionHdl>();
                        h->con_ptr = ptr;
                        h->hdl = hdl;
                        h->s   = s;
                        _hdl_map[uuid]=h;
                    }
                }
            }
            UIPush::getInstance()->setWebServer(_hdl_map);
        }
        else if(WEBPORT_RECV_TASK == _port) {
            msg->get_payload();
            doc.Parse(msg->get_payload().data());
            if(/*!doc.HasMember("task") ||*/ doc.HasParseError()) {
                Log::warn(USER_LOG, "[WebServer]on_message port {} recv a error format message:{}", _port, msg->get_payload().data());
                return ;
            }
            std::string type = doc["task"].GetString();

            if(_hdl_map.size() == 1) {
                this->s_active_uuid=_hdl_map.begin()->first;
                UIPush::getInstance()->setActiveUUID(this->s_active_uuid);
            }

            if(type == "Handshake") {
                Log::debug(USER_LOG, "[System] recv task data:{}", msg->get_payload().data());
                std::string uuid = doc["req"]["uuid"].GetString();
                if(!findHdl(s,hdl)) {
                    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
                    webServer::connection_ptr ptr=nullptr;

                    websocketpp::lib::error_code ec;
                    ptr = s->get_con_from_hdl(hdl,ec);
                    if(ptr) {
                        std::shared_ptr<WebConnectionHdl> h = std::make_shared<WebConnectionHdl>();
                        h->con_ptr=ptr;
                        h->hdl=hdl;
                        h->s=s;
                        _hdl_map[uuid]=h;
                    }
                }
                return ;
            }
            else if(type == "PreemptControl") {
                Log::debug(USER_LOG, "[System] recv task data:{}", msg->get_payload().data());
                std::string uuid=findHdlUUID(s,hdl);
                if(uuid != "") {
                    this->s_active_uuid = uuid;
                    UIPush::getInstance()->setActiveUUID(this->s_active_uuid);
                }
                return ;
            }

            std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(type);
            if(!task) {
                Log::error(USER_LOG, "[System][0x03010001]task not register:{}",type);
                return;
            }
            task->active_web_uuid = findHdlUUID(s, hdl);

            std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
            if(short_task->needLog()) {
                //std::cout << msg->get_payload().data() << std::endl;
                Log::debug(USER_LOG, "[task]:{}", msg->get_payload().data());
            }

            try {
                task->fromString(msg->get_payload());
            } catch (...) {
                Log::error(USER_LOG,"[System][0x03010002]task parse error");
                return;
            }

            if(doc.HasMember("ret") && doc["ret"].GetBool() == true)
            { task->setFinishCallBack(std::bind(&WebServer::webFunCall, this, std::placeholders::_1)); }
            if(_fun_task_init) _fun_task_init(task);
            ServiceCall::call(task, Task::SourceFrom::UI);
        }
    }
    catch(websocketpp::exception const &e)
    {
        std::cout << "Echo failed because: "
                  << "(" << e.what() << ")" << std::endl;
    }
}
static int oldState     = 0;
static int oldProgState = 0;

void WebServer::webFunCall(std::shared_ptr<Task> task)
{


    try
    {
        std::string result = task->toString();
        std::shared_ptr<WebConnectionHdl> h=findHdl(task->active_web_uuid);
        if(h && h->s)
            h->s->send(h->hdl,result, websocketpp::frame::opcode::value::TEXT);
    }
    catch(...)
    {
        Log::error(USER_LOG, "[System][0x03010003]task post-processing error");
    }
}
}    // namespace sapp
