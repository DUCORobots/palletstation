#include "PosePlanner.h"
#include "Algorithm.h"

#include <cmath>

namespace sapp {

using s::common::Pose3D;
using s::common::Vector3D;

Pose3D PosePlanner::computeDirPose(int dir)
{
    Pose3D dirTrans(0, 0, 0, 0, 0, 0);
    switch(dir)
    {
    case 1:    // X正
        break;
    case 2:    // X负
        dirTrans[5] = -M_PI;
        break;
    case 3:    // Y正
        dirTrans[5] = -M_PI / 2.0;
        break;
    case 4:    // Y负
        dirTrans[5] = M_PI / 2.0;
        break;
    default:
        break;
    }
    return dirTrans;
}

Pose3D PosePlanner::computePutNear(const Pose3D& lisPose, const Pose3D& lisNear, const Pose3D& dirPose,
                                   double boxHeight, int layer, double scaleOutRatio, double zOffset)
{
    const double tmp_height = layer * boxHeight;
    Pose3D       t1         = poseTransform(Pose3D(0, 0, tmp_height, 0, 0, 0), lisPose);
    Pose3D       tmp_pose   = poseTransform(t1, dirPose);
    Pose3D       ptemp      = lisNear;
    Vector3D     vec_xy     = ptemp.xyz() * scaleOutRatio;
    Vector3D     vec_z      = Vector3D(0, 0, 1) * (boxHeight * 1.2 + zOffset * 0.001);
    Vector3D     vec        = vec_xy + vec_z;
    return poseTransform(Pose3D(vec[0], vec[1], vec[2], 0, 0, 0), tmp_pose);
}

Pose3D PosePlanner::computePutOffset(const Pose3D& lisPose, const Pose3D& dirPose, double boxHeight, int layer,
                                     double putHeightRatio, double layerTolerance)
{
    const double tmp_height = layer * boxHeight;
    Pose3D       tmp_pose   = poseTransform(poseTransform(Pose3D(0, 0, tmp_height, 0, 0, 0), lisPose), dirPose);
    const double delta_tor  = (layer - 1) * layerTolerance / 1000.0;
    return poseTransform(tmp_pose, Pose3D(0, 0, -boxHeight * putHeightRatio - delta_tor, 0, 0, 0));
}

Pose3D PosePlanner::computePutPose(const Pose3D& lisPose, const Pose3D& dirPose, double boxHeight, int layer,
                                   double layerTolerance)
{
    const double tmp_height = layer * boxHeight;
    Pose3D       tmp_pose   = poseTransform(poseTransform(Pose3D(0, 0, tmp_height, 0, 0, 0), lisPose), dirPose);
    const double delta_tor  = (layer - 1) * layerTolerance / 1000.0;
    return poseTransform(tmp_pose, Pose3D(0, 0, -delta_tor, 0, 0, 0));
}

Pose3D PosePlanner::computePutUp(const Pose3D& lisPose, const Pose3D& dirPose, double boxHeight, int layer,
                                 double layerTolerance)
{
    const double tmp_height = layer * boxHeight;
    Pose3D       tmp_pose   = poseTransform(poseTransform(Pose3D(0, 0, tmp_height, 0, 0, 0), lisPose), dirPose);
    const double delta_tor  = (layer - 1) * layerTolerance / 1000.0;
    return poseTransform(tmp_pose, Pose3D(0, 0, -0.1 - delta_tor, 0, 0, 0));
}

}    // namespace sapp
