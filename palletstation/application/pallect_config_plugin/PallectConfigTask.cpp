#include "PallectConfigTask.h"
#include "PallectConfigPlugin.h"
#include <sys/stat.h>
#include "sapp/system/System.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include "Globalization.h"
#include <fstream>
#include <istream>
#include <iostream>
#include <regex>
#include <cstring>
#include <sys/wait.h>
#include <unistd.h>
#include "FileUtil.h"

#define MKDIR_MODEL (S_IRWXU | S_IRWXG | S_IRWXO)

using namespace s::common;
using namespace std;
namespace  sapp {

/// 重置工作站配置
void ResetSystemConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    // 删除用户配置文件 从模板文件复制一份
    plug->resetPallectStationConfig();
    this->setToEnd(StateTask::kStFinished);
}

/// 查看日志
void ViewLogData::run(void *arg) {
    ifstream read_file;
    int n = 0;
    string tmp;
    _path = System::getInstance()->getRootPath() + "/logs/" + _path;
    // 打开日志文件
    read_file.open(_path, ios::in); //ios::in 表示以只读的方式读取文件
    if (read_file.fail()) {
        Log::debug(USER_LOG, "[System]ViewLogData error, open file:{} failed", _path);
        this->setToEnd(StateTask::kStError);
        return;
    }
    else { 
        //文件存在
        std::vector<std::string> tempStr;
        while (getline(read_file, tmp)) {
            if(std::string::npos == tmp.find("debug")) {
                tempStr.push_back(tmp);
            }
        }
        std::reverse(tempStr.begin(), tempStr.end());
        while(n < tempStr.size()) {
            if(_start <= n) {
                _text.push_back(tempStr.at(n));
            }
            if(_start + _lines < n) {
                break;
            }
            n ++;
        }

//        while (getline(read_file, tmp)) {
//            if(_start <= n) {
//                if(std::string::npos == tmp.find("debug")) {
//                    _text.push_back(tmp);
//                }
//            }
//            if(_start + _lines < n) {
//                break;
//            }
//            n++;
//        }
    }
    read_file.close();
    this->setToEnd(StateTask::kStFinished);
}

// 查看日志
int ViewLogData::handleInput()
{
    _path  = this->getInputList()->get<string>("name");
    _start = this->getInputList()->get<int>("start");
    _lines = this->getInputList()->get<int>("lines");
    return 0;
}

int ViewLogData::handleOutput()
{
    this->getOutputList()->add("data","",_text);
    return 0;
}
// 获取日志文件大小
void GetLogSize::run(void *arg) {
    std::string path = System::getInstance()->getRootPath()+"/logs/"+_path;
    struct stat file;
    memset(&file, 0, sizeof(file));
    if(isSafeFileName(_path) && 0 == FileOperationPlugin::getFileDetail(path, file))
    {
        _size = file.st_size;
        _line_size = FileOperationPlugin::getFileLine(path);
    }
    else
    {
        _size = 0;
        _line_size = 0;
    }
    this->setToEnd(StateTask::kStFinished);
}

int GetLogSize::handleInput() {
    _path=this->getInputList()->get<string>("name");
    if(!isSafeFileName(_path))
        return -1;
    return 0;
}

int GetLogSize::handleOutput() {
    this->getOutputList()->add("lines","",_line_size);
    this->getOutputList()->add("size","",_size);
    return 0;
}

/// 导出日志
void ExportLogs::run(void *arg) {
    std::string file = System::getInstance()->getRootPath() + "/logs";
    // 判断文件是否存在
    if(0 != access(file.c_str(), F_OK)) {
        Log::error(USER_LOG, "{} {}", Globalization("[File]"), Globalization("Export logs failed"));
        return ;
    }
    // 先校验导出目标路径，避免路径穿越和 shell 注入
    if(_target.empty() || _target.find("..") != std::string::npos)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[File]"), Globalization("Export logs failed"));
        this->setToEnd(StateTask::kStError);
        return;
    }
    const std::string archive = _target + ".tar";
    pid_t pid = fork();
    if(pid == 0)
    {
        execlp("tar", "tar", "-czf", archive.c_str(), "-C", file.c_str(), ".", static_cast<char*>(nullptr));
        _exit(127);
    }
    int status = -1;
    if(pid < 0 || waitpid(pid, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[File]"), Globalization("Export logs failed"));
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

int ExportLogs::handleInput() {
     // 导出名称由用户导出时输入
    _target = this->getInputList()->get<std::string>("target");

    return 0;
}

/// 模式切换
void SwitchModel::run(void *arg) {
    Log::debug(USER_LOG, "[SwitchModel]psw:{}, model:{}", _psw, _model);
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    // 检查密码
    _result = plug->checkPassword(_psw);
    if(_result) {
        plug->switchModel(_model);
    }
    Log::info(USER_LOG, "[Task]SwitchModel model:{} end.", _model);
    this->setToEnd(StateTask::kStFinished);
}

int SwitchModel::handleInput() {
    _psw   = this->getInputList()->get<std::string>("password");
    _model = this->getInputList()->get<int>("model");
    return 0;
}

int SwitchModel::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 初始位置-记录当前点
void SaveCurrentStart::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    // 记录当前点 包括TCP和关节
    plug->saveCurrentRobotPose(_tcpPose, _jointPose, START_POINT);
    this->setToEnd(StateTask::kStFinished);
}

int SaveCurrentStart::handleOutput() {
    this->getOutputList()->add("tcpPose", "", _tcpPose);
    this->getOutputList()->add("jointPose", "", _jointPose);

    return 0;
}

/// 初始位置-移动到此点(一键回零)
void MoveToStart::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    // 移动到当前位置
    plug->moveToSpecific(START_POINT);
    this->setToEnd(StateTask::kStFinished);
}

/// 工站速度设置
void SetStationSpeed::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setRobotSpeed(_speed);
    this->setToEnd(StateTask::kStFinished);
}

int SetStationSpeed::handleInput() {
    _speed = this->getInputList()->get<int>("speed");
    return 0;
}

/// 停止移动机器人
void StopMove::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->stopRobot();
    this->setToEnd(StateTask::kStFinished);
}

/// 示教速度设置
void SetTeachSpeed::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setTeachSpeed(_speed);
    this->setToEnd(StateTask::kStFinished);
}

int SetTeachSpeed::handleInput() {
    _speed = this->getInputList()->get<int>("speed");
    return 0;
}

/// 示教类型设置
void SetTeachType::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setTeachType(_type);
    this->setToEnd(StateTask::kStFinished);
}

int SetTeachType::handleInput() {
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 示教关节角
void TeachJoint::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(4 == plug->jogJoint(_dir, _joint)) {
        _result = true;
    }
    else {
        _result = false;
    }
    this->setToEnd(StateTask::kStFinished);
}

int TeachJoint::handleInput() {
    _dir   = this->getInputList()->get<int>("dir");
    _joint = this->getInputList()->get<int>("joint");
    return 0;
}

int TeachJoint::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 示教末端tcp
void TeachTcp::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(4 == plug->jogTcp(_dir, _tcp)) {
        _result = true;
    }
    else {
        _result = false;
    }
    this->setToEnd(StateTask::kStFinished);
}

int TeachTcp::handleInput() {
    _dir = this->getInputList()->get<int>("dir");
    _tcp = this->getInputList()->get<int>("tcp");
    return 0;
}

int TeachTcp::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 按住调平
void MoveLeveling::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(0 != plug->moveLeveling()) {
        this->setToEnd(StateTask::kStError);
        return ;
    }
    this->setToEnd(StateTask::kStFinished);
}


/// 取料点位示教-记录当前取料等待点
void SaveCurrentWaitPick::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    // 保存当前机器人位姿
    plug->saveCurrentRobotPose(_tcpPose, _jointPose, PICK_WAIT_POINT, _type);
    this->setToEnd(StateTask::kStFinished);
}

int SaveCurrentWaitPick::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    return 0;
}

int SaveCurrentWaitPick::handleOutput() {
    this->getOutputList()->add("tcpPose", "", _tcpPose);
    this->getOutputList()->add("jointPose", "", _jointPose);

    return 0;
}

/// 取料点位示教-移动到当前取料等待点
void MoveToWaitPick::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->moveToSpecific(PICK_WAIT_POINT, _type);
    this->setToEnd(StateTask::kStFinished);
}

int MoveToWaitPick::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 取料点位示教-记录当前取料点
void SaveCurrentPick::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->saveCurrentRobotPose(_tcpPose, _jointPose, PICK_POINT, _type);
    this->setToEnd(StateTask::kStFinished);
}

int SaveCurrentPick::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    return 0;
}

// 取料点位示教-移动到当前取料点
void MoveToPick::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->moveToSpecific(PICK_POINT, _type);
    this->setToEnd(StateTask::kStFinished);
}

int MoveToPick::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    return 0;
}

int SaveCurrentPick::handleOutput() {
    this->getOutputList()->add("tcpPose", "", _tcpPose);
    this->getOutputList()->add("jointPose", "", _jointPose);

    return 0;
}

/// 取料点位示教-取料抬升高度
string SetPickHeight::getDescribe()
{
    std::string msg = "SetPickHeight:leftHeight:" + std::to_string(this->_leftHeight);
    msg += ",rightHeight:" + std::to_string(this->_rightHeight);
    return msg;
}

void SetPickHeight::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setWaitPickHeight(_leftHeight, _rightHeight);
    this->setToEnd(StateTask::kStFinished);
}

int SetPickHeight::handleInput() {
    _leftHeight = this->getInputList()->get<int>("heightLeft");
    _rightHeight = this->getInputList()->get<int>("heightRight");
    return 0;
}

/// 吸盘参数-取料延时
string SetWaitTime::getDescribe()
{
    std::string msg = "SetWaitTime:pickTime:" + std::to_string(this->_time);
    msg += ",releaseTime:" + std::to_string(this->_releaseTime);
    return msg;
}

void SetWaitTime::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setWaitTime(_time, _releaseTime);
    this->setToEnd(StateTask::kStFinished);
}

int SetWaitTime::handleInput() {
    _time = this->getInputList()->get<int>("pickWaitTime");
    _releaseTime = this->getInputList()->get<int>("releaseDelayTime");
    return 0;
}

/// 吸盘参数-手动取料
void ManualPick::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->manualSucker(SUCKER_ON);
    Log::debug(USER_LOG, "[Task]ManualPick end.");
    this->setToEnd(StateTask::kStFinished);
}

/// 吸盘参数-手动放料(释放吸盘)
void ManualPut::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->manualSucker(SUCKER_OFF);
    Log::debug(USER_LOG, "[Task]ManualPut end.");
    this->setToEnd(StateTask::kStFinished);
}

/// 箱体参数-长L1
void SetBoxL1::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_L1, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetBoxL1::handleInput() {
    _value = this->getInputList()->get<int>("value");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 箱体参数-长L2
void SetBoxL2::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_L2, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetBoxL2::handleInput() {
    _value = this->getInputList()->get<int>("value");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 箱体参数-高H
void SetBoxH::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_H, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetBoxH::handleInput() {
    _value = this->getInputList()->get<int>("value");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 箱体参数-质量
void SetBoxW::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_W, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetBoxW::handleInput() {
    _value = this->getInputList()->get<double>("value");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 箱体参数-正面(标签方向)
void SetBoxDirection::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_DIR, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetBoxDirection::handleInput() {
    _value = this->getInputList()->get<int>("value");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 获取垛型配置
void GetPallectConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    _params = plug->getPalletsConfig(_type);
    this->setToEnd(StateTask::kStFinished);
}

int GetPallectConfig::handleInput()
{
    std::string stackType = this->getInputList()->get<std::string>("palletType");
    if(stackType == "right")
        _type = 2;
    else
        _type = 1;
    return 0;
}

int GetPallectConfig::handleOutput() {
    if(_params) {
        this->getOutputList()->add("params", "", _params);
    }

    return 0;
}

/// 设置垛型配置
void SetPalletConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(plug->setPalletsConfig(_type, _params) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int SetPalletConfig::handleInput() {

    std::string palletType = "left";
    if(this->getInputList()->has("palletType"))
       palletType  = this->getInputList()->get<std::string>("palletType");

    if(palletType == "left")
        _type = 1;
    else
        _type = 2;
    _params = this->getInputList()->getPtr<s::common::PropertyMap>("params");
    return 0;
}

/// 获取当前垛板配置
void GetCurrentStackConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->getCurrentStackConfig(_isEanble_l, _isEnable_r);
    this->setToEnd(StateTask::kStFinished);
}

int GetCurrentStackConfig::handleOutput() {
    this->getOutputList()->add("leftEnable", "", _isEanble_l);
    this->getOutputList()->add("rightEnable", "", _isEnable_r);
    return 0;
}

/// 左/右垛配置-设置是否启用
void SetStackEnable::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setStackEnable(_type, _isEanble);
    this->setToEnd(StateTask::kStFinished);
}

int SetStackEnable::handleInput() {
    _isEanble = this->getInputList()->get<bool>("enable");
    _type = this->getInputList()->get<int>("type");
    return 0;
}

/// 获取升降台配置
void GetLiftingConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    int status = 0;
    plug->getEaxisConfig(_maxHeight, _minHeight, status, _currentHeight, _use);
    _connectStatus = status > 0;
    this->setToEnd(StateTask::kStFinished);
}

int GetLiftingConfig::handleOutput() {
    this->getOutputList()->add("connectStatus", "", _connectStatus);
    this->getOutputList()->add("minHeight", "", _minHeight);
    this->getOutputList()->add("maxHeight", "", _maxHeight);
    this->getOutputList()->add("currentHeight", "", _currentHeight);
    this->getOutputList()->add("enable", "", _use);
    return 0;
}

/// 过度点示教-记录当前点
void SaveCurrentOverPoint::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->saveCurrentRobotPose(_tcpPose, _jointPose, _type, _index);
    this->setToEnd(StateTask::kStFinished);
}

int SaveCurrentOverPoint::handleInput() {
    _type = static_cast<RECORD_CURRENT_POINT>(this->getInputList()->get<int>("type"));
    _index = this->getInputList()->get<int>("index");
    return 0;
}

int SaveCurrentOverPoint::handleOutput() {
    this->getOutputList()->add("tcpPose", "", _tcpPose);
    this->getOutputList()->add("jointPose", "", _jointPose);

    return 0;
}

/// 过度点示教-移动到此点
void MoveToOverPoint::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    if(!plug->moveToSpecific(_type, _index)) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

int MoveToOverPoint::handleInput() {
    _type = static_cast<RECORD_CURRENT_POINT>(this->getInputList()->get<int>("type"));
    _index = this->getInputList()->get<int>("index");
    return 0;
}

/// 手动调整升降台
void ManualMoveLifting::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(0 != plug->moveJogEaxis(_moveDirection)) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

int ManualMoveLifting::handleInput() {
    _moveHeight    = this->getInputList()->get<int>("moveHeight");
    _moveDirection = this->getInputList()->get<int>("moveDirection");
    return 0;
}

/// 升降台使能
void EnableEaxis::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->enableEaxis(_enable);
    this->setToEnd(StateTask::kStFinished);
}

int EnableEaxis::handleInput() {
    _enable = this->getInputList()->get<bool>("enable");
    return 0;
}

/// 将外部轴移动到目标位置
void MoveEaxisToPose::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(0 != plug->moveEaxis(_pose, DEF_MOVE_E_V)) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

int MoveEaxisToPose::handleInput() {
    _pose = this->getInputList()->get<std::vector<double> >("pose");
    return 0;
}

/// 获取安全配置
void GetSafeConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    int isused = 0;
    plug->getSaftyConfig(isused);
    if(1 == isused) {
        _safeType = "Enable";
    }
    else if(0 == isused) {
        _safeType = "Disable";
    }

    this->setToEnd(StateTask::kStFinished);
}

int GetSafeConfig::handleOutput() {
    this->getOutputList()->add("safeType", "", _safeType);

    return 0;
}

/// 可达性检测-检测
void ReachabilityDetect::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    vector<BoxInfo> boxAs, boxBs;
    _result = true;
    _leftResult.clear();
    _rightResult.clear();

    for (int i = 1; i <= 2; i++)
    {
        s::common::PropertyMap::Ptr pallectParas = plug->getPalletsConfig(i);
        if(!pallectParas)
        {
            _result = false;
            continue;
        }
        // A垛型箱体列表
        if(pallectParas->has("boxListA"))
            boxAs = pallectParas->get<std::vector<BoxInfo>>("boxListA");
        else
            Log::debug(USER_LOG, "[Pallet]runingThread There is no boxListA");

        // B垛型箱体列表
        if(pallectParas->has("boxListB"))
            boxBs = pallectParas->get<std::vector<BoxInfo>>("boxListB");
        else
            Log::debug(USER_LOG, "[Pallet]runingThread There is no boxListB");

        std::vector<int> layerTypes;
        if(pallectParas->has("layerTypes"))
            layerTypes = pallectParas->get<std::vector<int>>("layerTypes");
        else
            Log::error(USER_LOG, "{} {}",Globalization("[Pallet]"), Globalization("The parameters mismatch"));

        int layerNum = 0;
        if(pallectParas->has("layerNumber"))
            layerNum = pallectParas->get<int>("layerNumber");
        else
            Log::error(USER_LOG, "{} {}",Globalization("[Pallet]"), Globalization("The parameters mismatch"));

        if((boxAs.empty() && boxBs.empty()) || layerTypes.empty() || layerNum == 0)
        {
            this->setToEnd(StateTask::kStFinished);
            continue;
        }
        std::vector<std::string> uuidTemp;
        if(-1 == plug->reachabilityDetect(i, boxAs, boxBs, layerTypes, layerNum, uuidTemp, uuidTemp, uuidTemp, uuidTemp, 2))
        {
            _result = false;

            if(i == 1)
            {
                map<int, std::vector<BoxInfo>> leftResult;
                plug->getLeftReachCheckResult(leftResult);
                for (map<int, std::vector<BoxInfo>>::iterator it = leftResult.begin(); it != leftResult.end(); ++it) {
                    _leftResult.push_back(it->first);
                }
            }
            else
            {
                map<int, std::vector<BoxInfo>> rightResult;
                plug->getRightReachCheckResult(rightResult);
                for (map<int, std::vector<BoxInfo>>::iterator it = rightResult.begin(); it != rightResult.end(); ++it) {
                    _rightResult.push_back(it->first);
                }
            }
        }
    }

    this->setToEnd(StateTask::kStFinished);
}

int ReachabilityDetect::handleOutput() {

    this->getOutputList()->add("result", "", _result);
    this->getOutputList()->add("left", "", _leftResult);
    this->getOutputList()->add("right", "", _rightResult);
    return 0;
}

/// 可达性检测-查看结果
void ReachabilityViewData::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    map<int, std::vector<BoxInfo>> result;
    if(_pallet == "left")
    {
        _result = plug->viewReachResult(1, _layer);
        _d1 = g_user_station_info.leftAutoStackConfig.palletInfoA.d1;
        _d2 = g_user_station_info.leftAutoStackConfig.palletInfoA.d2;
        _top = g_user_station_info.leftAutoStackConfig.palletInfoA.top;
        _down = g_user_station_info.leftAutoStackConfig.palletInfoA.bottom;
        _left = g_user_station_info.leftAutoStackConfig.palletInfoA.left;
        _right = g_user_station_info.leftAutoStackConfig.palletInfoA.right;
    }
    else
    {
        _result = plug->viewReachResult(2, _layer);
        _d1 = g_user_station_info.rightAutoStackConfig.palletInfoA.d1;
        _d2 = g_user_station_info.rightAutoStackConfig.palletInfoA.d2;
        _top = g_user_station_info.rightAutoStackConfig.palletInfoA.top;
        _down = g_user_station_info.rightAutoStackConfig.palletInfoA.bottom;
        _left = g_user_station_info.rightAutoStackConfig.palletInfoA.left;
        _right = g_user_station_info.rightAutoStackConfig.palletInfoA.right;
    }

    this->setToEnd(StateTask::kStFinished);
}

int ReachabilityViewData::handleInput()
{
    _pallet = this->getInputList()->get<std::string>("pallet");
    _layer = this->getInputList()->get<int>("layer");
    return 0;
}

int ReachabilityViewData::handleOutput() {
    this->getOutputList()->add("boxList", "", _result);
    this->getOutputList()->add("d1", "", _d1);
    this->getOutputList()->add("d2", "", _d2);
    this->getOutputList()->add("top", "", _top);
    this->getOutputList()->add("down", "", _down);
    this->getOutputList()->add("left", "", _left);
    this->getOutputList()->add("right", "", _right);
    return 0;
}

/// 重置密码
void ResetPassword::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->resetPassword(_newPassword);
    Log::info(USER_LOG, "[Task]ResetPassword:{} end.", _newPassword);
    this->setToEnd(StateTask::kStFinished);
}

int ResetPassword::handleInput() {
    _newPassword = this->getInputList()->get<std::string>("newPassword");

    return 0;
}

int ResetPassword::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 启动按钮(初始化)
void InitPallectSystem::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    // 初始化
    if(0 != plug->init()) {
        _result = false;
        Log::info(USER_LOG, "[Task]码垛工作站初始化结果: {}", _result);
        this->setToEnd(StateTask::kStError);
        return ;
    }
    else {
        _result = true;
    }
    Log::info(USER_LOG, "[Task]码垛工作站初始化结果: {}", _result);
    this->setToEnd(StateTask::kStFinished);
}


int InitPallectSystem::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 手动清垛
void ManualClearPallect::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    /// TODO
    plug->manualClearPallet(_type);
    this->setToEnd(StateTask::kStFinished);
}

int ManualClearPallect::handleInput() {
    _type = this->getInputList()->get<int>("type");

    return 0;
}

/// 重置计数
void ResetPallectCount::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->resetPalletCount(_type);
    this->setToEnd(StateTask::kStFinished);
}

int ResetPallectCount::handleInput() {
    _type = this->getInputList()->get<int>("type");

    return 0;
}

/// 左/右垛开始
void StartPallectSystem::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    _result = (plug->startPallet(_type) == 0);
    this->setToEnd(_result ? StateTask::kStFinished : StateTask::kStError);
}

int StartPallectSystem::handleInput() {
    _type = this->getInputList()->get<int>("type");

    return 0;
}

int StartPallectSystem::handleOutput() {
    this->getOutputList()->add("result", "", _result);

    return 0;
}

/// 停止
void StopPallect::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    /// TODO
    plug->stopPallet();
    this->setToEnd(StateTask::kStFinished);
}

/// 暂停
void PausePallect::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    /// TODO
    plug->pausePallet();
    this->setToEnd(StateTask::kStFinished);
}

/// 继续/忽略并继续
void ContinuePallect::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    /// TODO
    if(1 == _type) {
        plug->continuePallet();
    }
    else if(2 == _type) {
        plug->ignorContinuePallet();
    }
    this->setToEnd(StateTask::kStFinished);
}

int ContinuePallect::handleInput() {
    _type = this->getInputList()->get<int>("type");

    return 0;
}

/// 故障信息查看
void ViewErrorInfos::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    _errorInfos = System::getInstance()->errorLogList;
    Log::info(USER_LOG, "[Task]ViewErrorInfos end.");
    this->setToEnd(StateTask::kStFinished);
}

int ViewErrorInfos::handleOutput() {
    this->getOutputList()->add("errorInfos", "", _errorInfos);

    return 0;
}

/// 机器人上电,重新上电，此过程不检查机器人状态
void RestRobot::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->rePowerRobot();
    this->setToEnd(StateTask::kStFinished);
}

/// 完成复位
void FinishReset::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->finishReset();
    this->setToEnd(StateTask::kStFinished);
}

/// 开启/关闭示教器
void TeachEnable::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setTeachEnable(_enable);
    this->setToEnd(StateTask::kStFinished);
}

int TeachEnable::handleInput() {
    _enable = this->getInputList()->get<bool>("enable");

    return 0;
}

/// 整站复位
void ResetStation::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->resetStation();
    this->setToEnd(StateTask::kStFinished);
}

/// 关机
void Shutdown::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    if(!plug->shutDown()) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

/// 过度点设置
void SetWayPoint::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    // 设置过渡点位姿
    plug->setWayPoint(_type, _index, _enable, _followLift);
    this->setToEnd(StateTask::kStFinished);
}

int SetWayPoint::handleInput() {
    _type     = static_cast<RECORD_CURRENT_POINT>(this->getInputList()->get<int>("type"));
    _index    = this->getInputList()->get<int>("index");
    _enable    = this->getInputList()->get<bool>("enable");
    _followLift = this->getInputList()->get<bool>("followLift");
    return 0;
}

/// 获取过渡点相关属性
void GetWayPoint::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    _wayPointParas = plug->getWayPoint();
    _pickWaitPoint = plug->getPickWaitPoint();
    if(nullptr == _wayPointParas || _pickWaitPoint == nullptr) {
        Log::error(USER_LOG, "{} {}",Globalization("[Pallet]"), Globalization("The transition point is empty"));
        this->setToEnd(StateTask::kStError);
        return;
    }
    this->setToEnd(StateTask::kStFinished);
}

int GetWayPoint::handleOutput() {
    this->getOutputList()->add("wayPointConfig", "", _wayPointParas);
    this->getOutputList()->add("pickWayPointConfig", "", _pickWaitPoint);
    return 0;
}

/// 高级设置
void SetConfig::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setConfig(_leftOffset, _rightOffset);
    this->setToEnd(StateTask::kStFinished);
}

int SetConfig::handleInput() {
    _leftOffset = this->getInputList()->get<s::common::Pose3D>("leftOffset");
    _rightOffset = this->getInputList()->get<s::common::Pose3D>("rightOffset");
    return 0;
}

/// 获取高级设置
void GetConfig::run(void *arg) {
    this->setToEnd(StateTask::kStFinished);
}

int GetConfig::handleOutput() {
    UserStationInfo tmpInfo;
    tmpInfo = g_user_station_info;
    tmpInfo.scaleOutRatio = tmpInfo.scaleOutRatio * 100;
    this->getOutputList()->add("station_info", "", tmpInfo);
    return 0;
}

/// 复位返回
void ExitRestore::run(void *arg) {
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->exitRestore();
    this->setToEnd(StateTask::kStFinished);
}

string AutoStackTask::getDescribe()
{
    fmt::memory_buffer des;
    fmt::format_to(des, "auto_strack: pack_type:{},alignment:{},positive_direction:{}",
                   std::to_string(_stackParams.packType), std::to_string(_stackParams.alignment), std::to_string(_stackParams.posDir));
    return fmt::to_string(des);
}
// 自动规划垛型
void AutoStackTask::run(void *arg)
{
    _layerMax = 0;
    _boxSum = 0;
    _result = false;
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    int d1 = 0, d2 = 0;
    BoxConfig boxConfig;
    if(_type == 1)
    {
        d1 = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][0];
        d2 = g_user_station_info.leftPalletSize[g_user_station_info.leftPalletIndex][1];
        plug->getBoxConfig(_type, boxConfig);
    }
    else
    {
        d1 = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][0];
        d2 = g_user_station_info.rightPalletSize[g_user_station_info.rightPalletIndex][1];
        plug->getBoxConfig(_type, boxConfig);
    }
    if(boxConfig.l1 <= 0 || boxConfig.l2 <= 0 || boxConfig.h <= 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Please modify the box parameters"));
        this->setToEnd(StateTask::kStError);
        return;
    }

    // A垛型配置参数
    _stackParams.palletInfoA.d1 = d1;
    _stackParams.palletInfoA.d2 = d2;
    _stackParams.palletInfoA.box_length = boxConfig.l2;
    _stackParams.palletInfoA.box_width = boxConfig.l1;
    _stackParams.palletInfoA.box_height = boxConfig.h;
    _stackParams.palletInfoA.top = _stackParams.palletA.top;
    _stackParams.palletInfoA.bottom = _stackParams.palletA.down;
    _stackParams.palletInfoA.left = _stackParams.palletA.left;
    _stackParams.palletInfoA.right = _stackParams.palletA.right;

    // B垛型配置参数
    _stackParams.palletInfoB = _stackParams.palletInfoA;
    _stackParams.palletInfoB.top = _stackParams.palletB.top;
    _stackParams.palletInfoB.bottom = _stackParams.palletB.down;
    _stackParams.palletInfoB.left = _stackParams.palletB.left;
    _stackParams.palletInfoB.right = _stackParams.palletB.right;

    if(g_user_station_info.sameProduct)
    {
        _stackParams.palletInfoB = _stackParams.palletInfoA;
    }

    shared_ptr<StackGeneration> stack = make_shared<StackGeneration>();
    // 生成A垛型
    _boxInfoA.clear();
    // 生成B垛型
    _boxInfoB.clear();

    FinalBoxesAB all_result = stack->StackGenerationSolve(_stackParams.palletInfoA,_stackParams.palletInfoB, _stackParams.packType, _stackParams.alignment, _stackParams.posDir, boxConfig.dir,_stackParams.gapA, _stackParams.gapB, _stackParams.ab_edage_alignment);
    _boxInfoA = all_result.boxes_A;
    _boxInfoB = all_result.boxes_B;

    ///TODO: 从前端获取参数,在此选择A，B垛
    /// A,B / A->B / B->A /
    switch (_stackParams.selectedAB) {
        case 0:
            break;
        case 1:
            _boxInfoB.clear();
            _boxInfoB = _boxInfoA;
            break;
        case 2:
            _boxInfoA.clear();
            _boxInfoA = _boxInfoB;
            break;
    }

    vector<std::string> errorList;

    // 可达性检测
    vector<int> layerType; // 每一层的垛型(默认:ABABAB~~)
    int type = 1;
    const int boxHeight = _stackParams.palletInfoA.box_height;
    _layerMax = (boxHeight > 0) ? (2000 / boxHeight) : 0;  // 系统默认最大层数

    // 用户自定义高度
    if(_stackParams.maxHeight.mode != 0 && boxHeight > 0)
        _layerMax = _stackParams.maxHeight.height / boxHeight;
    if(_layerMax <= 0)
    {
        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The parameters mismatch"));
        this->setToEnd(StateTask::kStError);
        return;
    }

    for (int i = 0; i < _layerMax; ++i) {
        layerType.push_back(type);
        type = type != 1 ? 1 : 2;
    }

    int lengthA = d1 - _stackParams.palletA.top - _stackParams.palletA.down;
    int widthA = d2 - _stackParams.palletA.left - _stackParams.palletA.right;
    int lengthB = d1 - _stackParams.palletB.top - _stackParams.palletB.down;
    int widthB = d2 - _stackParams.palletB.left - _stackParams.palletB.right;
    if(g_user_station_info.sameProduct)
    {
        std::vector<std::string> uuidAL;
        std::vector<std::string> uuidAR;
        std::vector<std::string> uuidBL;
        std::vector<std::string> uuidBR;
        plug->sortBoxsUUID(0, _boxInfoA, _boxInfoB, lengthA, widthA, lengthB, widthB,
                           uuidAL, uuidAR, uuidBL, uuidBR);
        _result = plug->reachabilityDetect(0, _boxInfoA, _boxInfoB, layerType, _layerMax,
                                           uuidAR, uuidAL, uuidBR, uuidBL, 1) == 0;
    }
    else
    {
        std::vector<std::string> uuidAL;
        std::vector<std::string> uuidAR;
        std::vector<std::string> uuidBL;
        std::vector<std::string> uuidBR;
        plug->sortBoxsUUID(_type, _boxInfoA, _boxInfoB, lengthA, widthA, lengthB, widthB,
                           uuidAL, uuidAR, uuidBL, uuidBR);
        _result = plug->reachabilityDetect(_type, _boxInfoA, _boxInfoB, layerType, _layerMax,
                                           uuidAR, uuidAL, uuidBR, uuidBL, 1) == 0;
    }

    // 最大可达层数：根据当前检测方向读取对应结果，相同产品时取左右两侧最保守值
    std::map<int, std::vector<BoxInfo>> leftRlt;
    std::map<int, std::vector<BoxInfo>> rightRlt;
    plug->getLeftReachCheckResult(leftRlt);
    plug->getRightReachCheckResult(rightRlt);
    int failedLayer = 0;
    if(g_user_station_info.sameProduct)
    {
        if(!leftRlt.empty()) failedLayer = leftRlt.begin()->first;
        if(!rightRlt.empty() && (failedLayer == 0 || rightRlt.begin()->first < failedLayer))
            failedLayer = rightRlt.begin()->first;
    }
    else if(_type == 1 && !leftRlt.empty())
        failedLayer = leftRlt.begin()->first;
    else if(_type == 2 && !rightRlt.empty())
        failedLayer = rightRlt.begin()->first;
    if(failedLayer > 0)
        _layerMax = failedLayer - 1;
    else if(!_result)
        _layerMax = 0;

    if(_layerMax > 0)
        _boxSum = _layerMax / 2 * _boxInfoB.size() + (_layerMax - _layerMax / 2) * _boxInfoA.size();
    else
        _boxSum = 0;

    if(_type == 1)
        g_user_station_info.leftAutoStackConfig = _stackParams;
    else
        g_user_station_info.rightAutoStackConfig = _stackParams;
    plug->saveStationToFile();
    this->setToEnd(StateTask::kStFinished);
}

int AutoStackTask::handleInput()
{
    _stackParams.packType = (PackType)this->getInputList()->get<int>("pack_type");
    _stackParams.alignment = (Alignment)this->getInputList()->get<int>("alignment");
    _stackParams.posDir = (PositiveDirection)this->getInputList()->get<int>("positive_direction");
    _stackParams.gapA = this->getInputList()->get<int>("auto_gap");
    _stackParams.gapB = this->getInputList()->has("auto_gap_b")
                            ? this->getInputList()->get<int>("auto_gap_b")
                            : _stackParams.gapA;
    _stackParams.ab_edage_alignment = this->getInputList()->get<int>("is_align");
    _stackParams.selectedAB = this->getInputList()->get<int>("is_same_stack");
    s::common::PropertyMap pmap = this->getInputList()->get<s::common::PropertyMap>("max_height");
    _stackParams.maxHeight.mode = pmap.get<int>("mode");
    _stackParams.maxHeight.height = pmap.get<int>("height");

    pmap = this->getInputList()->get<s::common::PropertyMap>("pallet_A");
    _stackParams.palletA.top = pmap.get<int>("top");
    _stackParams.palletA.down = pmap.get<int>("down");
    _stackParams.palletA.left = pmap.get<int>("left");
    _stackParams.palletA.right = pmap.get<int>("right");
    pmap = this->getInputList()->get<s::common::PropertyMap>("pallet_B");
    _stackParams.palletB.top = pmap.get<int>("top");
    _stackParams.palletB.down = pmap.get<int>("down");
    _stackParams.palletB.left = pmap.get<int>("left");
    _stackParams.palletB.right = pmap.get<int>("right");

    string palletType = "left";
    if(this->getInputList()->has("pallet_type"))
       palletType = this->getInputList()->get<std::string>("pallet_type");

    if(palletType == "left")
        _type = 1;
    else
        _type = 2;

    return 0;
}

int AutoStackTask::handleOutput()
{
    s::common::PropertyMap pmap;
    pmap.add("layers", "", _layerMax);
    pmap.add("height", "", _layerMax * _stackParams.palletInfoA.box_height);
    pmap.add("box_num", "", _boxSum);
    pmap.add("boxListA", "", _boxInfoA);
    pmap.add("boxListB", "", _boxInfoB);
    this->getOutputList()->add("stack_result", "", pmap);
    return 0;
}
// 获取根目录
void GetRootPath::run(void *arg)
{
    _root_path = System::getInstance()->getRootPath();
    this->setToEnd(StateTask::kStFinished);
}

int GetRootPath::handleOutput()
{
    this->getOutputList()->add("path", "", _root_path);
    return 0;
}

void UseLiftingColumn::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->useEaxis(_use);
    this->setToEnd(StateTask::kStFinished);
}

int UseLiftingColumn::handleInput()
{
    _use = this->getInputList()->get<bool>("use");
    return 0;
}

void ChangeLanguage::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->getStationConfigPtr()->getStationProject().language = _lang;
    plug->getStationConfigPtr()->writeStationProject();
    this->setToEnd(StateTask::kStFinished);
}

int ChangeLanguage::handleInput()
{
    _lang = this->getInputList()->get<string>("lang");
    return 0;
}

SetSuckerEnabled::SetSuckerEnabled():ShortTask("SetSuckerEnabled"){}

std::shared_ptr<Task> SetSuckerEnabled::copy()
{
    return std::shared_ptr<SetSuckerEnabled>(new SetSuckerEnabled(*this));
}

string SetSuckerEnabled::getDescribe() {
    return "SetSuckerEnabled";
}

void SetSuckerEnabled::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->setSuckerEnabled(_enable);
    this->setToEnd(StateTask::kStFinished);
}

int SetSuckerEnabled::handleInput()
{
    _enable = this->getInputList()->get<std::vector<bool> >("enabled");
    return 0;
}

void GetSuckerEnabled::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->getSuckerEnabled(_enable);
    this->setToEnd(StateTask::kStFinished);
}

int GetSuckerEnabled::handleOutput()
{
    this->getOutputList()->add("enabled", "", _enable);
    return 0;
}


void RemoteStartPallect::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    if (plug->remoteStartPallet(_type) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int RemoteStartPallect::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    return 0;
}

void RemoteControlTask::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->setRemoteControl(_enable);
    this->setToEnd(StateTask::kStFinished);
}

int RemoteControlTask::handleInput()
{
    _enable = this->getInputList()->get<bool>("enable");
    return 0;
}

void GetPickWaitPoints::run(void *arg)
{
    this->setToEnd(StateTask::kStFinished);
}

int GetPickWaitPoints::handleOutput()
{
    this->getOutputList()->add("leftTCP", "", g_user_station_info.leftPickWaitTCP);
    this->getOutputList()->add("leftJoints", "", g_user_station_info.leftPickWaitJoint);
    this->getOutputList()->add("rightTCP", "", g_user_station_info.rightPickWaitTCP);
    this->getOutputList()->add("rightJoints", "", g_user_station_info.rightPickWaitJoint);
    return 0;
}

string SelectPalletSize::getDescribe()
{
    std::string msg = "SelectPalletSize:type:" + std::to_string(this->_type);
    msg += ",index:" + std::to_string(this->_index);
    msg += ",xLen:" + std::to_string(this->_xLen);
    msg += ",yLen:" + std::to_string(this->_yLen);
    return msg;
}

void SelectPalletSize::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->setPalletSize(_type, _index, _xLen, _yLen);
    this->setToEnd(StateTask::kStFinished);
}

int SelectPalletSize::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    _index = this->getInputList()->get<int>("index");
    _xLen = this->getInputList()->get<int>("xLen");
    _yLen = this->getInputList()->get<int>("yLen");
    return 0;
}

string SetTagEnable::getDescribe()
{
    std::string msg = "TagEnable:type:" + std::to_string(this->_type);
    msg += ",index:" + std::to_string(this->_value);
    return msg;
}

void SetTagEnable::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setBoxConfig(_type, BOX_TAG, _value);
    this->setToEnd(StateTask::kStFinished);
}

int SetTagEnable::handleInput()
{
    _type = this->getInputList()->get<int>("type");
    _value = this->getInputList()->get<bool>("value");
    return 0;
}

string SetProductType::getDescribe()
{
    std::string msg = "SetProductType:value:" + std::to_string(this->_value);
    return msg;
}

void SetProductType::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->setProductType(_value);
    this->setToEnd(StateTask::kStFinished);
}

int SetProductType::handleInput()
{
    _value = this->getInputList()->get<bool>("value");
    return 0;
}

void GetPickPoints::run(void *arg)
{
    _leftTCP = g_user_station_info.leftPickTCP;
    _leftJoints = g_user_station_info.leftPickJoint;
    _rightTCP = g_user_station_info.rightPickTCP;
    _rightJoints = g_user_station_info.rightPickJoint;
    this->setToEnd(StateTask::kStFinished);
}

int GetPickPoints::handleOutput()
{
    this->getOutputList()->add("leftTCP", "", _leftTCP);
    this->getOutputList()->add("leftJoints", "", _leftJoints);
    this->getOutputList()->add("rightTCP", "", _rightTCP);
    this->getOutputList()->add("rightJoints", "", _rightJoints);
    return 0;
}

void GetBoxConfig::run(void *arg)
{
    _leftBoxConfig = g_user_station_info.leftBoxConfig;
    _rightBoxConfig = g_user_station_info.rightBoxConfig;
    _productType = g_user_station_info.sameProduct;
    this->setToEnd(StateTask::kStFinished);
}

int GetBoxConfig::handleOutput()
{
    this->getOutputList()->add("left", "", _leftBoxConfig);
    this->getOutputList()->add("right", "", _rightBoxConfig);
    this->getOutputList()->add("isSameProduct", "", _productType);
    return 0;
}

string SetAutoLiftHeight::getDescribe()
{
    std::string msg = "SetAutoLiftHeight:value:" + std::to_string(this->_value);
    return msg;
}

void SetAutoLiftHeight::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }
    plug->setEAxisAutoHeight(_value);
    this->setToEnd(StateTask::kStFinished);
}

int SetAutoLiftHeight::handleInput()
{
    _value = this->getInputList()->get<int>("height");
    return 0;
}

void SetStationConfig::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->getStationConfigPtr()->getStationInitConfig().clearPalletSignal = _config.clearPalletSignal;
    plug->getStationConfigPtr()->getStationInitConfig().stackAlternate = _config.stackAlternate;
    plug->getStationConfigPtr()->getStationInitConfig().liftingColumn = _config.liftingColumn;
    plug->getStationConfigPtr()->getStationInitConfig().safetySensor = _config.safetySensor;
    plug->getStationConfigPtr()->getStationInitConfig().doubleLine = _config.doubleLine;
    plug->getStationConfigPtr()->getStationInitConfig().rzOffset = _config.rzOffset;
    plug->getStationConfigPtr()->getStationInitConfig().speedOpt = _config.speedOpt;
    plug->getStationConfigPtr()->getStationInitConfig().gripper = _config.gripper;
    plug->getStationConfigPtr()->getStationInitConfig().tips = _config.tips;
    plug->getStationConfigPtr()->writeStationConfig();

    g_sucker_info.autoCalGripperPart = _sucker.autoCalGripperPart;
    g_sucker_info.tcpOffset = _sucker.tcpOffset;
    g_sucker_info.xRange = _sucker.xRange;
    g_sucker_info.yRange = _sucker.yRange;
    g_sucker_info.payLoad = _sucker.payLoad;
    g_sucker_info.outputSignal = _sucker.outputSignal;
    g_sucker_info.inputSignal = _sucker.inputSignal;
    plug->getStationConfigPtr()->writeGripperConfig();
    plug->load();
    plug->allocatePartitionIO();
    this->setToEnd(StateTask::kStFinished);
}

int SetStationConfig::handleInput()
{
    _config.liftingColumn = this->getInputList()->get<int>("liftingColumn");
    _config.safetySensor = this->getInputList()->get<int>("safetySensor");
    _config.clearPalletSignal = this->getInputList()->get<int>("clearPalletSignal");
    _config.gripper = this->getInputList()->get<int>("gripper");
    _config.speedOpt = this->getInputList()->get<bool>("speedOpt");
    _config.stackAlternate = this->getInputList()->get<bool>("stackAlternate");
    _config.tips = this->getInputList()->get<bool>("tips");
    _config.doubleLine = this->getInputList()->get<bool>("doubleLine");
    _config.rzOffset = this->getInputList()->get<double>("rzOffset");
    _sucker.autoCalGripperPart = this->getInputList()->get<bool>("autoCalGripperPart");
    _sucker.payLoad = this->getInputList()->get<vector<double> >("payLoad");
    _sucker.inputSignal = this->getInputList()->get<vector<bool> >("inputSignal");
    _sucker.outputSignal = this->getInputList()->get<vector<bool> >("outputSignal");
    _sucker.xRange = this->getInputList()->get<vector<int>>("xRange");
    _sucker.yRange = this->getInputList()->get<vector<int>>("yRange");
    vector<double> tmp = this->getInputList()->get<vector<double> >("tcpOffset");
    for (uint i = 0; i < tmp.size(); i++) {
        _sucker.tcpOffset[i] = tmp[i];
    }
    return 0;
}

void GetStationConfig::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    _config = plug->getStationConfigPtr()->getStationInitConfig();
    _sucker = g_sucker_info;
    _projectName = plug->getStationConfigPtr()->getStationProject().projectName;
    _lang = plug->getStationConfigPtr()->getStationProject().language;
    this->setToEnd(StateTask::kStFinished);
}

int GetStationConfig::handleOutput()
{
    this->getOutputList()->add("liftingColumn", "", _config.liftingColumn);
    this->getOutputList()->add("safetySensor", "", _config.safetySensor);
    this->getOutputList()->add("clearPalletSignal", "", _config.clearPalletSignal);
    this->getOutputList()->add("speedOpt", "", _config.speedOpt);
    this->getOutputList()->add("tips", "", _config.tips);
    this->getOutputList()->add("doubleLine", "", _config.doubleLine);
    this->getOutputList()->add("gripper", "", _config.gripper);
    this->getOutputList()->add("rzOffset", "", _config.rzOffset);
    this->getOutputList()->add("stackAlternate", "", _config.stackAlternate);

    this->getOutputList()->add("autoCalGripperPart", "", _sucker.autoCalGripperPart);
    this->getOutputList()->add("payLoad", "", _sucker.payLoad);
    this->getOutputList()->add("inputSignal", "", _sucker.inputSignal);
    this->getOutputList()->add("outputSignal", "", _sucker.outputSignal);
    this->getOutputList()->add("xRange", "", _sucker.xRange);
    this->getOutputList()->add("yRange", "", _sucker.yRange);
    this->getOutputList()->add("currentStation", "", _projectName);
    this->getOutputList()->add("language", "", _lang);
    vector<double> tcpTmp;
    for (uint i = 0; i < 6; i++) {
        tcpTmp.push_back(_sucker.tcpOffset[i]);
    }
    this->getOutputList()->add("tcpOffset", "", tcpTmp);
    return 0;
}

void GetPalletSize::run(void *arg)
{
    _indexL = g_user_station_info.leftPalletIndex;
    _xLenL = g_user_station_info.leftPalletSize[_indexL][0];
    _yLenL = g_user_station_info.leftPalletSize[_indexL][1];
    _indexR = g_user_station_info.rightPalletIndex;
    _xLenR = g_user_station_info.rightPalletSize[_indexR][0];
    _yLenR = g_user_station_info.rightPalletSize[_indexR][1];
    this->setToEnd(StateTask::kStFinished);
}

int GetPalletSize::handleOutput()
{
    this->getOutputList()->add("leftIndex", "", _indexL);
    this->getOutputList()->add("leftXLen", "", _xLenL);
    this->getOutputList()->add("leftYLen", "", _yLenL);
    this->getOutputList()->add("rightIndex", "", _indexR);
    this->getOutputList()->add("rightXLen", "", _xLenR);
    this->getOutputList()->add("rightYLen", "", _yLenR);
    return 0;
}

void GetGripperConfigTask::run(void *arg)
{
    shared_ptr<PallectConfigPlugin> plug = static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(plug == nullptr)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    if(plug->getStationConfigPtr()->readGripperConfig(_index, _sucker) == 0)
        this->setToEnd(StateTask::kStFinished);
    else
        this->setToEnd(StateTask::kStError);
}

int GetGripperConfigTask::handleOutput()
{
    this->getOutputList()->add("autoCalGripperPart", "", _sucker.autoCalGripperPart);
    this->getOutputList()->add("payLoad", "", _sucker.payLoad);
    this->getOutputList()->add("inputSignal", "", _sucker.inputSignal);
    this->getOutputList()->add("outputSignal", "", _sucker.outputSignal);
    this->getOutputList()->add("xRange", "", _sucker.xRange);
    this->getOutputList()->add("yRange", "", _sucker.yRange);
    vector<double> tcpTmp;
    for (uint i = 0; i < 6; i++) {
        tcpTmp.push_back(_sucker.tcpOffset[i]);
    }
    this->getOutputList()->add("tcpOffset", "", tcpTmp);
    return 0;
}

int GetGripperConfigTask::handleInput()
{
    _index = this->getInputList()->get<int>("index");
    return 0;
}

string GetAutoStrackConfigTask::getDescribe()
{
    std::string msg = "GetAutoStrackConfigTask";
    return msg;
}

void GetAutoStrackConfigTask::run(void *arg)
{
    _stackParams = g_user_station_info.leftAutoStackConfig;
    this->setToEnd(StateTask::kStFinished);
}

int GetAutoStrackConfigTask::handleOutput()
{
    this->getOutputList()->add("auto_gap", "", _stackParams.gapA);
    this->getOutputList()->add("is_align", "", (int)_stackParams.ab_edage_alignment);
    this->getOutputList()->add("is_same_stack", "", _stackParams.selectedAB);
    this->getOutputList()->add("pack_type", "", (int)_stackParams.packType);
    this->getOutputList()->add("alignment", "", (int)_stackParams.alignment);
    this->getOutputList()->add("positive_direction", "", (int)_stackParams.posDir);
    this->getOutputList()->add("mode", "", _stackParams.maxHeight.mode);
    this->getOutputList()->add("height", "", _stackParams.maxHeight.height);
    return 0;
}

string GetCustomPalletSizeTask::getDescribe()
{
    std::string msg = "GetCustomPalletSizeTask";
    return msg;
}

void GetCustomPalletSizeTask::run(void *arg)
{
    _xLenL = g_user_station_info.leftPalletSize[3][0];
    _yLenL = g_user_station_info.leftPalletSize[3][1];
    _xLenR = g_user_station_info.rightPalletSize[3][0];
    _yLenR = g_user_station_info.rightPalletSize[3][1];
    this->setToEnd(StateTask::kStFinished);
}

int GetCustomPalletSizeTask::handleOutput()
{
    this->getOutputList()->add("leftXLen", "", _xLenL);
    this->getOutputList()->add("leftYLen", "", _yLenL);
    this->getOutputList()->add("rightXLen", "", _xLenR);
    this->getOutputList()->add("rightYLen", "", _yLenR);
    return 0;
}

string SetScaleOutRatio::getDescribe()
{
    std::string msg = "SetScaleOutRatio:ratio:" + std::to_string(_ratio);
    return msg;
}

void SetScaleOutRatio::run(void *arg)
{
    if(_ratio < 0 || _ratio > 100)
    {
        this->setToEnd(StateTask::kStError);
        return;
    }

    g_user_station_info.scaleOutRatio = _ratio * 0.01;
    std::shared_ptr<PallectConfigPlugin> plug = std::static_pointer_cast<PallectConfigPlugin>(this->getPlugin());
    if(!plug) {
        this->setToEnd(StateTask::kStError);
        return;
    }

    plug->saveStationToFile();
    this->setToEnd(StateTask::kStFinished);
}

int SetScaleOutRatio::handleInput()
{
    _ratio = this->getInputList()->get<int>("ratio");
    return 0;
}

}
