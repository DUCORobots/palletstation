#ifndef COMMON_S_H
#define COMMON_S_H

#include "s/common/Core/Property.h"
#include "s/common/Math/Pose3D.h"

#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>

#define STATION_CONFIG "station_config"
#define DEF_STATION_CONFIG "def_station_config"
#define LEFT_WOBJ_NAME "left_pallet"
#define RIGHT_WOBJ_NAME "right_pallet"
#define DEFAULT_WOBJ_NAME "default"
#define DEFAULT_TOOL_NAME "pick_tool"
#define SUCKER_ON 1
#define SUCKER_OFF 0
#define DEF_PASSWORD "123"
#define DEF_ROBOT_IP "127.0.0.1"
#define DEF_ROBOT_PORT 7003
#define DEF_MOVE_E_V 800
#define PRECISION 1000000
#define LIGHT_SLEEP 100
#define NOT_ARRIVE_MAX 2
#define SAFETY_ON 0
#define SAFETY_OFF 1

namespace sapp {

enum SystemModel
{
    ConfigModel = 1,    // 配置
    RuningModel = 2     // 运行
};

enum SystemState
{
    INIT   = 0,    // 初始化（Init）
    REDY   = 1,    // 待机（Ready）
    ERROR  = 2,    // 故障（Error）
    Reset  = 3,    // 复位（Reset）
    Runing = 4,    // 运行中（Runing）
    Pause  = 5     // 暂停（Pause）
};

enum SignalState
{
    Full    = 0,    // 等待清垛
    Clear   = 1,    // 等待开始
    Running = 2,    // 码垛中
    Ready   = 3     // 待机
};

enum RECORD_CURRENT_POINT
{
    START_POINT            = 0,    // 初始位置-记录当前点
    LEFT_OVER_POINT        = 1,    // 放料过渡点
    RIGHT_OVER_POINT       = 2,    // 放料过渡点
    LEFT_PICK_OVER_POINT   = 3,    // 取料等待过渡点
    RIGHT_PICK_OVER_POINT  = 4,    // 取料等待过渡点
    PICK_POINT             = 5,    // 取料点
    PICK_WAIT_POINT        = 6,    // 取料等待点
};

enum BOX_CONFIG_TYPE
{
    BOX_L1  = 0,
    BOX_L2  = 1,
    BOX_H   = 2,
    BOX_W   = 3,
    BOX_DIR = 4,
    BOX_TAG = 5,
};

enum LIGHT_COLOR
{
    INIT_COLOR   = 0,
    RED_COLOR    = 1,
    YELLOW_COLOR = 2,
    BLUE_COLOR   = 3
};

/// 状态体现(IO状态中0表示低电平 1表示高电平)
typedef struct
{
    SystemState system_state_previous = INIT;     // 系统上一个状态
    SystemState system_state_current  = INIT;     // 系统当前状态
    SignalState left_state_previous   = Ready;    // 左垛上一个状态
    SignalState left_state_current    = Ready;    // 左垛当前状态
    SignalState right_state_previous  = Ready;    // 右垛上一个状态
    SignalState right_state_current   = Ready;    // 右垛当前状态
    int         io_sucker_out         = 0;        // IO状态-吸盘out
    int         io_pick_in            = 0;        // IO状态-取料信号(0/1)in  左
    int         io_pickRight_in       = 0;        // IO状态-取料信号(0/1)in  右
    int         io_safe1_in           = 0;        // IO状态-安全in1
    int         io_safe2_in           = 0;        // IO状态-安全in2
    int         io_l_arrive_in        = 0;        // IO状态-垛板到位in 左
    int         io_r_arrive_in        = 0;        // IO状态-垛板到位in 右
    int         io_l_full_out         = 0;        // IO状态-满垛out 左
    int         io_r_full_out         = 0;        // IO状态-满垛out 右
    int         io_l_clear_in         = 0;        // IO状态-清垛in 左
    int         io_r_clear_in         = 0;        // IO状态-清垛in 右
    int         io_light_1_out        = 0;        // IO状态-灯1 out
    int         io_light_2_out        = 0;        // IO状态-灯2 out
    int         io_light_3_out        = 0;        // IO状态-灯3 out
    int         enable_left           = 1;        // 左垛启用状态
    int         enable_right          = 1;        // 右垛启用状态
    bool        lifting_isLinkage     = false;    // 升降台是否联动
    bool        left_stack_has_box[2] = {true, true};  // 垛板上是否有箱子
    bool        right_stack_has_box[2] = {true, true}; // 垛板上是否有箱子
    std::vector<bool> io_inSuckerCheck = {false};      // 吸盘真空检测状态
} StatusInfo;

/// 7个实体按钮
typedef struct
{
    int inLeftStart = 0;       // 左垛启动
    int inLeftStartStatus = 0;
    int inRightStart = 0;      // 右垛启动
    int inRightStartStatus = 0;
    int inContinue = 0;        // 继续
    int inContinueStatus = 0;
    int inPause = 0;           // 暂停
    int inPauseStatus = 0;
    int inStop = 0;            // 停止
    int inStopStatus = 0;
    int inLeftClean = 0;       // 左清垛
    int inLeftCleanStatus = 0;
    int inRightClean = 0;      // 右清垛
    int inRightCleanStatus = 0;
} INPUT_IO;

/// 码垛各种计数器
typedef struct
{
    int leftCur_layer    = 1;    // 左垛当前层
    int left_layerSum    = 0;    // 左垛总共层
    int leftCur_count    = 0;    // 左垛当前箱(相对于总共箱)
    int left_Boxcount    = 0;    // 左垛总共箱
    int rightCur_layer   = 1;    // 右垛当前层
    int right_layerSum   = 0;    // 右垛总共层
    int rightCur_count   = 0;    // 右垛当前箱(相对于总共箱)
    int right_Boxcount   = 0;    // 右垛总共箱
    int leftBox_sum      = 0;    // 左垛累箱数
    int leftPallect_sum  = 0;    // 左垛累垛数
    int leftAvg_beat     = 0;    // 左垛平均节拍
    int leftAvg_time     = 0;    // 左垛平均耗时
    int rightBox_sum     = 0;    // 右垛累箱数
    int rightPallect_sum = 0;    // 右垛累垛数
    int rightAvg_beat    = 0;    // 右垛平均节拍
    int rightAvg_time    = 0;    // 右垛平均耗时
    int history_box      = 0;    // 历史箱数
    int history_pallect  = 0;    // 历史垛数
    int speed_box        = 0;    // 平均速度-箱
    int speed_pallect    = 0;    // 平均速度-垛

    // 时间计数器
    double leftBox_time     = 0;    // 左垛所有箱子耗时
    double rightBox_time    = 0;    // 右垛所有箱子耗时
    double leftPallet_time  = 0;    // 左垛所有垛（整垛）耗时
    double rightPallet_time = 0;    // 右垛所有垛（整垛）耗时

    int currentLayer_box_l = 0;    // 左垛当前层的当前箱
    int currentLayer_box_r = 0;    // 右垛当前层的当前箱
} PalletCounter;

/// 机器人位姿/状态/速度等
typedef struct
{
    std::string         type = "GCR-25";
    int                 global_speed = 100;        // 全局目标速度
    int                 teach_speed = 100;         // 示教目标速度
    int                 global_actual_speed = 0;   // 全局实际速度
    int                 teach_actual_speed = 0;    // 示教实际速度
    std::vector<double> current_joints;            // 机器人当前关节角
    std::vector<double> current_pose;              // 机器人当前位姿
    int                 robot_model  = 0;          // 机器人模式(0表示手动， 1表示自动)
    int                 robot_status = 0;          // 机器人状态(0:未使能,  1:已使能)
    int                 rapid_signal = 0;          // 急停信号(0/1)
    int                 robot_program_status = 0;  // 程序状态
} RobotData;

/// 箱体参数 -- 增加修改参数需要更改序列化
typedef struct
{
    int l1  = 200;    // 箱体参数-长L1
    int l2  = 200;    // 箱体参数-长L2
    int h   = 200;    // 箱体参数-高H
    int dir = 1;      // 箱体参数-正面(标签方向)
    double w  = 5;    // 箱体参数-质量
    bool tag = true;  // 标签方向是否启用
} BoxConfig;

typedef struct
{
    bool        use             = false;             // 是否使用(存在)升降台(外部轴)
    int         eaxisMaxHeight  = 650;               // 外部轴最大移动高度
    int         eaxisMinHeight  = 15;                // 外部轴最小移动高度
    int         eaxisSpeed      = 100;               // 外部轴移动速度
    int         eaxisAcc        = 100;               // 升降柱加速度
    std::string eaxisName       = "eaxis_1";         // 外部轴名称
    std::string eaxisSchemeName = "pallet_eaxis";    // 外部轴方案名称
} EAxisConfig;

typedef struct
{
    int num          = 0;             // 激光雷达数量
    std::vector<int> inSafety;        // 安全输入IO
    std::vector<int> outEnable;       // 激光雷达使能输出IO   IO-左右垛安全入侵检测使能信号
} LaserConfig;

/// 硬件配置-工站型号 -- 增加修改参数需要更改序列化
typedef struct
{
    s::common::Pose3D lWobj = s::common::Pose3D(360, -600, -950, 0, 0, 0);   //    左垛工件坐标系
    s::common::Pose3D rWobj = s::common::Pose3D(-360, -600, -950, 0, 0, 0);  //    右垛工件坐标系

    int inPick           = 6;    //    IO-取料信号in 左
    int inPickRight      = 9;    //    IO-取料信号in 右
    int inPalletArrive_l = 7;    //    IO-垛板到位in 左
    int inPalletArrive_r = 8;    //    IO-垛板到位in 右
    int inPalletClear_l  = 11;   //    IO-清垛in 左
    int inPalletClear_r  = 12;   //    IO-清垛in 右

    int outLightRed1     = 1;    //    IO-灯1 红色
    int outLightGreen1   = 2;    //    IO-灯1 绿色
    int outLightYellow1  = 3;    //    IO-灯1 黄色
    int outBuzzer1       = 4;    //    IO-蜂鸣器1
    int outLightRed2     = 5;    //    IO-灯2 红色
    int outLightGreen2   = 6;    //    IO-灯2 绿色
    int outLightYellow2  = 7;    //    IO-灯2 黄色
    int outBuzzer2       = 8;    //    IO-蜂鸣器2
    int outPalletFull_l  = 9;    //    IO-满垛out 左
    int outPalletFull_r  = 10;   //    IO-满垛out 右

    INPUT_IO inPushButton;       //    IO-几个实体按钮
} StationInfo;

// 垛型种类
enum PackType
{
    Chessboard = 0,     // 棋盘式
    Convoluted,         // 回旋式
    LengthAndBreadth    // 纵横式
};

// 对齐模式
enum Alignment
{
    Center = 0,    // 居中
    Tension        // 拉伸
};

// 正面方向
enum PositiveDirection
{
    Consistent = 0,    // 一致
    Outward            // 向外
};

// 垛型[A,B垛]
enum StackDeg
{
    Deg0 = 0,    // 0deg
    Deg90        // 90deg
};

// 设置参数
struct PalletInfo
{
    int top = 0;           //上边距
    int bottom = 0;        //下边距
    int left = 0;          //左边距
    int right = 0;         //右边距
    int d1 = 0;            //垛型的D1
    int d2 = 0;            //垛型的D2
    int box_length = 0;    //箱子长
    int box_width = 0;     //箱子宽
    int box_height = 0;    //箱子高
};

struct PalletParams
{
    int top = 0;           // 上边距
    int down = 0;          // 下边距
    int left = 0;          // 左边距
    int right = 0;         // 右边距
};

// 自定义高度
typedef struct
{
    int mode = 0;    // 模式 (系统默认,用户自定义)
    int height = 0;  // 自定义高度
}CustomHeight;


struct AutoStack
{
    PackType packType = Chessboard;            // 垛型种类 (棋盘式,回旋式,纵横式)
    Alignment alignment = Center;          // 对齐模式 (居中,拉伸)
    PositiveDirection posDir = Consistent;     // 正面方向 (一致,向外)
    StackDeg stackDeg = Deg0;            // 垛型(A/B)
    PalletInfo palletInfoA;       // A垛型和箱子参数
    PalletInfo palletInfoB;       // B垛型和箱子参数
    CustomHeight maxHeight;       // 最大高度
    int gapA = 0;                     // A垛型间隙
    int gapB = 0;                     // B垛型间隙
    bool ab_edage_alignment = false;   //A,B边缘生成对齐
    int selectedAB = 0;             // AB垛型选择,0(A,B),1(A,A),2(B,B)
    PalletParams palletA;         // A垛型配置
    PalletParams palletB;        // B垛型配置
};

typedef struct
{
    s::common::Pose3D lWobjOffset = s::common::Pose3D(0, 0, 0, 0, 0, 0);     //    左垛工件坐标系偏置量
    s::common::Pose3D rWobjOffset = s::common::Pose3D(0, 0, 0, 0, 0, 0);     //    右垛工件坐标系偏置量
    std::vector< std::vector<int> > leftPalletSize = {{1200,1200}, {1100,1100}, {1000,1000},{1200,1200}};//    托盘固定大小尺寸
    std::vector< std::vector<int> > rightPalletSize = {{1200,1200}, {1100,1100}, {1000,1000},{1200,1200}};//    托盘固定大小尺寸
    std::vector<double> startTCP;              // 初始tcp
    std::vector<double> startJoint;            // 初始关节角
    std::vector<double> leftPickWaitTCP;       // 当前取料等待点tcp
    std::vector<double> leftPickWaitJoint;     // 当前取料等待点关节角
    std::vector<double> rightPickWaitTCP;      // 当前取料等待点tcp
    std::vector<double> rightPickWaitJoint;    // 当前取料等待点关节角
    std::vector<double> leftPickTCP;           // 当前取料点tcp
    std::vector<double> leftPickJoint;         // 当前取料点关节角
    std::vector<double> rightPickTCP;          // 当前取料点tcp
    std::vector<double> rightPickJoint;        // 当前取料点关节角
    double scaleOutRatio = 0.08;               // 斜向渐进点比例系数
    double zOffset = 80;                       // Z轴高度偏置
    double putHeightRatio = 0.3;               // 渐进点(高度)比例系数
    int    leftPalletIndex = 3;                // 左托盘大小索引
    int    rightPalletIndex = 3;               // 右托盘大小索引
    int    eaxisHeight = 500;                  // 外部轴自动抬升高度
    int    pickWaitTime = 5000;                   // 最大真空等待时间
    int    releaseDelayTime = 300;                // 真空释放延时
    int    rightPickUpHeight = 500;               // 右取料提升安全间隙
    int    leftPickUpHeight = 500;                // 左取料提升安全间隙
    bool   enableColumn = false;               // 启用外部轴
    bool   sameProduct = true;                 // 双线产品是否相同
    std::vector<bool> suckerEnable = {true, false, false, false};            // 吸盘分区使能
    std::string robotError = "";               // 报错信息 MES用
    BoxConfig leftBoxConfig;                   // 左垛箱子参数
    BoxConfig rightBoxConfig;                  // 右垛箱子参数
    AutoStack leftAutoStackConfig;
    AutoStack rightAutoStackConfig;
} UserStationInfo;

typedef struct
{
    int vMoveJ = 2000;
    int aMoveJ = 1200;
    int vMoveL = 1200;
    int aMoveL = 1200;
    int rad    = 150;
    int minRad = 50;
    int maxRad = 300;
    int maxHeight = 1100;
} RobotInfo;

// 启动页配置
struct InitConfig
{
    int  liftingColumn = 1;                // 当前立柱型号索引
    int  safetySensor = 1;                 // 当前安全传感器索引
    int  clearPalletSignal = 0;            // 当前清垛检测索引
    int  gripper = 0;                      // 当前吸盘/手爪索引
    int  baseHeight = 950;                 // 机器人基座到工作站底座的高度
    double  rzOffset = 0;                  // RZ方向修正值
    bool speedOpt = false;                 // 速度优化
    bool stackAlternate = true;            // 垛型交替
    bool tips = false;                     // 运行配置信息提示
    bool doubleLine = false;               // 双线码垛
    std::string station = "PalletStation.json";
};

// 出厂配置工程
struct StationProject
{
    std::string language = "zh";             // 当前语言种类
    std::string projectName = "default";     // 出厂配置工程名称
};

/// 吸盘型号
typedef struct
{
    int  outAir = 0;                        // 吸盘吹气DO信号
    std::vector<int> xRange = {50, 100, 200, 300};   // 分区面积TCP的X范围
    std::vector<int> yRange = {50, 100, 200, 300};   // 分区面积TCP的Y范围
    std::vector<double> payLoad = {1, 0, 0, 170};    // 负载和质心
    s::common::Pose3D tcpOffset;            // tcp偏移量
    std::vector<int>  outSucker;            // 吸盘吸气DO列表
    std::vector<int>  inSuckerCheck;        // 吸盘真空检测信号DI列表
    std::string       suckerType;           // 吸盘型号
    std::vector<bool>  inputSignal = {true, false, false, false};         // 吸盘真空检测信号DI启用
    std::vector<bool>  outputSignal = {true, false, false, false};        // 吸盘吸气DO启用
    bool autoCalGripperPart = false;        // 自动计算吸盘分区
} SuckerInfo;

class PallectListener
{
public:
    // robot
    virtual void onRobotStatute(std::vector<int8_t> robotStatus) = 0;
    virtual void onRobotError(const std::string &errorStr)       = 0;
    virtual void onRobotIoStatus(const StatusInfo &io_status)    = 0;
    virtual void onRobotInputIoStatus(const INPUT_IO &io_status) = 0;
    virtual void onEaxisInfo(double height, int status)          = 0;
    virtual void onRobotStatus(bool collstatus)                  = 0;
};

typedef struct
{
    double xmin = 0;
    double ymin = 0;
    double xmax = 0;
    double ymax = 0;
} BoundingBox;

/// 箱体 -- 增加修改参数需要更改序列化
class BoxInfo : public s::common::UUID
{
public:
    BoxInfo() {}
    ~BoxInfo() {}
    BoxInfo(const BoxInfo &other) :
        _uuid(other._uuid), _xc(other._xc), _yc(other._yc), _width(other._width), _height(other._height), _depth(other._depth), _deg(other._deg),
        _boundingBox(other._boundingBox), _xp(other._xp), _xn(other._xn), _yp(other._yp), _yn(other._yn), _checkSuccess(other._checkSuccess),
        _status(other._status)
    {
    }

    std::string              _uuid;                    // 箱子id 唯一
    double                   _xc;                      // 中心的x mm
    double                   _yc;                      // 中心的y mm
    double                   _width;                   // 长 mm
    double                   _height;                  // 宽 mm
    double                   _depth;                   // 高 mm
    double                   _deg;                     // 旋转角度上deg
    BoundingBox              _boundingBox;             // 包围盒 [ xmin,ymin,xmax,ymax ]
    std::vector<std::string> _xp;                      // x+方向的相邻箱子
    std::vector<std::string> _xn;                      // x-方向的相邻箱子
    std::vector<std::string> _yp;                      // y+方向的箱子
    std::vector<std::string> _yn;                      // y-方向的箱子
    bool                     _checkSuccess = false;    // 可达性检测是否成功
    bool                     _status       = false;    //
};

/// 3个过渡点相关信息 -- 该结构已序列化，更改需更改序列化处
typedef struct
{
    std::vector<double> _wayPoint_tcp1_base;              // 过度点tcp1基于基座
    std::vector<double> _wayPoint_tcp1_world;             // 过度点tcp1基于世界
    std::vector<double> _wayPoint_joints1;                // 过度点1关节角度
    bool                _wayPoint_tcp1_enable = true;     // 过度点tcp1是否使能
    bool                _wayPoint_tcp1_lift   = false;    // 过度点tcp1是否与升降轴联动

    std::vector<double> _wayPoint_tcp2_base;              // 过度点tcp2基于基座
    std::vector<double> _wayPoint_tcp2_world;             // 过度点tcp2基于世界
    std::vector<double> _wayPoint_joints2;                // 过度点2关节角度
    bool                _wayPoint_tcp2_enable = false;    // 过度点tcp2是否使能
    bool                _wayPoint_tcp2_lift   = false;    // 过度点tcp2是否与升降轴联动

    std::vector<double> _wayPoint_tcp3_base;              // 过度点tcp3基于基座
    std::vector<double> _wayPoint_tcp3_world;             // 过度点tcp3基于世界
    std::vector<double> _wayPoint_joints3;                // 过度点3关节角度
    bool                _wayPoint_tcp3_enable = false;    // 过度点tcp3是否使能
    bool                _wayPoint_tcp3_lift   = false;    // 过度点tcp3是否与升降轴联动
} WayPointInfo;

//
struct ProjectSetting
{
    int creationTime = 0;
    int modifiedTime = 0;
    std::string name = "";
    std::string description = "";
    std::string stationName = "";
};

struct SystemSetting
{
    std::string currentProject = "";
    bool remoteControl = false;
};
// 垛型配置
struct StackTypeConfig
{
    int pallectAUpDis = 0;          // A垛上边距
    int pallectADownDis = 0;        // A垛下边距
    int pallectALeftDis = 0;        // A垛左边距
    int pallectARightDis = 0;       // A垛右边距
    int pallectBUpDis = 0;          // B垛上边距
    int pallectBDownDis = 0;        // B垛下边距
    int pallectBLeftDis = 0;        // B垛左边距
    int pallectBRightDis = 0;       // B垛右边距
    int layerTolerance = 0;         // 层间公差
    int layerNumber = 0;            // 层数
    int beginStack = 0;             // 起始垛型
    int gapA = 0;                   // A垛型间隙
    int gapB = 0;                   // B垛型间隙
    std::vector<int> layerTypes;    // 垛型类型
    std::vector<BoxInfo> boxListA;  // 箱体信息列表
    std::vector<BoxInfo> boxListB;  // 箱体信息列表
};

extern UserStationInfo   g_user_station_info;      // 用户配置参数
extern SuckerInfo        g_sucker_info;            // 吸盘信息
extern SystemSetting     g_system_setting;         // 系统设置

}    // namespace sapp

#endif
