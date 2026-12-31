#pragma once

#include <string>
#include "task/ShortTask.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/Log.h"
#include "s/common/Math/Pose3D.h"
#include "common.h"
#include "StackGeneration.h"

namespace  sapp {

class Task;

/// 重置工作站配置
class ResetSystemConfig : public ShortTask
{
public:
    ResetSystemConfig():ShortTask("ResetSystemConfig"){ }

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ResetSystemConfig>(new ResetSystemConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

};

/// 查看日志
class ViewLogData : public ShortTask
{
public:
    ViewLogData():ShortTask("ViewLogData"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ViewLogData>(new ViewLogData(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    std::vector<std::string >_text;
    std::string _path;
    int _start;
    int _lines;

};

/// 获取日志大小
class GetLogSize:public ShortTask
{
public:
    GetLogSize():ShortTask("GetLogSize"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetLogSize>(new GetLogSize(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    std::string _path;
    int _size=0;
    int _line_size=0;


};

/// 导出日志
class ExportLogs : public ShortTask
{
public:
    ExportLogs():ShortTask("ExportLogs"){ }

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ExportLogs>(new ExportLogs(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "ExportLogs:PallectConfigPlugin task target:{}", _target);
        return fmt::to_string(des);
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    std::string _target;

};

/// 模式切换
class SwitchModel : public ShortTask
{
public:
    SwitchModel():ShortTask("SwitchModel"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SwitchModel>(new SwitchModel(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    std::string _psw;
    int         _model;
    // output
    bool _result = false;

};

/// 初始位置-记录当前点
class SaveCurrentStart : public ShortTask
{
public:
    SaveCurrentStart():ShortTask("SaveCurrentStart"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveCurrentStart>(new SaveCurrentStart(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    s::common::Pose3D _tcpPose;
    s::common::Pose3D _jointPose;

};

/// 初始位置-移动到此点(一键回零)
class MoveToStart : public ShortTask
{
public:
    MoveToStart():ShortTask("MoveToStart"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveToStart>(new MoveToStart(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();


};

/// 停止移动机器人
class StopMove : public ShortTask
{
public:
    StopMove():ShortTask("StopMove"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<StopMove>(new StopMove(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();


};

/// 工站速度设置
class SetStationSpeed : public ShortTask
{
public:
    SetStationSpeed():ShortTask("SetStationSpeed"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetStationSpeed>(new SetStationSpeed(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _speed;

};

/// 开启/关闭示教器
class TeachEnable : public ShortTask {
public:
    TeachEnable():ShortTask("TeachEnable"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<TeachEnable>(new TeachEnable(*this));
    }

    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    bool _enable;
};

/// 示教速度设置
class SetTeachSpeed : public ShortTask
{
public:
    SetTeachSpeed():ShortTask("SetTeachSpeed"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetTeachSpeed>(new SetTeachSpeed(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _speed;

};

/// 示教类型设置
class SetTeachType : public ShortTask
{
public:
    SetTeachType():ShortTask("SetTeachType"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetTeachType>(new SetTeachType(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _type;

};

/// 示教关节角
class TeachJoint : public ShortTask
{
public:
    TeachJoint():ShortTask("TeachJoint"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<TeachJoint>(new TeachJoint(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    int  _dir;
    int  _joint;
    bool _result;

};

/// 示教末端tcp
class TeachTcp : public ShortTask
{
public:
    TeachTcp():ShortTask("TeachTcp"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<TeachTcp>(new TeachTcp(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    int  _dir;
    int  _tcp;
    bool _result;

};

/// 按住调平
class MoveLeveling : public ShortTask
{
public:
    MoveLeveling():ShortTask("MoveLeveling"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveLeveling>(new MoveLeveling(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();


};

/// 取料点位示教-记录当前取料等待点
class SaveCurrentWaitPick : public ShortTask
{
public:
    SaveCurrentWaitPick():ShortTask("SaveCurrentWaitPick"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveCurrentWaitPick>(new SaveCurrentWaitPick(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    int _type = 1;
    s::common::Pose3D _tcpPose;
    s::common::Pose3D _jointPose;

};

/// 取料点位示教-移动到当前取料等待点
class MoveToWaitPick : public ShortTask
{
public:
    MoveToWaitPick():ShortTask("MoveToWaitPick"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveToWaitPick>(new MoveToWaitPick(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();
private:
    // 1:左，2：右
    int _type = 1;
};

/// 取料点位示教-记录当前取料点
class SaveCurrentPick : public ShortTask
{
public:
    SaveCurrentPick():ShortTask("SaveCurrentPick"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveCurrentPick>(new SaveCurrentPick(*this));
    }

    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    s::common::Pose3D _tcpPose;
    s::common::Pose3D _jointPose;
    // 1:左，2：右
    int _type = 1;

};

/// 取料点位示教-移动到当前取料点
class MoveToPick : public ShortTask
{
public:
    MoveToPick():ShortTask("MoveToPick"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveToPick>(new MoveToPick(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();
private:
    // 1:左，2：右
    int _type = 1;
};

/// 取料点位示教-取料抬升高度
class SetPickHeight : public ShortTask
{
public:
    SetPickHeight():ShortTask("SetPickHeight"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetPickHeight>(new SetPickHeight(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _leftHeight = 500;
    int _rightHeight = 500;

};

/// 吸盘参数-取料延时
class SetWaitTime : public ShortTask
{
public:
    SetWaitTime():ShortTask("SetWaitTime"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetWaitTime>(new SetWaitTime(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _time;
    int _releaseTime = 0;

};

/// 吸盘参数-手动取料
class ManualPick : public ShortTask
{
public:
    ManualPick():ShortTask("ManualPick"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ManualPick>(new ManualPick(*this));
    }

    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);
    /**
     * @brief 获取输入参数
     * @return
     */
//    virtual int handleInput();

//    virtual int handleOutput();


};

/// 吸盘参数-手动放料(释放吸盘)
class ManualPut : public ShortTask
{
public:
    ManualPut():ShortTask("ManualPut"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ManualPut>(new ManualPut(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

//    virtual int handleInput();

    //virtual int handleOutput();

};

/// 箱体参数-长L1
class SetBoxL1 : public ShortTask
{
public:
    SetBoxL1():ShortTask("SetBoxL1"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetBoxL1>(new SetBoxL1(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _value;
    int _type = 1;

};

/// 箱体参数-长L2
class SetBoxL2 : public ShortTask
{
public:
    SetBoxL2():ShortTask("SetBoxL2"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetBoxL2>(new SetBoxL2(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    int _value;
    int _type = 1;
};

/// 箱体参数-高H
class SetBoxH : public ShortTask
{
public:
    SetBoxH():ShortTask("SetBoxH"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetBoxH>(new SetBoxH(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    int _value;
    int _type = 1;
};

/// 箱体参数-质量
class SetBoxW : public ShortTask
{
public:
    SetBoxW():ShortTask("SetBoxW"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetBoxW>(new SetBoxW(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    double _value;
    int _type = 1;
};

/// 箱体参数-正面(标签方向)
class SetBoxDirection : public ShortTask
{
public:
    SetBoxDirection():ShortTask("SetBoxDirection"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetBoxDirection>(new SetBoxDirection(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    int _value;
    int _type = 1;
};

/// 获取垛型配置
class GetPallectConfig : public ShortTask
{
public:
    GetPallectConfig():ShortTask("GetPallectConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetPallectConfig>(new GetPallectConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    s::common::PropertyMap::Ptr _params;
    int _type = 1;

};

/// 设置垛型配置
class SetPalletConfig : public ShortTask
{
public:
    SetPalletConfig():ShortTask("SetPallectConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetPalletConfig>(new SetPalletConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _type = 0;
    s::common::PropertyMap::Ptr _params;

};

/// 获取当前垛板配置
class GetCurrentStackConfig : public ShortTask
{
public:
    GetCurrentStackConfig():ShortTask("GetCurrentStackConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetCurrentStackConfig>(new GetCurrentStackConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    bool _isEanble_l = false;
    bool _isEnable_r = false;

};

/// 左/右垛配置-设置是否启用
class SetStackEnable : public ShortTask
{
public:
    SetStackEnable():ShortTask("SetStackEnable"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetStackEnable>(new SetStackEnable(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    bool _isEanble = false;
    int _type = 1;

};

/// 获取升降台配置
class GetLiftingConfig : public ShortTask
{
public:
    GetLiftingConfig():ShortTask("GetLiftingConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetLiftingConfig>(new GetLiftingConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    bool _connectStatus = false;
    bool _use = false;
    int  _minHeight;
    int  _maxHeight;
    int  _currentHeight;

};

/// 过度点示教-记录当前点
class SaveCurrentOverPoint : public ShortTask
{
public:
    SaveCurrentOverPoint():ShortTask("SaveCurrentOverPoint"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SaveCurrentOverPoint>(new SaveCurrentOverPoint(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    s::common::Pose3D _tcpPose;
    s::common::Pose3D _jointPose;
    // 1:左码，2：右码，3:左取，4:右取
    RECORD_CURRENT_POINT _type  = LEFT_OVER_POINT;
    // 1，2，3
    int _index = 1;

};

/// 过度点示教-移动到此点
class MoveToOverPoint : public ShortTask
{
public:
    MoveToOverPoint():ShortTask("MoveToOverPoint"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveToOverPoint>(new MoveToOverPoint(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    // 1:左码，2：右码，3:左取，4:右取
    RECORD_CURRENT_POINT _type  = LEFT_OVER_POINT;
    // 1，2，3
    int _index = 1;

};

/// 手动调整升降台
class ManualMoveLifting : public ShortTask
{
public:
    ManualMoveLifting():ShortTask("ManualMoveLifting"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ManualMoveLifting>(new ManualMoveLifting(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _moveHeight;
    int _moveDirection;

};

/// 升降台使能
class EnableEaxis : public ShortTask
{
public:
    EnableEaxis():ShortTask("EnableEaxis"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<EnableEaxis>(new EnableEaxis(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    bool _enable = false;

};

/// 移动到目标位置
class MoveEaxisToPose : public ShortTask
{
public:
    MoveEaxisToPose():ShortTask("MoveEaxisToPose"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<MoveEaxisToPose>(new MoveEaxisToPose(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    std::vector<double> _pose;

};

/// 获取安全配置
class  GetSafeConfig : public ShortTask
{
public:
    GetSafeConfig():ShortTask("GetSafeConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetSafeConfig>(new GetSafeConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    std::string _safeType; // 安全传感器型号

};

/// 可达性检测-检测
class ReachabilityDetect : public ShortTask
{
public:
    ReachabilityDetect():ShortTask("ReachabilityDetect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ReachabilityDetect>(new ReachabilityDetect(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    std::vector<int> _leftResult;
    std::vector<int> _rightResult;
    bool _result = true; // 检测是否通过
};

/// 可达性检测-查看结果
class ReachabilityViewData : public ShortTask
{
public:
    ReachabilityViewData():ShortTask("ReachabilityViewData"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ReachabilityViewData>(new ReachabilityViewData(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    std::string _pallet = "";
    std::vector<BoxInfo> _result;
    int _layer = 0;
    int _d1 = 1000;
    int _d2 = 1000;
    int _top = 0;
    int _down = 0;
    int _left = 0;
    int _right = 0;
};

/// 重置密码
class ResetPassword : public ShortTask
{
public:
    ResetPassword():ShortTask("ResetPassword"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ResetPassword>(new ResetPassword(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    std::string _newPassword;
    // output
    bool        _result;

};

/// 启动按钮(初始化)
class InitPallectSystem : public ShortTask
{
public:
    InitPallectSystem():ShortTask("InitPallectSystem"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<InitPallectSystem>(new InitPallectSystem(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    // output
    bool        _result = false;

};

/// 手动清垛
class ManualClearPallect : public ShortTask
{
public:
    ManualClearPallect():ShortTask("ManualClearPallect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ManualClearPallect>(new ManualClearPallect(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    // input
    int _type; // 清除左垛(1)还是右垛(2)

};

/// 重置计数
class ResetPallectCount : public ShortTask
{
public:
    ResetPallectCount():ShortTask("ResetPallectCount"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ResetPallectCount>(new ResetPallectCount(*this));
    }

    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    // input
    int _type; // 重置左垛(1)还是重置右垛(2), (3)表示重置历史计数

};

/// 左/右垛开始
class StartPallectSystem : public ShortTask
{
public:
    StartPallectSystem():ShortTask("StartPallectSystem"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<StartPallectSystem>(new StartPallectSystem(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    inline void setTaskData(int type)
    {
        _type = type;
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    // input
    int  _type;
    // output
    bool _result;

};

/// 停止
class StopPallect : public ShortTask
{
public:
    StopPallect():ShortTask("StopPallect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<StopPallect>(new StopPallect(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 暂停
class PausePallect : public ShortTask
{
public:
    PausePallect():ShortTask("PausePallect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<PausePallect>(new PausePallect(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 继续/忽略并继续
class ContinuePallect : public ShortTask
{
public:
    ContinuePallect():ShortTask("ContinuePallect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ContinuePallect>(new ContinuePallect(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    int _type; // 1表示继续， 2表示忽略并继续

};

/// 故障信息查看
class ViewErrorInfos : public ShortTask
{
public:
    ViewErrorInfos():ShortTask("ViewErrorInfos"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ViewErrorInfos>(new ViewErrorInfos(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    std::vector<std::string> _errorInfos; // 错误信息列表

};

/// 机器人上电
class RestRobot : public ShortTask
{
public:
    RestRobot():ShortTask("RestRobot"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RestRobot>(new RestRobot(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 完成复位
class FinishReset : public ShortTask
{
public:
    FinishReset():ShortTask("FinishReset"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<FinishReset>(new FinishReset(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 整站复位
class ResetStation : public ShortTask
{
public:
    ResetStation():ShortTask("ResetStation"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ResetStation>(new ResetStation(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 关机
class Shutdown : public ShortTask
{
public:
    Shutdown():ShortTask("Shutdown"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<Shutdown>(new Shutdown(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();

};

/// 过度点设置
class SetWayPoint : public ShortTask
{
public:
    SetWayPoint():ShortTask("SetWayPoint"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetWayPoint>(new SetWayPoint(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    //   1:左码，2：右码，3:左取，4:右取
    RECORD_CURRENT_POINT _type = LEFT_OVER_POINT;
    //   1，2，3
    int  _index  = 1;
    bool _enable;
    bool _followLift;
};

/// 获取过渡点相关属性
class GetWayPoint : public ShortTask
{
public:
    GetWayPoint():ShortTask("GetWayPoint"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetWayPoint>(new GetWayPoint(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

private:
    s::common::PropertyMap::Ptr _wayPointParas  = nullptr; // 过渡点配置参数,用于前端显示
    s::common::PropertyMap::Ptr _pickWaitPoint  = nullptr; // 取料等待过渡点,用于前端显示

};

/// 高级设置
class SetConfig : public ShortTask
{
public:
    SetConfig():ShortTask("SetConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetConfig>(new SetConfig(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

    //virtual int handleOutput();

private:
    s::common::Pose3D _leftOffset; // 左工件坐标系偏置量
    s::common::Pose3D _rightOffset; // 右工件坐标系偏置量
};

/// 获取高级设置
class GetConfig : public ShortTask
{
public:
    GetConfig():ShortTask("GetConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetConfig>(new GetConfig(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    virtual int handleOutput();

};

/// 复位返回
class ExitRestore : public ShortTask
{
public:
    ExitRestore():ShortTask("ExitRestore"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ExitRestore>(new ExitRestore(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    //virtual int handleInput();

    //virtual int handleOutput();
};

// 自动排垛形
class AutoStackTask : public ShortTask
{
public:
    AutoStackTask() : ShortTask("AutoStack"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<AutoStackTask>(new AutoStackTask(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    virtual void run(void *arg);
    virtual int handleInput();
    virtual int handleOutput();

private:
    AutoStack _stackParams;

    std::vector<BoxInfo> _boxInfoA;  // A垛型结果
    std::vector<BoxInfo> _boxInfoB;  // B垛型结果
    bool _result;               // 自动排垛结果
    int _layerMax;              // 可达性检测后最大层数
    int _boxSum;                // 箱子总数
    int _type;
};

// 自动排垛形
class GetAutoStrackConfigTask : public ShortTask
{
public:
    GetAutoStrackConfigTask() : ShortTask("GetAutoStrackConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetAutoStrackConfigTask>(new GetAutoStrackConfigTask(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    virtual void run(void *arg);
    virtual int handleOutput();

private:
    AutoStack _stackParams;
};

// 获取根目录
class GetRootPath : public ShortTask
{
public:
    GetRootPath():ShortTask("GetRootPath"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetRootPath>(new GetRootPath(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "GetRootPath";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    std::string _root_path;
};

// 是否使用升降柱
class UseLiftingColumn : public ShortTask
{
public:
    UseLiftingColumn():ShortTask("UseLiftingColumn"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<UseLiftingColumn>(new UseLiftingColumn(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "UseLiftingColumn";
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    bool _use;
};

// 设置语言类型
class ChangeLanguage : public ShortTask
{
public:
    ChangeLanguage():ShortTask("ChangeLanguage"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ChangeLanguage>(new ChangeLanguage(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "ChangeLanguage";
    }

    virtual void run(void* arg);

    virtual int handleInput();

private:
    std::string _lang;
};

// 设置吸盘使能信号
class SetSuckerEnabled : public ShortTask
{
public:
    SetSuckerEnabled();

    std::shared_ptr<Task>copy();

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();

    virtual void run(void* arg);

    virtual int handleInput();

private:
    std::vector<bool> _enable;
};

// 获取吸盘使能信号
class GetSuckerEnabled : public ShortTask
{
public:
    GetSuckerEnabled():ShortTask("GetSuckerEnabled"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetSuckerEnabled>(new GetSuckerEnabled(*this));
    }

    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        return "GetSuckerEnabled";
    }

    virtual void run(void* arg);

    virtual int handleOutput();

private:
    std::vector<bool> _enable;
};

/// 远程开始
class RemoteStartPallect : public ShortTask
{
public:
    RemoteStartPallect():ShortTask("RemoteStartPallect"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RemoteStartPallect>(new RemoteStartPallect(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        std::string msg = "RemoteStartPallect:type:" + std::to_string(this->_type);
        return msg;
    }
    /**
     * @brief 设置启动是左垛还是右垛
     * @param type 1: 左垛, 2: 右垛
     */
    inline void setTaskData(int type)
    {
        _type = type;
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    int  _type;
    // output
    bool _result;

};

/// 设置是否远程控制
class RemoteControlTask : public ShortTask
{
public:
    RemoteControlTask():ShortTask("RemoteControl"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RemoteControlTask>(new RemoteControlTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        std::string msg = "RemoteControlTask:enable:" + std::to_string(this->_enable);
        return msg;
    }
    /**
     * @brief 设置是否远程控制
     * @param type 是否远程控制
     */
    inline void setTaskData(bool enable)
    {
        _enable = enable;
    }

    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    bool  _enable;

};

// 获取取料等待点的信息
class GetPickWaitPoints : public ShortTask
{
public:
    GetPickWaitPoints():ShortTask("GetPickWaitPoints"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetPickWaitPoints>(new GetPickWaitPoints(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        std::string msg = "GetPickWaitPoints";
        return msg;
    }
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    std::vector<double> leftTCP;               // 左取料等待点 TCP    单线用左
    std::vector<double> leftJoints;            // 左取料等待点 关节
    std::vector<double> rightTCP;              // 右取料等待点 TCP
    std::vector<double> rightJoints;           // 右取料等待点 关节

};

// 设置托盘大小
class SelectPalletSize : public ShortTask
{
public:
    SelectPalletSize():ShortTask("SelectPalletSize"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SelectPalletSize>(new SelectPalletSize(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    int _type = 1;         // 1:left,  2:right
    int _index = 1;        // 选项索引，0：1.2    1：1.1    2：1.0   3：自定义
    int _xLen = 1000;      // X边
    int _yLen = 1000;      // Y边
};

class GetCustomPalletSizeTask : public ShortTask
{
public:
    GetCustomPalletSizeTask():ShortTask("GetCustomPalletSize"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetCustomPalletSizeTask>(new GetCustomPalletSizeTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    int _xLenL = 1000;      // X边
    int _yLenL = 1000;      // Y边
    int _xLenR = 1000;      // X边
    int _yLenR = 1000;      // Y边
};

// 是否启用标签
class SetTagEnable : public ShortTask
{
public:
    SetTagEnable():ShortTask("SetTagEnable"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetTagEnable>(new SetTagEnable(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    int _type = 1;         // 1:left,  2:right
    bool _value = true;    // true: 启用, false: 不启用
};

// 双线产品相同
class SetProductType : public ShortTask
{
public:
    SetProductType():ShortTask("SetProductType"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetProductType>(new SetProductType(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    bool _value = true;    // true: 启用, false: 不启用
};

// 获取取料点信息
class GetPickPoints : public ShortTask
{
public:
    GetPickPoints():ShortTask("GetPickPoints"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetPickPoints>(new GetPickPoints(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        std::string msg = "GetPickPoints";
        return msg;
    }
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    std::vector<double> _leftTCP;               // 左取料点 TCP    单线用左
    std::vector<double> _leftJoints;            // 左取料点 关节
    std::vector<double> _rightTCP;              // 右取料点 TCP
    std::vector<double> _rightJoints;           // 右取料点 关节
};

// 获取取料点信息
class GetBoxConfig : public ShortTask
{
public:
    GetBoxConfig():ShortTask("GetBoxConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetBoxConfig>(new GetBoxConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe() {
        std::string msg = "GetBoxConfig";
        return msg;
    }
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    BoxConfig _leftBoxConfig;  // 左侧箱子信息
    BoxConfig _rightBoxConfig; // 右侧箱子信息
    bool _productType = true;  // 左右箱子相同
};

// 设置自动升降高度
class SetAutoLiftHeight : public ShortTask
{
public:
    SetAutoLiftHeight():ShortTask("SetAutoLiftHeight"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetAutoLiftHeight>(new SetAutoLiftHeight(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    int _value = 500;    // 自动升降高度
};

// 设置启动配置页的信息
class SetStationConfig : public ShortTask
{
public:
    SetStationConfig():ShortTask("SetStationConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetStationConfig>(new SetStationConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe(){return "SetStationConfig";}
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    InitConfig _config;    //
    SuckerInfo _sucker;    //
    std::vector<bool> _inputSignal;
    std::vector<bool> _outputSignal;
};

// 设置启动配置页的信息
class GetStationConfig : public ShortTask
{
public:
    GetStationConfig():ShortTask("GetStationConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetStationConfig>(new GetStationConfig(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe(){return "GetStationConfig";}
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    // output
    InitConfig _config;    //
    SuckerInfo _sucker;    //
    std::string _projectName = "";
    std::string _lang = "zh";
    std::vector<bool> _inputSignal;
    std::vector<bool> _outputSignal;
};

// 设置启动配置页的信息
class GetGripperConfigTask : public ShortTask
{
public:
    GetGripperConfigTask():ShortTask("GetGripperConfig"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetGripperConfigTask>(new GetGripperConfigTask(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe(){return "GetGripperConfigTask";}
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

    virtual int handleInput();

private:
    SuckerInfo _sucker;
    int _index = 0;
};

// 设置托盘大小
class GetPalletSize : public ShortTask
{
public:
    GetPalletSize():ShortTask("GetPalletSize"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<GetPalletSize>(new GetPalletSize(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe(){return "GetPalletSize";}
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleOutput();

private:
    // output
    int _indexL = 1;        // 选项索引，0：1.2    1：1.1    2：1.0   3：自定义
    int _xLenL = 1000;      // X边
    int _yLenL = 1000;      // Y边
    int _indexR = 1;        // 选项索引，0：1.2    1：1.1    2：1.0   3：自定义
    int _xLenR = 1000;      // X边
    int _yLenR = 1000;      // Y边
};

// 设置自动升降高度
class SetScaleOutRatio : public ShortTask
{
public:
    SetScaleOutRatio():ShortTask("SetScaleOutRatio"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<SetScaleOutRatio>(new SetScaleOutRatio(*this));
    }
    /**
     * @brief task参数描述
     * @return
     */
    std::string getDescribe();
    /**
     * @brief task执行函数
     * @param arg
     */
    virtual void run(void* arg);

    virtual int handleInput();

private:
    // input
    int _ratio = 8;    // 放置偏移比例1--100
};

} // namespace sapp
