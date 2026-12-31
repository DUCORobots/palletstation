#include "WebServerMES.h"
#include "ServiceCall.h"
#include "s/common/Core/Log.h"
#include "spdlog/spdlog.h"
#include "system/System.h"
#include "task/ShortTask.h"
#include "task/Task.h"
#include "task/TaskBeanFactory.h"
#include "PallectConfigTask.h"
#include "ProjectTask.h"
#include "s/common/Core/StringUtil.h"
#include "common.h"
#include "Project.h"
#include "sapp/file_operation_plugin/FileOperationPlugin.h"
#include "PallectConfigPlugin.h"
#include "Globalization.h"
#include "FileUtil.h"
#include <fstream>
#include <iostream>

using namespace std;
using namespace rapidjson;
using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using namespace s::common;

extern sapp::RobotData  g_RobotData;     /// 机器人位姿/状态/速度等

namespace sapp {

static clock_t t_start, finish;

extern StatusInfo    g_Status;         /// 全局状态体现实例
extern PalletCounter g_PalletCounter;  /// 码垛各种计数器
extern SystemModel   g_SystemModel;
extern UserStationInfo   g_user_station_info;      // 用户配置参数


unsigned char ToHex(unsigned char x)
{
    return  x > 9 ? x + 55 : x + 48;
}

unsigned char FromHex(unsigned char x)
{
    if (x >= 'A' && x <= 'F') return static_cast<unsigned char>(x - 'A' + 10);
    if (x >= 'a' && x <= 'f') return static_cast<unsigned char>(x - 'a' + 10);
    if (x >= '0' && x <= '9') return static_cast<unsigned char>(x - '0');
    return 0;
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
            if(i + 2 >= length)
            {
                strTemp += str[i];
                continue;
            }
            unsigned char high = FromHex((unsigned char)str[++i]);
            unsigned char low = FromHex((unsigned char)str[++i]);
            strTemp += static_cast<char>(high*16 + low);
        }
        else strTemp += str[i];
    }
    return strTemp;
}


WebServerMES::WebServerMES(uint16_t port) : _port(port)
{
}

WebServerMES::~WebServerMES()
{
    try
    {
        echo_server.stop_listening();
        echo_server.stop();
    }
    catch(...)
    {
    }
    if(_thread)
    {
        if(_thread->joinable())
        {
            if(_thread->get_id() == std::this_thread::get_id())
                _thread->detach();
            else
                _thread->join();
        }
        delete _thread;
        _thread = nullptr;
    }
}
std::string WebServerMES::s_active_uuid="____none";

void WebServerMES::start()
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
        echo_server.set_message_handler(bind(&WebServerMES::on_message, this, &echo_server, ::_1, ::_2));

        echo_server.set_http_handler(bind(&WebServerMES::on_http, this, &echo_server, ::_1));
        echo_server.set_fail_handler(bind(&WebServerMES::on_fail, this, &echo_server, ::_1));
        echo_server.set_close_handler(bind(&WebServerMES::on_close, this, &echo_server,::_1));
        echo_server.set_validate_handler(bind(&WebServerMES::on_validate, this, &echo_server, ::_1));

        echo_server.listen(websocketpp::lib::asio::ip::tcp::v4(), _port);

        // Start the server accept loop
        echo_server.start_accept();

        _running.store(true);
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
    _running.store(false);
}

void WebServerMES::run()
{
    if(_thread)
        return;
    _thread = new std::thread(std::bind(&WebServerMES::start, this));
}

void WebServerMES::on_close(webServer *s,websocketpp::connection_hdl hdl)
{
    removeHdl(s, hdl);
}

void WebServerMES::on_fail(webServer *s, websocketpp::connection_hdl hdl)
{
    webServer::connection_ptr con = s->get_con_from_hdl(hdl);
    std::cout << "WebServer::on_fail" << con->get_ec() << ", " << con->get_ec().message();
}

void WebServerMES::on_http(webServer *s, websocketpp::connection_hdl hdl)
{
    webServer::connection_ptr con = s->get_con_from_hdl(hdl);
    std::string res = "";
    std::string errorMsg = "";
    std::string errorCode = "";
    res = con->get_request_header("Content-Length");
    res = con->get_request_body();
    res = con->get_resource();
    res = UrlDecode(res);
    vector<string> res_split = StringUtil::split(res,"?");
    res = res_split[0];

    if(res == "/api/status/system")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(true);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("system_status");
        writer.Int(g_Status.system_state_current);
        writer.Key("left_status");
        writer.Int(g_Status.left_state_current);
        writer.Key("right_status");
        writer.Int(g_Status.right_state_current);
        writer.Key("system_mode");
        writer.Int(g_SystemModel);
        writer.Key("robot_status");
        writer.Int(g_RobotData.robot_status);
        writer.Key("left_enable");
        writer.Bool(g_Status.enable_left);
        writer.Key("right_enable");
        writer.Bool(g_Status.enable_right);
        writer.Key("left_full_status");
        writer.Bool(g_Status.io_l_full_out);
        writer.Key("right_full_status");
        writer.Bool(g_Status.io_r_full_out);
        writer.Key("current_project");
        writer.String(g_system_setting.currentProject.c_str());
        writer.Key("lift_enable");
        writer.Bool(g_user_station_info.enableColumn);
        writer.Key("error");
        writer.String(g_user_station_info.robotError.c_str());
        writer.Key("remote_enable");
        writer.Bool(g_system_setting.remoteControl);
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else if(res == "/api/status/pallet")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(true);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("left_cur_layer");
        writer.Int(g_PalletCounter.leftCur_layer);
        writer.Key("left_cur_box");
        writer.Int(g_PalletCounter.leftCur_count);
        writer.Key("left_boxes");
        writer.Int(g_PalletCounter.left_Boxcount);
        writer.Key("left_layers");
        writer.Int(g_PalletCounter.left_layerSum);
        writer.Key("left_box_curr_layer");
        writer.Int(g_PalletCounter.currentLayer_box_l);
        writer.Key("right_cur_layer");
        writer.Int(g_PalletCounter.rightCur_layer);
        writer.Key("right_cur_box");
        writer.Int(g_PalletCounter.rightCur_count);
        writer.Key("right_boxes");
        writer.Int(g_PalletCounter.right_Boxcount);
        writer.Key("right_layers");
        writer.Int(g_PalletCounter.right_layerSum);
        writer.Key("right_box_curr_layer");
        writer.Int(g_PalletCounter.currentLayer_box_r);
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else if(res == "/api/status/sensor")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(true);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("left_stack_in_position");
        writer.Bool(g_Status.io_l_arrive_in);
        writer.Key("right_stack_in_position");
        writer.Bool(g_Status.io_r_arrive_in);
        writer.Key("sucker_vacuum_reached");
        writer.StartArray();
        for(uint i = 0; i < g_Status.io_inSuckerCheck.size(); i++)
        {
            writer.Bool(g_Status.io_inSuckerCheck[i]);
        }

        writer.EndArray();
        writer.Key("pick_station_has_box");
        writer.Bool(g_Status.io_pick_in);
        writer.Key("right_pick_station_has_box");
        writer.Bool(g_Status.io_pickRight_in);
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else if(res == "/api/statistics")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(true);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("left_sum_box");
        writer.Int(g_PalletCounter.leftBox_sum);
        writer.Key("left_sum_stack");
        writer.Int(g_PalletCounter.leftPallect_sum);
        writer.Key("left_average_beat");
        writer.Int(g_PalletCounter.leftAvg_beat);
        writer.Key("left_average_time");
        writer.Int(g_PalletCounter.leftAvg_time);
        writer.Key("right_sum_box");
        writer.Int(g_PalletCounter.rightBox_sum);
        writer.Key("right_sum_stack");
        writer.Int(g_PalletCounter.rightPallect_sum);
        writer.Key("right_average_beat");
        writer.Int(g_PalletCounter.rightAvg_beat);
        writer.Key("right_average_time");
        writer.Int(g_PalletCounter.rightAvg_time);
        writer.Key("total_sum_box");
        writer.Int(g_PalletCounter.history_box);
        writer.Key("total_sum_stack");
        writer.Int(g_PalletCounter.history_pallect);
        writer.Key("total_average_box_speed");
        writer.Int(g_PalletCounter.speed_box);
        writer.Key("total_average_stack_speed");
        writer.Int(g_PalletCounter.speed_pallect);
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else if(res == "/api/project/list")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(true);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("list");
        writer.StartArray();
        const auto& projectList = Project::getInstance()->getProjectSetting();
        for (const auto& project : projectList) {
            writer.StartObject();
            writer.Key("name");
            writer.String(project.name.c_str());
            writer.Key("description");
            writer.String(project.description.c_str());
            writer.EndObject();
        }

        writer.EndArray();
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
        t_start = clock();
    }
    else if(res == "/api/project/info")
    {
        bool result = false;
        int boxL1 = 0, boxL2 = 0, palletD1 = 0, palletD2 = 0, boxW = 0;
        rapidjson::Document dom;
        dom.SetObject();
        dom.Parse(con->get_request().get_body().c_str());
        std::string projectName;
        if(res_split.size() > 1)
        {
            const auto pairs = StringUtil::split(res_split[1],"=");
            if(pairs.size() > 1)
                projectName = pairs[1];
        }
        std::string filePath = System::getInstance()->getProjectPath() + projectName + "/systemInfo.json";
        if(isSafeFileName(projectName) && FileOperationPlugin::fileIsExist(filePath) == 0)
        {
            std::string fileContents = "";
            FileOperationPlugin::readFile(filePath, fileContents);
            if(!projectName.empty() && projectName.find("..") == std::string::npos)
            {
                dom.Parse(fileContents.c_str());
            }
            if(!dom.HasParseError() && dom.IsObject() && dom.HasMember("systemInfo") && dom["systemInfo"].IsObject()
                    && dom["systemInfo"].HasMember("value") && dom["systemInfo"]["value"].IsObject()
                    && dom["systemInfo"]["value"].HasMember("box_config") && dom["systemInfo"]["value"]["box_config"].IsObject()
                    && dom["systemInfo"]["value"]["box_config"].HasMember("value") && dom["systemInfo"]["value"]["box_config"]["value"].IsObject())
            {
                const rapidjson::Value& cfg = dom["systemInfo"]["value"]["box_config"]["value"];
                if(cfg.HasMember("l1") && cfg["l1"].IsInt()) boxL1 = cfg["l1"].GetInt();
                if(cfg.HasMember("l2") && cfg["l2"].IsInt()) boxL2 = cfg["l2"].GetInt();
                if(cfg.HasMember("w") && cfg["w"].IsNumber()) boxW = static_cast<int>(cfg["w"].GetDouble());
                result = true;
            }
        }
        else {
            errorMsg = Globalization("The project does not exist");
            errorCode = "0x03010001";
        }

        filePath = System::getInstance()->getProjectPath() + projectName + "/palletTypeInfo.json";
        if(result && isSafeFileName(projectName) && FileOperationPlugin::fileIsExist(filePath) == 0)
        {
            std::string fileContents = "";
            FileOperationPlugin::readFile(filePath, fileContents);
            dom.Parse(fileContents.c_str());
            if(!dom.HasParseError() && dom.IsObject() && dom.HasMember("palletTypeInfo") && dom["palletTypeInfo"].IsObject()
                    && dom["palletTypeInfo"].HasMember("value") && dom["palletTypeInfo"]["value"].IsObject())
            {
                const rapidjson::Value& pallet = dom["palletTypeInfo"]["value"];
                auto readValue = [&pallet](const char* key, int& target) {
                    if(pallet.HasMember(key) && pallet[key].IsObject() && pallet[key].HasMember("value") && pallet[key]["value"].IsInt())
                        target = pallet[key]["value"].GetInt();
                };
                readValue("d1value", palletD1);
                readValue("d2value", palletD2);
                result = true;
            }
            else
            {
                result = false;
            }
        }
        else
        {
            result = false;
            errorMsg = Globalization("File does not exist");
            errorCode = "0x03010002";
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.Key("data");
        writer.StartObject();
        writer.Key("d1");
        writer.Int(palletD1);
        writer.Key("d2");
        writer.Int(palletD2);
        writer.Key("l1");
        writer.Int(boxL1);
        writer.Key("l2");
        writer.Int(boxL2);
        writer.Key("weight");
        writer.Int(boxW);
        writer.EndObject();
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
    else if (res == "/api/action/pallet/start")
    {
        bool result = false;
        rapidjson::Document dom;
        dom.SetObject();
        dom.Parse(con->get_request().get_body().c_str());

        bool parsed = !dom.HasParseError() && dom.IsObject() && dom.HasMember("type") && dom["type"].IsInt();
        int type = parsed ? dom["type"].GetInt() : 0;
        if(parsed && g_system_setting.remoteControl && g_Status.system_state_current == SystemState::REDY)
        {
            if((type == 1 && (!g_Status.left_stack_has_box[0] && !g_Status.left_stack_has_box[1])
                && (g_Status.left_state_current == SignalState::Ready || g_Status.left_state_current == SignalState::Clear))
                    || (type == 2 && (!g_Status.right_stack_has_box[0] && !g_Status.right_stack_has_box[1])
                        && (g_Status.right_state_current == SignalState::Ready || g_Status.right_state_current == SignalState::Clear)))
            {
                std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(System::getInstance()->getPlugin("pallect_config_plugin"));
                result = plug->isReadyToRemoteStart(errorMsg);
                if(result)
                {
                    std::string taskName = "RemoteStartPallect";
                    std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(taskName);
                    std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
                    std::shared_ptr<RemoteStartPallect> remoteTask =std::static_pointer_cast<RemoteStartPallect>(short_task);
                    remoteTask->setTaskData(type);
                    remoteTask->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1));

                    if(_fun_task_init)
                        _fun_task_init(remoteTask);
                    ServiceCall::call(remoteTask, Task::SourceFrom::Remote);
                }
                else
                {
                    errorCode = "0x03010003";
                }
            }
            else
            {
                errorMsg = Globalization("The current state cannot be started");
                errorCode = "0x03010004";
            }
        }
        else if(parsed && g_system_setting.remoteControl && g_Status.system_state_current == SystemState::Pause)
        {
            std::string taskName = "ContinuePallect";
            std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(taskName);
            std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
            std::shared_ptr<ContinuePallect> continueTask =std::static_pointer_cast<ContinuePallect>(short_task);
            continueTask->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1));

            if(_fun_task_init)
                _fun_task_init(continueTask);
            ServiceCall::call(continueTask, Task::SourceFrom::Remote);
            result = true;
        }
        else
        {
            errorMsg = Globalization("The current state cannot be started");
            errorCode = "0x03010005";
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
    else if (res == "/api/action/project/switch")
    {
        bool result = false;

        if(g_system_setting.remoteControl && g_Status.system_state_current == SystemState::REDY
                && (!g_Status.left_stack_has_box[0] && !g_Status.left_stack_has_box[1])
                && (!g_Status.right_stack_has_box[0] && !g_Status.right_stack_has_box[1]))
        {
            rapidjson::Document dom;
            dom.SetObject();
            dom.Parse(con->get_request().get_body().c_str());
            std::string projectName;
            if(!dom.HasParseError() && dom.IsObject() && dom.HasMember("project") && dom["project"].IsString())
                projectName = dom["project"].GetString();
            if(!projectName.empty() && isSafeFileName(projectName))
            {
                const auto projectList = Project::getInstance()->getProjectSetting();
                for(const auto& project : projectList)
                {
                    if(project.name == projectName)
                    {
                        result = true;
                        break;
                    }
                }
            }

            if(!result)
            {
                errorMsg = Globalization("The project does not eaxit");
                errorCode = "0x03010001";
            }
            else
            {
                std::string taskName = "SwitchProject";
                std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(taskName);
                std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
                std::shared_ptr<SwitchProjectTask> switchTask =std::static_pointer_cast<SwitchProjectTask>(short_task);
                switchTask->setTaskData(projectName);
                switchTask->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1));

                if(_fun_task_init)
                    _fun_task_init(switchTask);
                ServiceCall::call(switchTask, Task::SourceFrom::Remote);
            }
        }
        else {
            errorMsg = Globalization("The current state cannot be switched to the project");
            errorCode = "0x03010006";
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
    else if (res == "/api/signal/stack")
    {
        bool result = false;
        rapidjson::Document dom;
        dom.SetObject();
        dom.Parse(con->get_request().get_body().c_str());
        if(!dom.HasParseError() && dom.IsObject() && dom.HasMember("left") && dom["left"].IsArray()
                && dom.HasMember("right") && dom["right"].IsArray()
                && dom["left"].Size() >= 2 && dom["right"].Size() >= 2)
        {
            bool valid = true;
            for (uint i = 0; i < 2; i++) {
                if(!dom["left"][i].IsBool() || !dom["right"][i].IsBool())
                {
                    valid = false;
                    break;
                }
            }
            if(valid)
            {
                for (uint i = 0; i < 2; i++) {
                    g_Status.left_stack_has_box[i] = dom["left"][i].GetBool();
                    g_Status.right_stack_has_box[i] = dom["right"][i].GetBool();
                }
                result = true;
            }
        }
        if(!result)
        {
            errorMsg = Globalization("The parameters mismatch");
            errorCode = "0x03010007";
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
    else if (res == "/api/action/pallet/stop")
    {
        bool result = false;
        if(g_system_setting.remoteControl)
        {
            std::string taskName = "StopPallect";
            std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(taskName);
            std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
            std::shared_ptr<StopPallect> stopTask =std::static_pointer_cast<StopPallect>(short_task);
            stopTask->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1));
            if(_fun_task_init)
                _fun_task_init(stopTask);
            ServiceCall::call(stopTask, Task::SourceFrom::Remote);
            result = true;
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
    else if (res == "/api/action/enable")
    {
        bool result = false;
        rapidjson::Document dom;
        dom.SetObject();
        dom.Parse(con->get_request().get_body().c_str());
        if(!dom.HasParseError() && dom.IsObject() && dom.HasMember("enable") && dom["enable"].IsBool())
        {
            std::string taskName = "RemoteControl";
            std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(taskName);
            std::shared_ptr<ShortTask> short_task = std::static_pointer_cast<ShortTask>(task);
            std::shared_ptr<RemoteControlTask> enableTask =std::static_pointer_cast<RemoteControlTask>(short_task);
            enableTask->setTaskData(dom["enable"].GetBool());
            enableTask->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1));
            if(_fun_task_init)
                _fun_task_init(enableTask);
            ServiceCall::call(enableTask, Task::SourceFrom::Remote);
            result = true;
        }
        else
        {
            errorMsg = Globalization("The parameters mismatch");
            errorCode = "0x03010008";
        }

        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.SetMaxDecimalPlaces(6);
        writer.StartObject();
        writer.Key("success");
        writer.Bool(result);
        writer.Key("message");
        writer.String(errorMsg.c_str());
        writer.Key("code");
        writer.String(errorCode.c_str());
        writer.EndObject();

        con->set_body(strBuf.GetString());
        con->set_status(websocketpp::http::status_code::ok);
    }
}

bool WebServerMES::on_validate(webServer *, websocketpp::connection_hdl)
{
    return true;
}

void WebServerMES::setTaskInit(std::function<void(std::shared_ptr<Task>)> task_init)
{
    _fun_task_init = task_init;
}

std::shared_ptr<WebServerMES::WebConnectionHdl> WebServerMES::findHdl(webServer *s, websocketpp::connection_hdl hdl)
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

std::shared_ptr<WebServerMES::WebConnectionHdl> WebServerMES::findHdl(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu_hdl_management);
    if(_hdl_map.find(uuid)==_hdl_map.end())
        return nullptr;
    return _hdl_map[uuid];
}

string WebServerMES::findHdlUUID(webServer *s, websocketpp::connection_hdl hdl)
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

bool WebServerMES::removeHdl(webServer *s, websocketpp::connection_hdl hdl)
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

void WebServerMES::on_message(webServer *s, websocketpp::connection_hdl hdl, message_ptr msg)
{
    rapidjson::Document doc;
    try
    {
        _s   = s;
        _hdl = hdl;
        if(WEBPORT_PUSH_LIST_MES == _port) {
            msg->get_payload();
            doc.Parse(msg->get_payload().data());
            if(doc.HasParseError() || !doc.IsObject() || !doc.HasMember("task") || !doc["task"].IsString()) {
                Log::warn(USER_LOG, "[WebServer]on_message port {} recv a error format message:{}", _port, msg->get_payload().data());
                return ;
            }
            Log::debug(USER_LOG, "[WebServer]on_message:{} recv:{}", _port, msg->get_payload().data());
            std::string type = doc["task"].GetString();
            if(type == "Handshake") {
                if(!doc.HasMember("req") || !doc["req"].IsObject()
                        || !doc["req"].HasMember("uuid") || !doc["req"]["uuid"].IsString())
                    return;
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
//            UIPush::getInstance()->setWebServer(_hdl_map);
        }
        else if(WEBPORT_RECV_TASK_MES == _port) {
            msg->get_payload();
            doc.Parse(msg->get_payload().data());
            if(doc.HasParseError() || !doc.IsObject() || !doc.HasMember("task") || !doc["task"].IsString()) {
                Log::warn(USER_LOG, "[WebServer]on_message port {} recv a error format message:{}", _port, msg->get_payload().data());
                return ;
            }
            std::string type = doc["task"].GetString();

            if(_hdl_map.size() == 1) {
                this->s_active_uuid=_hdl_map.begin()->first;
//                UIPush::getInstance()->setActiveUUID(this->s_active_uuid);
            }

            if(type == "Handshake") {
                Log::debug(USER_LOG, "[System] recv task data:{}", msg->get_payload().data());
                if(!doc.HasMember("req") || !doc["req"].IsObject()
                        || !doc["req"].HasMember("uuid") || !doc["req"]["uuid"].IsString())
                    return;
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
//                    UIPush::getInstance()->setActiveUUID(this->s_active_uuid);
                }
                return ;
            }

            std::shared_ptr<Task> task = TaskBeanFactory::createTaskByName(type);
            if(!task) {
                Log::error(USER_LOG, "[System] Task not register:{}",type);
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
                Log::error(USER_LOG,"[System] Task parse error");
                return;
            }

            if(doc.HasMember("ret") && doc["ret"].IsBool() && doc["ret"].GetBool() == true)
            { task->setFinishCallBack(std::bind(&WebServerMES::webFunCall, this, std::placeholders::_1)); }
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

void WebServerMES::webFunCall(std::shared_ptr<Task> task)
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
        Log::error(USER_LOG, "[System] Task post-processing error");
    }
}
}    // namespace sapp
