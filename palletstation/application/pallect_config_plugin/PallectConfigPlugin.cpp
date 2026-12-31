#include "PallectConfigPlugin.h"
#include "Algorithm.h"
#include "PallectConfigTask.h"
#define DEBUG_INFO 0
#if OPENCV_USED
#include "opencv2/opencv.hpp"
#endif
#include "s/common/Core/Log.h"
#include "sapp/Global.h"
#include "sapp/file_operation_plugin/FileOperationPlugin.h"
#include "sapp/system/System.h"
#include "Project.h"
#include "ProjectTask.h"
#include "Globalization.h"
#include "InitConfigTask.h"
#include "PalletGlobalValue.h"
#include "FileUtil.h"
#include "PosePlanner.h"

#include <fstream>
#include <functional>
#include <iostream>
#include <istream>
#include <time.h>

using namespace s::common;
using namespace std;
using namespace s::device;
using namespace rc::compiler;

#define MKDIR_MODEL (S_IRWXU | S_IRWXG | S_IRWXO)
/// 机器人位姿/状态/速度等
extern sapp::RobotData g_RobotData;
/// 按钮
extern sapp::INPUT_IO  g_InputIo;


namespace sapp {

extern PalletCounter g_PalletCounter;    /// 码垛各种计数器
extern StatusInfo    g_Status;           /// 全局状态体现实例
extern double        g_LigtingHeight;    /// 升降台当前高度  : Int
extern SystemModel   g_SystemModel;
extern int           g_LiftingStatus;

extern void registerScriptFun(lua_State *l);
extern void registerScriptLib(lua_State *l);

PallectConfigPlugin::PallectConfigPlugin() : Plugin()
{
    _palletsParas  = std::make_shared<s::common::PropertyMap>();
    _rightPalletsParas = std::make_shared<s::common::PropertyMap>();
    _wayPointParas = std::make_shared<s::common::PropertyMap>();
    _pickWaitPoint = std::make_shared<s::common::PropertyMap>();
    _station_config = std::make_shared<InitConfigParams>();
    pthread_t pt;
    pthread_create(&pt, nullptr, cleanListenerMap, nullptr);
    readParamFile();
    // 加载启动配置文件
    load();
    // 加载工程文件
    loadProjectFiles();
    // 写入SystemMap
    System::getInstance()->setSystemMap("project", g_system_setting.currentProject);
}

PallectConfigPlugin::PallectConfigPlugin(const std::string &name) : Plugin(name)
{
    _palletsParas  = std::make_shared<s::common::PropertyMap>();
    _rightPalletsParas = std::make_shared<s::common::PropertyMap>();
    _wayPointParas = std::make_shared<s::common::PropertyMap>();
    _pickWaitPoint = std::make_shared<s::common::PropertyMap>();
    _station_config = std::make_shared<InitConfigParams>();
    pthread_t pt;
    pthread_create(&pt, nullptr, cleanListenerMap, nullptr);
    readParamFile();
    // 加载启动配置文件
    load();
    // 加载工程文件
    loadProjectFiles();
    // 写入SystemMap
    System::getInstance()->setSystemMap("project", g_system_setting.currentProject);
}

// RPC连接 上电上使能
int PallectConfigPlugin::init()
{
    if(g_Status.system_state_current > SystemState::INIT)
    {
        Log::info(USER_LOG, "[Pallet] The software is already initialized and does not need to be initialized again");
        return 0;
    }

    // 连接机器人
    if(nullptr != _robot_manager)
    {
        // 如果已连接 先断开
        _robot_manager->disconnect();
        usleep(100000);
        _robot_manager = nullptr;
    }

    if(nullptr == _robot_manager)
    {
        _robot_manager = make_shared<RobotManager>();
        _robot_manager->setStationInfo(_station_info);
        _robot_manager->subScribe(this);
        _palletMgt = make_shared<PalletInsManagement>();
        if(!_robot_manager->isConnected())
        {
            // 连接 上电 上使能
            if(0 != _robot_manager->connect())
                return -1;
            // 外部轴上使能
            if(PalletGlobalValue::s_eaxisConfig.use)
            {
                if(_robot_manager->enableEaxis(PalletGlobalValue::s_eaxisConfig.eaxisSchemeName) != 0)
                    return -1;
            }
        }
    }

    // 机器人信息
    {
        // 在线获取机器人型号
        _station_config->readRobotConfig(_robot_manager->getRobotType());
//        _station_config->readRobotConfig("gcr25-1800");
        PalletGlobalValue::s_robotInfo = _station_config->getRobotInfo();
    }

    // 初始化机器人的通用输出
    initRobotOutput();
    // 系统状态机
    PalletGlobalValue::s_system_status = std::make_shared<fsm::stack>();
    initSystemStatusMechanism();
    // set initial fsm state
    PalletGlobalValue::s_system_status->set(SystemState::INIT);
    /// 检查默认配置文件夹是否存在, TODO 自动增加默认配置文件
    checkDefaultConfigDir();
    if(nullptr != _robot_manager)
        _robot_manager->startThread();

    // 设置系统状态机为READY
    PalletGlobalValue::s_system_status->command(SystemState::REDY);
    Log::debug(USER_LOG, "[System] The initialization is successful and the standby state is entered");
    _isInitSuccessed = true;
    g_SystemModel    = SystemModel::RuningModel;

    // 不启动激光雷达报警
    enableSafetySensor(0, SAFETY_OFF);
    // 设置机器人全局速度和示教速度
    _robot_manager->setSpeed(g_RobotData.global_speed);
    _robot_manager->setTeachSpeed(g_RobotData.teach_speed);
    // 设置工具/工件坐标系
    vector<double> toolOffset;
    vector<double> payLoad;
    for(int i = 0; i < 6; i++)
    {
        toolOffset.push_back(g_sucker_info.tcpOffset[i]);
        // 配置界面RZ方向修正值
        if(i == 5)
            toolOffset[i] += _init_config.rzOffset;
        if(i == 0)
            payLoad.push_back(g_sucker_info.payLoad[i]);
        else if(i < 4)
            payLoad.push_back(g_sucker_info.payLoad[i] * 0.001);
    }

    _robot_manager->setTool(DEFAULT_TOOL_NAME, toolOffset, payLoad, {0, 0, 0, 0, 0, 0});
    _robot_manager->setWobj(DEFAULT_WOBJ_NAME, {0, 0, 0, 0, 0, 0});
    return 0;
}
/**
 * @brief 重置配置和初始化配置
 * @return
 */
int PallectConfigPlugin::load()
{
    // 根目录
    std::string root = System::getInstance()->getRootPath();
    // 1. 读取报错信息语言包
    {
        std::string path = root + "/globalization/" + _station_config->getStationProject().language + ".language";
        rapidjson::Document dom;
        // 判断文件是否存在
        if(0 == FileOperationPlugin::fileIsExist(path))
        {
            Globalization globalization;
            if(0 == readJsonFromFile(dom, path))
                globalization.fromDom(dom);
            else
                globalization.clearLanguageMap();
        }
    }
    // 2. 读取工站配置信息
    {
        _init_config = _station_config->getStationInitConfig();
        PalletGlobalValue::s_doubleLine = _init_config.doubleLine;
        _station_config->readStationInfo();
        _station_info = _station_config->getStationInfo();
        _station_info.lWobj[2] = -1 * _init_config.baseHeight;
        _station_info.rWobj[2] = -1 * _init_config.baseHeight;
        g_InputIo.inLeftStart  = _station_info.inPushButton.inLeftStart;
        g_InputIo.inRightStart = _station_info.inPushButton.inRightStart;
        g_InputIo.inPause      = _station_info.inPushButton.inPause;
        g_InputIo.inStop       = _station_info.inPushButton.inStop;
        g_InputIo.inContinue   = _station_info.inPushButton.inContinue;
    }
    // 3. 激光传感器配置
    {
        _station_config->readSafetySensorConfig();
        _laser_config = _station_config->getSafetySensorInfo();
        if(_laser_config.num > 0)
            _usedSafeCheck = true;
        else
            _usedSafeCheck = false;
    }
    // 4. 读取升降柱配置
    {
        if(_station_config->getStationInitConfig().liftingColumn > 1)
        {
            _station_config->readLiftingColumnConfig();
            PalletGlobalValue::s_eaxisConfig = _station_config->getEAxisInfo();
        }
        else
        {
            PalletGlobalValue::s_eaxisConfig.use = false;
        }
    }
    return 0;
}

PallectConfigPlugin::~PallectConfigPlugin()
{
    stopRunningThread();
    if(_robot_manager)
    {
        _robot_manager->disconnect();
        _robot_manager.reset();
    }
    _webServer.reset();
}

int PallectConfigPlugin::unload()
{
    stopRunningThread();
    save();
    if(_robot_manager)
    {
        _robot_manager->disconnect();
    }
    _webServer.reset();
    return 0;
}
/**
 * @brief 保存所有配置
 * @return
 */
int PallectConfigPlugin::save()
{
    /// 1. 保存工作站信息
    {
        saveStationToFile();
    }
    /// 2. 保存垛型配置参数
    {
        if(_palletsParas)
            savePalletToFile(1, _palletsParas);
        if(_rightPalletsParas)
            savePalletToFile(2, _rightPalletsParas);
    }
    /// 3. 保存过程统计数据和速度等
    {
        saveSystemMapToFile();
    }
    /// 4. 保存过渡点信息
    {
        saveWayPointToFile("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
        saveWayPointToFile("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
        saveWayPointToFile("leftPickWaitPoint", PalletGlobalValue::s_leftPickWaitPoints);
        saveWayPointToFile("rightPickWaitPoint", PalletGlobalValue::s_rightPickWaitPoints);
    }
    _configDirty = false;
    return 0;
}
/**
 * @brief 注册task
 * @return
 */
int PallectConfigPlugin::registerHandle()
{
    this->registerTask(std::make_shared<ImportStationConfig>());
    this->registerTask(std::make_shared<ExportStationConfig>());
    this->registerTask(std::make_shared<ResetSystemConfig>());
    this->registerTask(std::make_shared<ViewLogData>());
    this->registerTask(std::make_shared<ExportLogs>());
    this->registerTask(std::make_shared<SwitchModel>());
    this->registerTask(std::make_shared<SaveCurrentStart>());
    this->registerTask(std::make_shared<MoveToStart>());
    this->registerTask(std::make_shared<StopMove>());
    this->registerTask(std::make_shared<SetStationSpeed>());
    this->registerTask(std::make_shared<SetTeachSpeed>());
    this->registerTask(std::make_shared<SetTeachType>());
    this->registerTask(std::make_shared<TeachEnable>());
    this->registerTask(std::make_shared<TeachJoint>());
    this->registerTask(std::make_shared<TeachTcp>());
    this->registerTask(std::make_shared<MoveLeveling>());
    this->registerTask(std::make_shared<SaveCurrentWaitPick>());
    this->registerTask(std::make_shared<MoveToWaitPick>());
    this->registerTask(std::make_shared<SaveCurrentPick>());
    this->registerTask(std::make_shared<MoveToPick>());
    this->registerTask(std::make_shared<SetPickHeight>());
    this->registerTask(std::make_shared<SetWaitTime>());
    this->registerTask(std::make_shared<ManualPick>());
    this->registerTask(std::make_shared<ManualPut>());
    this->registerTask(std::make_shared<SetBoxL1>());
    this->registerTask(std::make_shared<SetBoxL2>());
    this->registerTask(std::make_shared<SetBoxH>());
    this->registerTask(std::make_shared<SetBoxW>());
    this->registerTask(std::make_shared<SetBoxDirection>());
    this->registerTask(std::make_shared<GetPallectConfig>());
    this->registerTask(std::make_shared<SetPalletConfig>());
    this->registerTask(std::make_shared<GetCurrentStackConfig>());
    this->registerTask(std::make_shared<SetStackEnable>());
    this->registerTask(std::make_shared<GetLiftingConfig>());
    this->registerTask(std::make_shared<SaveCurrentOverPoint>());
    this->registerTask(std::make_shared<MoveToOverPoint>());
    this->registerTask(std::make_shared<ManualMoveLifting>());
    this->registerTask(std::make_shared<GetSafeConfig>());
    this->registerTask(std::make_shared<ReachabilityDetect>());
    this->registerTask(std::make_shared<ReachabilityViewData>());
    this->registerTask(std::make_shared<ResetPassword>());
    this->registerTask(std::make_shared<InitPallectSystem>());
    this->registerTask(std::make_shared<ManualClearPallect>());
    this->registerTask(std::make_shared<ResetPallectCount>());
    this->registerTask(std::make_shared<StartPallectSystem>());
    this->registerTask(std::make_shared<StopPallect>());
    this->registerTask(std::make_shared<PausePallect>());
    this->registerTask(std::make_shared<ContinuePallect>());
    this->registerTask(std::make_shared<ViewErrorInfos>());
    this->registerTask(std::make_shared<RestRobot>());
    this->registerTask(std::make_shared<FinishReset>());
    this->registerTask(std::make_shared<ResetStation>());
    this->registerTask(std::make_shared<Shutdown>());
    this->registerTask(std::make_shared<MoveEaxisToPose>());
    this->registerTask(std::make_shared<GetLogSize>());
    this->registerTask(std::make_shared<SetWayPoint>());
    this->registerTask(std::make_shared<GetWayPoint>());
    this->registerTask(std::make_shared<SetConfig>());
    this->registerTask(std::make_shared<GetConfig>());
    this->registerTask(std::make_shared<ExitRestore>());
    this->registerTask(std::make_shared<AutoStackTask>());
    this->registerTask(std::make_shared<GetRootPath>());
    this->registerTask(std::make_shared<UseLiftingColumn>());
    this->registerTask(std::make_shared<ChangeLanguage>());
    this->registerTask(std::make_shared<AddProjectTask>());
    this->registerTask(std::make_shared<DeleteProjectTask>());
    this->registerTask(std::make_shared<RenameProjectTask>());
    this->registerTask(std::make_shared<SwitchProjectTask>());
    this->registerTask(std::make_shared<GetProjectListTask>());
    this->registerTask(std::make_shared<ExportProjectTask>());
    this->registerTask(std::make_shared<ImportProjectTask>());
    this->registerTask(std::make_shared<SetSuckerEnabled>());
    this->registerTask(std::make_shared<GetSuckerEnabled>());
    this->registerTask(std::make_shared<RemoteStartPallect>());
    this->registerTask(std::make_shared<SaveProjectTask>());
    this->registerTask(std::make_shared<EditProjectInfo>());
    this->registerTask(std::make_shared<CopyProject>());
    this->registerTask(std::make_shared<RemoteControlTask>());
    this->registerTask(std::make_shared<AddConfigTask>());
    this->registerTask(std::make_shared<DeleteConfigTask>());
    this->registerTask(std::make_shared<RenameConfigTask>());
    this->registerTask(std::make_shared<SwitchConfigTask>());
    this->registerTask(std::make_shared<GetStationConfigListTask>());
    this->registerTask(std::make_shared<GetPickWaitPoints>());
    this->registerTask(std::make_shared<SelectPalletSize>());
    this->registerTask(std::make_shared<SetTagEnable>());
    this->registerTask(std::make_shared<SetProductType>());
    this->registerTask(std::make_shared<GetPickPoints>());
    this->registerTask(std::make_shared<GetBoxConfig>());
    this->registerTask(std::make_shared<SetAutoLiftHeight>());
    this->registerTask(std::make_shared<SetStationConfig>());
    this->registerTask(std::make_shared<GetStationConfig>());
    this->registerTask(std::make_shared<GetPalletSize>());
    this->registerTask(std::make_shared<ResetStationConfigTask>());
    this->registerTask(std::make_shared<GetGripperConfigTask>());
    this->registerTask(std::make_shared<GetAutoStrackConfigTask>());
    this->registerTask(std::make_shared<GetCustomPalletSizeTask>());
    this->registerTask(std::make_shared<SetScaleOutRatio>());
    return 0;
}

/**
 * @brief 接收到机器人状态信息
 * @param robotStatus
 */
void PallectConfigPlugin::onRobotStatute(std::vector<int8_t> robotStatus)
{
    if(robotStatus.size() < 4) { return; }
    if(SystemState::INIT == g_Status.system_state_current) { return; }
    bool isError = false;
    // 0:机器人状态    -- 0机器人启动,1机器人初始化,2机器人登出，暂未使用,3机器人登陆，暂未使用,4机器人下电,5机器人下使能,6机器人上使能,7机器人更新
    // 1:程序状态      -- 0程序停止,1程序正在停止中,2程序正在运行,3程序已经暂停,4程序暂停中,5手动示教任务执行中
    // 2:安全控制器状态 --
    // 0初始化,2等待,3配置模式,4下电状态,5正常运行模式,6恢复模式,7STOP2,8STOP1,9STOP0,10模型配置状态,12缩减模式状态,13引导,14致命错误状态,15更新状态
    // 3:操作模式      -- 0手动,1自动,2远程
    if(8 == robotStatus[2] || 9 == robotStatus[2])
    {
        // 安全控制器状态: STOP2或者STOP1或者STOP0
        if(ConfigModel == g_SystemModel)
        {
            Log::debug(USER_LOG, "[Robot] current is ConfigModel not goto ERROR status");
            return;
        }
        else
        {
            isError = true;
            if(SystemState::ERROR != g_Status.system_state_current && SystemState::Reset != g_Status.system_state_current)
            {
                Log::error(USER_LOG,  "{} {}. {}", Globalization("[Robot]"), Globalization("Robot safety stop signal trigger"),
                           Globalization("Please enable the robot"));
                Log::debug(USER_LOG, "[Robot] recv states ({},{},{},{})", robotStatus[0], robotStatus[1], robotStatus[2], robotStatus[3]);
            }
        }
    }
    if(7 == robotStatus[2])
    {
        // 安全控制器状态: STOP2
        if(ConfigModel == g_SystemModel)
        {
            Log::debug(USER_LOG, "[Robot] current is ConfigModel not goto ERROR status");
            return;
        }
        else
        {
            isError = true;
            if(SystemState::Runing == g_Status.system_state_current)
            {
                if(_usedSafeCheck)
                    Log::error(USER_LOG, "{} {}", Globalization("[Safety]"), Globalization("The safety stop signal was triggered, and there were obstacles in the work area"));
                else
                    Log::error(USER_LOG, "{} {}. {}", Globalization("[Robot]"), Globalization("The safety stop signal was triggered"), Globalization("Please check the station"));

                Log::debug(USER_LOG, "[Robot]recv states ({},{},{},{})", robotStatus[0], robotStatus[1], robotStatus[2], robotStatus[3]);
            }
        }
    }

    // 0:机器人状态 1:程序状态 2:安全控制器状态 3:操作模式
    if(4 == robotStatus[0] && 8 == robotStatus[2])
    {    // Stop1
        if(ConfigModel == g_SystemModel)
        {
            // Log::debug(USER_LOG, "[Robot]current is ConfigModel not goto ERROR status");
            return;
        }
        else
        {
            isError = true;
            if(SystemState::ERROR != g_Status.system_state_current && SystemState::Reset != g_Status.system_state_current)
            {
                Log::error(USER_LOG, "{} {}. {}",Globalization("[Robot]"),Globalization("The safety stop signal was triggered"),
                           Globalization("Please check the station"));
                Log::debug(USER_LOG, "[Robot]recv states ({},{},{},{})", robotStatus[0], robotStatus[1], robotStatus[2], robotStatus[3]);
            }
        }
    }

    if(robotStatus[0] == 4 || robotStatus[0] == 5)
    {
        // 机器人未上电或未使能
        if(ConfigModel == g_SystemModel)
        {
            // Log::debug(USER_LOG, "[Robot]current is ConfigModel not goto ERROR status");
            return;
        }
        else
        {
            isError = true;
            if(SystemState::ERROR != g_Status.system_state_current && SystemState::Reset != g_Status.system_state_current)
            {
                PalletGlobalValue::s_system_status->command(SystemState::ERROR);
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Please enable the robot"));
            }
        }
    }

    static int count = 0;
    // 检测到机器人程序暂停
    if(3 == robotStatus[1])
    {
        if(SystemState::Runing == g_Status.system_state_current)
            count++;

        if(count > 5 && !isError && SystemState::Runing == g_Status.system_state_current)
        {
            PalletGlobalValue::s_system_status->command(SystemState::Pause);
            g_Status.system_state_current = SystemState::Pause;
            count = 0;
            if(_palletMgt != nullptr && !_palletMgt->getOneLoopFin())
                _palletMgt->pause();

            Log::info(USER_LOG, "[Pallet] Robot status switched to paused");
        }

        if(count > 1000)
            count = 10;
    }
    else
    {
        count = 0;
    }
}

/**
 * @brief 机器人错误信息
 * @param errorStr
 */
void PallectConfigPlugin::onRobotError(const string &errorStr)
{
    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), errorStr);
    if(ConfigModel == g_SystemModel)
    {
        Log::debug(USER_LOG, "[Robot]current is ConfigModel not goto ERROR status");
        return;
    }
    Log::info(USER_LOG, "[System]onRobotError Set status to ERROR");
    if(PalletGlobalValue::s_system_status)
    {
        if(g_Status.system_state_current != SystemState::ERROR) { PalletGlobalValue::s_system_status->command(SystemState::ERROR); }
    }
    runningToError();
}

/**
 * @brief 接收机器人io信号
 * @param io_status
 */
void PallectConfigPlugin::onRobotIoStatus(const StatusInfo &io_status)
{
    static int left_clear_count = 0;
    static int right_clear_count = 0;
    static bool left_clear_latched = false;
    static bool right_clear_latched = false;
    g_Status.io_sucker_out = io_status.io_sucker_out;    // IO状态-吸盘out
    if(PalletGlobalValue::s_simulation)
    {
        g_Status.io_l_arrive_in = 1;    // IO状态-垛板到位in 左
        g_Status.io_r_arrive_in = 1;    // IO状态-垛板到位in 右
    }
    else
    {
        g_Status.io_l_arrive_in = io_status.io_l_arrive_in;    // IO状态-垛板到位in 左
        g_Status.io_r_arrive_in = io_status.io_r_arrive_in;    // IO状态-垛板到位in 右
    }

    g_Status.io_l_full_out    = io_status.io_l_full_out;       // IO状态-满垛out 左
    g_Status.io_r_full_out    = io_status.io_r_full_out;       // IO状态-满垛out 右
    g_Status.io_pick_in       = io_status.io_pick_in;          // IO状态-取料信号(0/1)in 左
    g_Status.io_pickRight_in  = io_status.io_pickRight_in;     // IO状态-取料信号(0/1)in 右
    g_Status.io_inSuckerCheck = io_status.io_inSuckerCheck;    // 吸盘真空检测信号

    if(_init_config.clearPalletSignal == 1)
    {
        // 清垛按钮为边沿触发：信号保持高电平时只触发一次
        if(io_status.io_l_clear_in == 1)
            left_clear_count++;
        else
        {
            left_clear_count = 0;
            left_clear_latched = false;
        }

        if(io_status.io_r_clear_in == 1)
            right_clear_count++;
        else
        {
            right_clear_count = 0;
            right_clear_latched = false;
        }

        if(left_clear_count > 3 && !left_clear_latched)
        {
            g_Status.io_l_clear_in = 1;  // IO状态-清垛in 左
            left_clear_latched = true;
            left_clear_count = 0;
        }
        else
        {
            g_Status.io_l_clear_in = 0;
        }

        if(right_clear_count > 3 && !right_clear_latched)
        {
            g_Status.io_r_clear_in = 1;  // IO状态-清垛in 右
            right_clear_latched = true;
            right_clear_count = 0;
        }
        else
        {
            g_Status.io_r_clear_in = 0;
        }
    }
    else
    {
        g_Status.io_l_clear_in = 0;
        g_Status.io_r_clear_in = 0;
        left_clear_count = 0;
        right_clear_count = 0;
        left_clear_latched = false;
        right_clear_latched = false;
    }

    /// 左垛垛板不到位
    if(0 == g_Status.io_l_arrive_in && 1 == PalletGlobalValue::s_startPalletType)
    {
        if(SystemState::Runing == g_Status.system_state_current && SignalState::Running == g_Status.left_state_current)
        {
            Log::error(USER_LOG, "{} {}", "[IO]", Globalization("The left stacking plate is not in place"));
            if(PalletGlobalValue::s_system_status) { PalletGlobalValue::s_system_status->command(SystemState::ERROR); }
            runningToError();
        }
    }
    /// 右垛垛板不到位
    if(0 == g_Status.io_r_arrive_in && 2 == PalletGlobalValue::s_startPalletType)
    {
        if(SystemState::Runing == g_Status.system_state_current && SignalState::Running == g_Status.right_state_current)
        {
            Log::error(USER_LOG, "{} {}", "[IO]", Globalization("The right stacking plate is not in place"));
            if(PalletGlobalValue::s_system_status) { PalletGlobalValue::s_system_status->command(SystemState::ERROR); }
            runningToError();
        }
    }

    if(!PalletGlobalValue::s_simulation)
    {
        /// 检测运行时吸盘真空检测信号：吸盘输出开启后持续一段时间无真空才报错，避免刚开启时误报
        static int vacuum_low_count = 0;
        if(g_Status.io_inSuckerCheck.size() > 0)
        {
            const bool running = (SystemState::Runing == g_Status.system_state_current)
                                 && (SignalState::Running == g_Status.right_state_current
                                     || SignalState::Running == g_Status.left_state_current);
            if(running && g_Status.io_sucker_out == 1)
            {
                if(!suckersVacuumState())
                {
                    vacuum_low_count++;
                    if(vacuum_low_count >= 50)
                    {
                        vacuum_low_count = 0;
                        Log::error(USER_LOG, "{} {}", "[IO]", Globalization("Sucker vacuum signal is low"));
                        if(PalletGlobalValue::s_system_status)
                            PalletGlobalValue::s_system_status->command(SystemState::ERROR);
                        runningToError();
                    }
                }
                else
                {
                    vacuum_low_count = 0;
                }
            }
            else
            {
                vacuum_low_count = 0;
            }
        }
    }

    /// 清垛信号暂不启用
    if(1 == g_Status.io_l_clear_in && g_Status.left_state_current != SignalState::Running)
    {
        Log::info(USER_LOG, "[Pallet] The left stack cleaning signal is triggered, and the left stack will be cleaned");
        manualClearPallet(1);
    }

    if(1 == g_Status.io_r_clear_in && g_Status.right_state_current != SignalState::Running)
    {
        Log::info(USER_LOG, "[Pallet] The right stack cleaning signal is triggered, and the left stack will be cleaned");
        manualClearPallet(2);
    }
}

/**
 * @brief 接收5个实体按钮的信号
 * @param io_status
 */
void PallectConfigPlugin::onRobotInputIoStatus(const INPUT_IO &io_status)
{
    // 左垛开始信号
    if(1 == io_status.inLeftStartStatus)
    {
        Log::info(USER_LOG, "[IO] The left stack start signal is triggered");
        // 运行模式才允许
        if(ConfigModel != g_SystemModel)
        {
            // REDY状态才允许
            if(SystemState::REDY == g_Status.system_state_current)
            {
                // 不满垛状态才允许
                if(SignalState::Full != g_Status.left_state_current)
                {
                    startPallet(1);
                }
                else
                {
                    Log::info(USER_LOG, "[IO] The left stack is currently full and cannot be started from the left stack");
                }
            }
            else
            {
                Log::info(USER_LOG, "[IO] The system is not currently in standby mode and cannot be started from the left stack");
            }
        }
        else
        {
            Log::info(USER_LOG, "[IO] It is currently in configuration mode and cannot start from the left stack");
        }

        return;
    }
    // 右垛开始信号
    if(1 == io_status.inRightStartStatus)
    {
        Log::info(USER_LOG, "[IO] The right stack start signal is detected");
        // 运行模式才允许
        if(ConfigModel != g_SystemModel)
        {
            // REDY状态才允许
            if(SystemState::REDY == g_Status.system_state_current)
            {
                // 不满垛状态才允许
                if(SignalState::Full != g_Status.right_state_current)
                {
                    startPallet(2);
                }
                else
                {
                    Log::info(USER_LOG, "[IO] The right stack is currently full and cannot be started from the right stack");
                }
            }
            else
            {
                Log::info(USER_LOG, "[IO] The system is not currently in standby mode and cannot be started from the right stack");
            }
        }
        else
        {
            Log::info(USER_LOG, "[IO] It is currently in configuration mode and cannot be started from the right stack");
        }

        return;
    }
    // 继续运行
    if(1 == io_status.inContinueStatus)
    {
        if(ConfigModel != g_SystemModel)
        {
            if(SystemState::Pause == g_Status.system_state_current)
            {
                Log::info(USER_LOG, "[IO] The continue signal is triggered");
                continuePallet();
            }
            else
            {
                Log::info(USER_LOG, "[IO] The system is not currently in standby and does not need to continue");
            }
        }
        else
        {
            Log::info(USER_LOG, "[IO] It is currently in configuration mode and cannot be continued");
        }

        return;
    }
    if(1 == io_status.inStopStatus)
    {
        if(ConfigModel != g_SystemModel)
        {
            if(SystemState::Runing == g_Status.system_state_current || SystemState::Pause == g_Status.system_state_current)
            {
                Log::info(USER_LOG, "[IO] The stop signal is triggered");
                stopPallet();
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] The system is not currently in motion or paused, and does not need to be stopped");
            }
        }
        else
        {
            Log::info(USER_LOG, "[Pallet] It is currently in configuration mode and cannot be stopped");
        }

        return;
    }
    if(1 == io_status.inPauseStatus)
    {
        if(ConfigModel != g_SystemModel)
        {
            if(SystemState::Runing == g_Status.system_state_current)
            {
                Log::info(USER_LOG, "[Pallet] The pause signal is triggered");
                pausePallet();
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] The system is not currently in motion and does not need to be paused");
            }
        }
        else
        {
            Log::info(USER_LOG, "[Pallet] It is currently in configuration mode and cannot be paused");
        }

        return;
    }
}

/**
 * @brief PallectConfigPlugin::onEaxisInfo
 * @param height
 * @param status
 */
void PallectConfigPlugin::onEaxisInfo(double height, int status)
{
    g_LigtingHeight = height;
    g_LiftingStatus = status;
    if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus != 2 && g_Status.system_state_current > SystemState::INIT && g_Status.system_state_current != SystemState::ERROR)
    {
        if(PalletGlobalValue::s_system_status)
            PalletGlobalValue::s_system_status->command(SystemState::ERROR);
        if(_palletMgt)
            _palletMgt->pause();
        Log::error(USER_LOG, "{} {}", Globalization("[Pallect]"), Globalization("Please enable the lifting column"));
    }
}

/**
 * @brief 机器人状态s RobotStatusList
 * @param status
 */
void PallectConfigPlugin::onRobotStatus(bool collstatus)
{
    _collStatus = collstatus;
    if(SystemState::Runing == g_Status.system_state_current)
    {
        if(_collStatus)
        {
            pausePallet();
            Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Robot collision detected"));
        }
    }
}

/**
 * @brief 保存工作站信息
 */
void PallectConfigPlugin::saveStationToFile()
{
    // 检查工程是否存在
    std::string saveDir = System::getInstance()->getCurrentProjectPath();
    if(0 != access(saveDir.c_str(), F_OK))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[Pallect]"), Globalization("Project does not exist"), g_system_setting.currentProject);
        return;
    }

    string save_path = saveDir + "/station.json";
//    if(0 == FileOperationPlugin::fileIsExist(save_path))
//    {
//        std::string cmd = "rm " + save_path;
//        system(cmd.c_str());
//    }

    // 保存
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<UserStationInfo>> station = std::make_shared<Property<UserStationInfo>>("userStation", "", g_user_station_info);
    ValueFactory::getValueTypeParse("UserStationInfo")->propertyToDom(station, writer);
    writer.EndObject();

    if(!writeFileAtomic(save_path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), "station.json");
        return;
    }
    Log::debug(USER_LOG, "[PallectConfigPlugin] save userStation saveToFile:{} end", save_path);
}
/**
 * @brief 保存垛型信息
 */
void PallectConfigPlugin::savePalletToFile(int leftOrRight, s::common::PropertyMap::Ptr param)
{
    // 检查保存的文件夹是否存在，不存在则创建
    std::string saveDir = System::getInstance()->getCurrentProjectPath();
    if(0 != access(saveDir.c_str(), F_OK))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[Pallect]"), Globalization("Project does not exist"), g_system_setting.currentProject);
        return;
    }

    string save_path = saveDir;
    if(leftOrRight == 1)
        save_path += "/palletTypeInfo.json";
    else
        save_path += "/rightPalletTypeInfo.json";

    // 保存
    rapidjson::StringBuffer                    buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<PropertyMap>> station = std::make_shared<Property<PropertyMap>>("palletTypeInfo", "", param);
    ValueFactory::getValueTypeParse("PropertyMap")->propertyToDom(station, writer);
    writer.EndObject();
    //写到文件
    if(!writeFileAtomic(save_path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), "palletTypeInfo.json");
        return;
    }
    Log::debug(USER_LOG, "[PallectConfigPlugin] save palletTypeInfo saveToFile:{} end.", save_path);
}

/**
 * @brief 保存系统信息
 */
void PallectConfigPlugin::saveSystemMapToFile()
{
    // 检查保存的文件夹是否存在，不存在则创建
    std::string saveDir = System::getInstance()->getCurrentProjectPath();
    if(0 != access(saveDir.c_str(), F_OK))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[Pallect]"), Globalization("Project does not exist"), g_system_setting.currentProject);
        return;
    }

    string save_path = saveDir + "/systemInfo.json";
    // 保存
    rapidjson::StringBuffer                    buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<PropertyMap>> sys_map =
        std::make_shared<Property<PropertyMap>>("systemInfo", "", System::getInstance()->getMap("system"));
    ValueFactory::getValueTypeParse("PropertyMap")->propertyToDom(sys_map, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(save_path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), "systemInfo.json");
        return;
    }
    Log::debug(USER_LOG, "[PallectConfigPlugin] save systemInfo saveToFile:{} end.", save_path);
}

/**
 * @brief 保存过渡点信息到文件
 */
void PallectConfigPlugin::saveWayPointToFile(const std::string &name, const WayPointInfo & wayPoint)
{
    // 检查保存的文件夹是否存在，不存在则创建
    std::string saveDir = System::getInstance()->getCurrentProjectPath();
    if(0 != access(saveDir.c_str(), F_OK))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[Pallect]"), Globalization("Project does not exist"), g_system_setting.currentProject);
        return;
    }

    // 保存
    string save_path = saveDir + "/" + name + ".json";
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<WayPointInfo>> filePtr = std::make_shared<Property<WayPointInfo>>(name, "", wayPoint);
    ValueFactory::getValueTypeParse("WayPointInfo")->propertyToDom(filePtr, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(save_path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), name + ".json");
        return;
    }
    Log::debug(USER_LOG, "[PallectConfigPlugin] save WayPointInfo saveToFile:{} end.", save_path);
}

/**
 * @brief 程序未点击启动前设置一些默认状态
 */
void PallectConfigPlugin::setDefaultState()
{
    g_Status.system_state_current = SystemState::INIT;
    g_SystemModel                 = SystemModel::ConfigModel;
    System::getInstance()->startThread();    // 开始向上连续传输数据
}

/**
 * @brief 读取系统变量
 */
void PallectConfigPlugin::loadSystemMap(std::shared_ptr<s::common::PropertyMap> pmap)
{
    if(!pmap)
        return;
    auto safeInt = [&pmap](const char* key, int fallback) -> int {
        if(!pmap->has(key)) return fallback;
        try { return pmap->get<int>(key); } catch(...) { return fallback; }
    };
    auto safeDouble = [&pmap](const char* key, double fallback) -> double {
        if(!pmap->has(key)) return fallback;
        try { return pmap->get<double>(key); } catch(...) { return fallback; }
    };
    try
    {
    /// 1. g_PalletCounter; /// 码垛各种计数器
    {
        g_PalletCounter.leftCur_layer    = safeInt("leftCur_layer", 1);       // 左垛当前层 : Int
        g_PalletCounter.left_layerSum    = safeInt("left_layerSum", 0);       // 左垛总共层 : Int
        g_PalletCounter.leftCur_count    = safeInt("leftCur_count", 0);       // 左垛当前箱(相对于总共箱) : Int
        g_PalletCounter.left_Boxcount    = safeInt("left_Boxcount", 0);       // 左垛总共箱 : Int
        g_PalletCounter.rightCur_layer   = safeInt("rightCur_layer", 1);      // 右垛当前层 : Int
        g_PalletCounter.right_layerSum   = safeInt("right_layerSum", 0);      // 右垛总共层 : Int
        g_PalletCounter.rightCur_count   = safeInt("rightCur_count", 0);      // 右垛当前箱(相对于总共箱) : Int
        g_PalletCounter.right_Boxcount   = safeInt("right_Boxcount", 0);      // 右垛总共箱 : Int
        g_PalletCounter.leftBox_sum      = safeInt("leftBox_sum", 0);         // 左垛累箱数 : Int
        g_PalletCounter.leftPallect_sum  = safeInt("leftPallect_sum", 0);     // 左垛累垛数 : Int
        g_PalletCounter.leftAvg_beat     = safeInt("leftAvg_beat", 0);        // 左垛平均节拍 : Int
        g_PalletCounter.leftAvg_time     = safeInt("leftAvg_time", 0);        // 左垛平均耗时 : Int
        g_PalletCounter.rightBox_sum     = safeInt("rightBox_sum", 0);        // 右垛累箱数 : Int
        g_PalletCounter.rightPallect_sum = safeInt("rightPallect_sum", 0);    // 右垛累垛数 : Int
        g_PalletCounter.rightAvg_beat    = safeInt("rightAvg_beat", 0);       // 右垛平均节拍 : Int
        g_PalletCounter.rightAvg_time    = safeInt("rightAvg_time", 0);       // 右垛平均耗时 : Int
        g_PalletCounter.history_box      = safeInt("history_box", 0);         // 历史箱数 : Int
        g_PalletCounter.history_pallect  = safeInt("history_pallect", 0);     // 历史垛数 : Int
        g_PalletCounter.speed_box        = safeInt("speed_box", 0);           // 平均速度-箱 : Int
        g_PalletCounter.speed_pallect    = safeInt("speed_pallect", 0);       // 平均速度-垛 : Int

        g_PalletCounter.leftBox_time     = safeDouble("leftBox_time", 0.0);        // 左垛所有箱子耗时
        g_PalletCounter.leftPallet_time  = safeDouble("leftPallet_time", 0.0);     // 左垛所有垛（整垛）耗时
        g_PalletCounter.rightBox_time    = safeDouble("rightBox_time", 0.0);       // 右垛所有箱子耗时
        g_PalletCounter.rightPallet_time = safeDouble("rightPallet_time", 0.0);    // 右垛所有垛（整垛）耗时

        g_PalletCounter.currentLayer_box_l = safeInt("currentLayer_box_l", 0);    // 左垛当前层的当前箱
        g_PalletCounter.currentLayer_box_r = safeInt("currentLayer_box_r", 0);    // 右垛当前层的当前箱
        if(pmap->has("box_index")) { _box_index = safeInt("box_index", 0); }
        else
        {
            _box_index = 0;
        }

        if(g_PalletCounter.leftAvg_beat < 0)
            g_PalletCounter.leftAvg_beat = 0;

        if(g_PalletCounter.rightAvg_beat < 0)
            g_PalletCounter.rightAvg_beat = 0;
    }
    /// 2. g_Status;        /// 全局状态体现实例
    {
        /// 其他状态直接动态获取不用文件
        g_Status.enable_left  = safeInt("left_enable", 1);     // 左垛启用状态
        g_Status.enable_right = safeInt("right_enable", 1);    // 右垛启用状态
        if(pmap->has("lifting_isLinkage"))
        {
            g_Status.lifting_isLinkage = pmap->get<bool>("lifting_isLinkage");    // 升降台是否联动
        }
        else
        {
            g_Status.lifting_isLinkage = false;
        }
        std::string password = DEF_PASSWORD;
        if(pmap->has("password"))
        {
            password = pmap->get<std::string>("password");    // password
            System::getInstance()->setSystemMap("password", password);
        }
        if(pmap->has("left_status"))
        {
            int left_state = pmap->get<int>("left_status");
            if(SignalState::Full == left_state) { g_Status.left_state_current = SignalState::Full; }
            else
            {
                g_Status.left_state_current = SignalState::Ready;
            }
        }
        else
        {
            g_Status.left_state_current = SignalState::Ready;
        }
        if(!PalletGlobalValue::s_left_status)
        {
            PalletGlobalValue::s_left_status = std::make_shared<fsm::stack>();    // 左垛状态机
            initLeftStatusMechanism();
        }

        PalletGlobalValue::s_left_status->set(g_Status.left_state_current);

        if(pmap->has("right_status"))
        {
            int left_state = pmap->get<int>("right_status");
            if(SignalState::Full == left_state) { g_Status.right_state_current = SignalState::Full; }
            else
            {
                g_Status.right_state_current = SignalState::Ready;
            }
        }
        else
        {
            g_Status.right_state_current = SignalState::Ready;
        }
        if(!PalletGlobalValue::s_right_status)
        {
            PalletGlobalValue::s_right_status = std::make_shared<fsm::stack>();    // 右垛状态机
            initRightStatusMechanism();
        }

        PalletGlobalValue::s_right_status->set(g_Status.right_state_current);
    }
    /// 3. g_RobotData;     /// 机器人速度
    {
        g_RobotData.global_speed = safeInt("robot_speed", 100);    // 全局速度
        g_RobotData.teach_speed = safeInt("robot_teachSpeed", 100);    // 示教速度
        // 为了兼容之前的文件系统
        if(pmap->has("start_tcp"))
        {
            std::vector<double> start_tcp  = pmap->get<std::vector<double>>("start_tcp");
            System::getInstance()->setSystemMap("start_tcp", start_tcp);              // 初始tcp
        }

        if(pmap->has("start_joint"))
        {
            std::vector<double> start_joint    = pmap->get<std::vector<double>>("start_joint");
            System::getInstance()->setSystemMap("start_joint", start_joint);          // 初始关节角
        }

        if(pmap->has("pickWait_tcp"))
        {
            std::vector<double> pickWait_tcp   = pmap->get<std::vector<double>>("pickWait_tcp");
            System::getInstance()->setSystemMap("pickWait_tcp", pickWait_tcp);        // 当前取料等待点tcp
        }

        if(pmap->has("pickWait_joint"))
        {
            std::vector<double> pickWait_joint = pmap->get<std::vector<double>>("pickWait_joint");
            System::getInstance()->setSystemMap("pickWait_joint", pickWait_joint);    // 当前取料等待点关节角
        }

        if(pmap->has("pick_tcp"))
        {
            std::vector<double> pick_tcp       = pmap->get<std::vector<double>>("pick_tcp");
            System::getInstance()->setSystemMap("pick_tcp", pick_tcp);                // 当前取料点tcp
        }

        if(pmap->has("pick_joint"))
        {
            std::vector<double> pick_joint     = pmap->get<std::vector<double>>("pick_joint");
            System::getInstance()->setSystemMap("pick_joint", pick_joint);            // 当前取料点关节角
        }

        if(pmap->has("box_config"))
        {
            BoxConfig box_config = pmap->get<BoxConfig>("box_config");
            System::getInstance()->setSystemMap("box_config", box_config);            // 箱体参数
        }

        if(pmap->has("pickUpHeight"))
        {
            int pickUp_height = pmap->get<int>("pickUpHeight");
            System::getInstance()->setSystemMap("pickUpHeight", pickUp_height);
        }

        if(pmap->has("pickDelayTime"))
        {
            int pick_delay_time = pmap->get<int>("pickDelayTime");
            System::getInstance()->setSystemMap("pickDelayTime", pick_delay_time);
        }

        System::getInstance()->setSystemMap("start_tcp", g_user_station_info.startTCP);      // 初始tcp
        System::getInstance()->setSystemMap("start_joint", g_user_station_info.startJoint);  // 初始关节角
    }
    /// 4. 排序列表
    {
        if(pmap->has("sort_box_uuid_a_l") && pmap->has("sort_box_uuid_a_r"))
        {
            _sortBoxUUID_A_l = pmap->get<std::vector<std::string>>("sort_box_uuid_a_l");
            System::getInstance()->setSystemMap("sort_box_uuid_a_l", _sortBoxUUID_A_l);
            _sortBoxUUID_A_r = pmap->get<std::vector<std::string>>("sort_box_uuid_a_r");
            System::getInstance()->setSystemMap("sort_box_uuid_a_r", _sortBoxUUID_A_r);
        }
        if(pmap->has("sort_box_uuid_b_l") && pmap->has("sort_box_uuid_b_r"))
        {
            _sortBoxUUID_B_l = pmap->get<std::vector<std::string>>("sort_box_uuid_b_l");
            System::getInstance()->setSystemMap("sort_box_uuid_b_l", _sortBoxUUID_B_l);
            _sortBoxUUID_B_r = pmap->get<std::vector<std::string>>("sort_box_uuid_b_r");
            System::getInstance()->setSystemMap("sort_box_uuid_b_r", _sortBoxUUID_B_r);
        }
    }
    }
    catch(const std::exception& e)
    {
        Log::error(USER_LOG, "[Load] loadSystemMap exception: {}", e.what());
    }
    catch(...)
    {
        Log::error(USER_LOG, "[Load] loadSystemMap unknown exception");
    }

    Log::debug(USER_LOG, "[Load] loadSystemMap end");
}

/**
 * @brief 检查默认配置文件夹是否存在
 */
void PallectConfigPlugin::checkDefaultConfigDir()
{
    std::string defDir   = System::getInstance()->getProjectPath() + "/template";
    if(0 != access(defDir.c_str(), F_OK))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Folder does not exist"), "template");
        return;
    }
}

/**
 * @brief 重置配置参数
 */
void PallectConfigPlugin::resetPallectStationConfig()
{
    Log::debug(USER_LOG, "[PallectConfigPlugin] will reset workingstation config");
    /// 先检查默认配置文件夹是否存在
    checkDefaultConfigDir();
    /// 将默认配置文件夹拷贝一份并命名为配置文件夹, 删除原有配置文件夹
    std::string cnfDir   = System::getInstance()->getCurrentProjectPath();        // 配置文件夹名
    std::string defDir   = System::getInstance()->getProjectPath() + "/template";    // 默认配置文件夹名
    if(0 == access(cnfDir.c_str(), F_OK))
    {
        if(!removePathRecursive(cnfDir))
            Log::warn(USER_LOG, "[Pallet] Failed to remove old project directory:{}", cnfDir);
    }

    Project::getInstance()->addProject(System::getInstance()->getCurrentProject(), "default");
    loadProjectFiles();
    Log::info(USER_LOG, "[PallectConfigPlugin] reset workingstation config end.");
}

/**
 * @brief 将rapidjson格式写入文件
 * @param jsonDoc
 * @param path
 * @return
 */
int PallectConfigPlugin::writeJsonToFile(rapidjson::Document &jsonDoc, const string &path)
{
    rapidjson::StringBuffer                          buffer;
    rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);
    jsonDoc.Accept(writer);

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("Failed to save file"), path);
        return -1;
    }

    return 0;
}

/**
 * @brief 从文件读取json到rapidjson类
 * @param dom
 * @param path
 * @return
 */
int PallectConfigPlugin::readJsonFromFile(rapidjson::Document &dom, const std::string &path)
{
    Log::debug(USER_LOG, "[System]start read {}", path);
    dom.SetObject();
    std::ifstream in(path.data());
    if(!in.is_open())
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("Failed to read file"), path);
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if(dom.Parse(json_content.c_str()).HasParseError())
    {
        in.close();
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), path);
        return -1;
    }
    in.close();

    return 0;
}

/**
 * @brief 初始化系统状态机
 * @return
 */
int PallectConfigPlugin::initSystemStatusMechanism()
{
    // 初始化状态 ==> 待机状态
    PalletGlobalValue::s_system_status->on(SystemState::INIT, SystemState::REDY) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        Log::info(USER_LOG, "[system] Currently is initialized state and will switch to the ready state");
        PalletGlobalValue::s_system_status->set(SystemState::REDY);
        System::getInstance()->errorLogList.clear();
        g_Status.system_state_previous = SystemState::INIT;
        g_Status.system_state_current  = SystemState::REDY;
        enableSafetySensor(0, SAFETY_OFF);
    };

    //// 从待机状态 ==> 故障状态
    PalletGlobalValue::s_system_status->on(SystemState::REDY, SystemState::ERROR) = [&](const fsm::args &args) {
        setLightColor(3, RED_COLOR, true, true);
        Log::info(USER_LOG, "[system] Currently is ready state and will switch to the fault state");
        g_Status.system_state_previous = SystemState::REDY;
        g_Status.system_state_current  = SystemState::ERROR;
        PalletGlobalValue::s_system_status->set(SystemState::ERROR);
        setLeftRightToReady();
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 从待机状态 ==> 复位状态
    PalletGlobalValue::s_system_status->on(SystemState::REDY, SystemState::Reset) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        Log::info(USER_LOG, "[system] Currently is ready state and will switch to the reset state");
        g_Status.system_state_previous = SystemState::REDY;
        g_Status.system_state_current  = SystemState::Reset;
        PalletGlobalValue::s_system_status->set(SystemState::Reset);
    };
    /// 从待机状态 ==> 运行状态
    PalletGlobalValue::s_system_status->on(SystemState::REDY, SystemState::Runing) = [&](const fsm::args &args) {
        setLightColor(3, BLUE_COLOR);
        Log::info(USER_LOG, "[system] Currently is ready state and will switch to the running state");
        g_Status.system_state_previous = SystemState::REDY;
        g_Status.system_state_current  = SystemState::Runing;
        PalletGlobalValue::s_system_status->set(SystemState::Runing);
    };

    /// 从故障状态 ==> 待机状态
    PalletGlobalValue::s_system_status->on(SystemState::ERROR, SystemState::REDY) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        System::getInstance()->errorLogList.clear();
        Log::info(USER_LOG, "[system] Currently is fault state and will switch to the ready state");
        g_Status.system_state_previous = SystemState::ERROR;
        g_Status.system_state_current  = SystemState::REDY;
        PalletGlobalValue::s_system_status->set(SystemState::REDY);
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 从故障状态 ==> 复位状态
    PalletGlobalValue::s_system_status->on(SystemState::ERROR, SystemState::Reset) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        Log::info(USER_LOG, "[system] Currently is fault state and will switch to the reset state");
        g_Status.system_state_previous = SystemState::ERROR;
        g_Status.system_state_current  = SystemState::Reset;
        PalletGlobalValue::s_system_status->set(SystemState::Reset);
    };
    /// 从故障状态 ==> 运行状态
    PalletGlobalValue::s_system_status->on(SystemState::ERROR, SystemState::Runing) = [&](const fsm::args &args) {
        setLightColor(3, BLUE_COLOR);
        Log::info(USER_LOG, "[system] Currently is fault state and will switch to the running state");
        g_Status.system_state_previous = SystemState::ERROR;
        g_Status.system_state_current  = SystemState::Runing;
        PalletGlobalValue::s_system_status->set(SystemState::Runing);
    };

    //// 从复位状态 ==> 待机状态
    PalletGlobalValue::s_system_status->on(SystemState::Reset, SystemState::REDY) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        System::getInstance()->errorLogList.clear();
        Log::info(USER_LOG, "[system] Currently is reset state and will switch to the ready state");
        g_Status.system_state_previous = SystemState::Reset;
        g_Status.system_state_current  = SystemState::REDY;
        PalletGlobalValue::s_system_status->set(SystemState::REDY);
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 从复位状态 ==> 运行状态
    PalletGlobalValue::s_system_status->on(SystemState::Reset, SystemState::Runing) = [&](const fsm::args &args) {
        setLightColor(3, BLUE_COLOR);
        Log::info(USER_LOG, "[system] Currently is reset state and will switch to the running state");
        g_Status.system_state_previous = SystemState::Reset;
        g_Status.system_state_current  = SystemState::Runing;
        PalletGlobalValue::s_system_status->set(SystemState::Runing);
    };
    /// 从复位状态 ==> 故障状态
    PalletGlobalValue::s_system_status->on(SystemState::Reset, SystemState::ERROR) = [&](const fsm::args &args) {
        setLightColor(3,RED_COLOR,true,true);
        Log::info(USER_LOG, "[system] Currently is reset state and will switch to the fault state");
        g_Status.system_state_previous = SystemState::Reset;
        g_Status.system_state_current  = SystemState::ERROR;
        PalletGlobalValue::s_system_status->set(SystemState::ERROR);
    };

    /// 从运行状态 ==> 待机状态
    PalletGlobalValue::s_system_status->on(SystemState::Runing, SystemState::REDY) = [&](const fsm::args &args) {
        setLightColor(3, YELLOW_COLOR);
        System::getInstance()->errorLogList.clear();
        Log::info(USER_LOG, "[system] Currently is running state and will switch to the ready state");
        g_Status.system_state_previous = SystemState::Runing;
        g_Status.system_state_current  = SystemState::REDY;
        PalletGlobalValue::s_system_status->set(SystemState::REDY);
        setLeftRightToReady();
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 从运行状态 ==> 故障状态
    PalletGlobalValue::s_system_status->on(SystemState::Runing, SystemState::ERROR) = [&](const fsm::args &args) {
        /// 控制3色灯红色
        setLightColor(3, RED_COLOR);
        Log::info(USER_LOG, "[system] Currently is running state and will switch to the fault state");
        g_Status.system_state_previous = SystemState::Runing;
        g_Status.system_state_current  = SystemState::ERROR;
        PalletGlobalValue::s_system_status->set(SystemState::ERROR);
        setLeftRightToReady();
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 从运行状态 ==> 暂停状态
    PalletGlobalValue::s_system_status->on(SystemState::Runing, SystemState::Pause) = [&](const fsm::args &args) {
        /// TODO 控制3色灯黄色
        setLightColor(3, YELLOW_COLOR);
        Log::info(USER_LOG, "[system] Currently is running state and will switch to the pause state");
        g_Status.system_state_previous = SystemState::Runing;
        g_Status.system_state_current  = SystemState::Pause;
        PalletGlobalValue::s_system_status->set(SystemState::Pause);
        enableSafetySensor(0, SAFETY_OFF);
    };

    /// 从暂停状态 ==> 待机状态
    PalletGlobalValue::s_system_status->on(SystemState::Pause, SystemState::REDY) = [&](const fsm::args &args) {
        System::getInstance()->errorLogList.clear();
        Log::info(USER_LOG, "[system] Currently is pause state and will switch to the ready state");
        g_Status.system_state_previous = SystemState::Pause;
        g_Status.system_state_current  = SystemState::REDY;
        PalletGlobalValue::s_system_status->set(SystemState::REDY);
        setLeftRightToReady();
        enableSafetySensor(0, SAFETY_OFF);
    };
    /// 暂停从状态 ==> 运行状态
    PalletGlobalValue::s_system_status->on(SystemState::Pause, SystemState::Runing) = [&](const fsm::args &args) {
        setLightColor(3, BLUE_COLOR);
        g_Status.system_state_previous = SystemState::Pause;
        g_Status.system_state_current  = SystemState::Runing;
        PalletGlobalValue::s_system_status->set(SystemState::Runing);
        Log::info(USER_LOG, "[system] Currently is pause state and will switch to the running state");
    };

    /// 暂停从状态 ==> 故障状态
    PalletGlobalValue::s_system_status->on(SystemState::Pause, SystemState::ERROR) = [&](const fsm::args &args) {
        setLightColor(3, RED_COLOR, true, true);
        Log::info(USER_LOG, "[system] Currently is running state and will switch to the fault state");
        g_Status.system_state_previous = SystemState::Pause;
        g_Status.system_state_current  = SystemState::ERROR;
        PalletGlobalValue::s_system_status->set(SystemState::ERROR);
        setLeftRightToReady();
    };

    return 0;
}

/**
 * @brief 初始化左垛状态机
 * @return
 */
int PallectConfigPlugin::initLeftStatusMechanism()
{
    // 从满垛到清空
    PalletGlobalValue::s_left_status->on(SignalState::Full, SignalState::Clear) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Clear);
        g_Status.left_state_previous = SignalState::Full;
        g_Status.left_state_current  = SignalState::Clear;
        Log::debug(USER_LOG, "[Status] Current is Full state, will set to Clear");
    };
    // 从清空到满垛
    PalletGlobalValue::s_left_status->on(SignalState::Clear, SignalState::Full) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_left_status->set(SignalState::Full);
        g_Status.left_state_previous = SignalState::Clear;
        g_Status.left_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Full");
    };
    // 从清空到码垛
    PalletGlobalValue::s_left_status->on(SignalState::Clear, SignalState::Running) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Running);
        g_Status.left_state_previous = SignalState::Clear;
        g_Status.left_state_current  = SignalState::Running;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Running");
    };
    // 从清空到待机
    PalletGlobalValue::s_left_status->on(SignalState::Clear, SignalState::Ready) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Ready);
        g_Status.left_state_previous = SignalState::Clear;
        g_Status.left_state_current  = SignalState::Ready;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Ready");
    };
    // 码垛到满垛
    PalletGlobalValue::s_left_status->on(SignalState::Running, SignalState::Full) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Full);
        g_Status.left_state_previous = SignalState::Running;
        g_Status.left_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Running state, will set to Full");
    };
    // 从码垛到待机
    PalletGlobalValue::s_left_status->on(SignalState::Running, SignalState::Ready) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Ready);
        g_Status.left_state_previous = SignalState::Running;
        g_Status.left_state_current  = SignalState::Ready;
        Log::debug(USER_LOG, "[Status] Current is Running state, will set to Ready");
    };
    // 从待机到满垛
    PalletGlobalValue::s_left_status->on(SignalState::Ready, SignalState::Full) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_left_status->set(SignalState::Full);
        g_Status.left_state_previous = SignalState::Ready;
        g_Status.left_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Ready state, will set to Full");
    };
    // 从待机到清空
    PalletGlobalValue::s_left_status->on(SignalState::Ready, SignalState::Clear) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_left_status->set(SignalState::Clear);
        g_Status.left_state_previous = SignalState::Ready;
        g_Status.left_state_current  = SignalState::Clear;
        Log::debug(USER_LOG, "[Status] Current is Ready state, will set to Clear");
    };
    // 从待机到码垛
    PalletGlobalValue::s_left_status->on(SignalState::Ready, SignalState::Running) = [&](const fsm::args &args) {
        PalletGlobalValue::s_left_status->set(SignalState::Running);
        g_Status.left_state_previous = SignalState::Ready;
        g_Status.left_state_current  = SignalState::Running;
        Log::debug(USER_LOG, "[Status]Current is Ready state, will set to Running");
    };

    return 0;
}

/**
 * @brief 初始化右垛状态机
 * @return
 */
int PallectConfigPlugin::initRightStatusMechanism()
{
    // 清垛（Full）
    PalletGlobalValue::s_right_status->on(SignalState::Full, SignalState::Clear) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Clear);
        g_Status.right_state_previous = SignalState::Full;
        g_Status.right_state_current  = SignalState::Clear;
        Log::debug(USER_LOG, "[Status] Current is Full state, will set to Clear");
    };
    // 从清空到满垛
    PalletGlobalValue::s_right_status->on(SignalState::Clear, SignalState::Full) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_right_status->set(SignalState::Full);
        g_Status.right_state_previous = SignalState::Clear;
        g_Status.right_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Full");
    };
    // 从清垛到码垛中
    PalletGlobalValue::s_right_status->on(SignalState::Clear, SignalState::Running) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Running);
        g_Status.right_state_previous = SignalState::Clear;
        g_Status.right_state_current  = SignalState::Running;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Running");
    };
    // 从清垛到待机
    PalletGlobalValue::s_right_status->on(SignalState::Clear, SignalState::Ready) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Ready);
        g_Status.right_state_previous = SignalState::Clear;
        g_Status.right_state_current  = SignalState::Ready;
        Log::debug(USER_LOG, "[Status] Current is Clear state, will set to Ready");
    };
    // 码垛中到满垛
    PalletGlobalValue::s_right_status->on(SignalState::Running, SignalState::Full) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Full);
        g_Status.right_state_previous = SignalState::Running;
        g_Status.right_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Running state, will set to Full");
    };
    // 从码垛中到待机
    PalletGlobalValue::s_right_status->on(SignalState::Running, SignalState::Ready) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Ready);
        g_Status.right_state_previous = SignalState::Running;
        g_Status.right_state_current  = SignalState::Ready;
        Log::debug(USER_LOG, "[Status] Current is Running state, will set to Ready");
    };
    // 待机到满垛
    PalletGlobalValue::s_right_status->on(SignalState::Ready, SignalState::Full) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_right_status->set(SignalState::Full);
        g_Status.right_state_previous = SignalState::Ready;
        g_Status.right_state_current  = SignalState::Full;
        Log::debug(USER_LOG, "[Status] Current is Ready state, will set to Full");
    };
    // 从待机到清垛
    PalletGlobalValue::s_right_status->on(SignalState::Ready, SignalState::Clear) = [&]( const fsm::args &args ) {
        PalletGlobalValue::s_right_status->set(SignalState::Clear);
        g_Status.right_state_previous = SignalState::Ready;
        g_Status.right_state_current  = SignalState::Clear;
        Log::debug(USER_LOG, "[Status] Current is Ready state, will set to Clear");
    };
    // 从待机到码垛中
    PalletGlobalValue::s_right_status->on(SignalState::Ready, SignalState::Running) = [&](const fsm::args &args) {
        PalletGlobalValue::s_right_status->set(SignalState::Running);
        g_Status.right_state_previous = SignalState::Ready;
        g_Status.right_state_current  = SignalState::Running;
        Log::debug(USER_LOG, "[Status]Current is Ready state, will set to Running");
    };

    return 0;
}

void PallectConfigPlugin::setLeftRightToReady()
{
    // 不在待机状态和满垛状态才能切换到待机状态
    // 满垛状态不允许直接切换到待机状态
    if(g_Status.right_state_current != SignalState::Ready && g_Status.right_state_current != SignalState::Full)
        PalletGlobalValue::s_right_status->command(SignalState::Ready);
    // 不在待机状态和满垛状态才能切换到待机状态
    // 满垛状态不允许直接切换到待机状态
    if(g_Status.left_state_current != SignalState::Ready && g_Status.left_state_current != SignalState::Full)
        PalletGlobalValue::s_left_status->command(SignalState::Ready);
}

/**
 * @brief 初始化配置
 */
void PallectConfigPlugin::initPalletParas()
{
    auto initOne = [](PropertyMap::Ptr& target, int palletType) {
        if(nullptr == target)
            target = std::make_shared<s::common::PropertyMap>();
        auto addDefault = [&target](const std::string& key, int value) {
            if(!target->has(key))
                target->add(key, "", value);
        };
        addDefault("pallectAUpDis", 0);       // A垛上边距
        addDefault("pallectADownDis", 0);     // A垛下边距
        addDefault("pallectALeftDis", 0);     // A垛左边距
        addDefault("pallectARightDis", 0);    // A垛右边距
        addDefault("pallectBUpDis", 0);       // B垛上边距
        addDefault("pallectBDownDis", 0);     // B垛下边距
        addDefault("pallectBLeftDis", 0);     // B垛左边距
        addDefault("pallectBRightDis", 0);    // B垛右边距
        addDefault("layerTolerance", 0);      // 层间公差
        addDefault("layerNumber", 0);         // 层数
        addDefault("beginStack", 1);          // 起始垛型
        addDefault("gapA", 0);                // A垛型间隙
        addDefault("gapB", 0);                // B垛型间隙
        const auto& sizes = (palletType == 2) ? g_user_station_info.rightPalletSize : g_user_station_info.leftPalletSize;
        const int palletIndex = (palletType == 2) ? g_user_station_info.rightPalletIndex : g_user_station_info.leftPalletIndex;
        if(!target->has("d1value"))
            target->add("d1value", "", sizes[palletIndex][0]);
        if(!target->has("d2value"))
            target->add("d2value", "", sizes[palletIndex][1]);
        if(!target->has("boxListA"))
            target->add("boxListA", "", std::vector<BoxInfo>());    // 箱体信息列表
        if(!target->has("boxListB"))
            target->add("boxListB", "", std::vector<BoxInfo>());    // 箱体信息列表
        if(!target->has("layerTypes"))
            target->add("layerTypes", "", std::vector<int>());
    };
    initOne(_palletsParas, 1);
    initOne(_rightPalletsParas, 2);
}

/**
 * @brief 检查密码是否正确
 * @param psw
 * @return
 */
bool PallectConfigPlugin::checkPassword(const string &psw)
{
    Log::debug(USER_LOG, "[Password] will check password:{}", psw);
    PropertyMap::Ptr systemMap = System::getInstance()->getMap("system");
    if(systemMap->get<std::string>("password") != psw) { return false; }

    return true;
}

/**
 * @brief 模式切换
 * @param model
 */
void PallectConfigPlugin::switchModel(int model)
{
    /// 配置模式推送时间设置为2s 运行模式推送时间设置为200ms
    if(1 == model)
    {
        g_SystemModel = ConfigModel;
        System::getInstance()->setSystemMap("system_model", (int)ConfigModel);
        System::getInstance()->flush_time_ms = 2000;    // 2s
    }
    else if(2 == model)
    {
        System::getInstance()->errorLogList.clear();
        g_SystemModel = RuningModel;
        System::getInstance()->setSystemMap("system_model", (int)RuningModel);
        System::getInstance()->flush_time_ms = 200;    // 200ms
        Log::info(USER_LOG, "[Pallet] The system will switch from configuration mode to run mode, and the configuration file is to be saved");
    }
}

/**
 * @brief 硬件配置-工站型号
 * @param type
 */
void PallectConfigPlugin::setWorkStationType(const std::string &type)
{
    generalDefStationConfig(type);
}

/**
 * @brief 生成默认工站信息
 */
void PallectConfigPlugin::generalDefStationConfig(const std::string &type)
{
    _station_info.inPushButton.inContinue    = 1;         // 继续
    _station_info.inPushButton.inPause       = 2;         // 暂停
    _station_info.inPushButton.inStop        = 3;         // 停止
    _station_info.inPushButton.inLeftStart   = 4;         // 左垛启动
    _station_info.inPushButton.inRightStart  = 5;         // 右垛启动
    _station_info.inPick                      = 6;        //    IO-取料信号in 左
    _station_info.inPickRight                 = 9;        //    IO-取料信号in 右
    _station_info.inPalletArrive_l            = 7;        //    IO-垛板到位in 左
    _station_info.inPalletArrive_r            = 8;        //    IO-垛板到位in 右
    _station_info.inPalletClear_l             = 13;       //    IO-清垛in 左  TODO
    _station_info.inPalletClear_r             = 14;       //    IO-清垛in 右  TODO

    _station_info.outLightRed1                = 1;        //    IO-灯1 红色
    _station_info.outLightGreen1              = 2;        //    IO-灯1 绿色
    _station_info.outLightYellow1             = 3;        //    IO-灯1 黄色
    _station_info.outBuzzer1                  = 4;        //    IO-蜂鸣器1
    _station_info.outLightRed2                = 5;        //    IO-灯2 红色
    _station_info.outLightGreen2              = 6;        //    IO-灯2 绿色
    _station_info.outLightYellow2             = 7;        //    IO-灯2 黄色
    _station_info.outBuzzer2                  = 8;        //    IO-蜂鸣器2
    _station_info.outPalletFull_l             = 10;       //    IO-满垛out 左 TODO
    _station_info.outPalletFull_r             = 10;       //    IO-满垛out 右 TODO

    ///  保存工作站信息
    {
        saveStationToFile();
    }
}

/**
 * @brief 记录当前点, 记录的所有点位均为毫米和度
 * @return
 */
int PallectConfigPlugin::saveCurrentRobotPose(s::common::Pose3D &tcpPose, s::common::Pose3D &jointPose, RECORD_CURRENT_POINT type, int index)
{
    if(!_robot_manager || !_robot_manager->isConnected())
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to connect robot"));
        return -1;
    }
    std::vector<double> tcp;
    std::vector<double> joint;
    if(0 != _robot_manager->getCurrentPose(tcp) || 0 != _robot_manager->getCurrentJoints(joint))
        return -1;
    if(tcp.size() != 6 || joint.size() != 6)
        return -1;
    for(int i = 0; i < 6; i++)
    {
        if(std::fabs(tcp[i] * PRECISION) < 1)
        {
            tcpPose[i] = 0.0;
            tcp[i]     = 0.0;
        }
        else
        {
            tcpPose[i] = tcp[i];
        }

        if(std::fabs(joint[i] * PRECISION) < 1)
        {
            jointPose[i] = 0.0;
            joint[i]     = 0.0;
        }
        else
        {
            jointPose[i] = joint[i];
        }
    }
    switch(type)
    {
        // 初始姿态
        case START_POINT:
            g_user_station_info.startTCP = tcp;
            g_user_station_info.startJoint = joint;
            System::getInstance()->setSystemMap("start_tcp", tcp);        // 初始tcp
            System::getInstance()->setSystemMap("start_joint", joint);    // 初始关节角
            saveStationToFile();
            break;
        // 左放料过渡点
        case LEFT_OVER_POINT:
            if(0 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_base);
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_world = tcp;
                PalletGlobalValue::s_leftWayPoints._wayPoint_joints1 = joint;
                saveWayPointToFile("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
                _wayPointParas->set("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
            }
            else if(1 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_base);
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_world = tcp;
                PalletGlobalValue::s_leftWayPoints._wayPoint_joints2 = joint;
                saveWayPointToFile("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
                _wayPointParas->set("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
            }
            else
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_base);
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_world = tcp;
                PalletGlobalValue::s_leftWayPoints._wayPoint_joints3 = joint;
                saveWayPointToFile("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
                _wayPointParas->set("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
            }

            break;
        // 右放料过渡点
        case RIGHT_OVER_POINT:
            if(0 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_base);
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_world = tcp;
                PalletGlobalValue::s_rightWayPoints._wayPoint_joints1 = joint;
                saveWayPointToFile("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
                _wayPointParas->set("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
            }
            else if(1 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_base);
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_world = tcp;
                PalletGlobalValue::s_rightWayPoints._wayPoint_joints2 = joint;
                saveWayPointToFile("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
                _wayPointParas->set("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
            }
            else
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_base);
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_world = tcp;
                PalletGlobalValue::s_rightWayPoints._wayPoint_joints3 = joint;
                saveWayPointToFile("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
                _wayPointParas->set("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
            }

            break;
        // 左取料等待过渡点
        case LEFT_PICK_OVER_POINT:
            if(0 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_base);
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_world = tcp;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints1 = joint;
                saveWayPointToFile("leftPickWaitPoint", PalletGlobalValue::s_leftPickWaitPoints);
                _pickWaitPoint->set("leftWayPoint", PalletGlobalValue::s_leftPickWaitPoints);
            }
            else if(1 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_base);
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_world = tcp;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints2 = joint;
                saveWayPointToFile("leftPickWaitPoint", PalletGlobalValue::s_leftPickWaitPoints);
                _pickWaitPoint->set("leftWayPoint", PalletGlobalValue::s_leftPickWaitPoints);
            }
            else
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp3_base);
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp3_world = tcp;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints3 = joint;
                saveWayPointToFile("leftPickWaitPoint", PalletGlobalValue::s_leftPickWaitPoints);
                _pickWaitPoint->set("leftWayPoint", PalletGlobalValue::s_leftPickWaitPoints);
            }

            break;
        // 右取料等待过渡点
        case RIGHT_PICK_OVER_POINT:
            if(0 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_base);
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_world = tcp;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints1 = joint;
                saveWayPointToFile("rightPickWaitPoint", PalletGlobalValue::s_rightPickWaitPoints);
                _pickWaitPoint->set("rightWayPoint", PalletGlobalValue::s_rightPickWaitPoints);
            }
            else if(1 == index)
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_base);
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_world = tcp;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints2 = joint;
                saveWayPointToFile("rightPickWaitPoint", PalletGlobalValue::s_rightPickWaitPoints);
                _pickWaitPoint->set("rightWayPoint", PalletGlobalValue::s_rightPickWaitPoints);
            }
            else
            {
                _robot_manager->getTcpPose(PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp3_base);
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp3_world = tcp;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints3 = joint;
                saveWayPointToFile("rightPickWaitPoint", PalletGlobalValue::s_rightPickWaitPoints);
                _pickWaitPoint->set("rightWayPoint", PalletGlobalValue::s_rightPickWaitPoints);
            }
            break;
        // 取料点
        case PICK_POINT:
            if(1 == index)
            {
                g_user_station_info.leftPickTCP = tcp;          // 取料点tcp
                g_user_station_info.leftPickJoint = joint;      // 取料点关节角
                if(g_user_station_info.leftPickWaitTCP.size() == 0)
                {
                    g_user_station_info.leftPickWaitTCP = tcp;
                    g_user_station_info.leftPickWaitTCP[2] += g_user_station_info.leftBoxConfig.h + g_user_station_info.leftPickUpHeight;
                    std::vector<double> waitJoint;
                    std::vector<double> waitTcp;
                    std::vector<double> tool;
                    std::vector<double> wobj = {0,0,0,0,0,0};
                    for (uint i = 0; i < 6; i++) {
                        if(i < 3)
                        {
                            tool.push_back(g_sucker_info.tcpOffset[i] * 0.001);
                            waitTcp.push_back(tcp[i] * 0.001);
                        }
                        else
                        {
                            tool.push_back(g_sucker_info.tcpOffset[i]/180.0*M_PI);
                            // 配置界面RZ方向修正值
                            if(i == 5)
                                tool[i] += _init_config.rzOffset/180.0*M_PI;
                            waitTcp.push_back(tcp[i]/180.0*M_PI);
                        }
                    }

                    if(4 == _robot_manager->calIkine(waitJoint, waitTcp, tool, wobj) && waitJoint.size() == 6) {
                        for (uint i = 0; i < 6; i++) {
                            waitJoint[i] = waitJoint[i] / M_PI * 180.0;
                        }
                        g_user_station_info.leftPickWaitJoint = waitJoint;
                    }
                }
            }
            else
            {
                g_user_station_info.rightPickTCP = tcp;          // 取料点tcp
                g_user_station_info.rightPickJoint = joint;      // 取料点关节角
                if(g_user_station_info.rightPickWaitTCP.size() == 0)
                {
                    g_user_station_info.rightPickWaitTCP = tcp;
                    g_user_station_info.rightPickWaitTCP[2] += g_user_station_info.rightBoxConfig.h + g_user_station_info.rightPickUpHeight;
                    std::vector<double> waitJoint;
                    std::vector<double> waitTcp;
                    std::vector<double> tool;
                    std::vector<double> wobj = {0,0,0,0,0,0};
                    for (uint i = 0; i < 6; i++) {
                        if(i < 3)
                        {
                            tool.push_back(g_sucker_info.tcpOffset[i] * 0.001);
                            waitTcp.push_back(tcp[i] * 0.001);
                        }
                        else
                        {
                            tool.push_back(g_sucker_info.tcpOffset[i]/180.0*M_PI);
                            // 配置界面RZ方向修正值
                            if(i == 5)
                                tool[i] += _init_config.rzOffset/180.0*M_PI;
                            waitTcp.push_back(tcp[i]/180.0*M_PI);
                        }
                    }

                    if(4 == _robot_manager->calIkine(waitJoint, waitTcp, tool, wobj) && waitJoint.size() == 6) {
                        for (uint i = 0; i < 6; i++) {
                            waitJoint[i] = waitJoint[i] / M_PI * 180.0;
                        }
                        g_user_station_info.rightPickWaitJoint = waitJoint;
                    }
                }
            }

            saveStationToFile();
            break;
        // 取料等待点
        case PICK_WAIT_POINT:
            if(1 == index)
            {
                g_user_station_info.leftPickWaitTCP = tcp;          // 取料等待点tcp
                g_user_station_info.leftPickWaitJoint = joint;      // 取料等待点关节角
            }
            else
            {
                g_user_station_info.rightPickWaitTCP = tcp;          // 取料等待点tcp
                g_user_station_info.rightPickWaitJoint = joint;      // 取料等待点关节角
            }

            saveStationToFile();
            break;
    }

    Log::debug(USER_LOG, "[Robot]({},{},{},{},{},{})", tcpPose[0], tcpPose[1], tcpPose[2], tcpPose[3], tcpPose[4], tcpPose[5]);
    Log::debug(USER_LOG, "[Robot]({},{},{},{},{},{})", jointPose[0], jointPose[1], jointPose[2], jointPose[3], jointPose[4], jointPose[5]);
    return 0;
}

/**
 * @brief 移动到此点 初始位置(一键回零)/当前取料等待点/过渡点
 * @param type
 * @return
 */
bool PallectConfigPlugin::moveToSpecific(RECORD_CURRENT_POINT type, int index)
{
    if(!_robot_manager || !_robot_manager->isConnected())
        return false;
    std::vector<double> tcp;
    std::vector<double> joints;
    switch(type)
    {
        case START_POINT:
            tcp = g_user_station_info.startTCP;
            joints = g_user_station_info.startJoint;
            break;
        case PICK_WAIT_POINT:
            if(index == 1)
            {
                tcp = g_user_station_info.leftPickWaitTCP;
                joints = g_user_station_info.leftPickWaitJoint;
            }
            else
            {
                tcp = g_user_station_info.rightPickWaitTCP;
                joints = g_user_station_info.rightPickWaitJoint;
            }
            break;
        // 左码过渡点
        case LEFT_OVER_POINT:
            if(index == 1)
            {
                tcp = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_leftWayPoints._wayPoint_joints1;
            }
            else if(index == 2)
            {
                tcp = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_leftWayPoints._wayPoint_joints2;
            }
            else if(index == 3)
            {
                tcp = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_world;
                joints = PalletGlobalValue::s_leftWayPoints._wayPoint_joints3;
            }
            break;
        // 右码过渡点
        case RIGHT_OVER_POINT:
            if(1 == index)
            {
                tcp = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_rightWayPoints._wayPoint_joints1;
            }
            else if(2 == index)
            {
                tcp = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_rightWayPoints._wayPoint_joints2;
            }
            else if(3 == index)
            {
                tcp = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_world;
                joints = PalletGlobalValue::s_rightWayPoints._wayPoint_joints3;
            }
            break;
        // 左取过渡点
        case LEFT_PICK_OVER_POINT:
            if(1 == index)
            {
                tcp = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints1;
            }
            else if(2 == index)
            {
                // 左取
                tcp = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints2;
            }
            else if(3 == index)
            {
                // 左取
                tcp = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp3_world;
                joints = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints3;
            }
            break;
        // 右取过渡点
        case RIGHT_PICK_OVER_POINT:
            if(1 == index)
            {
                tcp = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints1;
            }
            else if(2 == index)
            {
                tcp = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints2;
            }
            else if(3 == index)
            {
                tcp = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp3_world;
                joints = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints3;
            }
            break;
        case PICK_POINT:
            if(1 == index)
            {
                tcp = g_user_station_info.leftPickTCP;
                joints = g_user_station_info.leftPickJoint;
            }
            else {
                tcp = g_user_station_info.rightPickTCP;
                joints = g_user_station_info.rightPickJoint;
            }

            break;
    }

    if(joints.size() != 6 || tcp.size() != 6)
    {
        Log::error(USER_LOG,  "{} {}", Globalization("[Pallet]"),  Globalization("Please record the point first"));
        return false;
    }

    if(g_RobotData.robot_status == 6)
    {
        std::vector<double> toolPose;
        for(int i = 0; i < 6; i++)
        {
            toolPose.push_back(g_sucker_info.tcpOffset[i]);
            // 配置界面RZ方向修正值
            if(i == 5)
                toolPose[i] += _init_config.rzOffset/180.0*M_PI;
        }

        int rlt = 0;
        vector<double> pay_load;
        calPayLoad(pay_load);
        _robot_manager->setLoadData(pay_load);
        _robot_manager->setWobj(DEFAULT_WOBJ_NAME, {0, 0, 0, 0, 0, 0});

        if(START_POINT == type)
            rlt = _robot_manager->movej(joints, PalletGlobalValue::s_robotInfo.vMoveJ, PalletGlobalValue::s_robotInfo.aMoveJ, 0, true);
        else
            rlt = _robot_manager->movel(tcp, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", true, 0, joints);

        if(4 != rlt)
            return false;
        else
            return true;
    }
    else
    {
        // TODO error msg
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
        return false;
    }
}

/**
 * @brief 停止移动机器人
 * @return
 */
int PallectConfigPlugin::stopRobot()
{
    return _robot_manager ? _robot_manager->stop() : -1;
}

/**
 * @brief 工站速度设置
 * @return
 */
int PallectConfigPlugin::setRobotSpeed(int speed)
{
    g_RobotData.global_speed = speed;
    System::getInstance()->setSystemMap("robot_speed", g_RobotData.global_speed);    // 机器人全局运行速度 : Int
    saveSystemMapToFile();
    return (_robot_manager && _robot_manager->isConnected()) ? _robot_manager->setSpeed(speed) : -1;
}

/**
 * @brief PallectConfigPlugin::setTeachEnable
 * @param enable
 * @return
 */
int PallectConfigPlugin::setTeachEnable(bool enable)
{
    if(_robot_manager && _robot_manager->isConnected())
        return _robot_manager->setTeachEnable(enable);
    else
        return -1;
}

/**
 * @brief 示教速度设置
 * @param speed
 * @return
 */
int PallectConfigPlugin::setTeachSpeed(int speed)
{
    g_RobotData.teach_speed = speed;
    System::getInstance()->setSystemMap("robot_teachSpeed", g_RobotData.teach_speed);    // 机器人示教速度 : Int
    saveSystemMapToFile();
    if(_robot_manager && _robot_manager->isConnected())
        return _robot_manager->setTeachSpeed(speed);
    else
        return -1;
}

/**
 * @brief 示教类型设置
 * @param type 示教类型(1:关节角，2末端tcp)
 * @return
 */
int PallectConfigPlugin::setTeachType(int type)
{
    if(type == 2)
        _teachType = 1;
    else
        _teachType = 2;

    return (_robot_manager && _robot_manager->isConnected()) ? _robot_manager->setPendantType(_teachType) : -1;
}

/**
 * @brief 示教关节角
 * @param dir 方向(1:表示+, 2表示-)
 * @return
 */
int PallectConfigPlugin::jogJoint(int dir, int joint)
{
    DucoRPC::MoveJogTaskParams params;
    params.axis_num       = joint - 1;
    params.jog_direction  = dir == 1 ? 0 : 1;
    params.jog_coordinate = 0;
    params.jog_type       = 2;
    params.vel            = g_RobotData.teach_speed;
    params.use_step       = false;
    Log::debug(
        USER_LOG,
        "[Robot]jogJoint axis_num:{}, jog_direction:{}, jog_coordinate:{}, jog_type:{},"
        "vel:{}, use_step:{}",
        params.axis_num,
        params.jog_direction,
        params.jog_coordinate,
        params.jog_type,
        params.vel,
        params.use_step);
    if(_robot_manager && _robot_manager->isConnected() && g_RobotData.robot_status == 6)
    {
        return _robot_manager->moveJog(params);
    }

    return -1;
}

/**
 * @brief 示教末端tcp
 * @param dir 方向(1:表示+, 2表示-)
 * @return
 */
int PallectConfigPlugin::jogTcp(int dir, int tcp)
{
    DucoRPC::MoveJogTaskParams params;
    params.axis_num       = tcp - 1;
    params.jog_direction  = dir == 1 ? 0 : 1;
    params.jog_coordinate = 0;
    params.jog_type       = 1;
    params.vel            = g_RobotData.teach_speed;
    params.use_step       = false;
    Log::debug(
        USER_LOG,
        "[Robot]jogTcp axis_num:{}, jog_direction:{}, jog_coordinate:{}, jog_type:{},"
        "vel:{}, use_step:{}",
        params.axis_num,
        params.jog_direction,
        params.jog_coordinate,
        params.jog_type,
        params.vel,
        params.use_step);
    if(_robot_manager && _robot_manager->isConnected()) { return _robot_manager->moveJog(params); }

    return -1;
}

/**
 * @brief 按住调平
 * @return
 */
int PallectConfigPlugin::moveLeveling()
{
    if(!_robot_manager || !_robot_manager->isConnected())
        return -1;
    std::vector<double> curPose;
    if(0 != _robot_manager->getCurrentPose(curPose)) { return -1; }
    if(6 != curPose.size())
    {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
        return -1;
    }
    curPose[3] = -180;
    curPose[4] = 0;
    // curPose[5] = 0;
    if(4 != _robot_manager->movel(curPose, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "world"))
    {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Robot]"), Globalization("Failed to move"), Globalization("Please check the station"));
        return -1;
    }

    Log::info(USER_LOG, "[Robot] Leveling is complete.");
    return 0;
}

/**
 * @brief 取料点位示教-取料抬升高度
 * @param height
 */
void PallectConfigPlugin::setWaitPickHeight(int leftHeight, int rightHeight)
{
    g_user_station_info.leftPickUpHeight = leftHeight;
    g_user_station_info.rightPickUpHeight = rightHeight;
    saveStationToFile();
}

/**
 * @brief 吸盘参数-取料延时
 * @param time
 */
void PallectConfigPlugin::setWaitTime(int pickWaitTime, int releaseDelayTime)
{
    g_user_station_info.pickWaitTime = pickWaitTime;
    g_user_station_info.releaseDelayTime = releaseDelayTime;
    saveStationToFile();
}

/**
 * @brief 吸盘参数-手动取料/手动放料(释放吸盘)
 * @param io 0-放料, 1-取料
 */
int PallectConfigPlugin::manualSucker(int io)
{
    if(!_robot_manager || !_robot_manager->isConnected() || g_sucker_info.outSucker.empty())
        return -1;
    for (uint32_t i = 0; i < g_sucker_info.outSucker.size(); i++) {
        if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i])
        {
            int result = _robot_manager->setOutIO(g_sucker_info.outSucker[i], io);
            if(result != 4)
                return result;
        }
    }
    if(io == 0)
    {
        // 吹气只执行一次，避免多个吸盘分区重复吹气
        int airOn = _robot_manager->setOutIO(g_sucker_info.outAir, 1);
        if(airOn != 4)
            return airOn;
        usleep(1000000);
        int airOff = _robot_manager->setOutIO(g_sucker_info.outAir, 0);
        if(airOff != 4)
            return airOff;
    }
    return 4;
}

bool PallectConfigPlugin::getSuckerState(int value)
{
    if(_robot_manager && _robot_manager->isConnected() && g_sucker_info.outSucker.size() > 0)
    {
        for (uint32_t i = 0; i <g_sucker_info.outSucker.size(); i++) {
            if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i])
            {
                int rlt = _robot_manager->getOutIO(g_sucker_info.outSucker[i]);
                if(rlt != value)
                    return false;
            }
        }

        return true;
    }

    return false;
}

/**
 * @brief PallectConfigPlugin::setBoxConfig
 * @param pallet 1:left, 2:right
 * @param type  L1,L2,H,W,DIR
 * @param value
 */
void PallectConfigPlugin::setBoxConfig(int pallet, BOX_CONFIG_TYPE type, double value)
{
    if(pallet == 1)
    {
        // 左侧箱子
        switch(type)
        {
            case BOX_L1:
                g_user_station_info.leftBoxConfig.l1 = static_cast<int>(value);
                break;
            case BOX_L2:
                g_user_station_info.leftBoxConfig.l2 = static_cast<int>(value);
                break;
            case BOX_H:
                g_user_station_info.leftBoxConfig.h = static_cast<int>(value);
                break;
            case BOX_W:
                g_user_station_info.leftBoxConfig.w = value;
                break;
            case BOX_DIR:
                g_user_station_info.leftBoxConfig.dir = static_cast<int>(value);
                break;
            case BOX_TAG:
                g_user_station_info.leftBoxConfig.tag = static_cast<bool>(value);
                break;
        }
    }
    else
    {
        // 右侧箱子
        switch(type)
        {
            case BOX_L1:
                g_user_station_info.rightBoxConfig.l1 = static_cast<int>(value);
                break;
            case BOX_L2:
                g_user_station_info.rightBoxConfig.l2 = static_cast<int>(value);
                break;
            case BOX_H:
                g_user_station_info.rightBoxConfig.h = static_cast<int>(value);
                break;
            case BOX_W:
                g_user_station_info.rightBoxConfig.w = value;
                break;
            case BOX_DIR:
                g_user_station_info.rightBoxConfig.dir = static_cast<int>(value);
                break;
            case BOX_TAG:
                g_user_station_info.rightBoxConfig.tag = static_cast<bool>(value);
                break;
        }
    }

    if((PalletGlobalValue::s_doubleLine && g_user_station_info.sameProduct) || !PalletGlobalValue::s_doubleLine)
        g_user_station_info.rightBoxConfig = g_user_station_info.leftBoxConfig;

    allocatePartitionIO();
}

void PallectConfigPlugin::getBoxConfig(int type, BoxConfig &config)
{
    if(type == 1)
        config = g_user_station_info.leftBoxConfig;
    else
        config = g_user_station_info.rightBoxConfig;
}

/**
 * @brief 获取升降台配置
 * @param maxh
 * @param minh
 * @param status
 * @param h
 */
void PallectConfigPlugin::getEaxisConfig(int &maxh, int &minh, int &status, int &h, bool &use)
{
    maxh   = PalletGlobalValue::s_eaxisConfig.eaxisMaxHeight;
    minh   = PalletGlobalValue::s_eaxisConfig.eaxisMinHeight;
    status = g_LiftingStatus;
    h      = g_LigtingHeight;
    use    = g_user_station_info.enableColumn;
}

/**
 * @brief 升降台使能
 * @param enable
 * @return
 */
int PallectConfigPlugin::enableEaxis(bool enable)
{
    if(!_robot_manager || !_robot_manager->isConnected())
        return -1;
    int ret = _robot_manager->eaxisEnable(enable, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
    return ret == 4 ? 0 : -1;
}

void PallectConfigPlugin::useEaxis(bool use)
{
    g_user_station_info.enableColumn = use;
    saveStationToFile();
}

/**
 * @brief 获取垛型配置
 * @return
 */
PropertyMap::Ptr PallectConfigPlugin::getPalletsConfig(int palletType)
{
    if(palletType == 1)
        return _palletsParas;
    else
        return _rightPalletsParas;
}

/**
 * @brief 设置垛型配置
 * @param params
 */
int PallectConfigPlugin::setPalletsConfig(int palletType, PropertyMap::Ptr params)
{
    if(!params)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The parameters mismatch"));
        return -1;
    }

    const bool sameProductMode = !PalletGlobalValue::s_doubleLine || g_user_station_info.sameProduct;
    const BoxConfig& activeBox = (palletType == 2 && !sameProductMode)
                                     ? g_user_station_info.rightBoxConfig
                                     : g_user_station_info.leftBoxConfig;
    if(activeBox.l1 == 0 || activeBox.l2 == 0 || activeBox.h == 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please modify the box parameters"));
        return -1;
    }

    if(!params->has("layerNumber") || params->get<int>("layerNumber") <= 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please set the number of layers"));
        return -1;
    }

    const int beginStack = params->has("beginStack") ? params->get<int>("beginStack") : 1;
    const int layerNum = params->get<int>("layerNumber");
    const std::vector<BoxInfo> boxListA = params->has("boxListA") ? params->get<std::vector<BoxInfo>>("boxListA") : std::vector<BoxInfo>();
    const std::vector<BoxInfo> boxListB = params->has("boxListB") ? params->get<std::vector<BoxInfo>>("boxListB") : std::vector<BoxInfo>();
    if((_init_config.stackAlternate || beginStack == 1) && boxListA.empty())
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please set the A stacking type"));
        return -1;
    }
    if((_init_config.stackAlternate || beginStack == 2) && boxListB.empty())
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please set the B stacking type"));
        return -1;
    }

    // 先生成层类型，再更新缓存的配置，最后清垛/重算，避免清垛时仍引用旧参数
    vector<int> layerTypes;
    layerTypes.reserve(layerNum);
    if(_init_config.stackAlternate)
    {
        if(boxListA.empty() || boxListB.empty())
        {
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please set the A/B stacking type"));
            return -1;
        }
        for(int i = 1; i <= layerNum; i++)
        {
            const bool odd = (i % 2) != 0;
            layerTypes.push_back((beginStack == 1) ? (odd ? 1 : 2) : (odd ? 2 : 1));
        }
    }
    else
    {
        for(int i = 0; i < layerNum; i++)
            layerTypes.push_back(beginStack == 1 ? 1 : 2);
    }
    params->set("layerTypes", layerTypes);

    auto normalizeTag = [&](PropertyMap::Ptr& p, bool useTag) {
        if(useTag || !p)
            return;
        std::vector<BoxInfo> a = p->get<std::vector<BoxInfo>>("boxListA");
        std::vector<BoxInfo> b = p->get<std::vector<BoxInfo>>("boxListB");
        auto normalize = [](std::vector<BoxInfo>& list) {
            for(auto& box : list)
            {
                if(std::abs(box._deg - 180) < 1)
                    box._deg = 0;
                else if(std::abs(box._deg - 270) < 1)
                    box._deg = 90;
            }
        };
        normalize(a);
        normalize(b);
        p->set("boxListA", a);
        p->set("boxListB", b);
    };
    normalizeTag(params, activeBox.tag);

    // 停止并回收旧运行线程后再更新运行期配置
    stopRunningThread();
    usleep(100000);

    PropertyMap::Ptr rightParams;
    if(sameProductMode)
    {
        rightParams = std::make_shared<PropertyMap>(*params);
    }
    else if(palletType == 2)
    {
        rightParams = params;
    }

    if(sameProductMode)
    {
        _palletsParas = params;
        _rightPalletsParas = rightParams;
        sortBoxs(0, _palletsParas);
        // 右侧由左侧配置派生，保存一份独立副本
        _rightPalletsParas = std::make_shared<PropertyMap>(*_palletsParas);
        manualClearPallet(1, false);
        manualClearPallet(2, false);
        vector<BoxInfo> boxAs = _palletsParas->has("boxListA") ? _palletsParas->get<std::vector<BoxInfo>>("boxListA") : std::vector<BoxInfo>();
        vector<BoxInfo> boxBs = _palletsParas->has("boxListB") ? _palletsParas->get<std::vector<BoxInfo>>("boxListB") : std::vector<BoxInfo>();
        int d1 = _palletsParas->has("d1value") ? _palletsParas->get<int>("d1value") : g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0];
        int d2 = _palletsParas->has("d2value") ? _palletsParas->get<int>("d2value") : g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1];
        calPlacePos(0, boxAs, boxBs, layerTypes, layerNum, d1, d2);
        savePalletToFile(1, _palletsParas);
        savePalletToFile(2, _rightPalletsParas);
    }
    else
    {
        if(palletType == 1)
            _palletsParas = params;
        else
            _rightPalletsParas = rightParams;
        sortBoxs(palletType, params);
        manualClearPallet(palletType, false);
        vector<BoxInfo> boxAs = params->has("boxListA") ? params->get<std::vector<BoxInfo>>("boxListA") : std::vector<BoxInfo>();
        vector<BoxInfo> boxBs = params->has("boxListB") ? params->get<std::vector<BoxInfo>>("boxListB") : std::vector<BoxInfo>();
        const auto& palletSizes = (palletType == 2) ? g_user_station_info.rightPalletSize : g_user_station_info.leftPalletSize;
        const int palletIdx = (palletType == 2) ? g_user_station_info.rightPalletIndex : g_user_station_info.leftPalletIndex;
        int d1 = params->has("d1value") ? params->get<int>("d1value") : palletSizes[palletIdx][0];
        int d2 = params->has("d2value") ? params->get<int>("d2value") : palletSizes[palletIdx][1];
        calPlacePos(palletType, boxAs, boxBs, layerTypes, layerNum, d1, d2);
        savePalletToFile(palletType, params);
    }

    refreshWorkpieceFrames();
    calStackBoxNum();
    // 保存箱体参数，吸盘参数，取料参数以及一些特定位置参数和速度等 systemmap
    System::getInstance()->updateSystemMap();
    saveSystemMapToFile();
    return 0;
}

/**
 * @brief 获取当前垛板配置 左/右垛是否启用
 * @param enable_l
 * @param enable_r
 */
void PallectConfigPlugin::getCurrentStackConfig(bool &enable_l, bool &enable_r)
{
    enable_l = g_Status.enable_left;
    enable_r = g_Status.enable_right;
}

/**
 * @brief 左/右垛配置-设置是否启用
 * @param type
 * @param enable
 */
void PallectConfigPlugin::setStackEnable(int type, bool enable)
{
    if(1 == type)
    {
        Log::info(USER_LOG, "[Pallet] Set the left stack enable status:{}", enable);
        g_Status.enable_left = enable;
        System::getInstance()->setSystemMap("left_enable", g_Status.enable_left);    // 左垛启用状态 : Int
        enableSafetySensor(1, enable ? SAFETY_ON : SAFETY_OFF);
    }
    else if(2 == type)
    {
        Log::info(USER_LOG, "[Pallet] Set the right stack enable state:{}", enable);
        g_Status.enable_right = enable;
        System::getInstance()->setSystemMap("right_enable", g_Status.enable_right);    // 右垛启用状态 : Int
        enableSafetySensor(2, enable ? SAFETY_ON : SAFETY_OFF);
    }

    System::getInstance()->updateSystemMap();
    saveSystemMapToFile();
}

/**
 * @brief 重置密码
 * @param newPsw
 */
void PallectConfigPlugin::resetPassword(const string &newPsw)
{
    System::getInstance()->setSystemMap("password", newPsw);
}

/**
 * @brief 升降台联动
 * @param enable
 */
void PallectConfigPlugin::setLiftingLinkage(bool enable, RECORD_CURRENT_POINT type)
{
    g_Status.lifting_isLinkage = enable;
    System::getInstance()->setSystemMap("lifting_isLinkage", g_Status.lifting_isLinkage);    // 升降台是否联动
}

/**
 * @brief 机器人重新上电,此过程不检查机器人状态
 */
void PallectConfigPlugin::rePowerRobot()
{
    if(_robot_manager && _robot_manager->isConnected()) { _robot_manager->rePowerOn(PalletGlobalValue::s_eaxisConfig.eaxisSchemeName); }
}

/**
 * @brief 获取安全配置
 * @param isEnable
 */
void PallectConfigPlugin::getSaftyConfig(int &isEnable)
{
    isEnable = _usedSafeCheck;
}

void PallectConfigPlugin::clineFun(lua_State *l, lua_Debug *ar, rsi_media *pm) {}

/**
 * @brief 定时清除观察者列表
 * @param arg
 * @return
 */
void *PallectConfigPlugin::cleanListenerMap(void *arg)
{
    pthread_detach(pthread_self());
    while(1)
    {
        ListenerCollector::resourceRecycle();
        sleep(5);
    }
    pthread_exit(0);
}

/**
 * @brief 外部轴jog
 * @param dir 移动方向(1:向上，2:向下)
 * @return
 */
int PallectConfigPlugin::moveJogEaxis(int dir)
{
    if(_robot_manager && _robot_manager->isConnected() && g_RobotData.robot_status == 6
            && PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus == 2)
    {
        int ret = _robot_manager->moveJogLifting(PalletGlobalValue::s_eaxisConfig.eaxisName, dir == 1 ? 1 : -1, 100, true);    // 1:向上，-1:向下
        if(4 != ret)
        {
            Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Move task failed"), Globalization("Please check the robot"));
            return -1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Move task failed"), Globalization("Please check the robot"));
        return -1;
    }
}

/**
 * @brief 移动外部轴到目标位置
 * @param pose
 * @return
 */
int PallectConfigPlugin::moveEaxis(const std::vector<double> &pose, double e_v)
{
    if(!PalletGlobalValue::s_eaxisConfig.use || !g_user_station_info.enableColumn)
    {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("External axis not enabled"));
        return -1;
    }

    if(_robot_manager && _robot_manager->isConnected() && g_RobotData.robot_status == 6 && g_LiftingStatus == 2)
    {
        int ret = _robot_manager->moveEaxis(PalletGlobalValue::s_eaxisConfig.eaxisSchemeName, pose, e_v);
        if(4 != ret)
        {
            Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Move task failed"), Globalization("Please check the robot"));
            return -1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Move task failed"), Globalization("Please check the robot"));
        return -1;
    }
}

/**
 * @brief 设置过渡点属性
 * @param pallet
 * @param enable
 * @param followLift
 * @param followRPY
 */
void PallectConfigPlugin::setWayPoint(RECORD_CURRENT_POINT type, int index, bool enable, bool followLift)
{
    if(LEFT_OVER_POINT == type)
    {
        // 左码
        switch(index)
        {
            case 0:
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_enable = enable;
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_lift   = followLift;
                break;
            case 1:
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_enable = enable;
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_lift   = followLift;
                break;
            case 2:
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_enable = enable;
                PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_lift   = followLift;
                break;
        }
        saveWayPointToFile("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
        _wayPointParas->set("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
    }
    else if(RIGHT_OVER_POINT == type)
    {
        // 右码
        switch(index)
        {
            case 0:
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_enable = enable;
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_lift   = followLift;
                break;
            case 1:
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_enable = enable;
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_lift   = followLift;
                break;
            case 2:
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_enable = enable;
                PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_lift   = followLift;
                break;
        }
        saveWayPointToFile("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
        _wayPointParas->set("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
    }
    else if(LEFT_PICK_OVER_POINT == type)
    {
        // 左取
        switch(index)
        {
            case 0:
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_enable = enable;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_lift   = followLift;
                break;
            case 1:
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_enable = enable;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_lift   = followLift;
                break;
            case 2:
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp3_enable = enable;
                PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp3_lift   = followLift;
                break;
        }
        saveWayPointToFile("leftPickWaitPoint", PalletGlobalValue::s_leftPickWaitPoints);
        _pickWaitPoint->set("leftWayPoint", PalletGlobalValue::s_leftPickWaitPoints);
    }
    else if(RIGHT_PICK_OVER_POINT == type)
    {
        // 右取
        switch(index)
        {
            case 0:
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_enable = enable;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_lift   = followLift;
                break;
            case 1:
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_enable = enable;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_lift   = followLift;
                break;
            case 2:
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp3_enable = enable;
                PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp3_lift   = followLift;
                break;
        }
        saveWayPointToFile("rightPickWaitPoint", PalletGlobalValue::s_rightPickWaitPoints);
        _pickWaitPoint->set("rightWayPoint", PalletGlobalValue::s_rightPickWaitPoints);
    }
}

/**
 * @brief 获取过渡点属性
 * @return
 */
PropertyMap::Ptr PallectConfigPlugin::getWayPoint()
{
    return _wayPointParas;
}

PropertyMap::Ptr PallectConfigPlugin::getPickWaitPoint()
{
    return _pickWaitPoint;
}

/**
 * @brief 高级设置
 * @param left
 * @param right
 * @param h
 */
void PallectConfigPlugin::setConfig(Pose3D left, Pose3D right)
{
    g_user_station_info.lWobjOffset = left;
    g_user_station_info.rWobjOffset = right;
    refreshWorkpieceFrames();
    saveStationToFile();
}

void PallectConfigPlugin::refreshWorkpieceFrames()
{
    auto buildFrame = [](const s::common::Pose3D& base, const s::common::Pose3D& offsetArg, bool left) {
        s::common::Pose3D work = base;
        s::common::Pose3D offset = offsetArg;
        if(left)
        {
            const int idx = g_user_station_info.leftPalletIndex;
            if(idx >= 0 && idx < (int)g_user_station_info.leftPalletSize.size()
                    && g_user_station_info.leftPalletSize[idx].size() >= 2)
                work[0] = base[0] + g_user_station_info.leftPalletSize[idx][1];
            work[5] = base[5] + 90;
        }
        auto               transform = work.toTransform3D() * offset.toTransform3D();
        s::common::Pose3D result(transform);
        std::vector<double> values;
        values.reserve(6);
        for(int i = 0; i < 6; i++)
            values.push_back(result[i]);
        return values;
    };

    PalletGlobalValue::s_lWorkPiece = buildFrame(_station_info.lWobj, g_user_station_info.lWobjOffset, true);
    PalletGlobalValue::s_rWorkPiece = buildFrame(_station_info.rWobj, g_user_station_info.rWobjOffset, false);
    if(PalletGlobalValue::s_lWorkPiece.size() == 6 && PalletGlobalValue::s_rWorkPiece.size() == 6)
    {
        Log::info(
            USER_LOG,
            "[Pallet] Left workpiece offset({},{},{},{},{},{}), right workpiece offset({},{},{},{},{},{}),",
            PalletGlobalValue::s_lWorkPiece[0], PalletGlobalValue::s_lWorkPiece[1], PalletGlobalValue::s_lWorkPiece[2],
            PalletGlobalValue::s_lWorkPiece[3], PalletGlobalValue::s_lWorkPiece[4], PalletGlobalValue::s_lWorkPiece[5],
            PalletGlobalValue::s_rWorkPiece[0], PalletGlobalValue::s_rWorkPiece[1], PalletGlobalValue::s_rWorkPiece[2],
            PalletGlobalValue::s_rWorkPiece[3], PalletGlobalValue::s_rWorkPiece[4], PalletGlobalValue::s_rWorkPiece[5]);
    }
}

/**
 * @brief 复位返回
 */
void PallectConfigPlugin::exitRestore()
{
    if(PalletGlobalValue::s_system_status)
    {
        if(SystemState::Reset == g_Status.system_state_current)
        {
            Log::info(USER_LOG, "[Pallet] will switch to ready state");
            PalletGlobalValue::s_system_status->command(SystemState::REDY);
        }
        else
        {
            Log::error(USER_LOG, "{} {}",Globalization("[Pallet]"), Globalization("The current state cannot be moved"));
        }
    }
}

void PallectConfigPlugin::sortBoxsUUID(int type, std::vector<BoxInfo>& boxAList, std::vector<BoxInfo>& boxBList, int lengthA, int widthA, int lengthB, int widthB,
                                       std::vector<std::string>& uuidAL, std::vector<std::string>& uuidAR, std::vector<std::string>& uuidBL, std::vector<std::string>& uuidBR)
{
    if(type == 0 || type == 1)
    {
        Pose2D start_putLeftA = calPutPoint(_start_putModeLeft, lengthA, widthA, 0);
        Pose2D start_putLeftB = calPutPoint(_start_putModeLeft, lengthB, widthB, 0);
        uuidAL = sortBox(boxAList, {start_putLeftA.x(), start_putLeftA.y(), 0, 0, 0, 0});
        uuidBL = sortBox(boxBList, {start_putLeftB.x(), start_putLeftB.y(), 0, 0, 0, 0});
    }

    if(type == 0 || type == 2)
    {
        Pose2D start_putRightA = calPutPoint(_start_putModeRight, lengthA, widthA, 0);
        Pose2D start_putRightB = calPutPoint(_start_putModeRight, lengthB, widthB, 0);
        uuidAR = sortBox(boxAList, {start_putRightA.x(), start_putRightA.y(), 0, 0, 0, 0});
        uuidBR = sortBox(boxBList, {start_putRightB.x(), start_putRightB.y(), 0, 0, 0, 0});
    }
}

void PallectConfigPlugin::enableSafetySensor(int index, int enable)
{
    if(!_robot_manager)
        return;
    // 判断使用安全传感器的个数
    if((index == 0 || index == 1) && _laser_config.num > 0 && _laser_config.outEnable.size() > 0)
        _robot_manager->setOutIO(_laser_config.outEnable[0], enable);

    if((index == 0 || index == 2) && _laser_config.num > 0 && _laser_config.outEnable.size() > 1)
        _robot_manager->setOutIO(_laser_config.outEnable[1], enable);
}

void PallectConfigPlugin::initRobotOutput()
{
    if(!_robot_manager)
        return;
    _robot_manager->setDigitalOutputMode(_station_info.outLightGreen1, 0, 2, 50);
    _robot_manager->setDigitalOutputMode(_station_info.outLightGreen2, 0, 2, 50);
    _robot_manager->setOutIO(_station_info.outLightGreen1, 0);      // 绿色
    _robot_manager->setOutIO(_station_info.outLightGreen2, 0);      // 绿色
    _robot_manager->setOutIO(_station_info.outLightYellow1, 1);     // 黄色
    _robot_manager->setOutIO(_station_info.outLightYellow2, 1);     // 黄色
    _robot_manager->setDigitalOutputMode(_station_info.outLightRed1, 0, 2, 50);
    _robot_manager->setDigitalOutputMode(_station_info.outLightRed2, 0, 2, 50);
    _robot_manager->setOutIO(_station_info.outLightRed1, 0);        // 红色
    _robot_manager->setOutIO(_station_info.outLightRed2, 0);        // 红色
    _robot_manager->setOutIO(_station_info.outBuzzer1, 0);          // 蜂鸣器
    _robot_manager->setOutIO(_station_info.outBuzzer2, 0);          // 蜂鸣器
    // 重置吸盘IO
    for (uint32_t i = 0; i < g_sucker_info.outSucker.size(); i++) {
        if(i < g_sucker_info.outputSignal.size() && g_sucker_info.outputSignal[i])
            _robot_manager->setOutIO(g_sucker_info.outSucker[i], SUCKER_OFF);
    }

    _robot_manager->setOutIO(g_sucker_info.outAir, SUCKER_OFF);
    _leftCurLight = _station_info.outLightYellow1;
    _rightCurLight = _station_info.outLightYellow2;
    _leftLightFlash = false;
    _rightLightFlash = false;
}

Pose2D PallectConfigPlugin::calPutPoint(int startPoint, int length, int width, int type)
{
    Pose2D startPut;
    switch(startPoint)
    {
        //首放置点：右上
        case 0:
            startPut[0] = length;
            startPut[1] = 0;
            startPut[2] = 0;
            break;
        //首放置点：左上
        case 1:
            startPut[0] = length;
            startPut[1] = width;
            startPut[2] = 0;
            break;
        //首放置点：左下
        case 2:
            startPut[0] = 0;
            startPut[1] = width;
            startPut[2] = 0;
            break;
        //首放置点：右下
        case 3:
            startPut[0] = 0;
            startPut[1] = 0;
            startPut[2] = 0;
            break;
    }

    return startPut;
}

/**
 * @brief 切换到故障状态
 */
void PallectConfigPlugin::runningToError()
{
    usleep(10000);
    if(_robot_manager && _robot_manager->isConnected())
        _palletMgt->stop();

    _shouldRun = false;
    /// 停止时将左右垛各自的状态机置为待机(当且仅当不为满垛时)
    if(SignalState::Ready != g_Status.left_state_current && SignalState::Full != g_Status.left_state_current && PalletGlobalValue::s_left_status)
        PalletGlobalValue::s_left_status->command(SignalState::Ready);

    if(SignalState::Ready != g_Status.right_state_current && SignalState::Full != g_Status.right_state_current && PalletGlobalValue::s_right_status)
        PalletGlobalValue::s_right_status->command(SignalState::Ready);
}

// 设置灯颜色和蜂鸣器
int PallectConfigPlugin::setLightColor(int ctrMode, LIGHT_COLOR color, bool isFlashing, bool noise)
{
    if(!_robot_manager)
    {
        if(PalletGlobalValue::s_system_status) { PalletGlobalValue::s_system_status->command(SystemState::ERROR); }
        return -1;
    }

    int leftOutputIndex = 0;
    int rightOutputIndex = 0;

    if(ctrMode == 1 || ctrMode == 3)
    {
        _robot_manager->setOutIO(_station_info.outBuzzer1, 0);         // 蜂鸣器

        if(color == RED_COLOR)
            leftOutputIndex = _station_info.outLightRed1;
        else if(color == YELLOW_COLOR)
            leftOutputIndex = _station_info.outLightYellow1;
        else
            leftOutputIndex = _station_info.outLightGreen1;
        if(_leftCurLight == 0)
            _leftCurLight = leftOutputIndex;

        if(_leftLightFlash && _leftCurLight != leftOutputIndex)
        {
            _robot_manager->setDigitalOutputMode(_leftCurLight, 0, 2, 50);
            _robot_manager->setOutIO(_leftCurLight, 0);
            _leftLightFlash = false;
        }
        else if(!_leftLightFlash && _leftCurLight != leftOutputIndex)
        {
            _robot_manager->setOutIO(_leftCurLight, 0);
        }

        if(_leftCurLight != leftOutputIndex)
        {
            if(isFlashing)
            {
                // 闪烁
                _robot_manager->setDigitalOutputMode(leftOutputIndex, 1, 2, 50);
                _robot_manager->setOutIO(leftOutputIndex, 1);
                _leftLightFlash = true;
            }
            else
            {
                _robot_manager->setOutIO(leftOutputIndex, 1);
            }
        }

//        if(noise)
//            _robot_manager->setOutIO(_station_info.outBuzzer1, 1);    // 蜂鸣器

        _leftCurLight = leftOutputIndex;
    }

    if(ctrMode == 2 || ctrMode == 3)
    {
        _robot_manager->setOutIO(_station_info.outBuzzer2, 0);         // 蜂鸣器

        if(color == RED_COLOR)
            rightOutputIndex = _station_info.outLightRed2;
        else if(color == YELLOW_COLOR)
            rightOutputIndex = _station_info.outLightYellow2;
        else
            rightOutputIndex = _station_info.outLightGreen2;

        if(_rightCurLight == 0)
            _rightCurLight = rightOutputIndex;

        if(_rightLightFlash && _rightCurLight != rightOutputIndex)
        {
            _robot_manager->setDigitalOutputMode(_rightCurLight, 0, 2, 50);
            _robot_manager->setOutIO(_rightCurLight, 0);
            _rightLightFlash = false;
        }
        else if(!_rightLightFlash && _rightCurLight != rightOutputIndex)
        {
            _robot_manager->setOutIO(_rightCurLight, 0);
        }

        if(_rightCurLight != rightOutputIndex)
        {
            if(isFlashing)
            {
                // 闪烁
                _robot_manager->setDigitalOutputMode(rightOutputIndex, 1, 2, 50);
                _robot_manager->setOutIO(rightOutputIndex, 1);
                _rightLightFlash = true;
            }
            else
            {
                _robot_manager->setOutIO(rightOutputIndex, 1);
            }
        }

//        if(noise)
//            _robot_manager->setOutIO(_station_info.outBuzzer2, 1);    // 蜂鸣器

        _rightCurLight = rightOutputIndex;
    }

    return 0;
}

int PallectConfigPlugin::calPlacePos(int type, const std::vector<BoxInfo> &boxAs, const std::vector<BoxInfo> &boxBs, const std::vector<int> &layerTypes, int layerNum, int palletL, int palletW)
{
    if((boxAs.empty() && boxBs.empty()) || layerTypes.empty() || layerNum == 0)
        return -1;

    if(type == 0 || type == 1)
    {
        PalletGlobalValue::s_putPoseUpLeftA.clear();
        PalletGlobalValue::s_putPoseLeftA.clear();
        PalletGlobalValue::s_put1PoseLeftA.clear();
        PalletGlobalValue::s_put2PoseLeftA.clear();
        PalletGlobalValue::s_putPoseLeftB.clear();
        PalletGlobalValue::s_put1PoseLeftB.clear();
        PalletGlobalValue::s_put2PoseLeftB.clear();
        PalletGlobalValue::s_putPoseUpLeftB.clear();
    }

    if(type == 0 || type == 2)
    {
        PalletGlobalValue::s_putPoseUpRightA.clear();
        PalletGlobalValue::s_putPoseRightA.clear();
        PalletGlobalValue::s_put1PoseRightA.clear();
        PalletGlobalValue::s_put2PoseRightA.clear();
        PalletGlobalValue::s_putPoseRightB.clear();
        PalletGlobalValue::s_put1PoseRightB.clear();
        PalletGlobalValue::s_put2PoseRightB.clear();
        PalletGlobalValue::s_putPoseUpRightB.clear();
    }

#if OPENCV_USED
    cv::Mat srcAL = cv::imread("./AL.png");
    calculatePlacePos(srcAL, "left", boxAs, _width, _height, _delta_x, _delta_y, _sortBoxUUID_A_l, PalletGlobalValue::s_putPoseLeftA, PalletGlobalValue::s_put1PoseLeftA, PalletGlobalValue::s_put2PoseLeftA, 1);
    cv::imwrite("./ResultAL.png", srcAL);

    cv::Mat srcBL = cv::imread("./BL.png");
    calculatePlacePos(srcBL, "left", boxBs, _width, _height, _delta_x, _delta_y, _sortBoxUUID_B_l, PalletGlobalValue::s_putPoseLeftB, PalletGlobalValue::s_put1PoseLeftB, PalletGlobalValue::s_put2PoseLeftB, 1);
    cv::imwrite("./ResultBL.png", srcBL);

    cv::Mat srcAR = cv::imread("./AR.png");
    calculatePlacePos(srcAR, "right", boxAs, _width, _height, _delta_x, _delta_y, _sortBoxUUID_A_r, PalletGlobalValue::s_putPoseRightA, PalletGlobalValue::s_put1PoseRightA, PalletGlobalValue::s_put2PoseRightA, 1);
    cv::imwrite("./ResultAR.png", srcAR);

    cv::Mat srcBR = cv::imread("./BR.png");
    calculatePlacePos(srcBR, "right", boxBs, _width, _height, _delta_x, _delta_y, _sortBoxUUID_B_r, PalletGlobalValue::s_putPoseRightB, PalletGlobalValue::s_put1PoseRightB, PalletGlobalValue::s_put2PoseRightB, 1);
    cv::imwrite("./ResultBR.png", srcBR);
#else
    // 左右垛邻居关系不同，分别基于原始箱子几何重建，避免共用同一份邻居表导致右侧方向错误
    auto prepareBoxes = [&](const std::vector<BoxInfo>& source, const std::string& side) {
        std::vector<BoxInfo> copy = source;
        for(auto& box : copy)
        {
            box._xp.clear();
            box._xn.clear();
            box._yp.clear();
            box._yn.clear();
        }
        findNearBox(copy, side, _delta_x, _delta_y);
        return copy;
    };

    if(type == 0 || type == 1)
    {
        std::vector<BoxInfo> leftA = prepareBoxes(boxAs, "left");
        std::vector<BoxInfo> leftB = prepareBoxes(boxBs, "left");
        calculatePlacePos("left", leftA, palletW, palletL, _delta_x, _delta_y, _sortBoxUUID_A_l, PalletGlobalValue::s_putPoseLeftA, PalletGlobalValue::s_put1PoseLeftA, PalletGlobalValue::s_put2PoseLeftA, 1);
        calculatePlacePos("left", leftB, palletW, palletL, _delta_x, _delta_y, _sortBoxUUID_B_l, PalletGlobalValue::s_putPoseLeftB, PalletGlobalValue::s_put1PoseLeftB, PalletGlobalValue::s_put2PoseLeftB, 1);
    }
    if(type == 0 || type == 2)
    {
        std::vector<BoxInfo> rightA = prepareBoxes(boxAs, "right");
        std::vector<BoxInfo> rightB = prepareBoxes(boxBs, "right");
        calculatePlacePos("right", rightA, palletW, palletL, _delta_x, _delta_y, _sortBoxUUID_A_r, PalletGlobalValue::s_putPoseRightA, PalletGlobalValue::s_put1PoseRightA, PalletGlobalValue::s_put2PoseRightA, 1);
        calculatePlacePos("right", rightB, palletW, palletL, _delta_x, _delta_y, _sortBoxUUID_B_r, PalletGlobalValue::s_putPoseRightB, PalletGlobalValue::s_put1PoseRightB, PalletGlobalValue::s_put2PoseRightB, 1);
    }
#endif

    double boxHeight = 0;
    if(!boxAs.empty())
        boxHeight = boxAs.at(0)._depth;
    else if(!boxBs.empty())
        boxHeight = boxBs.at(0)._depth;
    _boxHeight = boxHeight;
    return 0;
}

int PallectConfigPlugin::calStackBoxNum()
{
    auto calcSide = [](const PropertyMap::Ptr& params, int& layerSum, int& boxCount) {
        if(!params)
            return;
        const int box_count_A = params->has("boxListA") ? params->get<std::vector<BoxInfo>>("boxListA").size() : 0;
        const int box_count_B = params->has("boxListB") ? params->get<std::vector<BoxInfo>>("boxListB").size() : 0;
        const std::vector<int> layerTypes = params->has("layerTypes")
                                                ? params->get<std::vector<int>>("layerTypes")
                                                : std::vector<int>();
        layerSum = static_cast<int>(layerTypes.size());
        int countBox = 0;
        for(int type : layerTypes)
            countBox += (1 == type) ? box_count_A : box_count_B;
        boxCount = countBox;
    };

    calcSide(_palletsParas, g_PalletCounter.left_layerSum, g_PalletCounter.left_Boxcount);
    if(0 == g_PalletCounter.leftCur_layer)
        g_PalletCounter.leftCur_layer = 1;

    calcSide(_rightPalletsParas, g_PalletCounter.right_layerSum, g_PalletCounter.right_Boxcount);
    if(0 == g_PalletCounter.rightCur_layer)
        g_PalletCounter.rightCur_layer = 1;

    return 0;
}

/// 可达性检测
int PallectConfigPlugin::reachabilityDetect(int type, const std::vector<BoxInfo> &boxAs, const std::vector<BoxInfo> &boxBs,
                                            const std::vector<int> &layerTypes, int layerNum, std::vector<std::string> uuidAR, std::vector<std::string> uuidAL,
                                            std::vector<std::string> uuidBR, std::vector<std::string> uuidBL, int32_t checkType)
{
    if((boxAs.empty() && boxBs.empty()) || layerTypes.empty() || layerNum == 0)
        return -1;

    if(g_user_station_info.startJoint.size() != 6)
    {
        Log::error(USER_LOG,  "{} {}", Globalization("[Pallet]"),  Globalization("Please record the point first"));
        return -1;
    }
    if(!PalletGlobalValue::s_simulation && (!_robot_manager || !_robot_manager->isConnected()))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to connect robot"));
        return -1;
    }
    if((int)layerTypes.size() < layerNum)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The parameters mismatch"));
        return -1;
    }

    if(type == 0 || type == 1)
        _leftReachCheckResult.clear();
    if(type == 0 || type == 2)
        _rightReachCheckResult.clear();

    int layer = 1;

    std::vector<double> lworkPiece /*= {1064.37,415.1,-228.91,0.002,0,-85.547}*/;    // 858.43,130.51,-113.55,-180,0.002,0.014
    std::vector<double> rworkPiece /*= {1064.37,415.1,-228.91,0.002,0,-85.547}*/;    // 858.43,130.51,-113.55,-180,0.002,0.014
    std::vector<double> tool;

    for(int i = 0; i < 6; i++)
    {
        if(i < 3)
        {
            tool.push_back(g_sucker_info.tcpOffset[i] / 1000.0);
            lworkPiece.push_back(PalletGlobalValue::s_lWorkPiece[i] / 1000.0);
            rworkPiece.push_back(PalletGlobalValue::s_rWorkPiece[i] / 1000.0);
        }
        else
        {
            tool.push_back(g_sucker_info.tcpOffset[i] / 180.0 * M_PI);
            // 配置界面RZ方向修正值
            if(i == 5)
                tool[i] += _init_config.rzOffset / 180.0*M_PI;
            lworkPiece.push_back(PalletGlobalValue::s_lWorkPiece[i] / 180.0 * M_PI);
            rworkPiece.push_back(PalletGlobalValue::s_rWorkPiece[i] / 180.0 * M_PI);
        }
    }

    bool result = true;
    std::string errorStr = "";

    // 左右垛
    int startIndex = 0;
    int endIndex = 2;
    if(type == 1)
        endIndex = 1;
    else if(type == 2)
        startIndex = 1;

    for(int k = startIndex; k < endIndex; k++)
    {
        std::vector<double> workPiece = (0 == k) ? lworkPiece : rworkPiece;
        std::vector<BoxInfo> sortedListA;
        std::vector<BoxInfo> sortedListB;

        const std::vector<std::string> emptyList;
        const std::vector<std::string>& sideUuidAL = (0 == k)
                                                         ? (uuidAL.empty() ? _sortBoxUUID_A_l : uuidAL)
                                                         : emptyList;
        const std::vector<std::string>& sideUuidBL = (0 == k)
                                                         ? (uuidBL.empty() ? _sortBoxUUID_B_l : uuidBL)
                                                         : emptyList;
        const std::vector<std::string>& sideUuidAR = (1 == k)
                                                         ? (uuidAR.empty() ? _sortBoxUUID_A_r : uuidAR)
                                                         : emptyList;
        const std::vector<std::string>& sideUuidBR = (1 == k)
                                                         ? (uuidBR.empty() ? _sortBoxUUID_B_r : uuidBR)
                                                         : emptyList;

        auto buildSorted = [](const std::vector<BoxInfo>& source, const std::vector<std::string>& uuids) {
            std::vector<BoxInfo> sorted;
            if(uuids.empty())
                return source;
            sorted.reserve(uuids.size());
            for(const auto& uuid : uuids)
            {
                for(const auto& item : source)
                {
                    if(item._uuid == uuid)
                    {
                        sorted.push_back(item);
                        break;
                    }
                }
            }
            return sorted;
        };

        if(0 == k)
        {
            sortedListA = buildSorted(boxAs, sideUuidAL);
            sortedListB = buildSorted(boxBs, sideUuidBL);
        }
        else
        {
            sortedListA = buildSorted(boxAs, sideUuidAR);
            sortedListB = buildSorted(boxBs, sideUuidBR);
        }

        const BoxConfig& sideBox = (0 == k) ? g_user_station_info.leftBoxConfig : g_user_station_info.rightBoxConfig;
        const double boxh = sideBox.h / 1000.0;
        const Pose3D dirTrans = PosePlanner::computeDirPose(sideBox.dir);
        const PropertyMap::Ptr sideMap = (0 == k) ? _palletsParas : _rightPalletsParas;
        const double layerTolerance = (sideMap && sideMap->has("layerTolerance"))
                                          ? sideMap->get<int>("layerTolerance")
                                          : 0;

        // 层数
        for(int j = 0; j < layerNum; j++)
        {
            // A or B
            int layerType = layerTypes.at(j);
            std::vector<BoxInfo> box;
            layer = j + 1;
            result = true;
            Log::debug(USER_LOG, "[Pallet] Reachability detect will check layer:{}, type:{}", layer, 1 == layerType ? "A" : "B");
            std::vector<s::common::Pose3D> putPose;
            std::vector<s::common::Pose3D> put1Pose;

            if(k == 0)
            {
                if(1 == layerType)
                {
                    putPose  = PalletGlobalValue::s_putPoseLeftA;
                    put1Pose = PalletGlobalValue::s_put1PoseLeftA;
                    box      = sortedListA;
                }
                else if(2 == layerType)
                {
                    putPose  = PalletGlobalValue::s_putPoseLeftB;
                    put1Pose = PalletGlobalValue::s_put1PoseLeftB;
                    box      = sortedListB;
                }
                else
                {
                    Log::error(USER_LOG, "{} {},{}:{}", Globalization("[Pallet]"), Globalization("Reachability detection failed"), Globalization("type is"), layerType);
                    return -1;
                }
            }
            else
            {
                if(1 == layerType)
                {
                    putPose  = PalletGlobalValue::s_putPoseRightA;
                    put1Pose = PalletGlobalValue::s_put1PoseRightA;
                    box      = sortedListA;
                }
                else if(2 == layerType)
                {
                    putPose  = PalletGlobalValue::s_putPoseRightB;
                    put1Pose = PalletGlobalValue::s_put1PoseRightB;
                    box      = sortedListB;
                }
                else
                {
                    Log::error(USER_LOG, "{} {},{}:{}", Globalization("[Pallet]"), Globalization("Reachability detection failed"), Globalization("type is"), layerType);
                    return -1;
                }
            }

            if(putPose.empty() || putPose.size() != box.size())
            {
                Log::error(USER_LOG, "[Pallet] Reachability detection failed: box/pose count mismatch, side:{}, layer:{}, boxes:{}, poses:{}",
                           k == 0 ? "left" : "right", layer, box.size(), putPose.size());
                result = false;
            }
            else if(PalletGlobalValue::s_simulation)
            {
                for(auto& item : box)
                    item._checkSuccess = true;
            }
            else
            {
                // 自动排垛检测与保存检测都需要执行，checkType 仅用于调用方语义区分
                for(size_t i = 0; i < putPose.size(); i++)
                {
                    if(i >= put1Pose.size())
                    {
                        result = false;
                        break;
                    }
                    DucoRPC::ReachabilityParams returnsconst;
                    Pose3D tmp_near_pose = PosePlanner::computePutNear(putPose[i], put1Pose[i], dirTrans, boxh, layer,
                                                                       g_user_station_info.scaleOutRatio, g_user_station_info.zOffset);
                    Pose3D _place_offset = PosePlanner::computePutOffset(putPose[i], dirTrans, boxh, layer,
                                                                         g_user_station_info.putHeightRatio, layerTolerance);
                    Pose3D _place        = PosePlanner::computePutPose(putPose[i], dirTrans, boxh, layer, layerTolerance);
                    Pose3D _place_up     = PosePlanner::computePutUp(putPose[i], dirTrans, boxh, layer, layerTolerance);

                    std::vector<std::vector<double>> checkPoints;
                    checkPoints.push_back({tmp_near_pose[0], tmp_near_pose[1], tmp_near_pose[2], tmp_near_pose[3], tmp_near_pose[4], tmp_near_pose[5]});
                    checkPoints.push_back({_place_offset[0], _place_offset[1], _place_offset[2], _place_offset[3], _place_offset[4], _place_offset[5]});
                    checkPoints.push_back({_place[0], _place[1], _place[2], _place[3], _place[4], _place[5]});
                    checkPoints.push_back({_place_up[0], _place_up[1], _place_up[2], _place_up[3], _place_up[4], _place_up[5]});
                    Log::debug(USER_LOG, "[Pallet] Start reach check .");
                    vector<double> current_pos;
                    for(int n = 0; n < 6; n++)
                        current_pos.push_back(g_user_station_info.startJoint[n]/180.0*M_PI);

                    int ret = _robot_manager->reachCheck(returnsconst, {0, 0, 0, 0, 0, 0}, workPiece, tool, current_pos, checkPoints);
                    bool reachable = (ret == 0) && returnsconst.result;
                    box.at(i)._checkSuccess = reachable;
                    Log::debug(USER_LOG, "[Pallet] Pallet:{}, layer:{}, box_index:{}, type:{}, reachCheck result:{}",
                              0 == k ? "left" : "right", layer, i, layerType, reachable);
                    if(!reachable)
                        result = false;
                }
            }

            if(!result)
            {
                if(0 == k)
                    _leftReachCheckResult[layer] = box;
                else
                    _rightReachCheckResult[layer] = box;
            }
        }
    }

    if(_leftReachCheckResult.size() > 0 || _rightReachCheckResult.size() > 0)
        return -1;

    return 0;
}

/**
 * @brief 查看可达性检测的结果
 * @param layer 层数
 * @return
 */
std::vector<BoxInfo> PallectConfigPlugin::viewReachResult(int type, int layer)
{
    if(type == 1)
    {
        auto it = _leftReachCheckResult.find(layer);
        if(it != _leftReachCheckResult.end())
            return it->second;
    }
    else
    {
        auto it = _rightReachCheckResult.find(layer);
        if(it != _rightReachCheckResult.end())
            return it->second;
    }

    return std::vector<BoxInfo>();
}

/**
 * @brief 箱体排序
 * @return
 */
int PallectConfigPlugin::sortBoxs(int type, PropertyMap::Ptr& params)
{
    std::vector<BoxInfo> boxAsLeft, boxAsRight;
    std::vector<BoxInfo> boxBsLeft, boxBsRight;
    // A垛型箱体列表排序
    if(params->has("boxListA"))
    {
        boxAsLeft  = params->get<std::vector<BoxInfo>>("boxListA");
        boxAsRight = params->get<std::vector<BoxInfo>>("boxListA");
    }
    else
    {
        Log::debug(USER_LOG, "[Pallet] There is no boxListA, no need sort");
    }
    if(params->has("boxListB"))
    {
        // B垛型箱体列表排序
        boxBsLeft  = params->get<std::vector<BoxInfo>>("boxListB");
        boxBsRight = params->get<std::vector<BoxInfo>>("boxListB");
    }
    else
    {
        Log::debug(USER_LOG, "[Pallet] There is no boxListB, no need sort");
    }

    // 重置数据
    for(int i = 0; i < boxAsLeft.size(); i++)
    {
        boxAsLeft.at(i)._xn.clear();
        boxAsLeft.at(i)._yn.clear();
        boxAsLeft.at(i)._xp.clear();
        boxAsLeft.at(i)._yp.clear();
    }
    for(int i = 0; i < boxBsLeft.size(); i++)
    {
        boxBsLeft.at(i)._xn.clear();
        boxBsLeft.at(i)._yn.clear();
        boxBsLeft.at(i)._xp.clear();
        boxBsLeft.at(i)._yp.clear();
    }
    for(int i = 0; i < boxAsRight.size(); i++)
    {
        boxAsRight.at(i)._xn.clear();
        boxAsRight.at(i)._yn.clear();
        boxAsRight.at(i)._xp.clear();
        boxAsRight.at(i)._yp.clear();
    }
    for(int i = 0; i < boxBsRight.size(); i++)
    {
        boxBsRight.at(i)._xn.clear();
        boxBsRight.at(i)._yn.clear();
        boxBsRight.at(i)._xp.clear();
        boxBsRight.at(i)._yp.clear();
    }

    //*****************************************************************************************
    //******************* 坐标系转化：前端返出的中心点与外接框的坐标点坐标系不一致 *********************
    //*****************************************************************************************
    for(auto &v : boxAsLeft)
    {
        auto temp1 = v._boundingBox.ymin;
        auto temp2 = v._boundingBox.ymax;
        auto temp3 = v._boundingBox.xmin;
        auto temp4 = v._boundingBox.xmax;

        v._boundingBox.xmin = temp1;
        v._boundingBox.xmax = temp2;
        v._boundingBox.ymin = temp3;
        v._boundingBox.ymax = temp4;
    }
    for(auto &v : boxBsLeft)
    {
        auto temp1 = v._boundingBox.ymin;
        auto temp2 = v._boundingBox.ymax;
        auto temp3 = v._boundingBox.xmin;
        auto temp4 = v._boundingBox.xmax;

        v._boundingBox.xmin = temp1;
        v._boundingBox.xmax = temp2;
        v._boundingBox.ymin = temp3;
        v._boundingBox.ymax = temp4;
    }
    for(auto &v : boxAsRight)
    {
        auto temp1 = v._boundingBox.ymin;
        auto temp2 = v._boundingBox.ymax;
        auto temp3 = v._boundingBox.xmin;
        auto temp4 = v._boundingBox.xmax;

        v._boundingBox.xmin = temp1;
        v._boundingBox.xmax = temp2;
        v._boundingBox.ymin = temp3;
        v._boundingBox.ymax = temp4;
    }
    for(auto &v : boxBsRight)
    {
        auto temp1 = v._boundingBox.ymin;
        auto temp2 = v._boundingBox.ymax;
        auto temp3 = v._boundingBox.xmin;
        auto temp4 = v._boundingBox.xmax;

        v._boundingBox.xmin = temp1;
        v._boundingBox.xmax = temp2;
        v._boundingBox.ymin = temp3;
        v._boundingBox.ymax = temp4;
    }

    //************************************************************
    //*******************  获取垛型配置：上下左右边距 ****************
    //************************************************************
    auto getInt = [&params](const char* key) -> int {
        return (params && params->has(key)) ? params->get<int>(key) : 0;
    };
    int lefttanceA  = getInt("pallectALeftDis");
    int righttanceA = getInt("pallectARightDis");
    int toptanceA   = getInt("pallectAUpDis");
    int downtanceA  = getInt("pallectADownDis");
    int lefttanceB  = getInt("pallectBLeftDis");
    int righttanceB = getInt("pallectBRightDis");
    int toptanceB   = getInt("pallectBUpDis");
    int downtanceB  = getInt("pallectBDownDis");
    Log::debug(USER_LOG, "[Pallet-A]L R T B:{},{},{},{}", lefttanceA, righttanceA, toptanceA, downtanceA);
    Log::debug(USER_LOG, "[Pallet-B]L R T B:{},{},{},{}", lefttanceB, righttanceB, toptanceB, downtanceB);

    //************************************************************
    //******************* 找邻近边：邻近组关系网 *********************
    //************************************************************
    if(type == 0 || type == 1)
    {
        _height = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0];
        _width  = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1];
        findNearBox(boxAsLeft, "left", _delta_x, _delta_y);
        findNearBox(boxBsLeft, "left", _delta_x, _delta_y);
    }
    if(type == 0 || type == 2)
    {
        _height = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][0];
        _width  = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][1];
        findNearBox(boxAsRight, "right", _delta_x, _delta_y);
        findNearBox(boxBsRight, "right", _delta_x, _delta_y);
    }

#if OPENCV_USED
    cv::Mat BoxAImg = cv::Mat(_height, _width, CV_8UC3, cv::Scalar(255, 255, 255));    //白色背景
    for(auto v : boxAsLeft)
    {
        cv::Point2f lt(v._boundingBox.ymin, v._boundingBox.xmin);
        cv::Point2f rb(v._boundingBox.ymax, v._boundingBox.xmax);
        cv::rectangle(BoxAImg, lt, rb, cv::Scalar(96, 164, 244), -1);    //-1填充矩形
        cv::rectangle(BoxAImg, lt, rb, cv::Scalar(0, 0, 0));
        cv::putText(BoxAImg, v._uuid.substr(0, 4), cv::Point2f(v._yc, v._xc), 1, 1, cv::Scalar(255, 255, 255));
    }
    cv::Mat BoxBImg = cv::Mat(_height, _width, CV_8UC3, cv::Scalar(255, 255, 255));    //白色背景
    for(auto v : boxBsLeft)
    {
        cv::Point2f lt(v._boundingBox.ymin, v._boundingBox.xmin);
        cv::Point2f rb(v._boundingBox.ymax, v._boundingBox.xmax);
        cv::rectangle(BoxBImg, lt, rb, cv::Scalar(96, 164, 244), -1);    //-1填充矩形
        cv::rectangle(BoxBImg, lt, rb, cv::Scalar(0, 0, 0));
        cv::putText(BoxBImg, v._uuid.substr(0, 4), cv::Point2f(v._yc, v._xc), 1, 1, cv::Scalar(255, 255, 255));
    }
#endif
    //************************************************************
    //************ 排序：根据A/B垛垛形，邻近组关系网排序  **************
    //************************************************************

    //************************************************************
    //************** 根据上下左右边距重新计算垛板的长宽  ***************
    //************************************************************
    const int leftPalletHeight  = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0];
    const int leftPalletWidth   = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1];
    const int rightPalletHeight = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][0];
    const int rightPalletWidth  = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][1];

    const int heightALeft  = leftPalletHeight - toptanceA - downtanceA;
    const int widthALeft   = leftPalletWidth - lefttanceA - righttanceA;
    const int heightARight = rightPalletHeight - toptanceA - downtanceA;
    const int widthARight  = rightPalletWidth - lefttanceA - righttanceA;
    const Pose2D start_ALeft  = calPutPoint(_start_putModeLeft, heightALeft, widthALeft, 0);
    const Pose2D start_ARight = calPutPoint(_start_putModeRight, heightARight, widthARight, 0);

    //************ A垛左/右边排序  **************
    //************************************************************
    if(boxAsLeft.size() >= 1)
    {
#if OPENCV_USED
        _sortBoxUUID_A_l = sortBox(boxAsLeft, {start_ALeft.x(), start_ALeft.y(), 0, 0, 0, 0}, "AL", BoxAImg);
        _sortBoxUUID_A_r = sortBox(boxAsRight, {start_ARight.x(), start_ARight.y(), 0, 0, 0, 0}, "AR", BoxAImg);
#else
        if(type == 0 || type == 1)
            _sortBoxUUID_A_l = sortBox(boxAsLeft, {start_ALeft.x(), start_ALeft.y(), 0, 0, 0, 0});
        if(type == 0 || type == 2)
            _sortBoxUUID_A_r = sortBox(boxAsRight, {start_ARight.x(), start_ARight.y(), 0, 0, 0, 0});
#endif
        if(type == 0 || type == 1)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_a_l", _sortBoxUUID_A_l);
            params->set("boxListA", boxAsLeft);
        }
        if(type == 2)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_a_r", _sortBoxUUID_A_r);
            params->set("boxListA", boxAsRight);
        }
        else if(type == 0)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_a_r", _sortBoxUUID_A_r);
        }
    }
    else
    {
        Log::debug(USER_LOG, "[Pallet] BoxListA size is {}, no need to sort", boxAsLeft.size());
    }

    //************ B垛左/右边排序  **************
    //************************************************************
    const int heightBLeft  = leftPalletHeight - toptanceB - downtanceB;
    const int widthBLeft   = leftPalletWidth - lefttanceB - righttanceB;
    const int heightBRight = rightPalletHeight - toptanceB - downtanceB;
    const int widthBRight  = rightPalletWidth - lefttanceB - righttanceB;
    const Pose2D start_BLeft  = calPutPoint(_start_putModeLeft, heightBLeft, widthBLeft, 0);
    const Pose2D start_BRight = calPutPoint(_start_putModeRight, heightBRight, widthBRight, 0);
    if(boxBsLeft.size() >= 1)
    {
#if OPENCV_USED
        _sortBoxUUID_B_l = sortBox(boxBsLeft, {start_BLeft.x(), start_BLeft.y(), 0, 0, 0, 0}, "BL", BoxBImg);
        _sortBoxUUID_B_r = sortBox(boxBsRight, {start_BRight.x(), start_BRight.y(), 0, 0, 0, 0}, "BR", BoxBImg);
#else
        if(type == 0 || type == 1)
            _sortBoxUUID_B_l = sortBox(boxBsLeft, {start_BLeft.x(), start_BLeft.y(), 0, 0, 0, 0});
        if(type == 0 || type == 2)
            _sortBoxUUID_B_r = sortBox(boxBsRight, {start_BRight.x(), start_BRight.y(), 0, 0, 0, 0});
#endif
        if(type == 0 || type == 1)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_b_l", _sortBoxUUID_B_l);
            params->set("boxListB", boxBsLeft);
        }
        if(type == 2)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_b_r", _sortBoxUUID_B_r);
            params->set("boxListB", boxBsRight);
        }
        else if(type == 0)
        {
            System::getInstance()->setSystemMap("sort_box_uuid_b_r", _sortBoxUUID_B_r);
        }
    }
    else
    {
        Log::debug(USER_LOG, "[Pallet] BoxListB size is {}, no need to sort", boxBsLeft.size());
    }

    return 0;
}

/// 手动清垛
int PallectConfigPlugin::manualClearPallet(int type, bool persist)
{
    Log::info(
        USER_LOG, "[Pallet] Manual palletizing:{}, enable_left:{}, enable_right:{}", 1 == type ? "左垛" : "右垛", g_Status.enable_left, g_Status.enable_right);

    if(1 == type && g_Status.enable_left)
    {
        g_PalletCounter.leftCur_layer      = 1;    // 左垛当前层 : Int
        g_PalletCounter.left_layerSum      = 0;    // 左垛总共层 : Int
        g_PalletCounter.leftCur_count      = 0;    // 左垛当前箱 : Int
        g_PalletCounter.left_Boxcount      = 0;    // 左垛总共箱 : Int
        g_PalletCounter.currentLayer_box_l = 0;    // 左垛当前层的当前箱
        _box_index                         = 0;

        if(PalletGlobalValue::s_left_status) { PalletGlobalValue::s_left_status->command(Clear); }
        if(_robot_manager) { _robot_manager->setOutIO(_station_info.outPalletFull_l, 0); }
    }
    else if(2 == type && g_Status.enable_right)
    {
        g_PalletCounter.rightCur_layer     = 1;    // 右垛当前层 : Int
        g_PalletCounter.right_layerSum     = 0;    // 右垛总共层 : Int
        g_PalletCounter.rightCur_count     = 0;    // 右垛当前箱 : Int
        g_PalletCounter.right_Boxcount     = 0;    // 右垛总共箱 : Int
        g_PalletCounter.currentLayer_box_r = 0;    // 右垛当前层的当前箱
        if(PalletGlobalValue::s_right_status) { PalletGlobalValue::s_right_status->command(Clear); }
        _box_index = 0;
        if(_robot_manager) { _robot_manager->setOutIO(_station_info.outPalletFull_r, 0); }
    }

    calStackBoxNum();
    if(persist)
    {
        System::getInstance()->updateSystemMap();
        saveSystemMapToFile();
    }
    return 0;
}

/// 重置计数
int PallectConfigPlugin::resetPalletCount(int type)
{
    switch(type)
    {
        case 1:    // 重置左垛相关
            Log::info(USER_LOG, "[Pallet] Reset the left stack related count");
            g_PalletCounter.leftBox_sum     = 0;    // 左垛累箱数 : Int
            g_PalletCounter.leftPallect_sum = 0;    // 左垛累垛数 : Int
            g_PalletCounter.leftAvg_beat    = 0;    // 左垛平均节拍 : Int
            g_PalletCounter.leftAvg_time    = 0;    // 左垛平均耗时 : Int
            g_PalletCounter.leftBox_time    = 0;    // 左垛所有箱子耗时
            g_PalletCounter.leftPallet_time = 0;    // 左垛所有垛（整垛）耗时
            break;
        case 2:    // 重置右垛相关
            Log::info(USER_LOG, "[Pallet] Reset the right stack related count");
            g_PalletCounter.rightBox_sum     = 0;    // 右垛累箱数 : Int
            g_PalletCounter.rightPallect_sum = 0;    // 右垛累垛数 : Int
            g_PalletCounter.rightAvg_beat    = 0;    // 右垛平均节拍 : Int
            g_PalletCounter.rightAvg_time    = 0;    // 右垛平均耗时 : Int
            g_PalletCounter.rightBox_time    = 0;    // 右垛所有箱子耗时
            g_PalletCounter.rightPallet_time = 0;    // 右垛所有垛（整垛）耗时
            break;
        case 3:    // 重置历史相关
            Log::info(USER_LOG, "[Pallet] Reset historical related counts");
            g_PalletCounter.history_box     = 0;    // 历史箱数 : Int
            g_PalletCounter.history_pallect = 0;    // 历史垛数 : Int
            g_PalletCounter.speed_box       = 0;    // 平均速度-箱 : Int
            g_PalletCounter.speed_pallect   = 0;    // 平均速度-垛 : Int
            break;
    }
    System::getInstance()->updateSystemMap();
    saveSystemMapToFile();

    return 0;
}

/// 暂停
void PallectConfigPlugin::pausePallet()
{
    if(g_Status.system_state_current == SystemState::Runing)
    {
        if(_palletMgt->getOneLoopFin())
            _robot_manager->pause();
        else
            _palletMgt->pause();

        PalletGlobalValue::s_system_status->command(SystemState::Pause);
        Log::info(USER_LOG, "[Pallet] Perform a pause operation");
    }
    else
    {
        Log::info(USER_LOG, "[Pallet] Currently is running state and does not require pause");
    }
}

/// 停止
void PallectConfigPlugin::stopPallet()
{
    if(SystemState::Runing == g_Status.system_state_current || SystemState::Pause == g_Status.system_state_current ||
       SystemState::ERROR == g_Status.system_state_current)
    {
        Log::info(USER_LOG, "[Pallet] Trigger stop and will switch to ready state");
        _shouldRun = false;
        if(SystemState::ERROR != g_Status.system_state_current)
            PalletGlobalValue::s_system_status->command(SystemState::REDY);

        // 等待系统状态机切换
        usleep(10000);
        // 码垛系统状态机和机器人状态机可能不同步
        if(_palletMgt != nullptr)
            _palletMgt->stop();
        stopRunningThread();

        // 停止时将左右垛各自的状态机置为待机(当且仅当不为满垛时)
        if(SignalState::Full != g_Status.left_state_current && PalletGlobalValue::s_left_status)
        {
            if(g_PalletCounter.leftCur_layer == g_PalletCounter.left_layerSum && g_PalletCounter.leftCur_count == g_PalletCounter.left_Boxcount)
            {
                Log::info(USER_LOG, "[Pallet] Left stack is set to full state");
                PalletGlobalValue::s_left_status->command(SignalState::Full);
            }
            else
            {
                PalletGlobalValue::s_left_status->command(SignalState::Ready);
            }
        }
        // 停止时将左右垛各自的状态机置为待机(当且仅当不为满垛时)
        if(SignalState::Full != g_Status.right_state_current && PalletGlobalValue::s_right_status)
        {
            if(g_PalletCounter.rightCur_layer == g_PalletCounter.right_layerSum && g_PalletCounter.rightCur_count == g_PalletCounter.right_Boxcount)
            {
                Log::info(USER_LOG, "[Pallet] Right stack is set to full state");
                PalletGlobalValue::s_right_status->command(SignalState::Full);
            }
            else
            {
                PalletGlobalValue::s_right_status->command(SignalState::Ready);
            }
        }
    }
    else
    {
        Log::info(USER_LOG, "[Pallet] Current status is {}, unable to switch to ready state", g_Status.system_state_current);
    }
}

/// 继续
void PallectConfigPlugin::continuePallet()
{
    if(g_Status.system_state_current == SystemState::Pause)
    {
        if(!_robot_manager->isConnected())
        {
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The network connection is disconnected, please restart"));
            return;
        }
        // 机器人碰撞会触发机器人暂停
        if(_collStatus)
            _robot_manager->collisionReset();

        PalletGlobalValue::s_system_status->command(SystemState::Runing);
        // 清除码垛暂停并由当前状态调用机器人继续, 使被阻塞的运动任务继续运行至目标点
        _palletMgt->resume();

        if(_usedSafeCheck)
        {
            // 左垛为满垛或左垛未启用
            if(SignalState::Full == g_Status.left_state_current || !g_Status.enable_left)
            {
                Log::info(USER_LOG, "[Pallet] The left stack safety signal enable state will be set: false");
                enableSafetySensor(1, SAFETY_OFF);
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] The left stack safety signal enable state will be set: true");
                enableSafetySensor(1, SAFETY_ON);
            }

            // 右垛为满垛或右垛未启用
            if(SignalState::Full == g_Status.right_state_current || !g_Status.enable_right)
            {
                Log::info(USER_LOG, "[Pallet] The right stack safety signal enable state will be set: false");
                enableSafetySensor(2, SAFETY_OFF);
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] The right stack safety signal enable state will be set: true");
                enableSafetySensor(2, SAFETY_ON);
            }
        }
    }
    else
    {
        Log::debug(USER_LOG, "[Pallet] Current state is not pause, don't continue");
    }
}

/// 忽略并继续
void PallectConfigPlugin::ignorContinuePallet()
{
    if(_collStatus)
        _robot_manager->collisionReset();
    if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus != 2)
        _robot_manager->eaxisEnable(true, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);

    if(SystemState::Runing == g_Status.system_state_previous)
    {
        PalletGlobalValue::s_system_status->command(SystemState::Runing);
        _palletMgt->resume();

        if( _usedSafeCheck)
        {
            // 左垛为满垛或左垛未启用
            if(SignalState::Full == g_Status.left_state_current || !g_Status.enable_left)
            {
                Log::info(USER_LOG, "[Pallet]将设置左垛安全入侵信号使能状态: false");
                enableSafetySensor(1, SAFETY_OFF);
            }
            else
            {
                Log::info(USER_LOG, "[Pallet]将设置左垛安全入侵信号使能状态: true");
                enableSafetySensor(1, SAFETY_ON);
            }

            // 右垛为满垛或右垛未启用
            if(SignalState::Full == g_Status.right_state_current || !g_Status.enable_right)
            {
                Log::info(USER_LOG, "[Pallet]将设置右垛安全入侵信号使能状态: false");
                enableSafetySensor(2, SAFETY_OFF);
            }
            else
            {
                Log::info(USER_LOG, "[Pallet]将设置右垛安全入侵信号使能状态: true");
                enableSafetySensor(2, SAFETY_ON);
            }
        }
    }
    else
    {
        Log::info(USER_LOG, "[Pallet]点击了忽略并继续, 将切换至待机状态 ...");
        if(PalletGlobalValue::s_system_status)
        {
            PalletGlobalValue::s_system_status->command(SystemState::REDY);
        }
    }
}

/// 左/右垛开始 palletType:1=左, 2=右
int PallectConfigPlugin::startPallet(int palletType)
{
    if(!_isInitSuccessed)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("station is not initialized, please restart"));
        return -1;
    }

    if(g_user_station_info.leftBoxConfig.l1 == 0 || g_user_station_info.leftBoxConfig.l2 == 0 || g_user_station_info.leftBoxConfig.h == 0
            || (PalletGlobalValue::s_doubleLine && !g_user_station_info.sameProduct && (g_user_station_info.rightBoxConfig.l1 == 0 || g_user_station_info.rightBoxConfig.l2 == 0 || g_user_station_info.rightBoxConfig.h == 0)))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please modify the box parameters"));
        return -1;
    }

    if(g_user_station_info.leftPickTCP.size() != 6 || g_user_station_info.leftPickJoint.size() != 6
            || (PalletGlobalValue::s_doubleLine && !g_user_station_info.sameProduct && (g_user_station_info.rightPickTCP.size() != 6 || g_user_station_info.rightPickJoint.size() != 6)))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please teach where to pick up the material"));
        return -1;
    }

    if(g_user_station_info.leftPickWaitTCP.size() != 6 || g_user_station_info.leftPickWaitJoint.size() != 6
            || (PalletGlobalValue::s_doubleLine && !g_user_station_info.sameProduct && (g_user_station_info.rightPickWaitTCP.size() != 6 || g_user_station_info.rightPickWaitJoint.size() != 6)))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please teach where to wait for the material"));
        return -1;
    }

    if(g_user_station_info.leftPickUpHeight <= 0
            || ((PalletGlobalValue::s_doubleLine && !g_user_station_info.sameProduct) && g_user_station_info.rightPickUpHeight <= 0))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please set the lifting height of the reclaim"));
        return -1;
    }

    auto hasStackConfig = [](const PropertyMap::Ptr& params) {
        if(!params || !params->has("layerNumber") || params->get<int>("layerNumber") <= 0)
            return false;
        const bool hasA = params->has("boxListA") && !params->get<std::vector<BoxInfo>>("boxListA").empty();
        const bool hasB = params->has("boxListB") && !params->get<std::vector<BoxInfo>>("boxListB").empty();
        return hasA || hasB;
    };

    if(!hasStackConfig(_palletsParas) || !hasStackConfig(_rightPalletsParas))
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please configure stack type"));
        return -1;
    }

    const bool canLeft = g_Status.enable_left && SignalState::Full != g_Status.left_state_current;
    const bool canRight = g_Status.enable_right && SignalState::Full != g_Status.right_state_current;
    const int requestedType = (palletType == 2) ? 2 : 1;
    int selectedType = 0;
    if(requestedType == 1 && canLeft)
        selectedType = 1;
    else if(requestedType == 2 && canRight)
        selectedType = 2;
    else if(canLeft)
        selectedType = 1;
    else if(canRight)
        selectedType = 2;

    if(selectedType == 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The stack is not enabled or the stack is full"));
        return -1;
    }
    PalletGlobalValue::s_startPalletType = selectedType;

    System::getInstance()->setSystemMap("current_stacking", PalletGlobalValue::s_startPalletType);
    if(_robot_manager && PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus != 2)
       _robot_manager->eaxisEnable(true, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);

    if(PalletGlobalValue::s_system_status) { PalletGlobalValue::s_system_status->command(SystemState::Reset); }

    return 0;
}

/// 完成复位/继续运行
int PallectConfigPlugin::finishReset()
{
    Log::info(USER_LOG, "[Pallet]点击了完成复位(继续运行), 上一个状态:{}", g_Status.system_state_previous);
    // if(SystemState::ERROR == g_Status.system_state_previous ||
    // SystemState::REDY  == g_Status.system_state_previous)
    {
        if(_robot_manager && _robot_manager->isConnected())
        {
            if(_collStatus)
                _robot_manager->collisionReset();
            if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus != 2)
                _robot_manager->eaxisEnable(true, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
        }
        if(nullptr != PalletGlobalValue::s_system_status)
        {
            if(!_palletsParas || !_rightPalletsParas)
            {
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please configure stack type"));
                return -1;
            }
            // 检查垛型箱子个数
            vector<int> layerTypes;
            _runNumber = 0;

            auto readInt = [](const PropertyMap::Ptr& map, const char* key, int fallback) {
                return (map && map->has(key)) ? map->get<int>(key) : fallback;
            };
            layerTypes = _palletsParas->has("layerTypes") ? _palletsParas->get<vector<int>>("layerTypes") : vector<int>();
            vector<BoxInfo> boxAs = _palletsParas->has("boxListA") ? _palletsParas->get<std::vector<BoxInfo>>("boxListA") : vector<BoxInfo>();
            vector<BoxInfo> boxBs = _palletsParas->has("boxListB") ? _palletsParas->get<std::vector<BoxInfo>>("boxListB") : vector<BoxInfo>();
            int layerNum = readInt(_palletsParas, "layerNumber", 0);
            int d1 = readInt(_palletsParas, "d1value", g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0]);
            int d2 = readInt(_palletsParas, "d2value", g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1]);
            calPlacePos(1, boxAs, boxBs, layerTypes, layerNum, d1, d2);

            layerTypes = _rightPalletsParas->has("layerTypes") ? _rightPalletsParas->get<vector<int>>("layerTypes") : vector<int>();
            boxAs = _rightPalletsParas->has("boxListA") ? _rightPalletsParas->get<std::vector<BoxInfo>>("boxListA") : vector<BoxInfo>();
            boxBs = _rightPalletsParas->has("boxListB") ? _rightPalletsParas->get<std::vector<BoxInfo>>("boxListB") : vector<BoxInfo>();
            layerNum = readInt(_rightPalletsParas, "layerNumber", 0);
            d1 = readInt(_rightPalletsParas, "d1value", g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][0]);
            d2 = readInt(_rightPalletsParas, "d2value", g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][1]);
            calPlacePos(2, boxAs, boxBs, layerTypes, layerNum, d1, d2);

            int box_count_A = PalletGlobalValue::s_putPoseLeftA.size();
            int box_count_B = PalletGlobalValue::s_putPoseLeftB.size();
            if(PalletGlobalValue::s_startPalletType == 1)
            {
                box_count_A = PalletGlobalValue::s_putPoseLeftA.size();
                box_count_B = PalletGlobalValue::s_putPoseLeftB.size();
                layerTypes = _palletsParas->has("layerTypes") ? _palletsParas->get<std::vector<int>>("layerTypes") : std::vector<int>();
            }
            else
            {
                box_count_A = PalletGlobalValue::s_putPoseRightA.size();
                box_count_B = PalletGlobalValue::s_putPoseRightB.size();
                layerTypes = _rightPalletsParas->has("layerTypes")
                                 ? _rightPalletsParas->get<std::vector<int>>("layerTypes")
                                 : std::vector<int>();
            }

            // 判断层数
            if(0 == layerTypes.size())
            {
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The number of stack layers is 0"));
                return -1;
            }

            if(box_count_A == 0 && box_count_B == 0)
            {
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please configure stack type"));
                PalletGlobalValue::s_system_status->command(ERROR);
                return -1;
            }

            stopRunningThread();

            if(_palletMgt == nullptr)
                _palletMgt = make_shared<PalletInsManagement>();
            // 上一次故障/暂停可能遗留暂停标志，重新启动线程前必须清理，否则请求循环不会推进
            _palletMgt->clearPauseState();
            StackingState::s_layerToleranceLeft = readInt(_palletsParas, "layerTolerance", 0);
            StackingState::s_layerToleranceRight = readInt(_rightPalletsParas, "layerTolerance", 0);
            {
                std::lock_guard<std::mutex> lock(_runing_mutex);
                _shouldRun.store(true);
                _runingThread = new std::thread(&PallectConfigPlugin::runingThread, this);
            }
        }
        else
        {
            return -1;
        }
    }

    return 0;
}

void PallectConfigPlugin::stopRunningThread()
{
    _shouldRun.store(false);
    std::thread* worker = nullptr;
    {
        std::lock_guard<std::mutex> lock(_runing_mutex);
        worker = _runingThread;
        _runingThread = nullptr;
    }
    if(worker == nullptr)
        return;
    if(_palletMgt)
        _palletMgt->stop();
    if(worker->joinable())
    {
        if(worker->get_id() == std::this_thread::get_id())
            worker->detach();
        else
            worker->join();
    }
    delete worker;
}

/// 运行线程
void PallectConfigPlugin::runingThread()
{
    Log::info(USER_LOG, "[Pallet]创建码垛运行线程 ...");
    int moveRet = 0;
    time_t  pallet_start_time, pallet_end_time;
    double  countTime_all_box    = 0;    // 两个垛所有箱子的耗时
    double  countTime_all_pallet = 0;    // 两个垛的耗时
    std::vector<double> lworkPiece;
    std::vector<double> rworkPiece;
    std::vector<double> toolPose;
    std::vector<int> layerTypes;
    std::vector<double> epose = {0,0,0};

    int box_count_AL = PalletGlobalValue::s_putPoseLeftA.size();
    int box_count_BL = PalletGlobalValue::s_putPoseLeftB.size();
    int box_count_AR = PalletGlobalValue::s_putPoseRightA.size();
    int box_count_BR = PalletGlobalValue::s_putPoseRightB.size();

    lworkPiece.clear();
    rworkPiece.clear();
    toolPose.clear();
    for(int i = 0; i < 6; i++)
    {
        lworkPiece.push_back(PalletGlobalValue::s_lWorkPiece[i]);
        rworkPiece.push_back(PalletGlobalValue::s_rWorkPiece[i]);
        toolPose.push_back(g_sucker_info.tcpOffset[i]);
        // 配置界面RZ方向修正值
        if(i == 5)
            toolPose[i] += _init_config.rzOffset;
    }

    // 为了融合 如果是过程连续就不修改坐标系
    if(_checkOutThread)
    {
        vector<double> pay_load;
        // 设置负载
        calPayLoad(pay_load);
        _robot_manager->setLoadData(pay_load);
        _checkOutThread = false;
    }

    std::string wobjName = LEFT_WOBJ_NAME;
    // 设置融合预读取百分比
    _robot_manager->setBlendAhead(30);
    if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
    {
        std::vector<double> pose{(double) PalletGlobalValue::s_eaxisConfig.eaxisMinHeight, 0, 0};
        moveRet = _robot_manager->moveEaxis(PalletGlobalValue::s_eaxisConfig.eaxisSchemeName, pose, DEF_MOVE_E_V);
        if(4 != moveRet)
        {
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move the lifting column"));
            PalletGlobalValue::s_system_status->command(ERROR);
            return;
        }
    }

    if(PalletGlobalValue::s_system_status)
        PalletGlobalValue::s_system_status->command(SystemState::Runing);
    else
        return;

    shared_ptr<StartPos> startPos = make_shared<StartPos>();
    StackingState::_robotPtr = _robot_manager;
    _palletMgt->setState(startPos);
    _palletMgt->clearPauseState();
    _shouldRun = true;

    calStackBoxNum();
    layerTypes = (_palletsParas && _palletsParas->has("layerTypes")) ? _palletsParas->get<std::vector<int>>("layerTypes") : std::vector<int>();
    _palletMgt->setLayerTypeLeft(layerTypes);
    layerTypes = (_rightPalletsParas && _rightPalletsParas->has("layerTypes")) ? _rightPalletsParas->get<std::vector<int>>("layerTypes") : std::vector<int>();
    _palletMgt->setLayerTypeRight(layerTypes);
    time(&pallet_start_time);

    while(_shouldRun)
    {
        // 系统状态机不在Running 不允许码垛
        if(SystemState::Runing != g_Status.system_state_current)
        {
            usleep(100000);
            continue;
        }

        if((PalletGlobalValue::s_doubleLine || 1 == PalletGlobalValue::s_startPalletType) && g_Status.enable_left && g_Status.left_state_current != SignalState::Full)
        {
            PalletGlobalValue::s_left_status->command(Running);
            // 激活安全传感器
            enableSafetySensor(1, SAFETY_OFF);
            enableSafetySensor(2, SAFETY_ON);
        }

        if((PalletGlobalValue::s_doubleLine || 2 == PalletGlobalValue::s_startPalletType) && g_Status.enable_right && g_Status.right_state_current != SignalState::Full)
        {
            PalletGlobalValue::s_right_status->command(Running);
            // 激活安全传感器
            enableSafetySensor(1, SAFETY_ON);
            enableSafetySensor(2, SAFETY_OFF);
        }

        if((2 == PalletGlobalValue::s_startPalletType && (!g_Status.enable_right || g_Status.right_state_current == SignalState::Full))
                || (1 == PalletGlobalValue::s_startPalletType && (!g_Status.enable_left || g_Status.left_state_current == SignalState::Full)))
        {
            // 左右垛都满垛 一直等待
            if(1 == PalletGlobalValue::s_startPalletType && g_Status.enable_right)
                PalletGlobalValue::s_startPalletType = 2;
            else if(2 == PalletGlobalValue::s_startPalletType && g_Status.enable_left)
                PalletGlobalValue::s_startPalletType = 1;

            usleep(100000);
            continue;
        }

        _palletMgt->setOneLoopFin(false);

        while(!_palletMgt->getOneLoopFin() && _shouldRun)
        {
            if(!_palletMgt->isPaused())
            {
                int rlt = _palletMgt->request();
                PalletGlobalValue::s_startPalletType = PalletGlobalValue::s_startPalletType;
                if(rlt != 0 || (SystemState::Runing != g_Status.system_state_current && SystemState::Pause != g_Status.system_state_current))
                {
                    _shouldRun = false;
                    break;
                }
            }

            usleep(10000);
        }

        long time_error = _palletMgt->getLoopTime();
        int type = 1;
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            _layer = g_PalletCounter.leftCur_layer;
            layerTypes = _palletsParas ? _palletsParas->get<std::vector<int>>("layerTypes") : std::vector<int>();
        }
        else
        {
            _layer = g_PalletCounter.rightCur_layer;
            layerTypes = _rightPalletsParas ? _rightPalletsParas->get<std::vector<int>>("layerTypes") : std::vector<int>();
        }
        if(_layer <= 0 || _layer > (int)layerTypes.size())
        {
            Log::error(USER_LOG, "[Pallet] Invalid layer {} (total {})", _layer, layerTypes.size());
            _shouldRun.store(false);
            break;
        }
        type = layerTypes.at(_layer - 1);

        Log::info(USER_LOG,"[Pallet] Pallet end, Total Layers:{}, Current Layer:{}, Current Stack:{}, Current Case Serial Number:{}",
            layerTypes.size(), _layer, 1 == PalletGlobalValue::s_startPalletType ? "Left stack" : "Right stack",
            1 == PalletGlobalValue::s_startPalletType ? g_PalletCounter.currentLayer_box_l : g_PalletCounter.currentLayer_box_r);

        if(1 == PalletGlobalValue::s_startPalletType)
        {
            // 左垛箱子总耗时 (秒)
            g_PalletCounter.leftBox_time += time_error;
            // 左垛平均节拍 (秒/箱)
            if(g_PalletCounter.leftBox_sum > 0)
                g_PalletCounter.leftAvg_beat = g_PalletCounter.leftBox_time / g_PalletCounter.leftBox_sum;
            else
                g_PalletCounter.leftAvg_beat = 0;
            if(g_PalletCounter.leftAvg_beat < 0)
                g_PalletCounter.leftAvg_beat = 0;
        }
        else if(2 == PalletGlobalValue::s_startPalletType)
        {
            // 右垛箱子总耗时 (秒)
            g_PalletCounter.rightBox_time += time_error;
            // 右垛平均节拍  (秒/箱)
            if(g_PalletCounter.rightBox_sum > 0)
                g_PalletCounter.rightAvg_beat = g_PalletCounter.rightBox_time / g_PalletCounter.rightBox_sum;
            else
                g_PalletCounter.rightAvg_beat = 0;
            if(g_PalletCounter.rightAvg_beat < 0)
                g_PalletCounter.rightAvg_beat = 0;
        }

        countTime_all_box = g_PalletCounter.leftBox_time / 3600 + g_PalletCounter.rightBox_time / 3600;    // 小时
        // 平均速度-箱 : Int 箱/小时
        g_PalletCounter.speed_box = (countTime_all_box > 0) ? (g_PalletCounter.history_box / countTime_all_box) : 0;

        // 判断当前层是否码完当前是A垛型
        if(1 == type)
        {
            // 当前是左垛
            if(1 == PalletGlobalValue::s_startPalletType && g_PalletCounter.currentLayer_box_l >= box_count_AL)
            {
                // 如果是左垛且当前层当前箱子数与A垛型数相等，则层数加加
                g_PalletCounter.currentLayer_box_l = 0;
                if(g_PalletCounter.leftCur_layer < layerTypes.size())
                {
                    g_PalletCounter.leftCur_layer++;    // 左垛当前层 : Int
                    _layer = g_PalletCounter.leftCur_layer;
                }
                else
                {
                    _layer++;
                }
            } // 当前是右垛
            else if(2 == PalletGlobalValue::s_startPalletType && g_PalletCounter.currentLayer_box_r >= box_count_AR)
            {
                // 如果是右垛且当前层当前箱子数与A垛型数相等，则层数加加
                g_PalletCounter.currentLayer_box_r = 0;
                if(g_PalletCounter.rightCur_layer < layerTypes.size())
                {
                    g_PalletCounter.rightCur_layer++;    // 右垛当前层 : Int
                    _layer = g_PalletCounter.rightCur_layer;
                }
                else
                {
                    _layer++;
                }
            }
        }
        else if(2 == type)
        {    // 当前是B垛型
            if(1 == PalletGlobalValue::s_startPalletType && g_PalletCounter.currentLayer_box_l >= box_count_BL)
            {
                // 如果是左垛且当前层当前箱子数与B垛型数相等，则层数加加
                g_PalletCounter.currentLayer_box_l = 0;
                if(g_PalletCounter.leftCur_layer < layerTypes.size())
                {
                    g_PalletCounter.leftCur_layer++;    // 左垛当前层 : Int
                    _layer = g_PalletCounter.leftCur_layer;
                }
                else
                {
                    _layer++;
                }
            }
            else if(2 == PalletGlobalValue::s_startPalletType && g_PalletCounter.currentLayer_box_r >= box_count_BR)
            {
                // 如果是右垛且当前层当前箱子数与B垛型数相等，则层数加加
                g_PalletCounter.currentLayer_box_r = 0;
                if(g_PalletCounter.rightCur_layer < layerTypes.size())
                {
                    g_PalletCounter.rightCur_layer++;    // 右垛当前层 : Int
                    _layer = g_PalletCounter.rightCur_layer;
                }
                else
                {
                    _layer++;
                }
            }
        }

        ////  放置完成 当前垛所有层数已经码完
        if(_layer > layerTypes.size())
        {
            _count_box = 0;
            _layer = 1;
            time(&pallet_end_time);
            long pallet_time_error = pallet_end_time - pallet_start_time;
            time(&pallet_start_time);
            if(1 == PalletGlobalValue::s_startPalletType)
            {
                PalletGlobalValue::s_left_status->command(Full);
                g_PalletCounter.leftPallect_sum++;    // 左垛累垛数 : Int
                g_PalletCounter.leftPallet_time += pallet_time_error;
                // 左垛平均耗时
                g_PalletCounter.leftAvg_time = g_PalletCounter.leftPallet_time / g_PalletCounter.leftPallect_sum;

                Log::info(USER_LOG, "[Pallet] The left stack has been stacked");
                _robot_manager->setOutIO(_station_info.outPalletFull_l, 1);
                enableSafetySensor(1, SAFETY_ON);
                Log::info(USER_LOG, "[Pallet] There are no palletizing tasks to perform and will continue to wait for the detection of the palletizing signal");
            }
            else if(2 == PalletGlobalValue::s_startPalletType)
            {
                PalletGlobalValue::s_right_status->command(Full);
                g_PalletCounter.rightPallect_sum++;    // 右垛累垛数 : Int
                g_PalletCounter.rightPallet_time += pallet_time_error;
                // 右垛平均耗时
                g_PalletCounter.rightAvg_time = g_PalletCounter.rightPallet_time / g_PalletCounter.rightPallect_sum;

                Log::info(USER_LOG, "[Pallet] The right stack has been stacked");
                _robot_manager->setOutIO(_station_info.outPalletFull_r, 1);
                enableSafetySensor(2, SAFETY_ON);
                Log::info(USER_LOG, "[Pallet] There are no palletizing tasks to perform and will continue to wait for the detection of the palletizing signal");
            }

            // 升降柱启用
            if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
            {
                Log::info(USER_LOG, "[Robot] The left has been stacked, lifting column is moved to the minimum height, height:{}, scheme:{}",
                    PalletGlobalValue::s_eaxisConfig.eaxisMinHeight,
                    PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
                std::vector<double> epose_tmp{static_cast<double>(PalletGlobalValue::s_eaxisConfig.eaxisMinHeight), 0, 0};
                moveRet = _robot_manager->movelEaxis(g_user_station_info.startTCP, epose_tmp, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_eaxisConfig.eaxisSpeed,
                 PalletGlobalValue::s_robotInfo.aMoveL, 0, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
                Log::info(USER_LOG, "[Robot] The left stack has been stacked, moving the lifting column result:{}", moveRet);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move the lifting column"));
                    break;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current)
                    {
                        Log::info(
                            USER_LOG,
                            "[Pallet] The left stack has been stacked, received {} signal, sign:{}",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error",
                            _runNumber);
                        _shouldRun = false;
                        break;
                    }
                    else if(SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] The left stack has been stacked, received stop signal, sign:{}", _runNumber);
                        _count_box = 0;
                        _shouldRun = false;
                        _runNumber = 0;
                        break;
                    }
                }
            }
            else // 仅将机械臂移动等待点
            {

                Log::info(USER_LOG, "[Pallet] The left stack has been stacked, will move to the initial position");
                moveRet = _robot_manager->movel(g_user_station_info.startTCP, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", true, 0, g_user_station_info.startJoint);
                Log::info(
                    USER_LOG,
                    "[Robot] Move to initial position ({},{},{},{},{},{}) resule:{}",
                    g_user_station_info.startTCP[0],
                    g_user_station_info.startTCP[1],
                    g_user_station_info.startTCP[2],
                    g_user_station_info.startTCP[3],
                    g_user_station_info.startTCP[4],
                    g_user_station_info.startTCP[5],
                    moveRet);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to initial position failed"));
                    break;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] The left stack has been stacked, received {} signal, sign:{}",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error",
                            _runNumber);
                        _shouldRun = false;
                        break;
                    }
                    else if(SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] The left stack has been stacked, received stop signal, sign:{}", _runNumber);
                        _count_box = 0;
                        _shouldRun = false;
                        _runNumber = 0;
                        break;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Pallet] The left stack has been stacked, move to the initial position was successful");
                    }
                }
            }

            moveRet = _robot_manager->movej(g_user_station_info.startJoint, PalletGlobalValue::s_robotInfo.vMoveJ, PalletGlobalValue::s_robotInfo.aMoveJ, 0, true);

            // 历史垛数 : Int
            g_PalletCounter.history_pallect = g_PalletCounter.rightPallect_sum + g_PalletCounter.leftPallect_sum;
            countTime_all_pallet = g_PalletCounter.leftPallet_time / 3600 + g_PalletCounter.rightPallet_time / 3600;    // 小时
            // 平均速度-垛 : Int 垛/小时
            g_PalletCounter.speed_pallect = (countTime_all_pallet > 0) ? (g_PalletCounter.history_pallect / countTime_all_pallet) : 0;
        }

        /// 保存
        System::getInstance()->setSystemMap("current_stacking", PalletGlobalValue::s_startPalletType);
        System::getInstance()->updateSystemMap();
        saveSystemMapToFile();

        usleep(10000);    // 10ms
    }


    Log::info(USER_LOG, "[Pallet] The palletizing worker thread ends");
}

/// 整站复位
void PallectConfigPlugin::resetStation()
{
    if(Reset != g_Status.system_state_current)
    {
        if(nullptr != PalletGlobalValue::s_system_status)
        {
            _robot_manager->stop();
            if(_collStatus) { _robot_manager->collisionReset(); }
            Log::info(USER_LOG, "[Pallet] Whole station reset is triggered");
            if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && g_LiftingStatus != 2)
                _robot_manager->eaxisEnable(true, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
            PalletGlobalValue::s_system_status->command(Reset);
        }
    }
}

/// 关机
bool PallectConfigPlugin::shutDown()
{
    if(_robot_manager && _robot_manager->isConnected())
    {
        if(0 != _robot_manager->shutDown()) { return false; }
        return true;
    }
    else
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Shutdown failed"));
        return false;
    }
}

void PallectConfigPlugin::setInitStatus(bool init)
{
    _isInitSuccessed = init;
}

void PallectConfigPlugin::calPayLoad(std::vector<double> &pay_load)
{
    pay_load.clear();
    if(suckersVacuumState())
    {
        pay_load.push_back(g_user_station_info.leftBoxConfig.w);
        pay_load.push_back(g_user_station_info.leftBoxConfig.l1/2000.0);
        pay_load.push_back(g_user_station_info.leftBoxConfig.l2/2000.0);
        pay_load.push_back(g_user_station_info.leftBoxConfig.h/2000.0 + g_sucker_info.tcpOffset[2]/1000.0);
    }
    else
    {
        pay_load = {0,0,0,0};
    }

    Log::debug(USER_LOG, "[Robot] payload({},{},{},{})", pay_load[0], pay_load[1], pay_load[2], pay_load[3]);
}

void PallectConfigPlugin::setProjectName(const string &name)
{
    std::string root    = System::getInstance()->getRootPath();
    std::string saveDir = root + "/" + STATION_CONFIG;
    std::string path    = saveDir + "/station.json";
    rapidjson::Document dom;

    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("userStation"))
            {
                writeJsonToFile(dom, path);
            }
        }
    }
}

void PallectConfigPlugin::readParamFile()
{
    // 读取语言类型和初始化工程名称
    std::string root = System::getInstance()->getRootPath();
    std::string path = root + "/config/station.config";
    int rlt = _station_config->readStationProject(path);
    if(rlt == 0)
    {
        _station_config->readStationConfig();
        _station_config->readGripperConfig(_station_config->getStationInitConfig().gripper, g_sucker_info);
    }
}

void PallectConfigPlugin::setSuckerEnabled(const std::vector<bool> &enable)
{
    if(enable.size() != g_user_station_info.suckerEnable.size())
        return;

    for (uint32_t i = 0; i < g_user_station_info.suckerEnable.size(); i++) {
        g_user_station_info.suckerEnable[i] = enable[i];
    }

    System::getInstance()->setSystemMap("sucker_enable", g_user_station_info.suckerEnable);
    saveStationToFile();
}

void PallectConfigPlugin::getSuckerEnabled(std::vector<bool> &enable)
{
    enable.clear();
    for (uint32_t i = 0; i < g_user_station_info.suckerEnable.size(); i++) {
        enable.push_back(g_user_station_info.suckerEnable[i]);
    }
}

void PallectConfigPlugin::loadProjectFiles()
{
    // 切换/重载工程前清理旧工程遗留的运行期配置，避免缺省文件时沿用上一个工程数据
    _palletsParas.reset();
    _rightPalletsParas.reset();
    _leftReachCheckResult.clear();
    _rightReachCheckResult.clear();
    _sortBoxUUID_A_l.clear();
    _sortBoxUUID_A_r.clear();
    _sortBoxUUID_B_l.clear();
    _sortBoxUUID_B_r.clear();
    PalletGlobalValue::s_leftWayPoints = WayPointInfo();
    PalletGlobalValue::s_rightWayPoints = WayPointInfo();
    PalletGlobalValue::s_leftPickWaitPoints = WayPointInfo();
    PalletGlobalValue::s_rightPickWaitPoints = WayPointInfo();
    if(_wayPointParas)
        _wayPointParas->clear();
    if(_pickWaitPoint)
        _pickWaitPoint->clear();

    // 工程路径
    std::string project_path = System::getInstance()->getProjectPath();
    // 模板工程路径
    std::string def_path = System::getInstance()->getProjectPath() + "template";;
    // 0. 获取当前工程
    {
        std::string path = project_path + "/systemSetting.json";
        rapidjson::Document dom;
        if(0 == FileOperationPlugin::fileIsExist(path))
        {
            if(0 == readJsonFromFile(dom, path))
            {
                if(dom.HasMember("system"))
                {
                    std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("SystemSetting")->propertyFromDom("system", dom["system"]);
                    std::shared_ptr<Property<SystemSetting>> params = static_pointer_cast<Property<SystemSetting>>(p_base);
                    g_system_setting = *(params->getPtr().get());
                    System::getInstance()->setCurrentProject(g_system_setting.currentProject);
                }
                else
                {
                    Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), "systemSetting.json");
                }
            }
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), "systemSetting.json");
        }
    }

    if(g_system_setting.currentProject.empty())
        g_system_setting.currentProject = "default";
    project_path += g_system_setting.currentProject;

    // 1. 读取用户配置信息
    {
        std::string path = project_path + "/station.json" ;
        rapidjson::Document dom;
        // 判断文件是否存在
        if(0 != FileOperationPlugin::fileIsExist(path) || 0 != readJsonFromFile(dom, path))
        {
            // 解析失败后从默认工程里读取对应文件
            path = def_path + "/station.json";
            dom.SetObject();
            // 解析
            readJsonFromFile(dom, path);
        }

        if(dom.HasMember("userStation"))
        {
            std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("UserStationInfo")->propertyFromDom("userStation", dom["userStation"]);
            std::shared_ptr<Property<UserStationInfo>> params = static_pointer_cast<Property<UserStationInfo>>(p_base);
            g_user_station_info = *(params->getPtr().get());

            // 计算坐标系
            PalletGlobalValue::s_lWorkPiece.clear();
            PalletGlobalValue::s_rWorkPiece.clear();

            for(int i = 0; i < 6; i++)
            {
                PalletGlobalValue::s_lWorkPiece.push_back(_station_info.lWobj[i]);
                PalletGlobalValue::s_rWorkPiece.push_back(_station_info.rWobj[i]);
            }
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("station.json"));
        }
    }
    // 2. 读取systemmap
    {
        std::string path = project_path + "/systemInfo.json";
        rapidjson::Document dom;
        if(0 != FileOperationPlugin::fileIsExist(path) || 0 != readJsonFromFile(dom, path))
        {
            // 解析失败后从默认工程里读取对应文件
            path = def_path + "/systemInfo.json";
            // 解析
            readJsonFromFile(dom, path);
        }

        if(dom.HasMember("systemInfo"))
        {
            std::shared_ptr<PropertyBase> p_base =
                ValueFactory::getValueTypeParse("PropertyMap")->propertyFromDom("systemInfo", dom["systemInfo"]);
            std::shared_ptr<Property<PropertyMap>> params = static_pointer_cast<Property<PropertyMap>>(p_base);
            auto pmap = params->getPtr();
            // 添加到数据列表中
            loadSystemMap(pmap);
        }
        else
        {
            // 工作站信息文件不存在
            generalDefStationConfig("my_station");
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("systemInfo.json"));
        }
    }
    // 3. 读取垛型配置参数
    {
        // 保证工件坐标系缓存始终为 6 维，避免 station.json 缺失时越界
        if(PalletGlobalValue::s_lWorkPiece.size() != 6 || PalletGlobalValue::s_rWorkPiece.size() != 6)
        {
            PalletGlobalValue::s_lWorkPiece.clear();
            PalletGlobalValue::s_rWorkPiece.clear();
            for(int i = 0; i < 6; i++)
            {
                PalletGlobalValue::s_lWorkPiece.push_back(_station_info.lWobj[i]);
                PalletGlobalValue::s_rWorkPiece.push_back(_station_info.rWobj[i]);
            }
        }
        std::string path = project_path + "/palletTypeInfo.json";
        rapidjson::Document dom;
        // 判断文件是否存在
        if(0 == FileOperationPlugin::fileIsExist(path))
        {
            if(0 == readJsonFromFile(dom, path))
            {
                if(dom.HasMember("palletTypeInfo"))
                {
                    std::shared_ptr<PropertyBase> p_base =
                        ValueFactory::getValueTypeParse("PropertyMap")->propertyFromDom("palletTypeInfo", dom["palletTypeInfo"]);
                    std::shared_ptr<Property<PropertyMap>> params = static_pointer_cast<Property<PropertyMap>>(p_base);
                    _palletsParas = params->getPtr();
                    if(!_palletsParas->has("beginStack"))
                    {
                        _palletsParas->add("beginStack", "", 1);          // 起始垛型
                        _palletsParas->add("gapA", "", 0);                // A垛型间隙
                        _palletsParas->add("gapB", "", 0);                // B垛型间隙
                        g_user_station_info.leftPalletIndex = 3;
                        g_user_station_info.leftPalletSize[3][0] = _palletsParas->get<int>("d1value");
                        g_user_station_info.leftPalletSize[3][1] = _palletsParas->get<int>("d2value");
                        g_user_station_info.startTCP = System::getInstance()->getSystemMap()->get<std::vector<double>>("start_tcp");
                        g_user_station_info.startJoint = System::getInstance()->getSystemMap()->get<std::vector<double>>("start_joint");
                        g_user_station_info.leftPickWaitTCP = System::getInstance()->getSystemMap()->get<std::vector<double>>("pickWait_tcp");
                        g_user_station_info.leftPickWaitJoint = System::getInstance()->getSystemMap()->get<std::vector<double>>("pickWait_joint");
                        g_user_station_info.leftPickTCP = System::getInstance()->getSystemMap()->get<std::vector<double>>("pick_tcp");
                        g_user_station_info.leftPickJoint = System::getInstance()->getSystemMap()->get<std::vector<double>>("pick_joint");
                        g_user_station_info.leftBoxConfig = System::getInstance()->getSystemMap()->get<BoxConfig>("box_config");
                        g_user_station_info.leftPickUpHeight = System::getInstance()->getSystemMap()->get<int>("pickUpHeight");
                        g_user_station_info.pickWaitTime = System::getInstance()->getSystemMap()->get<int>("pickDelayTime");
                    }

                    if(System::getInstance()->getSystemMap()->has("current_stacking"))
                        PalletGlobalValue::s_startPalletType = System::getInstance()->getSystemMap()->get<int>("current_stacking");

                    // 垛板大小
                    _palletsParas->set("d1value", g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0]);
                    _palletsParas->set("d2value", g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1]);
                    // 坐标系转换
                    PalletGlobalValue::s_lWorkPiece[0] = _station_info.lWobj[0] + _palletsParas->get<int>("d2value");
                    PalletGlobalValue::s_lWorkPiece[5] = _station_info.lWobj[5] + 90;

                    // 毫米和度
                    s::common::Pose3D plTemp(PalletGlobalValue::s_lWorkPiece[0], PalletGlobalValue::s_lWorkPiece[1], PalletGlobalValue::s_lWorkPiece[2], PalletGlobalValue::s_lWorkPiece[3], PalletGlobalValue::s_lWorkPiece[4], PalletGlobalValue::s_lWorkPiece[5]);
                    auto              lt = plTemp.toTransform3D() * g_user_station_info.lWobjOffset.toTransform3D();
                    s::common::Pose3D poseResult_l(lt);
                    PalletGlobalValue::s_lWorkPiece.clear();
                    for(int i = 0; i < 6; i++)
                    {
                        PalletGlobalValue::s_lWorkPiece.push_back(poseResult_l[i]);
                    }
                    // 毫米和度
                    s::common::Pose3D prTemp(_station_info.rWobj[0], _station_info.rWobj[1], _station_info.rWobj[2], _station_info.rWobj[3], _station_info.rWobj[4], _station_info.rWobj[5]);
                    auto              rt = prTemp.toTransform3D() * g_user_station_info.rWobjOffset.toTransform3D();
                    s::common::Pose3D poseResult_r(rt);
                    PalletGlobalValue::s_rWorkPiece.clear();
                    for(int i = 0; i < 6; i++)
                    {
                        PalletGlobalValue::s_rWorkPiece.push_back(poseResult_r[i]);
                    }

                    Log::info(
                        USER_LOG,
                        "[Pallet] Left workpiece offset({},{},{},{},{},{}), right workpiece offset({},{},{},{},{},{}),",
                        PalletGlobalValue::s_lWorkPiece[0], PalletGlobalValue::s_lWorkPiece[1], PalletGlobalValue::s_lWorkPiece[2],
                        PalletGlobalValue::s_lWorkPiece[3], PalletGlobalValue::s_lWorkPiece[4], PalletGlobalValue::s_lWorkPiece[5],
                        PalletGlobalValue::s_rWorkPiece[0], PalletGlobalValue::s_rWorkPiece[1], PalletGlobalValue::s_rWorkPiece[2],
                        PalletGlobalValue::s_rWorkPiece[3], PalletGlobalValue::s_rWorkPiece[4], PalletGlobalValue::s_rWorkPiece[5]);
                }
                else
                {
                    Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("palletTypeInfo.json"));
                }
            }
        }
        else
        {
            /// 垛型配置参数文件不存在
            initPalletParas();
        }
    }
    // 3. 读取垛型配置参数
    {
        std::string path = project_path + "/rightPalletTypeInfo.json";
        rapidjson::Document dom;
        // 双线改成单线
        if(!PalletGlobalValue::s_doubleLine)
        {
            g_user_station_info.sameProduct = true;
            g_user_station_info.rightPalletSize = g_user_station_info.leftPalletSize;
            g_user_station_info.rightPalletIndex = g_user_station_info.leftPalletIndex;
            g_user_station_info.rightBoxConfig = g_user_station_info.leftBoxConfig;
            saveStationToFile();
            _rightPalletsParas = _palletsParas
                                     ? std::make_shared<PropertyMap>(*_palletsParas)
                                     : std::make_shared<PropertyMap>();
            savePalletToFile(2, _rightPalletsParas);
        }
        else
        {
            // 判断文件是否存在，不存在或解析失败时回退模板工程
            if(0 == FileOperationPlugin::fileIsExist(path) || 0 != readJsonFromFile(dom, path))
            {
                path = def_path + "/rightPalletTypeInfo.json";
                dom.SetObject();
                if(0 == FileOperationPlugin::fileIsExist(path))
                    readJsonFromFile(dom, path);
            }
            if(dom.HasMember("palletTypeInfo"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("PropertyMap")->propertyFromDom("palletTypeInfo", dom["palletTypeInfo"]);
                std::shared_ptr<Property<PropertyMap>> params = static_pointer_cast<Property<PropertyMap>>(p_base);
                _rightPalletsParas = params->getPtr();

                // 垛板大小
                _rightPalletsParas->set("d1value", g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][0]);
                _rightPalletsParas->set("d2value", g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][1]);
            }
            else
            {
                /// 垛型配置参数文件不存在
                initPalletParas();
            }
        }
    }
    // 4. 读取过渡点信息
    {
        // 左垛过渡点
        std::string path = project_path + "/leftWayPoint.json";
        // 右垛过渡点
        std::string path1 = project_path + "/rightWayPoint.json";
        rapidjson::Document dom;
        if(0 != FileOperationPlugin::fileIsExist(path) || 0 != readJsonFromFile(dom, path))
        {
            // 解析失败后从默认工程里读取对应文件
            path = def_path + "/leftWayPoint.json";
            dom.SetObject();
            // 解析
            readJsonFromFile(dom, path);
        }

        if(dom.HasMember("leftWayPoint"))
        {
            std::shared_ptr<PropertyBase> p_base =
                ValueFactory::getValueTypeParse("WayPointInfo")->propertyFromDom("leftWayPoint", dom["leftWayPoint"]);
            std::shared_ptr<Property<WayPointInfo>> params = static_pointer_cast<Property<WayPointInfo>>(p_base);
            PalletGlobalValue::s_leftWayPoints = *(params->getPtr().get());
            // 设置过渡点
            if(_wayPointParas->has("leftWayPoint"))
                _wayPointParas->set("leftWayPoint", PalletGlobalValue::s_leftWayPoints);
            else
                _wayPointParas->add("leftWayPoint", "", PalletGlobalValue::s_leftWayPoints);
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("leftWayPoint.json"));
        }

        rapidjson::Document dom1;
        if(0 != FileOperationPlugin::fileIsExist(path1) || 0 != readJsonFromFile(dom1, path1))
        {
            // 解析失败后从默认工程里读取对应文件
            path1 = def_path + "/rightWayPoint.json";
            dom1.SetObject();
            readJsonFromFile(dom1, path1);
        }

        if(dom1.HasMember("rightWayPoint"))
        {
            std::shared_ptr<PropertyBase> p_base =
                ValueFactory::getValueTypeParse("WayPointInfo")->propertyFromDom("rightWayPoint", dom1["rightWayPoint"]);
            std::shared_ptr<Property<WayPointInfo>> params = static_pointer_cast<Property<WayPointInfo>>(p_base);
            PalletGlobalValue::s_rightWayPoints = *(params->getPtr().get());
            if(_wayPointParas->has("rightWayPoint"))
                _wayPointParas->set("rightWayPoint", PalletGlobalValue::s_rightWayPoints);
            else
                _wayPointParas->add("rightWayPoint", "", PalletGlobalValue::s_rightWayPoints);
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("rightWayPoint.json"));
        }
    }
    // 5. 读取取料过渡点
    {
        // 左垛取料过渡点
        std::string path = project_path + "/leftPickWaitPoint.json";
        // 右垛取料过渡点
        std::string path1 = project_path + "/rightPickWaitPoint.json";
        rapidjson::Document dom;
        if(0 != FileOperationPlugin::fileIsExist(path) || 0 != readJsonFromFile(dom, path))
        {
            // 解析失败后从默认工程里读取对应文件
            path = def_path + "/leftPickWaitPoint.json";
            dom.SetObject();
            // 解析
            readJsonFromFile(dom, path);
        }

        if(dom.HasMember("leftPickWaitPoint"))
        {
            std::shared_ptr<PropertyBase> p_base =
                ValueFactory::getValueTypeParse("WayPointInfo")->propertyFromDom("leftPickWaitPoint", dom["leftPickWaitPoint"]);
            std::shared_ptr<Property<WayPointInfo>> params = static_pointer_cast<Property<WayPointInfo>>(p_base);
            PalletGlobalValue::s_leftPickWaitPoints = *(params->getPtr().get());
            // 设置过渡点
            if(_pickWaitPoint->has("leftWayPoint"))
                _pickWaitPoint->set("leftWayPoint", PalletGlobalValue::s_leftPickWaitPoints);
            else
                _pickWaitPoint->add("leftWayPoint", "", PalletGlobalValue::s_leftPickWaitPoints);
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("leftPickWaitPoint.json"));
        }

        rapidjson::Document dom1;
        if(0 != FileOperationPlugin::fileIsExist(path1) || 0 != readJsonFromFile(dom1, path1))
        {
            // 解析失败后从默认工程里读取对应文件
            path1 = def_path + "/rightPickWaitPoint.json";
            dom1.SetObject();
            // 解析
            readJsonFromFile(dom1, path1);
        }

        if(dom1.HasMember("rightPickWaitPoint"))
        {
            std::shared_ptr<PropertyBase> p_base =
                ValueFactory::getValueTypeParse("WayPointInfo")->propertyFromDom("rightPickWaitPoint", dom1["rightPickWaitPoint"]);
            std::shared_ptr<Property<WayPointInfo>> params = static_pointer_cast<Property<WayPointInfo>>(p_base);
            PalletGlobalValue::s_rightPickWaitPoints = *(params->getPtr().get());
            if(_pickWaitPoint->has("rightWayPoint"))
                _pickWaitPoint->set("rightWayPoint", PalletGlobalValue::s_rightPickWaitPoints);
            else
                _pickWaitPoint->add("rightWayPoint", "", PalletGlobalValue::s_rightPickWaitPoints);
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("rightPickWaitPoint.json"));
        }
    }
    // 6. 重新计算左右工件坐标系，保证加载与运行使用同一套公式
    refreshWorkpieceFrames();
}

int PallectConfigPlugin::switchProject(const string &projectName)
{
    if(!isSafeFileName(projectName))
        return -1;
    // 如果是当前工程就不切换
    if(projectName == System::getInstance()->getCurrentProject())
        return 0;
    // 判断工程是否存在
    if(FileOperationPlugin::directoryIsExist(System::getInstance()->getProjectPath() + projectName) != 0)
        return -1;
    // 停止码垛线程并清空左右垛历史数据
    stopRunningThread();
    _isStopRunning = true;
    manualClearPallet(1);
    manualClearPallet(2);
    // 更新当前工程
    g_system_setting.currentProject = projectName;
    System::getInstance()->setCurrentProject(projectName);
    // 当前工程名称
    System::getInstance()->setSystemMap("project", g_system_setting.currentProject);
    Project::getInstance()->saveSystemSetting(System::getInstance()->getProjectPath() + "systemSetting.json");
    // 重新加载工程文件
    loadProjectFiles();
    // 计算坐标系
    setConfig(g_user_station_info.lWobjOffset, g_user_station_info.rWobjOffset);
    PalletGlobalValue::s_left_status->command(Clear);
    if(_robot_manager) { _robot_manager->setOutIO(_station_info.outPalletFull_l, 0); }
    PalletGlobalValue::s_right_status->command(Clear);
    if(_robot_manager) { _robot_manager->setOutIO(_station_info.outPalletFull_r, 0); }
    System::getInstance()->updateSystemMap();
    setTeachSpeed(g_RobotData.teach_speed);
    setRobotSpeed(g_RobotData.global_speed);

    stopRunningThread();

    return 0;
}

int PallectConfigPlugin::remoteStartPallet(int type)
{
    // 判断码垛工作站的状态
    if(g_Status.system_state_current == SystemState::REDY)
    {
        // 判断左右垛状态
        if((type == 1 && (g_Status.left_state_current == SignalState::Ready || g_Status.left_state_current == SignalState::Clear))
                || (type == 2 && (g_Status.right_state_current == SignalState::Ready || g_Status.right_state_current == SignalState::Clear)))
        {
            // 清垛
            manualClearPallet(type);
            // 计算
            if(startPallet(type) != 0)
            {
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The stacking type is not set or cannot be started in the current state"));
                return -1;
            }
            // 开始码垛
            if(finishReset() != 0)
            {
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to remotely start palletizing"));
                return -1;
            }
        }
        else
        {
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The current state cannot be started"));
            return -1;
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The current state cannot be started"));
        return -1;
    }

    return 0;
}

int PallectConfigPlugin::setRemoteControl(bool enable)
{
    g_system_setting.remoteControl = enable;
    std::string path = System::getInstance()->getProjectPath() + "/systemSetting.json";
    Project::getInstance()->saveSystemSetting(path);
    return 0;
}

bool PallectConfigPlugin::isReadyToRemoteStart(std::string &errmsg)
{
    errmsg = "";
    // 判断机器人的状态
    if(g_RobotData.robot_status < 6)
    {
        // 重新上电上使能
        rePowerRobot();
    }
    else if(g_RobotData.robot_status == 7)
    {
        errmsg = Globalization("The current state of the robot cannot be started");
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"),errmsg);
        return false;
    }
    // 判断是否在初始位置
    double deviation = 0;
    for (uint i = 0; i < g_RobotData.current_joints.size(); i++)
    {
        deviation += abs(g_RobotData.current_joints[i] - g_user_station_info.startJoint[i]);
    }

    if(deviation > 1)
    {
        errmsg = Globalization("The robot is not in the starting position");
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), errmsg);
        return false;
    }

    // 判断升降柱是否在初始位置
    if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
    {
        // 升降柱是否使能
        if(g_LiftingStatus == 2)
        {
            if(abs(PalletGlobalValue::s_eaxisConfig.eaxisMinHeight - g_LigtingHeight) > 2)
            {
                errmsg = Globalization("The lifting column is not in the starting position");
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), errmsg);
                return false;
            }
        }
        else
        {
            errmsg = Globalization("The lifting column is not in the starting position");
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), errmsg);
            return false;
        }
    }

    // 判断吸盘状态
    if(!suckersVacuumState())
    {
        errmsg = Globalization("Please release the material manually");
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), errmsg);
        return false;
    }

    return true;
}

bool PallectConfigPlugin::suckersVacuumState()
{
    bool selected = false;
    for (uint i = 0; i < g_user_station_info.suckerEnable.size(); i++) {
        if(g_user_station_info.suckerEnable[i])
        {
            selected = true;
            break;
        }
    }

    if(!selected)
        return false;

    for (uint i = 0; i < g_sucker_info.inSuckerCheck.size(); i++) {
        if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i]
                && (i >= g_Status.io_inSuckerCheck.size() || !g_Status.io_inSuckerCheck[i]))
            return false;
    }

    return true;
}

void PallectConfigPlugin::setPalletSize(int type, int index, int x, int y)
{
    auto& palletSize = (type == 1) ? g_user_station_info.leftPalletSize : g_user_station_info.rightPalletSize;
    if(index < 0 || index >= (int)palletSize.size())
    {
        Log::error(USER_LOG, "[Pallet] Invalid pallet index:{}", index);
        return;
    }
    if(index == 3)
    {
        if(x <= 0 || y <= 0)
        {
            Log::error(USER_LOG, "[Pallet] Invalid pallet size:{}x{}", x, y);
            return;
        }
        palletSize[index][0] = x;
        palletSize[index][1] = y;
    }

    auto applySide = [&](int side) {
        const bool left = (side == 1);
        auto& idx = left ? g_user_station_info.leftPalletIndex : g_user_station_info.rightPalletIndex;
        if(index >= 0 && index < (int)palletSize.size())
            idx = index;
        const auto& sizes = left ? g_user_station_info.leftPalletSize : g_user_station_info.rightPalletSize;
        const int palletIdx = left ? g_user_station_info.leftPalletIndex : g_user_station_info.rightPalletIndex;
        const int d1 = sizes[palletIdx][0];
        const int d2 = sizes[palletIdx][1];
        PropertyMap::Ptr params = left ? _palletsParas : _rightPalletsParas;
        if(params)
        {
            params->set("d1value", d1);
            params->set("d2value", d2);
            sortBoxs(side, params);
            const int layerNum = params->has("layerNumber") ? params->get<int>("layerNumber") : 0;
            if(layerNum > 0 && params->has("layerTypes"))
            {
                const std::vector<int> layerTypes = params->get<std::vector<int>>("layerTypes");
                const std::vector<BoxInfo> boxAs = params->has("boxListA") ? params->get<std::vector<BoxInfo>>("boxListA") : std::vector<BoxInfo>();
                const std::vector<BoxInfo> boxBs = params->has("boxListB") ? params->get<std::vector<BoxInfo>>("boxListB") : std::vector<BoxInfo>();
                calPlacePos(side, boxAs, boxBs, layerTypes, layerNum, d1, d2);
            }
            savePalletToFile(side, params);
        }
        manualClearPallet(side, false);
    };

    if(type == 1)
    {
        applySide(1);
        if(PalletGlobalValue::s_doubleLine && g_user_station_info.sameProduct)
        {
            g_user_station_info.rightPalletSize = g_user_station_info.leftPalletSize;
            g_user_station_info.rightPalletIndex = g_user_station_info.leftPalletIndex;
            applySide(2);
        }
    }
    else
    {
        applySide(2);
    }

    refreshWorkpieceFrames();
    System::getInstance()->updateSystemMap();
    saveSystemMapToFile();
    saveStationToFile();
}

void PallectConfigPlugin::setProductType(bool same)
{
    g_user_station_info.sameProduct = same;
    if(g_user_station_info.sameProduct)
    {
        // 双线产品相同：右侧配置由左侧深拷贝派生，避免共享指针互相污染
        g_user_station_info.rightPalletSize = g_user_station_info.leftPalletSize;
        g_user_station_info.rightPalletIndex = g_user_station_info.leftPalletIndex;
        g_user_station_info.rightBoxConfig = g_user_station_info.leftBoxConfig;
        if(_palletsParas)
        {
            _rightPalletsParas = std::make_shared<PropertyMap>(*_palletsParas);
            sortBoxs(0, _palletsParas);
            _rightPalletsParas = std::make_shared<PropertyMap>(*_palletsParas);
            manualClearPallet(1, false);
            manualClearPallet(2, false);
            const int layerNum = _palletsParas->has("layerNumber") ? _palletsParas->get<int>("layerNumber") : 0;
            if(layerNum > 0 && _palletsParas->has("layerTypes"))
            {
                const std::vector<int> layerTypes = _palletsParas->get<std::vector<int>>("layerTypes");
                const std::vector<BoxInfo> boxAs = _palletsParas->has("boxListA") ? _palletsParas->get<std::vector<BoxInfo>>("boxListA") : std::vector<BoxInfo>();
                const std::vector<BoxInfo> boxBs = _palletsParas->has("boxListB") ? _palletsParas->get<std::vector<BoxInfo>>("boxListB") : std::vector<BoxInfo>();
                const int d1 = _palletsParas->get<int>("d1value");
                const int d2 = _palletsParas->get<int>("d2value");
                calPlacePos(0, boxAs, boxBs, layerTypes, layerNum, d1, d2);
            }
            savePalletToFile(1, _palletsParas);
            savePalletToFile(2, _rightPalletsParas);
        }
    }
    else if(_rightPalletsParas && _palletsParas && _rightPalletsParas == _palletsParas)
    {
        // 取消相同产品时，右侧脱离共享指针
        _rightPalletsParas = std::make_shared<PropertyMap>(*_palletsParas);
        savePalletToFile(2, _rightPalletsParas);
    }

    refreshWorkpieceFrames();
    saveStationToFile();
    System::getInstance()->updateSystemMap();
    saveSystemMapToFile();
}

void PallectConfigPlugin::setEAxisAutoHeight(int height)
{
    g_user_station_info.eaxisHeight = height;
    saveStationToFile();
}

void PallectConfigPlugin::allocatePartitionIO()
{
    const size_t partitionCount = std::min<size_t>(4, g_user_station_info.suckerEnable.size());
    for(size_t i = 0; i < g_sucker_info.xRange.size(); ++i) {
        if(i >= 4) break;
        // ensure vectors have 4 entries for safe index below
    }
    if(g_sucker_info.xRange.size() < 4) g_sucker_info.xRange.resize(4, 0);
    if(g_sucker_info.yRange.size() < 4) g_sucker_info.yRange.resize(4, 0);
    if(g_sucker_info.inputSignal.size() < 4) g_sucker_info.inputSignal.resize(4, false);
    if(g_sucker_info.outputSignal.size() < 4) g_sucker_info.outputSignal.resize(4, false);

    // 先全部清零，避免旧的使能残留
    for(size_t i = 0; i < partitionCount; ++i)
    {
        g_sucker_info.inputSignal[i] = false;
        g_sucker_info.outputSignal[i] = false;
        g_user_station_info.suckerEnable[i] = false;
    }

    if(g_sucker_info.autoCalGripperPart)
    {
        const BoxConfig& box = g_user_station_info.leftBoxConfig;
        for(size_t i = 0; i < partitionCount; ++i)
        {
            const bool enabled = (box.l1 / 2 > g_sucker_info.xRange[i]) && (box.l2 / 2 > g_sucker_info.yRange[i]);
            g_sucker_info.inputSignal[i] = enabled;
            g_sucker_info.outputSignal[i] = enabled;
            g_user_station_info.suckerEnable[i] = enabled;
        }
        _station_config->writeGripperConfig();
    }
    else
    {
        for(size_t i = 0; i < partitionCount; ++i)
            g_user_station_info.suckerEnable[i] = g_sucker_info.inputSignal[i];
    }

    saveStationToFile();
}

void PallectConfigPlugin::getLeftReachCheckResult(std::map<int, std::vector<BoxInfo> > &rlt)
{
    rlt = _leftReachCheckResult;
}

void PallectConfigPlugin::getRightReachCheckResult(std::map<int, std::vector<BoxInfo> > &rlt)
{
    rlt = _rightReachCheckResult;
}

/**
 * @brief 计算放置渐近点(斜向)
 * @param lisPose
 * @param lisNear
 * @param dirPose
 * @param boxHeight
 * @param layer
 * @return
 */
Pose3D PallectConfigPlugin::computePutNear(const Pose3D &lisPose, const Pose3D &lisNear, const Pose3D &dirPose, double boxHeight, int layer)
{
    return PosePlanner::computePutNear(lisPose, lisNear, dirPose, boxHeight, layer,
                                       g_user_station_info.scaleOutRatio, g_user_station_info.zOffset);
}

Pose3D PallectConfigPlugin::computePutOffset(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer)
{
    const double tol = (_palletsParas && _palletsParas->has("layerTolerance"))
                           ? _palletsParas->get<int>("layerTolerance")
                           : 0;
    return PosePlanner::computePutOffset(lisPose, dirPose, boxHeight, layer,
                                         g_user_station_info.putHeightRatio, tol);
}

Pose3D PallectConfigPlugin::computePutPose(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer)
{
    const double tol = (_palletsParas && _palletsParas->has("layerTolerance"))
                           ? _palletsParas->get<int>("layerTolerance")
                           : 0;
    return PosePlanner::computePutPose(lisPose, dirPose, boxHeight, layer, tol);
}

Pose3D PallectConfigPlugin::computePutUp(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer)
{
    const double tol = (_palletsParas && _palletsParas->has("layerTolerance"))
                           ? _palletsParas->get<int>("layerTolerance")
                           : 0;
    return PosePlanner::computePutUp(lisPose, dirPose, boxHeight, layer, tol);
}

Pose3D PallectConfigPlugin::computeDirPose()
{
    return PosePlanner::computeDirPose(g_user_station_info.leftBoxConfig.dir);
}

}    // namespace sapp
