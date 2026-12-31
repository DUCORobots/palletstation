#include "System.h"
#include <iostream>
#include <fstream>
#include "Dispatcher.h"
#include "Global.h"
#include "ServiceCall.h"
#include "common/SettingType.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include "log/log.h"
#include "plugin/Plugin.h"
#include "s/common/Core/ParamManager.h"
#include "s/common/Core/StringUtil.h"
#include "s/common/Core/ValueFactory.h"
#include "task/ShortTask.h"
#include "task/TaskBeanFactory.h"
#include "thread_pool/ThreadPool.h"
#include "ui_push/UIPush.h"
#include "websocket/WebServer.h"
#include <Eigen/Geometry>
#include <ui_push/UIPush.h>
#include "s/common/Math/Pose2D.h"
#include "s/common/Math/Pose3D.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include "ValueType.h"
#include "device_interface/Device.h"
#include "pallect_config_plugin/common.h"
#include "pallect_config_plugin/ValueType.h"

using namespace s::common;
using namespace s::device;
using namespace std;

extern sapp::RobotData     g_RobotData;     /// 机器人位姿/状态/速度等
extern sapp::INPUT_IO      g_InputIo;       /// 5个实体按钮

namespace sapp {
std::shared_ptr<System> System::_system;

extern PalletCounter g_PalletCounter; /// 码垛各种计数器
extern StatusInfo    g_Status;        /// 全局状态体现实例
extern double        g_LigtingHeight; /// 升降台当前高度  : Int
extern SystemModel   g_SystemModel;
extern int           g_LiftingStatus;
std::mutex System::s_mutex;

int System::initProperty()
{
    ValueFactory::registerValueTypeParse("PropertyMap", std::make_shared<PropertyMapTypeParse>());
    ValueFactory::registerValueTypeParse("PropertyList", std::make_shared<PropertyListTypeParse>());

    ValueFactory::registerValueTypeParse("String", std::make_shared<StringTypeParse>());
    ValueFactory::registerValueTypeParse("StringList", std::make_shared<StringListTypeParse>());
    ValueFactory::registerValueTypeParse("Double", std::make_shared<DoubleTypeParse>());

    ValueFactory::registerValueTypeParse("DoubleList", std::make_shared<DoubleListTypeParse>());
    ValueFactory::registerValueTypeParse("Int", std::make_shared<IntTypeParse>());

    ValueFactory::registerValueTypeParse("IntList", std::make_shared<IntListTypeParse>());
    ValueFactory::registerValueTypeParse("Bool", std::make_shared<BoolTypeParse>());
    ValueFactory::registerValueTypeParse("BoolList", std::make_shared<BoolListTypeParse>());
    ValueFactory::registerValueTypeParse("PropertyType", std::make_shared<PropertyTypeTypeParse>());
    ValueFactory::registerValueTypeParse("PropertyTypeList", std::make_shared<PropertyTypeListTypeParse>());

    ValueFactory::registerValueTypeParse("PInt", std::make_shared<PIntTypeParse>());
    ValueFactory::registerValueTypeParse("PDouble", std::make_shared<PDoubleTypeParse>());
    ValueFactory::registerValueTypeParse("PBool", std::make_shared<PBoolTypeParse>());
    ValueFactory::registerValueTypeParse("PComboString", std::make_shared<PComboStringTypeParse>());
    ValueFactory::registerValueTypeParse("PButton", std::make_shared<PButtonTypeParse>());
    ValueFactory::registerValueTypeParse("PButtonTool", std::make_shared<PButtonToolTypeParse>());
    ValueFactory::registerValueTypeParse("Pose3D", std::make_shared<Pose3DTypeParse>());
    ValueFactory::registerValueTypeParse("Pose3DList", std::make_shared<Pose3DListTypeParse>());
    ValueFactory::registerValueTypeParse("Pose2D", std::make_shared<Pose2DTypeParse>());
    ValueFactory::registerValueTypeParse("Pose2DList", std::make_shared<Pose2DListTypeParse>());
    ValueFactory::registerValueTypeParse("ReactList", std::make_shared<ReactListTypeParse>());
    ValueFactory::registerValueTypeParse("PString", std::make_shared<PStringTypeParse>());
    ValueFactory::registerValueTypeParse("PIntRange", std::make_shared<PIntRangeTypeParse>());
    ValueFactory::registerValueTypeParse("PDoubleRange", std::make_shared<PDoubleRangeTypeParse>());
    ValueFactory::registerValueTypeParse("PText", std::make_shared<PTextTypeParse>());
    ValueFactory::registerValueTypeParse("PButtonPath", std::make_shared<PButtonPathTypeParse>());

    ValueFactory::registerValueTypeParse("Vector3D", std::make_shared<Vector3DTypeParse>());
    ValueFactory::registerValueTypeParse("Vector2D", std::make_shared<Vector2DTypeParse>());
    ValueFactory::registerValueTypeParse("Vector4D", std::make_shared<Vector4DTypeParse>());

    ValueFactory::registerValueTypeParse("Vector3DList", std::make_shared<Vector3DListTypeParse>());
    ValueFactory::registerValueTypeParse("Vector2DList", std::make_shared<Vector2DListTypeParse>());
    ValueFactory::registerValueTypeParse("Vector4DList", std::make_shared<Vector4DListTypeParse>());

    ValueFactory::registerValueTypeParse("Rotation3D", std::make_shared<Rotation3DTypeParse>());
    ValueFactory::registerValueTypeParse("Transform3D", std::make_shared<Transform3DTypeParse>());
    ValueFactory::registerValueTypeParse("RPY", std::make_shared<RPYTypeParse>());

    registerType<PropertyMap>("PropertyMap");
    registerType<PropertyList>("PropertyList");
    registerType<PropertyType>("PropertyType");
    registerType<std::string>("String");
    registerType<float>("Float");
    registerType<double>("Double");
    registerType<int>("Int");
    registerType<bool>("Bool");
    registerType<std::vector<bool>>("BoolList");
    registerType<std::vector<std::string>>("StringList");
    registerType<std::vector<double>>("DoubleList");
    registerType<std::vector<int>>("IntList");
    registerType<PInt>("PInt");
    registerType<PDouble>("PDouble");
    registerType<PBool>("PBool");
    registerType<PComboString>("PComboString");

    registerType<std::vector<PropertyType>>("PropertyTypeList");
    registerType<Pose3D>("Pose3D");
    registerType<std::vector<Pose3D>>("Pose3DList");
    registerType<Pose2D>("Pose2D");
    registerType<std::vector<Pose2D>>("Pose2DList");

    registerType<std::vector<React::Ptr>>("ReactList");
    registerType<PString>("PString");
    registerType<PIntRange>("PIntRange");
    registerType<PDoubleRange>("PDoubleRange");
    registerType<PText>("PText");
    registerType<PButtonPath>("PButtonPath");

    registerType<Vector3D>("Vector3D");
    registerType<Vector2D>("Vector2D");
    registerType<Vector4D>("Vector4D");

    registerType<vector<Vector3D>>("Vector3DList");
    registerType<vector<Vector2D>>("Vector2DList");
    registerType<vector<Vector4D>>("Vector4DList");

    registerType<Rotation3D>("Rotation3D");
    registerType<Transform3D>("Transform3D");
    registerType<RPY>("RPY");

    ValueFactory::registerValueTypeParse("PPose2D", std::make_shared<PPose2DTypeParse>());
    registerType<PPose2D>("PPose2D");

    ValueFactory::registerValueTypeParse("PRpy", std::make_shared<PRpyTypeParse>());
    registerType<PRpy>("PRpy");

    ValueFactory::registerValueTypeParse("PPose3D", std::make_shared<PPose3DTypeParse>());
    registerType<PPose3D>("PPose3D");

    ValueFactory::registerValueTypeParse("PCode", std::make_shared<PCodeTypeParse>());
    registerType<PCode>("PCode");

    ValueFactory::registerValueTypeParse("PButtonColorRange", std::make_shared<PButtonColorRangeTypeParse>());
    registerType<PButtonColorRange>("PButtonColorRange");

    registerType<BoxInfo>("BoxInfo");
    ValueFactory::registerValueTypeParse("BoxInfo", std::make_shared<BoxInfoTypeParse>());

    registerType<vector<BoxInfo>>("BoxInfoList");
    ValueFactory::registerValueTypeParse("BoxInfoList", std::make_shared<BoxInfoListTypeParse>());

    registerType<StationInfo>("StationInfo");
    ValueFactory::registerValueTypeParse("StationInfo", std::make_shared<StationInfoTypeParse>());

    registerType<UserStationInfo>("UserStationInfo");
    ValueFactory::registerValueTypeParse("UserStationInfo", std::make_shared<UserStationInfoTypeParse>());

    registerType<InitConfig>("InitConfig");
    ValueFactory::registerValueTypeParse("InitConfig", std::make_shared<StationInitConfigParse>());

    registerType<StationProject>("StationProject");
    ValueFactory::registerValueTypeParse("StationProject", std::make_shared<StationProjectParse>());

    registerType<BoxConfig>("BoxConfig");
    ValueFactory::registerValueTypeParse("BoxConfig", std::make_shared<BoxConfigTypeParse>());

    registerType<SuckerInfo>("GripperInfo");
    ValueFactory::registerValueTypeParse("GripperInfo", std::make_shared<SuckerInfoTypeParse>());

    registerType<WayPointInfo>("WayPointInfo");
    ValueFactory::registerValueTypeParse("WayPointInfo", std::make_shared<WayPointInfoTypeParse>());

    registerType<SuckerInfo>("RobotInfo");
    ValueFactory::registerValueTypeParse("RobotInfo", std::make_shared<RobotInfoTypeParse>());

    registerType<SuckerInfo>("LiftingColumnInfo");
    ValueFactory::registerValueTypeParse("LiftingColumnInfo", std::make_shared<LiftingColumnInfoTypeParse>());

    registerType<SuckerInfo>("SensorInfo");
    ValueFactory::registerValueTypeParse("SensorInfo", std::make_shared<SafetySensorInfoTypeParse>());

    registerType<ProjectSetting>("ProjectSetting");
    ValueFactory::registerValueTypeParse("ProjectSetting", std::make_shared<ProjectSettingTypeParse>());

    registerType<std::vector<ProjectSetting>>("ProjectList");
    ValueFactory::registerValueTypeParse("ProjectList", std::make_shared<ProjectListTypeParse>());

    registerType<std::vector<SystemSetting>>("SystemSetting");
    ValueFactory::registerValueTypeParse("SystemSetting", std::make_shared<SystemSettingTypeParse>());
    return 0;
}

int System::init()
{
    initProperty();
    return 0;
}

int System::addPlugin(std::shared_ptr<Plugin> plugin)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);

    try {
        if(plugin)
        {
            std::shared_ptr<Property<PropertyMap>> plugin_map =
                    std::make_shared<Property<PropertyMap>>(plugin->getName(), "", std::make_shared<PropertyMap>(plugin->getName()));
            _root_map->add(plugin_map);
            plugin->setPluginMap(plugin_map->getPtr());
            _plugin_p_map.push_back(plugin_map->getPtr());
            if(plugin->getName() != "pallect_config_plugin") {
                plugin->init();
            }
            else {
                Log::debug(USER_LOG, "----- This is pallect_config_plugin not init");
            }
            plugin->registerHandle();
            _plugin_table.push_back(plugin);
            return 0;
        }
    } catch (...) {
    }

    return -1;
}

std::shared_ptr<Plugin> System::getPlugin(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    for(int i = 0; i < _plugin_table.size(); i++)
    {
        if(_plugin_table[i]->getName() == name) return _plugin_table[i];
    }
    return nullptr;
}

int System::uninstallPlugin(const std::string &plugin_name)
{
    //    std::lock_guard<std::recursive_mutex>                              lock(_mu);
    //    std::map<std::string, std::shared_ptr<Plugin>>::iterator it = _plugin_table.find(plugin_name);
    //    if(it != _plugin_table.end())
    //    {
    //        it->second->uninstallPlugin();
    //        _root_map->erase(it->second->getName());
    //        _plugin_table.erase(it);
    //        return 0;
    //    }
    //    return -1;
}

int System::run(int nArgc, char *ppArgv[])
{
    std::string path;
    if(nArgc > 1) {
        path = ppArgv[1];
    }
    else {
        std::cout << "运行配置中没有设置文件系统的目录, 请设置文件系统的目录后再运行" << std::endl;
        return -1;
    }
    this->update_path  = path + "/ducopallect_update";
    path = path + "/DMPallectFileSystem";
    if(0 != access(path.c_str(), F_OK)) {
        printf("设置的文件系统的目录(%s)不存在 !!!\n", path.c_str());
        return -1;
    }
    this->setRootPath(path);
    this->writeVersion();
    this->checkManager();

    project_state = ProjectState::ProjectStopped;
    _thread_pool = std::make_shared<ThreadPool>(20);
    _dispatcher  = std::make_shared<Dispatcher>(_thread_pool);
    ServiceCall::registerTaskDispatcher(_dispatcher);
    _dispatcher->activate();

    _web_server = std::make_shared<WebServer>(WEBPORT_RECV_TASK);
    _web_server->run();
    _web_server2 = std::make_shared<WebServer>(WEBPORT_PUSH_LIST);
    _web_server2->run();
    Log::debug(USER_LOG, "[System]Websocket WEBPORT_RECV_TASK port:{}, WEBPORT_PUSH_LIST port:{}", WEBPORT_RECV_TASK, WEBPORT_PUSH_LIST);
    UIPush::getInstance()->run();

    //_pushMap = std::make_shared<Property<PropertyMap>>("system", "", _system_p_map);

    Log::current_project = "system";
    Log::info(USER_LOG, "[System]DUCOPallect System Start...");

    return 0;
}

std::shared_ptr<PropertyMap> System::getMap(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if("root" == name) return _root_map;
    _root_map->lock();
    PropertyMap::Range iter = _root_map->getProperties();
    for(auto it = iter.first; it != iter.second; ++it)
    {
        if((*it)->getType().getTypeName() == "PropertyMap" && (*it)->getName() == name)
        {
            std::shared_ptr<Property<PropertyMap>> temp = std::static_pointer_cast<Property<PropertyMap>>(*it);
            _root_map->unlock();
            return temp->getPtr();
        }
    }
    _root_map->lock();
    return nullptr;
}

void System::setRootPath(const std::string &path)
{
    this->_root_path = path;
}

std::string System::getRootPath()
{
    return _root_path;
}

void System::setCurrentProject(string project)
{
    this->_current_project = project;
}

string System::getCurrentProject()
{
    return this->_current_project;
}

string System::getProjectPath()
{
    return this->_root_path + "/project/";
}

string System::getCurrentProjectPath()
{
    return this->_root_path + "/project/" + _current_project + "/";
}

void System::userLogInit()
{
    _root_map     = std::make_shared<PropertyMap>("root");
    _system_p_map = std::make_shared<PropertyMap>("system");
    std::string path_log = this->getRootPath() + "/logs";
    if(0 != access(path_log.c_str(), F_OK)) {
        mkdir(path_log.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
    }
    std::shared_ptr<UISink> ui_log    = std::make_shared<UISink>();
    auto                    file_sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(this->getRootPath() + "/logs/user", 23, 59);
    auto                    cout_sink = std::make_shared<spdlog::sinks::stdout_sink_mt>();
    ui_log->set_level(spdlog::level::err);
#ifdef BUILD_LOG_DEBUG
    file_sink->set_level(spdlog::level::trace);
    cout_sink->set_level(spdlog::level::trace);
#else
    file_sink->set_level(spdlog::level::debug);
    cout_sink->set_level(spdlog::level::debug);
#endif



    std::vector<spdlog::sink_ptr> v_sink;
    v_sink.push_back(ui_log);
    v_sink.push_back(file_sink);
    v_sink.push_back(cout_sink);

    std::shared_ptr<spdlog::logger> user_logger = std::make_shared<spdlog::logger>(USER_LOG, v_sink.begin(), v_sink.end());
    user_logger->set_pattern("[%C-%m-%d-%H:%M:%S][%l]%v");
    user_logger->flush_on(spdlog::level::info);
    user_logger->set_level(spdlog::level::debug);

    spdlog::register_logger(user_logger);
}

std::shared_ptr<Property<PropertyMap>> p;
void System::systemThreadFun()
{
    int clearCount = 0;
    while(!system_thread_stop)
    {
        usleep(flush_time_ms * 1000);
        // update map
        updateSystemMap();
        p = std::make_shared<Property<PropertyMap>>("system", "", this->_system_p_map);
        p->setUUID("1234-5678-9101-2345");
//        rapidjson::StringBuffer                    strBuf;
//        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
//        writer.StartObject();
//        ValueFactory::getValueTypeParse(p->getType().getTypeName())->propertyToDom(p, writer, true, false);
        UIPush::getInstance()->pushProperty(p, false);
//        if(10 == clearCount) {
//            ListenerCollector::resourceRecycle();
//            clearCount = 0;
//        }
//        clearCount ++;
        //ListenerCollector::resourceRecycle();
        if(errorLogList.size() > 0)
        {
            std::lock_guard<std::mutex> lock(s_mutex);
            errorLogList.erase(errorLogList.begin());
        }
    }
}


std::vector<std::shared_ptr<Plugin>> System::getPluginList()
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    return _plugin_table;
}

void System::writeVersion()
{
    std::string version_path = this->getRootPath()+"/.info";
    std::ofstream ofile;  //定义输出文件
    ofile.open(version_path.data());     //作为输出文件打开
    rapidjson::StringBuffer strBuf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
    writer.StartObject();
    writer.Key("version");
    writer.String(GlobalValue::version.data());
    writer.EndObject();
    if(ofile.is_open())
    {
        ofile<<strBuf.GetString()<<std::endl;
        ofile.flush();
        sync();
        ofile.close();
    }
}

void System::checkManager()
{
    if(0==FileOperationPlugin::fileIsExist("/opt/.manager"))
    {
        GlobalValue::use_manage=true;
    }
}

pid_t System::getProcessPidByName(const char *proc_name)
{
    FILE *fp;
    char buf[100];
    char cmd[200] = {'\0'};
    pid_t pid = -1;
    sprintf(cmd, "pidof %s", proc_name);

    if((fp = popen(cmd, "r")) != NULL)
    {
        if(fgets(buf, 255, fp) != NULL)
        {
            pid = atoi(buf);
        }
    }

    printf("pid = %d \n", pid);

    pclose(fp);
    return pid;
}

void System::initPushToUiData() {
    _root_map     = std::make_shared<PropertyMap>("root");
    _system_p_map = std::make_shared<PropertyMap>("system");
    _system_p_map->add("root_path", "", this->_root_path);
    _system_p_map->add("system_model", "", (int)RuningModel);   // 系统模式(1配置/2运行) : Int
    _system_p_map->add("system_status", "", 0); // 系统总体状态 : Int
    _system_p_map->add("left_status", "", 3);  // 左垛状态 : Int
    _system_p_map->add("right_status", "", 3); // 右垛状态 : Int
    _system_p_map->add("robot_tcp", "", g_RobotData.current_pose);          // 机器人当前tcp位姿 : Pose3D
    _system_p_map->add("robot_joints", "", g_RobotData.current_joints);     // 机器人当前关节角   : Pose3D
    _system_p_map->add("robot_status", "", g_RobotData.robot_status);       // 机器人状态(0:未使能, 1:已使能) : Int
    _system_p_map->add("sucker_status", "", 0);                 // 吸盘状态(0/1) : Int
    _system_p_map->add("lifting_height", "", g_LigtingHeight);  // 升降台当前高度  : Int
    _system_p_map->add("pick_status", "", 0);                   // 取料信号(0/1)      : Int
    _system_p_map->add("eStop_status", "", g_RobotData.rapid_signal);   // 急停信号(0/1) : Int
    _system_p_map->add("leftFull_status", "", 0);               // 左垛满垛信号(0/1) : Int
    _system_p_map->add("rightFull_status", "", 0);              // 右垛满垛信号(0/1) : Int
    _system_p_map->add("leftClear_status", "", 0);              // 左垛清垛信号(0/1) : Int
    _system_p_map->add("rightClear_status", "", 0);             // 右垛清垛信号(0/1) : Int
    _system_p_map->add("leftBoard_status", "", 0);              // 左垛板到位信号(0/1) : Int
    _system_p_map->add("rightBoard_status", "", 0);             // 右垛板到位信号(0/1) : Int
    _system_p_map->add("safe_status", "", 0);                   // 安全传感器连接状态(0/1) : Int
    _system_p_map->add("safe_left", "", 0);                     // 左垛侵入信号(0/1) : Int
    _system_p_map->add("safe_right", "", 0);                    // 右垛侵入信号(0/1) : Int
    _system_p_map->add("leftCur_layer", "", 0);                 // 左垛当前层 : Int
    _system_p_map->add("left_layerSum", "", 0);                 // 左垛总共层 : Int
    _system_p_map->add("leftCur_count", "", 0);                 // 左垛当前箱 : Int
    _system_p_map->add("left_Boxcount", "", 0);                 // 左垛总共箱 : Int
    _system_p_map->add("rightCur_layer", "", 0);                // 右垛当前层 : Int
    _system_p_map->add("right_layerSum", "", 0);                // 右垛总共层 : Int
    _system_p_map->add("rightCur_count", "", 0);                // 右垛当前箱 : Int
    _system_p_map->add("right_Boxcount", "", 0);                // 右垛总共箱 : Int
    _system_p_map->add("leftBox_sum", "", 0);                   // 左垛累箱数 : Int
    _system_p_map->add("leftPallect_sum", "", 0);               // 左垛累垛数 : Int
    _system_p_map->add("leftAvg_beat", "", 0);                  // 左垛平均节拍 : Int
    _system_p_map->add("leftAvg_time", "", 0);                  // 左垛平均耗时 : Int
    _system_p_map->add("rightBox_sum", "", 0);                  // 右垛累箱数 : Int
    _system_p_map->add("rightPallect_sum", "", 0);              // 右垛累垛数 : Int
    _system_p_map->add("rightAvg_beat", "", 0);                 // 右垛平均节拍 : Int
    _system_p_map->add("rightAvg_time", "", 0);                 // 右垛平均耗时 : Int
    _system_p_map->add("history_box", "", 0);                   // 历史箱数 : Int
    _system_p_map->add("history_pallect", "", 0);               // 历史垛数 : Int
    _system_p_map->add("speed_box", "", 0);                     // 平均速度-箱 : Int
    _system_p_map->add("speed_pallect", "", 0);                 // 平均速度-垛 : Int
    _system_p_map->add("password", "", std::string("duco123"));               // 密码 : String
    _system_p_map->add("pallect_software", "", std::string("1.2.1"));   // 当前软件版本 : String
    _system_p_map->add("duco_core_software", "", std::string("3.0.0"));     // DUCOCore软件版本 : String
    _system_p_map->add("robot_mode", "", g_RobotData.robot_model );         // 机器人模式(0表示手动， 1表示自动) : Int
    _system_p_map->add("robot_speed", "", 70);                  // 机器人全局运行速度 : Int
    _system_p_map->add("robot_teachSpeed", "", 70);             // 机器人示教速度 : Int
    _system_p_map->add("left_enable", "", 1);                   // 左垛启用状态 : Int
    _system_p_map->add("right_enable", "", 1);                  // 右垛启用状态 : Int
    _system_p_map->add("project", "", std::string("project_1"));    // 当前工程名称 : String
    _system_p_map->add("lifting_status", "", false);            // 外部轴状态
    vector<bool> sucker_enable = {true,false,false,false};
    _system_p_map->add("sucker_enable", "", sucker_enable);     // 吸盘分区使能
    _system_p_map->add("current_stacking", "", 1);              // 当前正在码的垛

    _root_map->add("system", "", _system_p_map);
    _pushPro = std::make_shared<Property<PropertyMap> >("system", "", this->_system_p_map);
    _pushPro->setUUID("1234-5678-9101-2345");
}

/**
 * @brief 推送前更新必要的变量
 */
void System::updateSystemMap() {
    /// 1. 更新机器人位姿/状态/速度等
    {
        if(g_RobotData.current_pose.size() == g_RobotData.current_joints.size() && g_RobotData.current_joints.size() == 6) {
            setSystemMap("robot_joints", g_RobotData.current_joints);
            setSystemMap("robot_tcp", g_RobotData.current_pose);
        }
        if(g_LiftingStatus == 2)
            setSystemMap("lifting_status", true);
        else
            setSystemMap("lifting_status", false);
        setSystemMap("robot_mode", g_RobotData.robot_model);
        setSystemMap("robot_status", g_RobotData.robot_status);
        setSystemMap("eStop_status", g_RobotData.rapid_signal);
        setSystemMap("robot_speed", g_RobotData.global_actual_speed);     // 机器人全局运行速度 : Int
        setSystemMap("robot_teachSpeed", g_RobotData.teach_actual_speed); // 机器人示教速度 : Int
        setSystemMap("duco_core_software", GlobalValue::core_version); // DucoCore软件版本号
        setSystemMap("pallect_software", GlobalValue::version);        // DucoPallect软件版本号
    }
    /// 2. 更新各种状态(系统状态/码垛状态/IO状态等)
    {
        int s_status = (int)g_Status.system_state_current;
        int l_status = (int)g_Status.left_state_current;
        int r_status = (int)g_Status.right_state_current;
        setSystemMap("system_status", s_status);   // 系统总体状态 : Int
        setSystemMap("left_status", l_status);     // 左垛状态 : Int
        setSystemMap("right_status", r_status);    // 右垛状态 : Int
        setSystemMap("sucker_status", g_Status.io_sucker_out);        // 吸盘状态(0/1) : Int
        setSystemMap("pick_status", g_Status.io_pick_in);             // 取料信号(0/1) : Int 左
        setSystemMap("right_pick_status", g_Status.io_pickRight_in);  // 取料信号(0/1) : Int 右
        setSystemMap("leftFull_status", g_Status.io_l_full_out);      // 左垛满垛信号(0/1) : Int
        setSystemMap("rightFull_status", g_Status.io_r_full_out);     // 右垛满垛信号(0/1) : Int
        setSystemMap("leftClear_status", g_Status.io_l_clear_in);     // 左垛清垛信号(0/1) : Int
        setSystemMap("rightClear_status", g_Status.io_r_clear_in);    // 右垛清垛信号(0/1) : Int
        setSystemMap("leftBoard_status", g_Status.io_l_arrive_in);    // 左垛板到位信号(0/1) : Int
        setSystemMap("rightBoard_status", g_Status.io_r_arrive_in);    // 右垛板到位信号(0/1) : Int
        //setSystemMap("safe_status", g_Status.io_r_arrive_in);    // 安全传感器连接状态(0/1) : Int
        setSystemMap("safe_left", g_Status.io_safe1_in);     // 左垛侵入信号(0/1) : Int
        setSystemMap("safe_right", g_Status.io_safe2_in);    // 右垛侵入信号(0/1) : Int
        setSystemMap("left_enable", g_Status.enable_left);   // 左垛启用状态 : Int
        setSystemMap("right_enable", g_Status.enable_right); // 右垛启用状态 : Int
        setSystemMap("io_inSuckerCheck", g_Status.io_inSuckerCheck);
        setSystemMap("sucker_enable", g_user_station_info.suckerEnable);
    }
    /// 3. 更新码垛各种计数器
    {
        setSystemMap("leftCur_layer", g_PalletCounter.leftCur_layer);  // 左垛当前层 : Int
        setSystemMap("left_layerSum", g_PalletCounter.left_layerSum);  // 左垛总共层 : Int
        setSystemMap("leftCur_count", g_PalletCounter.leftCur_count);  // 左垛当前箱 : Int
        setSystemMap("left_Boxcount", g_PalletCounter.left_Boxcount);  // 左垛总共箱 : Int
        setSystemMap("rightCur_layer", g_PalletCounter.rightCur_layer);  // 右垛当前层 : Int
        setSystemMap("right_layerSum", g_PalletCounter.right_layerSum);  // 右垛总共层 : Int
        setSystemMap("rightCur_count", g_PalletCounter.rightCur_count);  // 右垛当前箱 : Int
        setSystemMap("right_Boxcount", g_PalletCounter.right_Boxcount);  // 右垛总共箱 : Int
        setSystemMap("leftBox_sum", g_PalletCounter.leftBox_sum);        // 左垛累箱数 : Int
        setSystemMap("leftPallect_sum", g_PalletCounter.leftPallect_sum);// 左垛累垛数 : Int
        setSystemMap("leftAvg_beat", g_PalletCounter.leftAvg_beat);// 左垛平均节拍 : Int
        setSystemMap("leftAvg_time", g_PalletCounter.leftAvg_time);// 左垛平均耗时 : Int
        setSystemMap("rightBox_sum", g_PalletCounter.rightBox_sum);// 右垛累箱数 : Int
        setSystemMap("rightPallect_sum", g_PalletCounter.rightPallect_sum);// 右垛累垛数 : Int
        setSystemMap("rightAvg_beat", g_PalletCounter.rightAvg_beat);    // 右垛平均节拍 : Int
        setSystemMap("rightAvg_time", g_PalletCounter.rightAvg_time);    // 右垛平均耗时 : Int
        setSystemMap("history_box", g_PalletCounter.history_box);        // 历史箱数 : Int
        setSystemMap("history_pallect", g_PalletCounter.history_pallect);// 历史垛数 : Int
        setSystemMap("speed_box", g_PalletCounter.speed_box);            // 平均速度-箱 : Int
        setSystemMap("speed_pallect", g_PalletCounter.speed_pallect);    // 平均速度-垛 : Int
        setSystemMap("leftBox_time", g_PalletCounter.leftBox_time);        // 左垛所有箱子耗时
        setSystemMap("rightBox_time", g_PalletCounter.rightBox_time);      // 右垛所有箱子耗时
        setSystemMap("leftPallet_time", g_PalletCounter.leftPallet_time);  // 左垛所有垛（整垛）耗时
        setSystemMap("rightPallet_time", g_PalletCounter.rightPallet_time);// 右垛所有垛（整垛）耗时
        setSystemMap("currentLayer_box_l", g_PalletCounter.currentLayer_box_l);  // 左垛当前层的当前箱
        setSystemMap("currentLayer_box_r", g_PalletCounter.currentLayer_box_r);  // 右垛当前层的当前箱
    }
    /// 4. 5个实体按钮
    {
        setSystemMap("left_start_io_status", g_InputIo.inLeftStartStatus);
        setSystemMap("right_start_io_status", g_InputIo.inRightStartStatus);
        setSystemMap("pause_io_status", g_InputIo.inPauseStatus);
        setSystemMap("stop_io_status", g_InputIo.inStopStatus);
        setSystemMap("continue_io_status", g_InputIo.inContinueStatus);
    }
    setSystemMap("lifting_height", g_LigtingHeight);                // 升降台当前高度  : Int
    setSystemMap("system_model", (int)g_SystemModel);               // 系统模式(1配置/2运行) : Int
    setSystemMap("lifting_isLinkage", g_Status.lifting_isLinkage);  // 升降台是否联动
}

void System::startThread()
{
    _th = new std::thread(std::bind(&System::systemThreadFun, this));
}

std::shared_ptr<System> System::getInstance()
{
    if(_system) return _system;
    if(!_system) _system = std::make_shared<System>();
    return _system;
}

PropertyBase::Ptr System::findProperty(const string &name)
{
    if(name.empty()) return nullptr;
    vector<string> v_s = StringUtil::split(name, ".");
    return findProperty(this->_root_map, v_s);
}

PropertyBase::Ptr System::findProperty(std::shared_ptr<PropertyMap> pro, vector<string> &v_name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase>         f_pro = pro->findPropertyBase(v_name[0]);
    if(1 == v_name.size() && f_pro)
        return f_pro;
    else if(f_pro->getType().getTypeName() == "PropertyMap" && v_name.size() > 1)
    {
        v_name.erase(v_name.begin());
        return findProperty((static_pointer_cast<Property<PropertyMap>>(f_pro))->getPtr(), v_name);
    }
    else if(f_pro->getType().getTypeName() == "PropertyList" && v_name.size() > 1)
    {
        v_name.erase(v_name.begin());
        return findProperty((static_pointer_cast<Property<PropertyMap>>(f_pro))->getPtr(), v_name);
    }
    else
    {
        return nullptr;
    }

    return nullptr;
}

PropertyBase::Ptr System::findProperty(std::shared_ptr<PropertyList> pro, vector<string> &v_name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::shared_ptr<PropertyBase>         f_pro = pro->findPropertyBase(v_name[0]);
    if(1 == v_name.size() && f_pro)
        return f_pro;
    else if(f_pro->getType().getTypeName() == "PropertyMap" && v_name.size() > 1)
    {
        v_name.erase(v_name.begin());
        return findProperty((static_pointer_cast<Property<PropertyList>>(f_pro))->getPtr(), v_name);
    }
    else if(f_pro->getType().getTypeName() == "PropertyList" && v_name.size() > 1)
    {
        v_name.erase(v_name.begin());
        return findProperty((static_pointer_cast<Property<PropertyList>>(f_pro))->getPtr(), v_name);
    }
    else
    {
        return nullptr;
    }

    return nullptr;
}

PropertyBase::Ptr System::findPropertyByUUID(std::shared_ptr<PropertyMap> pro, const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(!pro) return nullptr;
    pro->lock();
    PropertyBase::Ptr  ptr   = nullptr;
    PropertyMap::Range range = pro->getProperties();
    for(auto it = range.first; it != range.second; ++it)
    {
        if((*it)->getUUID() == uuid)
        {
            ptr = (*it);
            pro->unlock();
            return ptr;
        }
        else if((*it)->getType().getTypeName() == "PropertyMap")
        {
            std::shared_ptr<Property<PropertyMap>> tmp = std::static_pointer_cast<Property<PropertyMap>>(*it);
            ptr                                        = findPropertyByUUID(tmp->getPtr(), uuid);
            if(ptr)
            {
                pro->unlock();
                return ptr;
            }
        }
        else if((*it)->getType().getTypeName() == "PropertyList")
        {
            std::shared_ptr<Property<PropertyList>> tmp = std::static_pointer_cast<Property<PropertyList>>(*it);
            ptr                                         = findPropertyByUUID(tmp->getPtr(), uuid);
            if(ptr)
            {
                pro->unlock();
                return ptr;
            }
        }
    }
    pro->unlock();
    return nullptr;
}

PropertyBase::Ptr System::findPropertyByUUID(std::shared_ptr<PropertyList> pro, const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(!pro) return nullptr;
    pro->lock();
    PropertyBase::Ptr   ptr   = nullptr;
    PropertyList::Range range = pro->getProperties();
    for(auto it = range.first; it != range.second; ++it)
    {
        if((*it)->getUUID() == uuid)
        {
            ptr = (*it);
            pro->unlock();
            return ptr;
        }
        else if((*it)->getType().getTypeName() == "PropertyMap")
        {
            std::shared_ptr<Property<PropertyMap>> tmp = std::static_pointer_cast<Property<PropertyMap>>(*it);
            ptr                                        = findPropertyByUUID(tmp->getPtr(), uuid);
            if(ptr)
            {
                pro->unlock();
                return ptr;
            }
        }
        else if((*it)->getType().getTypeName() == "PropertyList")
        {
            std::shared_ptr<Property<PropertyList>> tmp = std::static_pointer_cast<Property<PropertyList>>(*it);
            ptr                                         = findPropertyByUUID(tmp->getPtr(), uuid);
            if(ptr)
            {
                pro->unlock();
                return ptr;
            }
        }
    }
    pro->unlock();
    return nullptr;
}

PropertyBase::Ptr System::findPropertyByUUID(const string &uuid)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(uuid.empty()) return nullptr;
    return findPropertyByUUID(this->_root_map, uuid);
}

}    // namespace sapp
