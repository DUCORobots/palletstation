#ifndef PALLETGLOBALVALUE_H
#define PALLETGLOBALVALUE_H
#include <memory>
#include <vector>
#include "common.h"
#include "fsm.hpp"

namespace sapp {

class PalletGlobalValue
{
public:
    static EAxisConfig s_eaxisConfig;
    static RobotInfo   s_robotInfo;                // 配置文件中机器人运动相关参数
    static WayPointInfo s_leftWayPoints;           // 左过渡点信息
    static WayPointInfo s_rightWayPoints;          // 右过渡点信息
    static WayPointInfo s_leftPickWaitPoints;      // 左取料取料过渡点信息
    static WayPointInfo s_rightPickWaitPoints;     // 右取料取料过渡点信息

    static std::vector<s::common::Pose3D> s_putPoseLeftA;      // A垛放置点
    static std::vector<s::common::Pose3D> s_put1PoseLeftA;     // A垛放置近进点（斜向）
    static std::vector<s::common::Pose3D> s_put2PoseLeftA;     // A垛放置近进点（高度）
    static std::vector<s::common::Pose3D> s_putPoseUpLeftA;    // A垛放置抬升点

    static std::vector<s::common::Pose3D> s_putPoseLeftB;      // B垛放置点
    static std::vector<s::common::Pose3D> s_put1PoseLeftB;     // B垛放置近进点（斜向）
    static std::vector<s::common::Pose3D> s_put2PoseLeftB;     // B垛放置近进点（高度）
    static std::vector<s::common::Pose3D> s_putPoseUpLeftB;    // B垛放置抬升点

    static std::vector<s::common::Pose3D> s_putPoseRightA;      // A垛放置点
    static std::vector<s::common::Pose3D> s_put1PoseRightA;     // A垛放置近进点（斜向）
    static std::vector<s::common::Pose3D> s_put2PoseRightA;     // A垛放置近进点（高度）
    static std::vector<s::common::Pose3D> s_putPoseUpRightA;    // A垛放置抬升点

    static std::vector<s::common::Pose3D> s_putPoseRightB;      // B垛放置点
    static std::vector<s::common::Pose3D> s_put1PoseRightB;     // B垛放置近进点（斜向）
    static std::vector<s::common::Pose3D> s_put2PoseRightB;     // B垛放置近进点（高度）
    static std::vector<s::common::Pose3D> s_putPoseUpRightB;    // B垛放置抬升点
    static std::vector<double> s_lWorkPiece;       // 左工件坐标系
    static std::vector<double> s_rWorkPiece;       // 右工件坐标系
    static std::shared_ptr<fsm::stack> s_system_status;    // 系统状态机
    static std::shared_ptr<fsm::stack> s_left_status;      // 左垛状态机
    static std::shared_ptr<fsm::stack> s_right_status;     // 右垛状态机
    static double s_adjustHeight;                          // 末端需要额外抬升的高度
    static int s_layer;
    static int s_layerTolerance;
    static int s_lastLayer;
    static int s_startPalletType;                  // 左/右垛开始  1=左, 2=右
    static bool s_eaxisMove;
    static bool s_shouldRun;
    static bool s_doubleLine;
    static bool s_simulation;
    static bool s_productType;

};

}
#endif // PALLETGLOBALVALUE_H
