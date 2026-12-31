#ifndef ROBOT_MANAGER_H
#define ROBOT_MANAGER_H

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <DucoCobot.h>

#include "s/common/Math/Pose3D.h"
#include "sapp/device_interface/Device.h"
#include "common.h"

namespace s {

namespace  device {

class RobotManager : public Device
{
public:
    RobotManager();
    RobotManager(const std::string& name);
    ~RobotManager();

    int  connect()     override;
    int  disconnect()  override;
    int  reconnect()   override;
    int  close()       override;
    bool isConnected() override;
    std::string getRobotType();

    void subScribe(sapp::PallectListener *listener);
    // 机器人相关线程
    void ducoCobotThread();

    void startThread();
    void stopThread();

public:
    // 机器人运动状态相关
    int  getRobotState();
    int  movel(std::vector<double> pose, double v, double a, const std::string &tool = "", const std::string &wobj = "", bool isTrans = true, double r = 0.0, std::vector<double> qnear={});
    int  movej(std::vector<double> joints, double v, double a, double r, bool isTrans = true);
    int  moveTcp(std::vector<double> pose,double v,double a, double r);
    int  stop();
    int  pause();
    int  resume();
    int  getCurrentJoints(std::vector<double> &joints);
    int  getCurrentPose(std::vector<double> &pose);
    int  getTcpPose(std::vector<double> &pose);
    int  setSpeed(int speed);
    int  setTeachSpeed(int speed);
    int  robotPower(int power);
    int  robotEnable(int enable);
    void dealErrorRobotState(const std::string &info, int state);
    int  enableEaxis(const std::string &name);
    int  rePowerOn(const std::string &name);
    int  moveJog(const DucoRPC::MoveJogTaskParams &paras);
    int  stopJog();
    int  setTeachEnable(bool enable);
    int  collisionReset();
    inline void setStationInfo(const sapp::StationInfo &station_info) {
        _station_info = station_info;
    }
    // IO
    int  setOutIO(int io, int l);
    int  getOutIO(int io);
    int  getInIO(int io);

    int  setWobj(const std::string &name, std::vector<double> offset);
    int  setTool(const std::string &name, std::vector<double> tool_offset, const std::vector<double> &payload, const std::vector<double> &inertia_tensor);
    int  reachCheck(DucoRPC::ReachabilityParams& _return, const std::vector<double> & base, const std::vector<double> & wobj, const std::vector<double> & tool, const std::vector<double> & ref_pos, const std::vector<std::vector<double> > & check_points);

    int  shutDown();

    int  moveJogLifting(const std::string &name, int32_t direction, double vel, bool block);
    int  moveEaxis(const std::string &name, const std::vector<double> &pose, double e_v);
    int  movelEaxis(std::vector<double> pose, std::vector<double> epose, double v, double e_v, double a, double r, const std::string &scheme_name, const std::string &wobj = "", bool isTrans = true);
    int  eaxisEnable(bool enable, const std::string &name);
    int  setPendantType(int type);
    int  movejPose(std::vector<double> pose, double v, double a, double r, std::vector<double> q_near, const std::string& tool = "", const std::string& wobj = "", bool isTrans = true);
    int  calIkine(std::vector<double> &joints, const std::vector<double> &pose, const std::vector<double> & tool, const std::vector<double> & wobj);

    int setLoadData(const std::vector<double> &data);
    /**
     * @brief 设置通用IO输出的信号类型
     * @param index 控制柜上的IO输出口序号, 范围从1-16
     * @param mode  输出的信号类型, 0: 高低电平, 1: 脉冲
     * @param freq  脉冲频率
     * @param duty_cycle  脉冲占空比
     * @return
     */
    int setDigitalOutputMode(int index, int mode, int freq, int duty_cycle);
    /**
     * @brief 设置融合预读取配置
     * @param per 百分比(%)
     * @return
     */
    int setBlendAhead(int per);
private:
    std::atomic<bool>            _is_stop_robot_thread{false};      // 线程是否停止
    std::atomic<bool>            _is_robot_connect{false};          // 机器人RPC是否连接
    std::mutex                   _thread_mu;                       // 保护机器人线程的创建/回收
    std::shared_ptr<std::thread> _robotThread          = nullptr;  // 机器人线程
    std::recursive_mutex         _call_mu;                         // 控制机器人运动实例锁
    std::recursive_mutex         _state_mu;                        // 获取机器人状态实例锁
    mutable std::mutex           _data_mu;                         // 保护当前位姿/关节缓存
    std::shared_ptr<DucoRPC::DucoCobot>   _duco_call  = nullptr;           // 控制机器人运动实例
    std::shared_ptr<DucoRPC::DucoCobot>   _duco_state = nullptr;           // 获取机器人状态实例
    std::shared_ptr<DucoRPC::DucoCobot>   _duco_stop  = nullptr;           // 执行暂停 继续 停止
    double                       _current_joints[6] = {0};         // 机器人当前关节角
    double                       _current_pose[6]   = {0};         // 机器人当前位姿
    sapp::PallectListener        *_listener = nullptr;            // 机器人数据回调监听
    sapp::StationInfo            _station_info;                   // 工站信息
    std::string                  _last_error;                     // 上次报错

};

} // device

} // s

#endif
