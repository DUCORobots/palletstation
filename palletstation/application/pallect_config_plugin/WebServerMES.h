#ifndef WEBSERVER_H
#define WEBSERVER_H
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include <atomic>
#include <thread>
#include "websocketpp/server.hpp"
#include "websocketpp/config/asio_no_tls.hpp"
#include <websocketpp/extensions/permessage_deflate/enabled.hpp>


#define  WEBPORT_RECV_TASK_MES 7410
#define  WEBPORT_PUSH_LIST_MES 7411

struct deflate_server_config : public websocketpp::config::asio {
    // ... additional custom config if you need it for other things

    /// permessage_compress extension
    struct permessage_deflate_config {};

    typedef websocketpp::extensions::permessage_deflate::enabled
        <permessage_deflate_config> permessage_deflate_type;
};

typedef websocketpp::server<deflate_server_config> server_endpoint_type;

namespace sapp {
class Task;
/**
 * @brief web socket server
 *
 */
typedef server_endpoint_type webServer;
/**
 * @brief web socket server message pointer
 *
 */
typedef webServer::message_ptr message_ptr;
/**
 * @brief WebServer class
 *
 */
class WebServerMES
{
public:
    class WebConnectionHdl
    {
    public:
        webServer::connection_ptr con_ptr;
        webServer* s;
        websocketpp::connection_hdl hdl;
    };
    /**
     * @brief WebServer construction
     *
     * @param port: server listening port
     */
    explicit WebServerMES(uint16_t port);
    /**
     * @brief WebServer destruction
     *
     */
    ~WebServerMES();
    /**
     * @brief start server
     *
     */
    void start();

    void run();

    void setTaskInit(std::function<void (std::shared_ptr<Task>)> task_init=nullptr);

protected:


private:
    /**
     * @brief websocket receive massage callback function
     *
     * @param s
     * @param hdl
     * @param msg
     */
    void on_message(webServer* s, websocketpp::connection_hdl hdl, message_ptr msg);
    /**
     * @brief websocket close callback function
     *
     * @param websocketpp::connection_hdl
     */
    void on_close(webServer *s, websocketpp::connection_hdl hdl);
    /**
     * @brief websocket connect fail callback function
     *
     * @param s
     * @param hdl
     */
    void on_fail(webServer* s, websocketpp::connection_hdl hdl);
    /**
     * @brief websocket http request callback function
     *
     * @param s
     * @param hdl
     */
    void on_http(webServer* s, websocketpp::connection_hdl hdl);
    /**
     * @brief websocket validation callback function
     *
     * @param
     * @param websocketpp::connection_hdl
     * @return bool
     */
    bool on_validate(webServer *, websocketpp::connection_hdl);

    uint16_t _port; /**< port to listen to */
    webServer echo_server; /**< TODO: describe */
    webServer* _s=nullptr; /**< TODO: describe */
    websocketpp::connection_hdl _hdl; /**< TODO: describe */
    /**
     * @brief call created tasks
     *
     * @param task: created task
     */
    void webFunCall(std::shared_ptr<Task> task);

    std::thread *_thread = nullptr;
    std::atomic<bool> _running{false};
    std::function<void (std::shared_ptr<Task>) >_fun_task_init;
    std::map<std::string ,std::shared_ptr<WebConnectionHdl>>  _hdl_map;
    std::recursive_mutex _mu_hdl_management;
    static std::string s_active_uuid;
    std::shared_ptr<WebConnectionHdl> findHdl(webServer *s, websocketpp::connection_hdl hdl);
    std::shared_ptr<WebConnectionHdl> findHdl(const std::string &uuid);
    std::string findHdlUUID(webServer *s, websocketpp::connection_hdl hdl);
    bool removeHdl(webServer *s,websocketpp::connection_hdl hdl);

};

}

#endif // WEBSERVER_H
