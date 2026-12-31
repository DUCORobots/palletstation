#include "PalletGlobalValue.h"
#include <unistd.h>

namespace sapp {

EAxisConfig  PalletGlobalValue::s_eaxisConfig;
RobotInfo    PalletGlobalValue::s_robotInfo;                // 配置文件中机器人运动相关参数
WayPointInfo PalletGlobalValue::s_leftWayPoints;           // 左过渡点信息
WayPointInfo PalletGlobalValue::s_rightWayPoints;          // 右过渡点信息
WayPointInfo PalletGlobalValue::s_leftPickWaitPoints;      // 左取料取料过渡点信息
WayPointInfo PalletGlobalValue::s_rightPickWaitPoints;


std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseLeftA;      // A垛放置点
std::vector<s::common::Pose3D> PalletGlobalValue::s_put1PoseLeftA;     // A垛放置近进点（斜向）
std::vector<s::common::Pose3D> PalletGlobalValue::s_put2PoseLeftA;     // A垛放置近进点（高度）
std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseUpLeftA;    // A垛放置抬升点

std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseLeftB;      // B垛放置点
std::vector<s::common::Pose3D> PalletGlobalValue::s_put1PoseLeftB;     // B垛放置近进点（斜向）
std::vector<s::common::Pose3D> PalletGlobalValue::s_put2PoseLeftB;     // B垛放置近进点（高度）
std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseUpLeftB;    // B垛放置抬升点

std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseRightA;      // A垛放置点
std::vector<s::common::Pose3D> PalletGlobalValue::s_put1PoseRightA;     // A垛放置近进点（斜向）
std::vector<s::common::Pose3D> PalletGlobalValue::s_put2PoseRightA;     // A垛放置近进点（高度）
std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseUpRightA;    // A垛放置抬升点

std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseRightB;      // B垛放置点
std::vector<s::common::Pose3D> PalletGlobalValue::s_put1PoseRightB;     // B垛放置近进点（斜向）
std::vector<s::common::Pose3D> PalletGlobalValue::s_put2PoseRightB;     // B垛放置近进点（高度）
std::vector<s::common::Pose3D> PalletGlobalValue::s_putPoseUpRightB;

std::vector<double> PalletGlobalValue::s_lWorkPiece;               // 左工件坐标系
std::vector<double> PalletGlobalValue::s_rWorkPiece;               // 右工件坐标系
std::shared_ptr<fsm::stack> PalletGlobalValue::s_system_status;    // 系统状态机
std::shared_ptr<fsm::stack> PalletGlobalValue::s_left_status;      // 左垛状态机
std::shared_ptr<fsm::stack> PalletGlobalValue::s_right_status;     // 右垛状态机
double PalletGlobalValue::s_adjustHeight = 0;                      // 末端需要额外抬升的高度
int  PalletGlobalValue::s_layer = 0;
int  PalletGlobalValue::s_layerTolerance = 0;
int  PalletGlobalValue::s_lastLayer = 0;
int  PalletGlobalValue::s_startPalletType = 1;              // 左/右垛开始  1=左, 2=右
bool PalletGlobalValue::s_eaxisMove = false;
bool PalletGlobalValue::s_shouldRun = false;
bool PalletGlobalValue::s_doubleLine = false;
bool PalletGlobalValue::s_simulation = false;
bool PalletGlobalValue::s_productType = true;
}
