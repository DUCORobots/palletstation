#ifndef PALLET_POSE_PLANNER_H
#define PALLET_POSE_PLANNER_H

#include "common.h"
#include "s/common/Math/Pose3D.h"

namespace sapp {

/**
 * @brief 放置点位姿计算的唯一入口，供运行状态机与可达性检测共用
 */
class PosePlanner
{
public:
    static s::common::Pose3D computeDirPose(int dir);

    static s::common::Pose3D computePutNear(const s::common::Pose3D& lisPose,
                                            const s::common::Pose3D& lisNear,
                                            const s::common::Pose3D& dirPose,
                                            double                   boxHeight,
                                            int                      layer,
                                            double                   scaleOutRatio,
                                            double                   zOffset);

    static s::common::Pose3D computePutOffset(const s::common::Pose3D& lisPose,
                                              const s::common::Pose3D& dirPose,
                                              double                   boxHeight,
                                              int                      layer,
                                              double                   putHeightRatio,
                                              double                   layerTolerance);

    static s::common::Pose3D computePutPose(const s::common::Pose3D& lisPose,
                                            const s::common::Pose3D& dirPose,
                                            double                   boxHeight,
                                            int                      layer,
                                            double                   layerTolerance);

    static s::common::Pose3D computePutUp(const s::common::Pose3D& lisPose,
                                          const s::common::Pose3D& dirPose,
                                          double                   boxHeight,
                                          int                      layer,
                                          double                   layerTolerance);
};

}    // namespace sapp

#endif    // PALLET_POSE_PLANNER_H
