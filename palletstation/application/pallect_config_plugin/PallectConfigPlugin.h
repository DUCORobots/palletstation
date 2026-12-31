#ifndef PALLECT_STATION_PLUGIN
#define PALLECT_STATION_PLUGIN

#include "RobotManager.h"
#include "common.h"
#include "fsm.hpp"
#include "plugin/Plugin.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/PropertyList.h"
#include "s/common/Core/PropertyMap.h"
#include "system/ValueType.h"
#include "WebServerMES.h"
#include "InitConfig.h"
#include "StackingState.h"
#include <atomic>
#include <memory>
#include <mutex>
#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include <string>
#include <thread>

namespace rc {
namespace compiler {

class rsi_media;
}
}    // namespace rc
class lua_State;
class lua_Debug;

typedef struct
{
    // 开始点
    bool isStopStart = false;
    // 取料过渡点1
    bool isTransitionPoint1 = false;
    // 取料过渡点2
    bool isTransitionPoint2 = false;
    // 取料等待点
    bool isPickWait  = false;
    // 取料信号
    bool isPickSignal = false;
    // 取料点
    bool isStopPick = false;
    // 取料抬升点
    bool isStopPickUp = false;
    // 过度点1
    bool isStopLiftOver1 = false;
    // 过度点2
    bool isStopLiftOver2 = false;
    // 过度点3
    bool isStopLiftOver3 = false;
    // 放置近进点（斜向）
    bool isStopPut1 = false;
    // 放置近进点（高度）
    bool isStopPut2 = false;
    // 放置点
    bool isStopPut = false;
    // 放置抬升点
    bool isStopPutUp = false;
    // 过度点1
    bool isStopLiftBack1 = false;
    // 过度点2
    bool isStopLiftBack2 = false;
    // 过度点3
    bool isStopLiftBack3 = false;
} ControlRuning;

namespace sapp {

class PallectConfigPlugin : public Plugin, public PallectListener
{
public:
    PallectConfigPlugin();
    PallectConfigPlugin(const std::string &name);
    ~PallectConfigPlugin();
    /**
     * @brief RPC连接 上电上使能
     * @return
     */
    virtual int init();
    virtual int load();
    virtual int unload();
    virtual int save();
    virtual int registerHandle();
    void onRobotStatute(std::vector<int8_t> robotStatus);
    void onRobotError(const std::string &errorStr);
    void onRobotIoStatus(const StatusInfo &io_status);
    void onRobotInputIoStatus(const INPUT_IO &io_status);
    void onEaxisInfo(double height, int status);
    void onRobotStatus(bool collstatus);

    // 保存工作站信息
    void saveStationToFile();
    // 保存垛型信息
    void savePalletToFile(int leftOrRight, s::common::PropertyMap::Ptr param);
    // 保存系统信息
    void saveSystemMapToFile();
    // 保存过渡点信息
    void saveWayPointToFile(const std::string &name, const WayPointInfo & wayPoint);

    /// 设置默认模式
    void setDefaultState();
    // 读取系统变量
    void loadSystemMap(std::shared_ptr<s::common::PropertyMap> pmap);
    // 检查默认配置文件夹是否存在
    void checkDefaultConfigDir();
    // 重置配置参数
    void resetPallectStationConfig();
    // 将rapidjson格式写入文件
    int writeJsonToFile(rapidjson::Document &jsonDoc, const std::string &path);
    // 从文件读取json到rapidjson类
    int readJsonFromFile(rapidjson::Document &dom, const std::string &path);
    // 初始化系统状态机
    int initSystemStatusMechanism();
    // 初始化左垛状态机
    int initLeftStatusMechanism();
    // 初始化右垛状态机
    int initRightStatusMechanism();
    // 设置左右垛为待机状态
    void setLeftRightToReady();
    // 初始化配置
    void initPalletParas();
    // 检查密码是否正确
    bool checkPassword(const std::string &psw);
    // 模式切换
    void switchModel(int model);
    // 硬件配置-工站型号
    void setWorkStationType(const std::string &type);
    // 硬件配置-生成默认工站信息
    void generalDefStationConfig(const std::string &type);
    // 记录当前点
    int saveCurrentRobotPose(s::common::Pose3D &tcpPose, s::common::Pose3D &jointPose, RECORD_CURRENT_POINT type, int index = 0);
    // 移动到此点(一键回零) 初始位置/当前取料等待点/过度点
    bool moveToSpecific(RECORD_CURRENT_POINT type, int index = 1);
    // 停止移动机器人
    int stopRobot();
    // 工站速度设置
    int setRobotSpeed(int speed);
    // 示教enable/disable
    int setTeachEnable(bool enable);
    // 示教速度设置
    int setTeachSpeed(int speed);
    // 示教类型设置
    int setTeachType(int type);
    // 示教关节角
    int jogJoint(int dir, int joint);
    // 示教末端tcp
    int jogTcp(int dir, int tcp);
    // 按住调平
    int moveLeveling();
    // 取料点位示教-取料抬升高度
    void setWaitPickHeight(int leftHeight, int rightHeight);
    // 吸盘参数-取料延时
    void setWaitTime(int pickWaitTime, int releaseDelayTime);
    // 吸盘参数-手动取料/手动放料(释放吸盘)
    int manualSucker(int io);
    /**
     * @brief 是否存在已经使能的吸盘的状态等于value
     * @param value 已经使能的吸盘的状态
     * @return false: 不存在   1: 存在
     */
    bool getSuckerState(int value);
    // 设置箱体参数
    void setBoxConfig(int pallet, BOX_CONFIG_TYPE type, double value);
    // 获取箱体参数
    void getBoxConfig(int type, BoxConfig& config);
    // 获取升降台信息
    void getEaxisConfig(int &maxh, int &minh, int &status, int &h, bool &use);
    // 升降台是否使能
    int enableEaxis(bool enable);
    // 是否使用升降柱
    void useEaxis(bool use);
    // 获取垛型配置
    s::common::PropertyMap::Ptr getPalletsConfig(int palletType);
    // 设置垛型配置
    int setPalletsConfig(int palletType, s::common::PropertyMap::Ptr params);
    // 获取当前垛板配置 左/右垛是否启用
    void getCurrentStackConfig(bool &enable_l, bool &enable_r);
    // 左/右垛配置-设置是否启用
    void setStackEnable(int type, bool enable);
    // 重置密码
    void resetPassword(const std::string &newPsw);
    // 升降台联动
    void setLiftingLinkage(bool enable, RECORD_CURRENT_POINT type);
    // 机器人重新上电
    void rePowerRobot();
    // 获取安全配置
    void getSaftyConfig(int &isEnable);

    /// 设置参数, 如果该参数存在则设置参数值为新值，不存在则添加
    template <typename T>
    void setConfigParas(const std::string &name, const T &value)
    {
        if(name.empty() || " " == name) { return; }
        if(nullptr == _palletsParas) { _palletsParas = std::make_shared<s::common::PropertyMap>(); }
        if(_palletsParas->has(name)) { _palletsParas->set(name, value); }
        else
        {
            _palletsParas->add(name, "", value);
        }
    }

    void clineFun(lua_State *l, lua_Debug *ar, rc::compiler::rsi_media *pm);
    // 定时清除观察者列表
    static void *cleanListenerMap(void *arg);

    // 外部轴jog
    int moveJogEaxis(int dir);
    // 移动外部轴到目标位置
    int moveEaxis(const std::vector<double> &pose, double e_v);
    // 设置过渡点属性
    void setWayPoint(RECORD_CURRENT_POINT type, int index, bool enable, bool followLift);
    // 获取过渡点属性
    s::common::PropertyMap::Ptr getWayPoint();
    // 获取取料等待过渡点属性
    s::common::PropertyMap::Ptr getPickWaitPoint();
    // 高级设置
    void setConfig(s::common::Pose3D left, s::common::Pose3D right);
    // 根据工站坐标与偏置重新计算左右工件坐标系
    void refreshWorkpieceFrames();
    // 复位返回
    void exitRestore();

    void sortBoxsUUID(int type, std::vector<BoxInfo>& boxAList, std::vector<BoxInfo>& boxBList, int lengthA, int widthA, int lengthB, int widthB,
                      std::vector<std::string>& uuidAL, std::vector<std::string>& uuidAR, std::vector<std::string>& uuidBL, std::vector<std::string>& uuidBR);
    // 使能激光传感器
    void enableSafetySensor(int index, int enable);
    // 初始化机器人的通用输出
    void initRobotOutput();

public:
    // 切换到故障状态
    void runningToError();
    /**
     * @brief 设置灯颜色和蜂鸣器
     * @param ctrMode      1:左 2:右 3: 所有
     * @param light        灯颜色
     * @param isFlashing   灯闪烁 false:不闪烁 true:闪烁
     * @param noise        蜂鸣器 false:响 true:不响
     * @return
     */
    int setLightColor(int ctrMode, LIGHT_COLOR light, bool isFlashing = false, bool noise = false);
    /**
     * @brief 可达性检测
     * @param type          0: 所有 1:左 2:右
     * @param boxAs         A垛型
     * @param boxBs         B垛型
     * @param layerTypes    垛型顺序
     * @param layerNum      层数
     * @param uuidAR        右垛A垛型的箱子序列号
     * @param uuidAL        左垛A垛型的箱子序列号
     * @param uuidBR        右垛B垛型的箱子序列号
     * @param uuidBL        左垛B垛型的箱子序列号
     * @param checkType     1: 自动排垛时检测(不保存文件) 2: 保存垛型时检测
     * @return
     */
    int reachabilityDetect(int type, const std::vector<BoxInfo> &boxAs, const std::vector<BoxInfo> &boxBs, const std::vector<int> &layerTypes, int layerNum,
                           std::vector<std::string> uuidAR, std::vector<std::string> uuidAL, std::vector<std::string> uuidBR, std::vector<std::string> uuidBL, int32_t checkType);
    // 查看可达性检测结果
    std::vector<BoxInfo> viewReachResult(int type, int layer);
    // 箱体排序
    int sortBoxs(int type, PropertyMap::Ptr& params);
    // 手动清垛
    int manualClearPallet(int type, bool persist = true);
    // 重置计数
    int resetPalletCount(int type);
    // 暂停
    void pausePallet();
    // 停止
    void stopPallet();
    // 继续
    void continuePallet();
    // 忽略并继续
    void ignorContinuePallet();
    // 左/右垛开始
    int startPallet(int palletType);
    // 完成复位
    int finishReset();
    // 运行线程
    void runingThread();
    // 整站复位
    void resetStation();
    // 停止并回收码垛运行线程
    void stopRunningThread();
    // 关机
    bool shutDown();
    // 设置是否重新初始化
    void setInitStatus(bool init);
    // 计算负载和和质心
    void calPayLoad(std::vector<double>& pay_load);
    // 设置工程名称
    void setProjectName(const std::string &name);
    // 读取初始化文件
    void readParamFile();
    // 设置吸盘使能
    void setSuckerEnabled(const std::vector<bool> &enable);
    // 获取吸盘使能信息
    void getSuckerEnabled(std::vector<bool> &enable);
    // 加载工程文件
    void loadProjectFiles();
    // 切换工程
    int switchProject(const std::string &projectName);
    // 远程开始码垛
    int remoteStartPallet(int type);
    // 是否启用远程控制
    int setRemoteControl(bool enable);
    // 判断是否满足远程启动的条件
    bool isReadyToRemoteStart(std::string &errmsg);
    // 吸盘整体真空状态
    bool suckersVacuumState();
    //
    std::shared_ptr<InitConfigParams> getStationConfigPtr(){return _station_config;}
    // 选择或者设置托盘大小
    void setPalletSize(int type, int index, int x, int y);
    // 双线产品是否相同
    void setProductType(bool same);
    // 自动升降高度
    void setEAxisAutoHeight(int height);
    /**
     * @brief 分配各个分区的IO
     */
    void allocatePartitionIO();
    /**
     * @brief getLeftReachCheckResult
     * @param rlt
     */
    void getLeftReachCheckResult(std::map<int, std::vector<BoxInfo>> &rlt);
    /**
     * @brief getRightReachCheckResult
     * @param rlt
     */
    void getRightReachCheckResult(std::map<int, std::vector<BoxInfo>> &rlt);
    /**
     * @brief 计算放置点 渐进点的位姿
     * @param type
     * @param boxAs
     * @param boxBs
     * @param layerTypes
     * @param layerNum
     * @param palletL
     * @param palletW
     * @return
     */
    int calPlacePos(int type, const std::vector<BoxInfo> &boxAs, const std::vector<BoxInfo> &boxBs, const std::vector<int> &layerTypes, int layerNum, int palletL, int palletW);
    /**
     * @brief 计算左右垛型箱子个数和层数
     * @return
     */
    int calStackBoxNum();
protected:
    s::common::Pose3D computePutNear(
        const s::common::Pose3D &lisPose,
        const s::common::Pose3D &lisNear,
        const s::common::Pose3D &dirPose,
        double                   boxHeight,
        int                      layer);
    s::common::Pose3D computePutOffset(const s::common::Pose3D &lisPose, const s::common::Pose3D &dirPose, double boxHeight, int layer);
    s::common::Pose3D computePutPose(const s::common::Pose3D &lisPose, const s::common::Pose3D &dirPose, double boxHeight, int layer);
    s::common::Pose3D computePutUp(const s::common::Pose3D &lisPose, const s::common::Pose3D &dirPose, double boxHeight, int layer);
    s::common::Pose3D computeDirPose();
    s::common::Pose2D calPutPoint(int startPoint,  int length, int width, int type);

private:
    std::shared_ptr<s::device::RobotManager> _robot_manager = nullptr;    // 机器人实例
    s::common::PropertyMap::Ptr _palletsParas  = nullptr;    // 垛型配置参数
    s::common::PropertyMap::Ptr _rightPalletsParas = nullptr;// 垛型配置参数
    std::vector<double>         _pay_load;                   // 机器人负载

    StationInfo       _station_info;            // 工站配置
    StationProject    _config_project;          // 语言类型和初始化工程名称
    InitConfig        _init_config;
    ControlRuning     _controlRun;
    LaserConfig       _laser_config;            // 激光雷达相关

    std::thread *                _runingThread    = nullptr;    // 码垛运动线程
    std::mutex                   _runing_mutex;                  // 保护运行线程创建与回收
    bool                         _deferSave       = false;      // 批量配置期间延迟落盘
    bool                         _configDirty     = false;      // 配置有变更待保存

    std::vector<std::string> _sortBoxUUID_A_l;    // 左垛A垛型排序后的结果列表
    std::vector<std::string> _sortBoxUUID_B_l;    // 左垛B垛型排序后的结果列表
    std::vector<std::string> _sortBoxUUID_A_r;    // 右垛A垛型排序后的结果列表
    std::vector<std::string> _sortBoxUUID_B_r;    // 右垛B垛型排序后的结果列表

    std::map<int, std::vector<BoxInfo>> _leftReachCheckResult;         // 可达性检测结果 层数，箱子列表
    std::map<int, std::vector<BoxInfo>> _rightReachCheckResult;         // 可达性检测结果 层数，箱子列表
    std::vector<int> _layerTypes;          // 当前垛型列表

    int     _boxHeight       = 0;
    int     _runNumber       = 0;          // 当前程序运行的序号
    int     _layer           = 1;          // 码垛时的当前层
    int     _box_index       = 0;          // 码垛时当前箱子在数组中的下标
    int     _count_box       = 0;          // 单垛当前玛到第几个箱子

    std::atomic<bool> _isStopRunning{false};      // 是否停止运行线程
    std::atomic<bool> _shouldRun{false};          // 是否满足运行条件
    bool    _isInitSuccessed = false;      // 是否初始化成功
    bool    _collStatus      = false;      // 机器人状态列表
    bool    _usedSafeCheck   = false;      // 是否使用安全入侵检测

    s::common::PropertyMap::Ptr _wayPointParas = nullptr;    // 过渡点配置参数,用于前端显示
    s::common::PropertyMap::Ptr _pickWaitPoint = nullptr;    // 取料等待过渡点,用于前端显示

    int _start_putModeLeft  = 0;    //左垛: 0-右上,1-左上,2-左下,3-右下
    int _start_putModeRight = 1;    //左垛: 0-右上,1-左上,2-左下,3-右下
    int _width   = 1000;            //垛板宽度
    int _height  = 1000;
    int _delta_x = 100;    // 箱子间被认定相邻的最大距离
    int _delta_y = 100;
    int _teachType;        // 示教类型
    bool _checkOutThread = true;
    bool _doubleLine = false;         // 双线
    int _leftCurLight = 0;          // 当前灯闪烁的功能输出索引
    int _rightCurLight = 0;         // 当前灯闪烁的功能输出索引
    bool _leftLightFlash = 0;          // 当前灯闪烁的功能输出索引
    bool _rightLightFlash = 0;         // 当前灯闪烁的功能输出索引

    std::shared_ptr<WebServerMES> _webServer;
    std::shared_ptr<InitConfigParams> _station_config; 
    std::shared_ptr<PalletInsManagement> _palletMgt = nullptr;
};

}    // namespace sapp

#endif
