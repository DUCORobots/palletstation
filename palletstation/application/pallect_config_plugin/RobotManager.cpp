#include "RobotManager.h"
#include "s/common/Core/Log.h"
#include "sapp/system/System.h"
#include <stdlib.h>
#include <unistd.h>
#include "sapp/system/System.h"
#include "common.h"
#include "sapp/Global.h"
#include "Globalization.h"

using namespace s::device;
using namespace s::common;
using namespace sapp;
using namespace std;
using namespace DucoRPC;

RobotData            g_RobotData;     /// 机器人位姿/状态/速度等
INPUT_IO             g_InputIo;       /// 实体io
//extern sapp::SuckerInfo g_sucker_info;      // 吸盘信息
//extern sapp::UserStationInfo   g_user_station_info;      // 用户配置参数

RobotManager::RobotManager() :
    Device("")
{
    _duco_call   = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
    _duco_state  = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
    _duco_stop  = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
}

RobotManager::RobotManager(const std::string &name) :
    Device(name)
{
    _duco_call   = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
    _duco_state  = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
    _duco_stop  = std::make_shared<DucoCobot>(DEF_ROBOT_IP, DEF_ROBOT_PORT);
}

RobotManager::~RobotManager()
{
    stopThread();
    close();
}

int RobotManager::connect()
{
    std::lock_guard<std::recursive_mutex > lock(_call_mu);
    if(!_is_robot_connect.load()) {
        bool callOpened = false;
        bool stateOpened = false;
        bool stopOpened = false;
        auto closeOpened = [&]() {
            if(callOpened && _duco_call) { _duco_call->close(); }
            if(stateOpened && _duco_state) { _duco_state->close(); }
            if(stopOpened && _duco_stop) { _duco_stop->close(); }
        };

        int ret_duco = _duco_call->open();
        Log::debug(USER_LOG, "[Robot]_duco_call open result:{}", ret_duco);
        if(-1 == ret_duco) {
            Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
            return -1;
        }
        callOpened = true;

        int ret_state = _duco_state->open();
        Log::debug(USER_LOG, "[Robot]_duco_state open result:{}", ret_state);
        if(-1 == ret_state) {
            closeOpened();
            Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
            return -1;
        }
        stateOpened = true;

        int ret_stop = _duco_stop->open();
        Log::debug(USER_LOG, "[Robot]_duco_stop open result:{}", ret_stop);
        if(-1 == ret_stop) {
            closeOpened();
            Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
            return -1;
        }
        stopOpened = true;

        int ret = _duco_state->power_on(true);
        Log::debug(USER_LOG, "[Robot]power_on result:{}", ret);
        dealErrorRobotState("Robot power_on", ret);
        if(4 != ret) {
            closeOpened();
            return -1;
        }
        ret = _duco_state->enable(true);
        Log::debug(USER_LOG, "[Robot]enable result:{}", ret);
        dealErrorRobotState("Robot enable", ret);
        if(4 != ret) {
            closeOpened();
            return -1;
        }

        _is_robot_connect.store(true);
        _is_stop_robot_thread.store(false);
        Log::debug(USER_LOG, "[Robot]Robot connect {}:{} successed", DEF_ROBOT_IP, DEF_ROBOT_PORT);
        _duco_state->get_robot_version(GlobalValue::core_version);
    }

    return 0;
}

int RobotManager::disconnect() {
    // 先让状态采集线程退出，避免关闭 RPC 时线程仍在使用连接
    stopThread();
    if(!_is_robot_connect.load()) {
        return 0;
    }

    std::lock_guard<std::recursive_mutex > lock(_call_mu);
    if(_is_robot_connect.load()) {
        if(nullptr != _duco_call) {
           _duco_call->close();
        }
        if(nullptr != _duco_state) {
            _duco_state->close();
        }

        if(nullptr != _duco_stop) {
            _duco_stop->close();
        }
        _is_robot_connect.store(false);
    }

    return 0;
}

int RobotManager::reconnect() {
    disconnect();
    return connect();
}

int RobotManager::close() {
    stopThread();
    if(!_is_robot_connect.load()) {
        return 0;
    }
    std::lock_guard<std::recursive_mutex > lock(_call_mu);
    if(_is_robot_connect.load()) {
        if(nullptr != _duco_call) { _duco_call->close(); }
        if(nullptr != _duco_state) { _duco_state->close(); }
        if(nullptr != _duco_stop) { _duco_stop->close(); }
        _is_robot_connect.store(false);
    }
    return 0;
}

bool RobotManager::isConnected() {
    return _is_robot_connect.load();
}

string RobotManager::getRobotType()
{
    vector<string> type;
    try {
        _duco_call->get_robot_type(type);
        if(type.size() < 2)
            return "gcr25-1800";
        else
            return type[1];
    } catch (...) {
        return "gcr25-1800";
    }
}

void RobotManager::subScribe(sapp::PallectListener *listener) {
    this->_listener = listener;
}

/**
 * @brief RobotManager::ducoCobotThread
 */
void RobotManager::ducoCobotThread() {
    char buf[32];
    int status_l = 0;
    int status_r = 0;
    int status_c = 0;
    int status_s = 0;
    int status_p = 0;
    int temp_l = 0;
    int temp_r = 0;
    int temp_c = 0;
    int temp_s = 0;
    int temp_p = 0;
    int arrive_flag_l = 0;
    int arrive_flag_r = 0;
    timeval start_l, end_l; // 耗时
    timeval start_r, end_r; // 耗时
    while(!_is_stop_robot_thread.load()) {
        if(_is_robot_connect.load()) {
            try {
                std::vector<int8_t> state;
                RobotStatusList robot_status;
                // 0:机器人状态    -- 0机器人启动,1机器人初始化,2机器人登出，暂未使用,3机器人登陆，暂未使用,4机器人下电,5机器人下使能,6机器人上使能,7机器人更新
                // 1:程序状态      -- 0程序停止,1程序正在停止中,2程序正在运行,3程序已经暂停,4程序暂停中,5手动示教任务执行中
                // 2:安全控制器状态 -- 0初始化,2等待,3配置模式,4下电状态,5正常运行模式,6恢复模式,7STOP2,8STOP1,9STOP0,10模型配置状态,12缩减模式状态,13引导,14致命错误状态,15更新状态
                // 3:操作模式      -- 0手动,1自动,2远程
                _duco_state->get_robot_state(state);
                if(state.size() < 4) {
                    usleep(20000);
                    continue;
                }
                g_RobotData.robot_status = state[0];
                _duco_state->getRobotStatus(robot_status);
                g_RobotData.rapid_signal = robot_status.emcStopSignal;

                if(_listener) {
                    _listener->onRobotStatus(robot_status.collision);
                }
                g_RobotData.robot_model = state[3];
                g_RobotData.robot_status = state[0];
                g_RobotData.robot_program_status = state[1];
                const bool safetyStop = (7 == state[2] || 8 == state[2] || 9 == state[2]);
                const bool programStop = (6 != g_RobotData.robot_status || 3 == state[1]);
                if((safetyStop || programStop) && _listener) {
                    _listener->onRobotStatute(state);
                }

                usleep(2000);
                std::vector<double> joints = robot_status.jointActualPosition;
                if(joints.size() >= 6)
                {
                    std::vector<double> cachedJoints;
                    cachedJoints.reserve(6);
                    for(int i=0;i<6;i++)
                    {
                        double value = joints[i]/M_PI*180;
                        if(std::fabs(value * PRECISION) < 1) {
                            value = 0.0;
                        }
                        cachedJoints.push_back(value);
                    }
                    {
                        std::lock_guard<std::mutex> dataLock(_data_mu);
                        for(int i=0;i<6;i++)
                            _current_joints[i] = cachedJoints[i];
                    }
                    g_RobotData.current_joints = cachedJoints;
                }

                vector<double> pose;
                _duco_state->get_tcp_pose_coord(pose, "", std::string("world"));

                if(6 == pose.size()) {
                    pose[0]=pose[0]*1000;
                    pose[1]=pose[1]*1000;
                    pose[2]=pose[2]*1000;
                    pose[3]=pose[3]*180/M_PI;
                    pose[4]=pose[4]*180/M_PI;
                    pose[5]=pose[5]*180/M_PI;

                    std::vector<double> cachedPose;
                    cachedPose.reserve(6);
                    for(int i=0;i<6;i++)
                    {
                        if(std::fabs(pose[i] * PRECISION) < 1) {
                            pose[i] = 0.0;
                        }
                        cachedPose.push_back(pose[i]);
                    }
                    {
                        std::lock_guard<std::mutex> dataLock(_data_mu);
                        for(int i=0;i<6;i++)
                            _current_pose[i] = cachedPose[i];
                    }
                    g_RobotData.current_pose = cachedPose;
                }
                else {
                    Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
                }

                g_RobotData.global_actual_speed = _duco_state->get_global_speed();
                g_RobotData.teach_actual_speed  = _duco_state->get_teach_speed();

                usleep(2000);
                StatusInfo statusIo;
                IOStatusList ioStatus;
                _duco_state->getRobotIOStatus(ioStatus);
                auto readDigital = [](const auto& levels, int io) -> int {
                    if(io <= 0 || static_cast<size_t>(io) > levels.size())
                        return 0;
                    return static_cast<int>(levels[static_cast<size_t>(io - 1)]);
                };
                statusIo.io_pick_in = readDigital(ioStatus.digitalInputs, _station_info.inPick);                // IO状态-取料信号(0/1)in 左
                statusIo.io_pickRight_in = readDigital(ioStatus.digitalInputs, _station_info.inPickRight);      // IO状态-取料信号(0/1)in 右
                statusIo.io_l_arrive_in = readDigital(ioStatus.digitalInputs, _station_info.inPalletArrive_l);  // IO状态-垛板到位in 左
                statusIo.io_r_arrive_in = readDigital(ioStatus.digitalInputs, _station_info.inPalletArrive_r);  // IO状态-垛板到位in 右
                statusIo.io_l_clear_in = readDigital(ioStatus.digitalInputs, _station_info.inPalletClear_l);    // IO状态-清垛in 左
                statusIo.io_r_clear_in = readDigital(ioStatus.digitalInputs, _station_info.inPalletClear_r);    // IO状态-清垛in 右
                // 5个实体按钮
                temp_l = readDigital(ioStatus.digitalInputs, _station_info.inPushButton.inLeftStart);
                temp_r = readDigital(ioStatus.digitalInputs, _station_info.inPushButton.inRightStart);
                temp_c = readDigital(ioStatus.digitalInputs, _station_info.inPushButton.inContinue);
                temp_s = readDigital(ioStatus.digitalInputs, _station_info.inPushButton.inStop);
                temp_p = readDigital(ioStatus.digitalInputs, _station_info.inPushButton.inPause);

                statusIo.io_l_full_out = readDigital(ioStatus.digitalOutputs, _station_info.outPalletFull_l); // IO状态-满垛out 左
                statusIo.io_r_full_out = readDigital(ioStatus.digitalOutputs, _station_info.outPalletFull_r); // IO状态-满垛out 右

                for (uint m = 0; m < g_sucker_info.outSucker.size(); m++) {
                    if(m < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[m])
                    {
                        bool rlt = readDigital(ioStatus.digitalOutputs, g_sucker_info.outSucker[m]) != 0;  // IO状态-吸盘out 吸料
                        if(!rlt)
                        {
                            statusIo.io_sucker_out = 0;
                            break;
                        }
                        else {
                            statusIo.io_sucker_out = 1;
                        }
                    }
                }

                if(0 == statusIo.io_l_arrive_in && 0 == arrive_flag_l) {
                    arrive_flag_l = 1;
                    gettimeofday(&start_l, nullptr);
                }
                else if(0 == statusIo.io_l_arrive_in && 1 == arrive_flag_l) {
                    gettimeofday(&end_l, nullptr);
                    double usedMs = 1000*(end_l.tv_sec - start_l.tv_sec) + (end_l.tv_usec - start_l.tv_usec)/1000;//ms
                    double usedS = usedMs/1000;
                    if(usedS > NOT_ARRIVE_MAX) {
                        statusIo.io_l_arrive_in = 0;
                        //Log::debug(USER_LOG, "[IO]左垛垛板到位IO已经超过2秒({}s)未到位 !!!", usedS);
                    }
                    else {
                        statusIo.io_l_arrive_in = 1;
                    }
                }
                else {
                    statusIo.io_l_arrive_in = 1;
                    arrive_flag_l = 0;
                }

                if(0 == statusIo.io_r_arrive_in && 0 == arrive_flag_r) {
                    arrive_flag_r = 1;
                    gettimeofday(&start_r, nullptr);
                }
                else if(0 == statusIo.io_r_arrive_in && 1 == arrive_flag_r) {
                    gettimeofday(&end_r, nullptr);
                    double usedMs = 1000*(end_r.tv_sec - start_r.tv_sec) + (end_r.tv_usec - start_r.tv_usec)/1000;//ms
                    double usedS = usedMs/1000;
                    if(usedS > NOT_ARRIVE_MAX) {
                        statusIo.io_r_arrive_in = 0;
                        //Log::debug(USER_LOG, "[IO]右垛垛板到位IO已经超过2秒({}s)未到位 !!!", usedS);
                    }
                    else {
                        statusIo.io_r_arrive_in = 1;
                    }
                }
                else {
                    statusIo.io_r_arrive_in = 1;
                    arrive_flag_r = 0;
                }

                statusIo.io_inSuckerCheck.clear();
                for (uint m = 0; m < g_sucker_info.inSuckerCheck.size(); m++) {
                    statusIo.io_inSuckerCheck.push_back(readDigital(ioStatus.digitalInputs, g_sucker_info.inSuckerCheck[m]) != 0);  // IO-吸盘真空检测信号in
                }

                if(_listener) {
                    _listener->onRobotIoStatus(statusIo);
                }

                //  5个实体按钮
                {
                    if(1 == temp_l) {
                        status_l = 1;
                    }
                    if(0 == temp_l && 1 == status_l) {
                        g_InputIo.inLeftStartStatus = 1;
                        status_l = 0;
                    }
                    else {
                        g_InputIo.inLeftStartStatus = 0;
                    }

                    if(1 == temp_r) {
                        status_r = 1;
                    }
                    if(0 == temp_r && 1 == status_r) {
                        g_InputIo.inRightStartStatus = 1;
                        status_r = 0;
                    }
                    else {
                        g_InputIo.inRightStartStatus = 0;
                    }

                    if(1 == temp_c) {
                        status_c = 1;
                    }
                    if(0 == temp_c && 1 == status_c) {
                        g_InputIo.inContinueStatus = 1;
                        status_c = 0;
                    }
                    else {
                        g_InputIo.inContinueStatus = 0;
                    }

                    if(1 == temp_s) {
                        status_s = 1;
                    }
                    if(0 == temp_s && 1 == status_s) {
                        g_InputIo.inStopStatus = 1;
                        status_s = 0;
                    }
                    else {
                        g_InputIo.inStopStatus = 0;
                    }

                    if(1 == temp_p) {
                        status_p = 1;
                    }
                    if(0 == temp_p && 1 == status_p) {
                        g_InputIo.inPauseStatus = 1;
                        status_p = 0;
                    }
                    else {
                        g_InputIo.inPauseStatus = 0;
                    }
                }
                if(_listener) {
                    _listener->onRobotInputIoStatus(g_InputIo);
                }
                /// 获取升降台信息
                {
                    std::vector<EAxisInfo>  info;
                    _duco_state->get_eaxis_info(info);
                    if(info.size() > 0) {
                        double h = info.at(0).pos * 1000;
                        if(_listener) {
                            _listener->onEaxisInfo(h, info.at(0).status);
                        }
                    }
                }
            }
            catch (...) {
                if(_is_robot_connect.load()) {
                    Log::debug(USER_LOG, "[Robot]DucoCore catch error, will close");
                    if(nullptr != _duco_call) {
                        _duco_call->close();
                    }
                    if(nullptr != _duco_state) {
                        _duco_state->close();
                    }
                    if(nullptr != _duco_stop) {
                        _duco_stop->close();
                    }
                    _is_robot_connect.store(false);
                }
                else {
                    Log::debug(USER_LOG, "[Robot]DucoCore catch error, but not connect don't close");
                }
            }
        }

        usleep(20000);
    }
}

void RobotManager::startThread() {
    std::lock_guard<std::mutex> lock(_thread_mu);
    if(_robotThread && _robotThread->joinable()) {
        if(_robotThread->get_id() == std::this_thread::get_id())
            _robotThread->detach();
        else
            _robotThread->join();
    }
    _robotThread.reset();
    _is_stop_robot_thread.store(false);
    _robotThread = std::make_shared<std::thread>(&RobotManager::ducoCobotThread, this);
}

void RobotManager::stopThread() {
    _is_stop_robot_thread.store(true);
    std::shared_ptr<std::thread> worker;
    {
        std::lock_guard<std::mutex> lock(_thread_mu);
        worker.swap(_robotThread);
    }
    if(worker && worker->joinable()) {
        if(worker->get_id() == std::this_thread::get_id())
            worker->detach();
        else
            worker->join();
    }
}

/**
 * @brief RobotManager::getRobotState
 * @return
 */
int RobotManager::getRobotState() {
    //// 4未上电 5已上电未使能 6已上电使能
    return 6 != g_RobotData.robot_status ? 0 : 1;
}

/**
 * @brief RobotManager::movel
 * @param pose
 * @param v
 * @param a
 * @return 4 is successed
 */
int RobotManager::movel(std::vector<double> pose, double v, double a, const std::string &tool, const std::string &wobj, bool isTrans, double r, vector<double> qnear) {

    if(pose.size()!=6) {
        return -1;
    }
    if(isTrans) {
        pose[0]=pose[0]/1000;
        pose[1]=pose[1]/1000;
        pose[2]=pose[2]/1000;
        pose[3]=pose[3]/180*M_PI;
        pose[4]=pose[4]/180*M_PI;
        pose[5]=pose[5]/180*M_PI;

        for (int i = 0; i < qnear.size(); i++) {
            qnear[i] = qnear[i]/180*M_PI;
        }
    }

    v = v/1000;
    a = a/1000;
    r = r/1000;

    int ret = 0;
    try {
        {
            std::lock_guard<std::recursive_mutex > lock(_call_mu);
            ret = _duco_call->movel(pose, v, a, r, qnear, tool, wobj, true);
        }
        fmt::memory_buffer buf;
        fmt::format_to(buf, "movel({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
        dealErrorRobotState(fmt::to_string(buf), ret);
    }
    catch(...) {
        Log::debug(USER_LOG, "------------------------- CATCH ,,,");
    }

    return ret;
}

/**
 * @brief RobotManager::movej
 * @param joints
 * @param v
 * @param a
 * @return
 */
int RobotManager::movej(std::vector<double> joints, double v, double a, double r, bool isTrans) {
    if(joints.size() != 6)
        return -1;
    if(isTrans)
    {
        for(int i = 0; i < 6; i ++) {
            joints[i] = joints[i]/180*M_PI;
        }
    }

    v = v/1000;
    a = a/1000;
    r = r/1000;
    int ret = 0;
    Log::debug(USER_LOG, "[Robot]movej v:{}, a:{}, r:{}", v, a, r);
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->movej2(joints, v, a, r, true);
    }
    fmt::memory_buffer buf;
    fmt::format_to(buf, "movej2({},{},{},{},{},{})", joints[0], joints[1], joints[2], joints[3], joints[4], joints[5]);
    dealErrorRobotState(fmt::to_string(buf), ret);
    return ret;
}

/**
 * @brief RobotManager::moveTcp
 * @param pose
 * @param v
 * @param a
 * @return
 */
int RobotManager::moveTcp(std::vector<double> pose, double v, double a, double r) {

    if(pose.size()!=6)
        return -1;
    int ret = 0;
    pose[0]=pose[0]/1000;
    pose[1]=pose[1]/1000;
    pose[2]=pose[2]/1000;
    pose[3]=pose[3]/180*M_PI;
    pose[4]=pose[4]/180*M_PI;
    pose[5]=pose[5]/180*M_PI;
    v=v/1000;
    a=a/1000;
    r=r/1000;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->tcp_move(pose, v, a, r, "", true);
    }

    fmt::memory_buffer buf;
    fmt::format_to(buf, "tcp_move({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
    dealErrorRobotState(fmt::to_string(buf), ret);
    return ret;
}

/**
 * @brief RobotManager::stop
 * @return
 */
int RobotManager::stop() {

    int ret = 0;
    if(_is_robot_connect) {
        Log::info(USER_LOG, "[Robot] Send stop command");
        {
            std::lock_guard<std::recursive_mutex > lock(_state_mu);
            ret = _duco_stop->stop(false);
        }

        dealErrorRobotState("Robot stop", ret);
    }

    return ret;
}

int RobotManager::pause()
{
    int ret = 0;
    if(_is_robot_connect) {
        Log::info(USER_LOG, "[Robot] Send pause command");
        {
            std::lock_guard<std::recursive_mutex > lock(_state_mu);
            ret = _duco_stop->pause(true);
        }

        dealErrorRobotState("Robot pause", ret);
    }

    return ret;
}

/**
 * @brief 恢复所有暂停任务
 * @return
 */
int RobotManager::resume()
{
    int ret = 0;
    if(_is_robot_connect) {
        Log::info(USER_LOG, "[Robot] Send resume command");
        {
            std::lock_guard<std::recursive_mutex > lock(_state_mu);
            ret = _duco_stop->resume(true);
        }

        dealErrorRobotState("Robot resume", ret);
    }

    return ret;
}

/**
 * @brief RobotManager::getCurrentJoints
 * @param joints
 */
int RobotManager::getCurrentJoints(std::vector<double> &joints) {
    double cached[6];
    {
        std::lock_guard<std::mutex> lock(_data_mu);
        for(int i = 0; i < 6; i ++)
            cached[i] = _current_joints[i];
    }
    joints.clear();
    joints.reserve(6);
    for(int i = 0; i < 6; i ++) {
        if(std::isnan(cached[i])) {
            if(_listener) {
                char buf[128];
                std::snprintf(buf, sizeof(buf), "getCurrentJoints error, joints[%d] is nan", i);
                _listener->onRobotError(buf);
            }
            return -1;
        }
        joints.push_back(cached[i]);
    }

    return 0;
}

/**
 * @brief RobotManager::getCurrentPose
 * @param pose
 */
int RobotManager::getCurrentPose(std::vector<double> &pose) {
    double cached[6];
    {
        std::lock_guard<std::mutex> lock(_data_mu);
        for(int i = 0; i < 6; i ++)
            cached[i] = _current_pose[i];
    }
    pose.clear();
    pose.reserve(6);
    for(int i = 0; i < 6; i ++) {
        if(std::isnan(cached[i])) {
            if(_listener) {
                char buf[128];
                std::snprintf(buf, sizeof(buf), "getCurrentPose error, pose[%d] is nan", i);
                _listener->onRobotError(buf);
            }
            return -1;
        }
        pose.push_back(cached[i]);
    }

    return 0;
}

/**
 * @brief 记录基于基座的坐标
 * @param pose
 * @return
 */
int RobotManager::getTcpPose(std::vector<double> &pose) {
    {
        std::lock_guard<std::recursive_mutex > lock(_state_mu);
        _duco_stop->get_tcp_pose(pose);
    }
    if(6 != pose.size()) {
        Log::error(USER_LOG, "{} {}.{}", Globalization("[Pallet]"), Globalization("Failed to connect robot"), Globalization("Please check the network"));
        return -1;
    }
    else {
        pose[0]=pose[0]*1000;
        pose[1]=pose[1]*1000;
        pose[2]=pose[2]*1000;
        pose[3]=pose[3]*180/M_PI;
        pose[4]=pose[4]*180/M_PI;
        pose[5]=pose[5]*180/M_PI;
    }

    return 0;
}

/**
 * @brief 设置机器人全局运行速度
 * @param speed
 * @return
 */
int RobotManager::setSpeed(int speed) {
    int ret = 0;
    if(speed > 0 && _is_robot_connect) {
        {
            std::lock_guard<std::recursive_mutex > lock(_call_mu);
            ret = _duco_call->speed(speed);
        }

        Log::debug(USER_LOG, "[Robot] set global speed:{}, and result:{}", speed, ret);
        dealErrorRobotState("set robot global speed", ret);
        if(4 == ret) {
            return 0;
        }
        else {
            return -1;
        }
    }
    return -1;
}

int RobotManager::setTeachSpeed(int speed) {
    int ret = 0;
    if(speed > 0 && _is_robot_connect) {
        {
            std::lock_guard<std::recursive_mutex > lock(_call_mu);
            ret = _duco_call->set_teach_speed(speed);
        }

         Log::debug(USER_LOG, "[Robot] setTeachSpeed:{}, and result:{}", speed, ret);
         dealErrorRobotState("set setTeachSpeed", ret);
        if(4 == ret) {
            return 0;
        }
        else {
            return -1;
        }
    }
    return -1;
}

/**
 * @brief RobotManager::robotPowerOn
 * @return
 */
int RobotManager::robotPower(int power) {
    int ret = 0;
    if(_is_robot_connect) {
        if(1 == power) {
            Log::info(USER_LOG, "[Robot]Robot start power_on");
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->power_on(true);
            }

            Log::info(USER_LOG, "[Robot]Robot power_on end.");
            dealErrorRobotState("robot power_on", ret);
            return ret;
        }
        else if(0 == power) {
            Log::info(USER_LOG, "[Robot]Robot start power_off");
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->power_off(true);
            }

            Log::info(USER_LOG, "[Robot]Robot power_off end.");
            dealErrorRobotState("robot power_off", ret);
            return ret;
        }
    }
    return -1;
}

/**
 * @brief RobotManager::robotEnable
 * @return
 */
int RobotManager::robotEnable(int enable) {
    int ret = 0;
    if(_is_robot_connect) {
        if(1 == enable) {
            Log::info(USER_LOG, "[Robot]Robot start enable");
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->enable(true);
            }

            Log::info(USER_LOG, "[Robot]Robot enable end.");
            dealErrorRobotState("robot enable", ret);
            return ret;
        }
        else if(0 == enable) {
            Log::info(USER_LOG, "[Robot]Robot start disable");
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->disable(true);
            }

            Log::info(USER_LOG, "[Robot]Robot disable end.");
            dealErrorRobotState("robot disable", ret);
            return ret;
        }
    }

    return -1;
}

/**
 * @brief 处理机器人错误信息
 * @param state
 */
void RobotManager::dealErrorRobotState(const string &info, int state) {
    // 4: 成功, 5: 被暂停/停止打断，均不是错误，不应读取及上报上次错误
    if(state == 4 || state == 5)
    {
        Log::debug(USER_LOG, "[Robot] {}, task finish state:{}", info, state);
        return;
    }
    Log::info(USER_LOG, "[Robot] {}, task finish state:{}", info, state);

    if(!_listener)
        return;
    if(state != 6 && state != 7 && state != 8)
        return;

    vector<string> robot_err;
    string err_msg = "";
    {
        std::lock_guard<std::recursive_mutex > lock(_state_mu);
        _duco_stop->get_last_error(robot_err);
    }

    if(!robot_err.empty())
    {
        err_msg = robot_err.back();
        if(_last_error != robot_err.back())
            _last_error = robot_err.back();
    }

    string msg = "move";
    switch(state)
    {
    case 6:
        _listener->onRobotError(info + " Task error, please enable the robot " + err_msg);
        break;
    case 7:
        if(info.find(msg) != string::npos)
        {
            // 只有move类
            _listener->onRobotError(info + " Task error, please re-run " + err_msg);
        }
        break;
    case 8:
        _listener->onRobotError(info + " error, task parameters error");
        break;
    }
}

/**
 * @brief 升降台使能
 * @param name
 * @return
 */
int RobotManager::enableEaxis(const string &name) {
    int ret = 0;
    Log::info(USER_LOG, "[Robot]enable eaxis name:{}", name);
    {
        std::lock_guard<std::recursive_mutex > lock(_state_mu);
        ret = _duco_stop->enable_eaxis_scheme(name);
    }
    Log::debug(USER_LOG, "[Robot]enable_eaxis_scheme result:{}", ret);
    dealErrorRobotState("enable_eaxis_scheme enable", ret);
    if(4 != ret) {
        return -1;
    }

    return 0;
}

/**
 * @brief 机器人重新上电, 需要停止检查状态等线程
 * @return
 */
int RobotManager::rePowerOn(const std::string &name) {
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    _duco_stop->disable(true);
    _duco_stop->power_off(true);
    int ret = _duco_stop->power_on(true);
    dealErrorRobotState("Robot power_on", ret);
    if(4 != ret) {
        return -1;
    }
    ret = _duco_stop->enable(true);
    dealErrorRobotState("Robot enable", ret);
    if(4 != ret) {
        return -1;
    }
    Log::info(USER_LOG, "[Robot]enable eaxis name:{}", name);
    ret = _duco_stop->enable_eaxis_scheme(name);
    dealErrorRobotState("enable_eaxis_scheme enable", ret);
    if(4 != ret) {
        return -1;
    }

    return 0;
}

int RobotManager::moveJog(const MoveJogTaskParams &paras) {
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->move_jog(paras, true);
    }
    fmt::memory_buffer des;
    fmt::format_to(des, "axis_num:{}, jog_direction:{}, jog_type:{}", paras.axis_num, paras.jog_direction, paras.jog_type);
    dealErrorRobotState(fmt::to_string(des), ret);

    return ret;
}

int RobotManager::stopJog() {
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_state_mu);
        ret = _duco_stop->stop_manual_move(true);
    }
    fmt::memory_buffer des;
    fmt::format_to(des, "stopJog error");
    dealErrorRobotState(fmt::to_string(des), ret);

    return ret;
}

int RobotManager::setTeachEnable(bool enable) {
    int ret = 0;
    Log::debug(USER_LOG, "[Robot]will set_teach_pendant:{} ", enable);
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->set_teach_pendant(enable);
    }
    Log::debug(USER_LOG, "[Robot]set_teach_pendant ret:{} ", ret);
    fmt::memory_buffer des;
    fmt::format_to(des, "set_teach_pendant:{}", enable);
    dealErrorRobotState(fmt::to_string(des), ret);

    return ret;
}

/**
 * @brief 碰撞复位
 * @return
 */
int RobotManager::collisionReset()
{
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->collision_detection_reset();
    }

    return ret;
}

/**
 * @brief 设置输出IO口电平状态
 * @param io IO口 1-16
 * @param l  电平 0低电平,1高电平
 * @return
 */
int RobotManager::setOutIO(int io, int l) {
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_state_mu);
        ret = _duco_stop->set_standard_digital_out(io, l == 0 ? false : true, true);
    }
    fmt::memory_buffer des;
    fmt::format_to(des, "io:{}, level:{}", io, l);
    Log::debug(USER_LOG, "[Light] Set Output IO: {}", fmt::to_string(des));
    dealErrorRobotState(fmt::to_string(des), ret);
    return ret;
}

/**
 * @brief 获取输出IO口电平状态
 * @param io IO口 1-16
 * @return 0低电平,1高电平
 */
int RobotManager::getOutIO(int io) {
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    bool ret = _duco_stop->get_standard_digital_out(io);

    return (int)ret;
}

/**
 * @brief 获取输入IO口电平状态
 * @param io IO口 1-16
 * @return 0低电平,1高电平
 */
int RobotManager::getInIO(int io) {
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    bool ret = _duco_stop->get_standard_digital_in(io);
    return (int)ret;
}

/**
 * @brief RobotManager::setWobj
 * @param pose
 * @return
 */
int RobotManager::setWobj(const std::string &name, std::vector<double> offset) {
    if(offset.size() != 6)
        return -1;

    offset[0] = offset[0]/1000;
    offset[1] = offset[1]/1000;
    offset[2] = offset[2]/1000;
    offset[3] = offset[3]/180*M_PI;
    offset[4] = offset[4]/180*M_PI;
    offset[5] = offset[5]/180*M_PI;
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->set_wobj(name, offset);
    }
    fmt::memory_buffer des1;
    fmt::format_to(des1, "set_wobj {} offset:({},{},{},{},{},{}) ", name,
                   offset[0], offset[1], offset[2], offset[3], offset[4], offset[5]);
    dealErrorRobotState(fmt::to_string(des1), ret);
    Log::debug(USER_LOG, "[Robot]set_wobj ({},{},{},{},{},{},{}) result:{}", name, offset[0], offset[1], offset[2], offset[3], offset[4], offset[5], ret);
    return ret;
}

/**
 * @brief 设置工具坐标系
 * @param name
 * @param pose
 * @param offset
 * @return
 */
int RobotManager::setTool(const string &name, std::vector<double> tool_offset, const std::vector<double> & payload, const std::vector<double>& inertia_tensor)
{
    if(tool_offset.size() != 6)
        return -1;
    tool_offset[0] = tool_offset[0]/1000;
    tool_offset[1] = tool_offset[1]/1000;
    tool_offset[2] = tool_offset[2]/1000;
    tool_offset[3] = tool_offset[3]/180*M_PI;
    tool_offset[4] = tool_offset[4]/180*M_PI;
    tool_offset[5] = tool_offset[5]/180*M_PI;
    int ret = 0;

    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->set_tool_data(name, tool_offset, payload, inertia_tensor);
    }

    fmt::memory_buffer des;
    fmt::format_to(des, "setTool name:{}, tool_offset:({},{},{},{},{},{}) ", name,
                   tool_offset[0], tool_offset[1], tool_offset[2], tool_offset[3], tool_offset[4], tool_offset[5]);
    dealErrorRobotState(fmt::to_string(des), ret);
    Log::debug(USER_LOG, "[Robot]setTool name:{}, pose:({},{},{},{},{},{}) result:{}", name, tool_offset[0], tool_offset[1], tool_offset[2], tool_offset[3], tool_offset[4], tool_offset[5], ret);

    return ret;
}

/**
 * @brief 可达性检测
 * @return
 */
int RobotManager::reachCheck(DucoRPC::ReachabilityParams &returns, const std::vector<double> & base, const std::vector<double> & wobj, const std::vector<double> & tool, const std::vector<double> & ref_pos, const std::vector<std::vector<double> > & check_points) {
    if(!_is_robot_connect.load())
        return -1;
    std::lock_guard<std::recursive_mutex > lock(_call_mu);
    // 多可 RPC 的形参顺序是 (base, tool, wobj, ref_pos, check_points)
    returns = _duco_call->reach_check(base, tool, wobj, ref_pos, check_points);

    return 0;
}

/**
 * @brief 关机
 * @return
 */
int RobotManager::shutDown() {
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    _is_stop_robot_thread = true;
    int ret = _duco_stop->disable(true);
    Log::info(USER_LOG, "[Robot] Robot disable failed:{}", ret);
    if(4 != ret) {
        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Robot disable failed"));
        return -2;
    }
    ret = _duco_stop->power_off(true);
    Log::info(USER_LOG, "[Robot] Robot poweroff failed:{}", ret);
    if(4 != ret) {
        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Robot poweroff failed"));
        return -3;
    }
    ret = _duco_stop->shutdown(true);
    return 0;
}

/**
 * @brief 外部轴jog
 * @param name
 * @param direction
 * @param vel
 * @param block
 * @return
 */
int RobotManager::moveJogLifting(const std::string& name, int32_t direction, double vel, bool block) {
    int ret = 0;
    vel = vel/1000;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->move_jog_eaxis(name, direction, vel, true);
    }

    fmt::memory_buffer des;
    fmt::format_to(des, "move_jog_eaxis, name:{}, direction:{}, vel:{}, block:{}",
                   name, direction, vel, block);
    dealErrorRobotState(fmt::to_string(des), ret);
    Log::debug(USER_LOG, "[Robot]{}, ret = {}", fmt::to_string(des), ret);

    return ret;
}

/**
 * @brief 移动外部轴
 * @param pose
 * @return
 */
int RobotManager::moveEaxis(const std::string &name, const std::vector<double> &pose, double e_v) {
    int ret = 0;
    std::vector<double> m_pose = pose;
    for(int i = 0; i < m_pose.size(); i ++) {
        m_pose[i] = m_pose[i]/1000;
    }

    e_v = e_v / 1000.0;
    Log::debug(USER_LOG, "[Robot]move_eaxis pose size:{}, name:{}", m_pose.size(), name);
    if(0 == m_pose.size()) {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The parameters mismatch"));
        return -1;
    }
    if(1 == m_pose.size()) {
        m_pose.push_back(0.0);
        m_pose.push_back(0.0);
    }
    {
        std::vector<std::string> name_list = {name};
        std::vector<std::vector<double> > pose_list = {m_pose};
        std::vector<double> v_list = {e_v};
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->move_eaxis(name_list, pose_list, v_list, true);
    }

    fmt::memory_buffer des;
    fmt::format_to(des, "move_eaxis, name:{}, pose:{}, vel:{}, block:{}",
                   name, m_pose[0], 0.1, true);
    dealErrorRobotState(fmt::to_string(des), ret);
    Log::debug(USER_LOG, "[Robot]{}, ret = {}", fmt::to_string(des), ret);

    return ret;
}

/**
 * @brief 外部轴联动
 * @param pose
 * @param v
 * @param a
 * @param scheme_name
 * @return
 */
int RobotManager::movelEaxis(std::vector<double> pose, std::vector<double> epose, double v, double e_v, double a, double r, const string &scheme_name, const std::string &wobj, bool isTrans) {

    if(pose.size()!=6) {
        return -1;
    }
    if(isTrans) {
        pose[0]=pose[0]/1000;
        pose[1]=pose[1]/1000;
        pose[2]=pose[2]/1000;
        pose[3]=pose[3]/180*M_PI;
        pose[4]=pose[4]/180*M_PI;
        pose[5]=pose[5]/180*M_PI;
    }

    if(epose.size() < 3) {
        epose.resize(3, 0.0);
    }
    for(int i = 0; i < 3; i ++) {
        epose[i] = epose[i]/1000;
    }

    v = v/1000;
    a = a/1000;
    r = r/1000;
    e_v = e_v/1000;
    int ret = 0;
    try {
        Log::debug(USER_LOG, "[Robot] Will movel_eaxis pose({},{},{},{},{},{}), epose({},{},{}) ",
                   pose[0], pose[1], pose[2], pose[3], pose[4], pose[5], epose[0], epose[1], epose[2]);
        {
            std::vector<std::string> name_list = {scheme_name};
            std::vector<std::vector<double> > pose_list = {epose};
            std::vector<double> v_list = {e_v};
            std::lock_guard<std::recursive_mutex > lock(_call_mu);
            ret = _duco_call->movel_eaxis(pose, v, a, r, vector<double>(), "", wobj, name_list, pose_list, v_list, true);
        }
        Log::debug(USER_LOG, "[Robot] movel_eaxis end and ret:{}", ret);
        fmt::memory_buffer buf;
        fmt::format_to(buf, "movel_eaxis({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
        dealErrorRobotState(fmt::to_string(buf), ret);
    }
    catch(...) {
        Log::debug(USER_LOG, "------------------------- CATCH ,,,");
    }

    return ret;
}

/**
 * @brief 升降轴是否使能
 * @param enable
 * @return
 */
int RobotManager::eaxisEnable(bool enable, const std::string &name) {
    int ret = 0;
    if(_duco_call) {
        if(enable) {
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->enable_eaxis_scheme(name);
            }
            fmt::memory_buffer des;
            fmt::format_to(des, "enable_eaxis_scheme:{}", name);
            dealErrorRobotState(fmt::to_string(des), ret);
            Log::debug(USER_LOG, "[Robot]{}, ret = {}", fmt::to_string(des), ret);
            return ret;
        }
        else {
            {
                std::lock_guard<std::recursive_mutex > lock(_state_mu);
                ret = _duco_stop->disable_eaxis_scheme(name);
            }
            fmt::memory_buffer des;
            fmt::format_to(des, "disable_eaxis_scheme:{}", name);
            dealErrorRobotState(fmt::to_string(des), ret);
            Log::debug(USER_LOG, "[Robot]{}, ret = {}", fmt::to_string(des), ret);
            return ret;
        }
    }

    return -1;
}

int RobotManager::setPendantType(int type)
{
    std::lock_guard<std::recursive_mutex > lock(_call_mu);
    return _duco_call->set_pendant_type(type);
}

int RobotManager::movejPose(std::vector<double> pose, double v, double a, double r, std::vector<double> q_near, const string &tool, const string &wobj, bool isTrans)
{
    if(pose.size() != 6 || q_near.size() != 6) {
        return -1;
    }
    if(isTrans) {
        for(uint i = 0; i < 6; i++)
        {
            if(i < 3)
                pose[i] = pose[i]/1000;
            else
                pose[i] = pose[i]/180*M_PI;

            q_near[i] = q_near[i]/180*M_PI;
        }
    }

    v = v/1000;
    a = a/1000;
    r = r/1000;
    int ret = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        ret = _duco_call->movej_pose2(pose, v, a, r, q_near, tool, wobj, true);
    }
    fmt::memory_buffer buf;
    fmt::format_to(buf, "movej_pose2({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
    dealErrorRobotState(fmt::to_string(buf), ret);
    return ret;
}

int RobotManager::calIkine(std::vector<double> &joints, const std::vector<double> &pose, const std::vector<double> &tool, const std::vector<double> &wobj)
{
    if(pose.size() != 6 || tool.size() != 6 || wobj.size() != 6)
        return -1;
    fmt::memory_buffer buf;
    fmt::format_to(buf, "cal_ikine({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
    joints.clear();
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        _duco_call->cal_ikine(joints, pose, vector<double>(), tool, wobj);
    }
    if(joints.size() != 6)
    {
        Log::error(USER_LOG, "[Robot] cal_ikine failed, result size:{}", joints.size());
        return -1;
    }
    dealErrorRobotState(fmt::to_string(buf), 4);
    return 4;
}

int RobotManager::setLoadData(const std::vector<double> &data)
{
    if(data.size() < 4)
        return -1;
    int rlt = 0;
    {
        std::lock_guard<std::recursive_mutex > lock(_call_mu);
        rlt = _duco_call->set_load_data(data);
    }
    Log::info(USER_LOG, "[Robot] Set the load and centroid: {},{},{},{}", data[0], data[1], data[2], data[3]);
    return rlt;
}

int RobotManager::setDigitalOutputMode(int index, int mode, int freq, int duty_cycle)
{
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    int ret = _duco_stop->set_digital_output_mode(index, mode, freq, duty_cycle);
    return ret;
}

int RobotManager::setBlendAhead(int per)
{
    std::lock_guard<std::recursive_mutex > lock(_state_mu);
    int ret = _duco_stop->set_blend_ahead(per);
    return ret;
}
