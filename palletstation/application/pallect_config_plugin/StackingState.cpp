#include "StackingState.h"
#include "Globalization.h"
#include "Algorithm.h"
#include "PalletGlobalValue.h"
#include "PosePlanner.h"
#include "sapp/system/System.h"
#include <unistd.h>
#include <vector>
#include <string>

using namespace std;
using namespace s::common;
namespace sapp {
extern StatusInfo    g_Status;        /// 全局状态体现实例
extern int           g_LiftingStatus;
extern double        g_LigtingHeight;    /// 升降台当前高度  : Int
extern PalletCounter g_PalletCounter;    /// 码垛各种计数器

std::shared_ptr<s::device::RobotManager> StackingState::_robotPtr = nullptr;
s::common::Pose3D StackingState::s_putNearpose;
s::common::Pose3D StackingState::s_putOffset;
s::common::Pose3D StackingState::s_putPose;
s::common::Pose3D StackingState::s_putUp;
std::vector<double> StackingState::_epose = {0,0,0};
bool StackingState::_shouldRun = true;
int StackingState::s_layerTypeLeft = 0;
int StackingState::s_layerTypeRight = 0;
int StackingState::s_layerToleranceLeft = 0;
int StackingState::s_layerToleranceRight = 0;
time_t StackingState::s_startTime = 0;
time_t StackingState::s_endTime = 0;
long StackingState::s_loopTime = 0;
std::vector<int> StackingState::s_layerTypesRight;
std::vector<int> StackingState::s_layerTypesLeft;

StackingState::StackingState()
{

}

void StackingState::pause()
{
    if(_robotPtr != nullptr)
    {
        _isPaused = true;
        _robotPtr->pause();
    }
}

void StackingState::resume(PalletInsManagement *context)
{
    _isPaused = false;
    if(_robotPtr != nullptr)
        _robotPtr->resume();
}

void StackingState::stop()
{
    if(_robotPtr != nullptr)
    {
        _isPaused = false;
        _isStopped = true;
        _robotPtr->stop();
    }
}

bool StackingState::getSuckerState(int value)
{
    if(_robotPtr && _robotPtr->isConnected() && g_sucker_info.outSucker.size() > 0)
    {
        for (uint32_t i = 0; i < g_sucker_info.outSucker.size(); i++) {
            if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i])
            {
                int rlt = _robotPtr->getOutIO(g_sucker_info.outSucker[i]);
                if(rlt != value)
                    return false;
            }
        }

        return true;
    }

    return false;
}

int StackingState::manualSucker(int io)
{
    if(_robotPtr && _robotPtr->isConnected() && g_sucker_info.outSucker.size())
    {
        for (uint32_t i = 0; i < g_sucker_info.outSucker.size(); i++) {
            if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i])
            {
                int result = _robotPtr->setOutIO(g_sucker_info.outSucker[i], io);
                if(result != 4)
                    return result;
            }
        }

        return 4;
    }

    return -1;
}

bool StackingState::suckersVacuumState()
{
    bool selected = false;
    for (uint i = 0; i < g_user_station_info.suckerEnable.size(); i++) {
        if(g_user_station_info.suckerEnable[i])
        {
            selected = true;
            break;
        }
    }

    if(!selected)
        return false;

    for (uint i = 0; i < g_sucker_info.inSuckerCheck.size(); i++) {
        if(i < g_user_station_info.suckerEnable.size() && g_user_station_info.suckerEnable[i]
                && (i >= g_Status.io_inSuckerCheck.size() || !g_Status.io_inSuckerCheck[i]))
            return false;
    }

    return true;
}

void StackingState::calPayLoad(std::vector<double> &pay_load)
{
    pay_load.clear();
    if(suckersVacuumState())
    {
        // 左侧箱子
        if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
        {
            pay_load.push_back(g_user_station_info.leftBoxConfig.w);
            pay_load.push_back(g_user_station_info.leftBoxConfig.l1/2000.0);
            pay_load.push_back(g_user_station_info.leftBoxConfig.l2/2000.0);
            pay_load.push_back(g_user_station_info.leftBoxConfig.h/2000.0 + g_sucker_info.tcpOffset[2]/1000.0);
        }
        else
        {
            // 右侧箱子
            pay_load.push_back(g_user_station_info.rightBoxConfig.w);
            pay_load.push_back(g_user_station_info.rightBoxConfig.l1/2000.0);
            pay_load.push_back(g_user_station_info.rightBoxConfig.l2/2000.0);
            pay_load.push_back(g_user_station_info.rightBoxConfig.h/2000.0 + g_sucker_info.tcpOffset[2]/1000.0);
        }
    }
    else
    {
        pay_load = {0,0,0,0};
    }

    Log::debug(USER_LOG, "[Robot] payload({},{},{},{})", pay_load[0], pay_load[1], pay_load[2], pay_load[3]);
}

void StackingState::calLiftingColumnHeight()
{
    // 计算升降轴高度
    // 判断升降台当前高度是否比当前箱子码的层数的高度小，小的话就升, 同一层不升
    int heightTarget = 0;
    int curHeight = 0;
    _epose[0] = 0;
    PalletGlobalValue::s_adjustHeight = 0;
    PalletGlobalValue::s_eaxisMove = false;
    Pose3D list_pos;       // 放置点
    Pose3D putPose1;       // 放置点
    Pose3D dirTrans;
    int layer = 0;
    double boxHeight = 0;
    int layerTolerance = 0;
    double tcpOffset = 0;
    Pose3D pose_wobj;

    // 升降柱是否启用
    if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
    {
        curHeight = g_user_station_info.eaxisHeight + g_LigtingHeight - PalletGlobalValue::s_eaxisConfig.eaxisMinHeight;
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            heightTarget = g_PalletCounter.leftCur_layer * g_user_station_info.leftBoxConfig.h + (g_PalletCounter.leftCur_layer - 1) * s_layerToleranceLeft;
            if(heightTarget > g_user_station_info.eaxisHeight)
            {
                _epose[0] = ceil((heightTarget - g_user_station_info.eaxisHeight) * 1.0 / g_user_station_info.leftBoxConfig.h) * g_user_station_info.leftBoxConfig.h;
            }

            if(1 == s_layerTypeLeft)
            {
                if(g_PalletCounter.currentLayer_box_l < 0 || g_PalletCounter.currentLayer_box_l >= (int)PalletGlobalValue::s_putPoseLeftA.size())
                    return;
                list_pos  = PalletGlobalValue::s_putPoseLeftA[g_PalletCounter.currentLayer_box_l];
            }
            else
            {
                if(g_PalletCounter.currentLayer_box_l < 0 || g_PalletCounter.currentLayer_box_l >= (int)PalletGlobalValue::s_putPoseLeftB.size())
                    return;
                list_pos  = PalletGlobalValue::s_putPoseLeftB[g_PalletCounter.currentLayer_box_l];
            }

            boxHeight = g_user_station_info.leftBoxConfig.h;
            layerTolerance = s_layerToleranceLeft;
            dirTrans = computeDirPose(g_user_station_info.leftBoxConfig.dir);
            layer = g_PalletCounter.leftCur_layer;
            for (int i = 0; i < 6; i++) {
                if(i < 3)
                    pose_wobj[i] = PalletGlobalValue::s_lWorkPiece[i] / 1000;
                else
                   pose_wobj[i] =  PalletGlobalValue::s_lWorkPiece[i] / 180 * M_PI;
            }
        }
        else
        {
            heightTarget = g_PalletCounter.rightCur_layer * g_user_station_info.rightBoxConfig.h + (g_PalletCounter.rightCur_layer - 1) * s_layerToleranceRight;
            if(heightTarget > g_user_station_info.eaxisHeight)
            {
                _epose[0] = ceil((heightTarget - g_user_station_info.eaxisHeight) * 1.0 / g_user_station_info.rightBoxConfig.h) * g_user_station_info.rightBoxConfig.h;
            }

            if(1 == s_layerTypeRight)
            {
                if(g_PalletCounter.currentLayer_box_r < 0 || g_PalletCounter.currentLayer_box_r >= (int)PalletGlobalValue::s_putPoseRightA.size())
                    return;
                list_pos  = PalletGlobalValue::s_putPoseRightA[g_PalletCounter.currentLayer_box_r];
            }
            else
            {
                if(g_PalletCounter.currentLayer_box_r < 0 || g_PalletCounter.currentLayer_box_r >= (int)PalletGlobalValue::s_putPoseRightB.size())
                    return;
                list_pos  = PalletGlobalValue::s_putPoseRightB[g_PalletCounter.currentLayer_box_r];
            }

            boxHeight = g_user_station_info.rightBoxConfig.h;
            layerTolerance = s_layerToleranceRight;
            dirTrans = computeDirPose(g_user_station_info.rightBoxConfig.dir);
            layer = g_PalletCounter.rightCur_layer;
            for (int i = 0; i < 6; i++) {
                if(i < 3)
                   pose_wobj[i] = PalletGlobalValue::s_rWorkPiece[i] / 1000;
                else
                   pose_wobj[i] =  PalletGlobalValue::s_rWorkPiece[i] / 180 * M_PI;
            }
        }

        // 双线检查末端可达性 存在一测接近码完 高度很高 而另一测高度很低
        if(PalletGlobalValue::s_doubleLine)
        {
            // 放置点
            putPose1 = computePutPose(list_pos, dirTrans, boxHeight * 0.001, layer, layerTolerance);
            s::common::Pose3D putPose = poseTransform(pose_wobj, putPose1);
            DucoRPC::ReachabilityParams returnsconst;
            std::vector<double> tool;
            std::vector<double> curJoints;
            if(_robotPtr->getCurrentJoints(curJoints) != 0 || curJoints.size() != 6)
                return;
            std::vector<std::vector<double> > checkPoint;
            std::vector<double> tmp;
            for(int i = 0; i < 6; i++)
            {
                curJoints[i] = curJoints[i] / 180.0 * M_PI;
                tmp.push_back(putPose[i]);
                if(i < 3)
                    tool.push_back(g_sucker_info.tcpOffset[i] / 1000.0);
                else
                    tool.push_back(g_sucker_info.tcpOffset[i] / 180.0 * M_PI);
            }

            checkPoint.push_back(tmp);
            _robotPtr->reachCheck(returnsconst, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}, tool, curJoints, checkPoint);
            if(!returnsconst.result && heightTarget < curHeight)
            {
                _epose[0] = (heightTarget < PalletGlobalValue::s_eaxisConfig.eaxisMinHeight) ? heightTarget : PalletGlobalValue::s_eaxisConfig.eaxisMinHeight;
            }
        }

        if(_epose[0] > PalletGlobalValue::s_eaxisConfig.eaxisMaxHeight)
        {
            // 超过最大值后 将高度补偿到末端
            tcpOffset = _epose[0] - PalletGlobalValue::s_eaxisConfig.eaxisMaxHeight;
            _epose[0] = PalletGlobalValue::s_eaxisConfig.eaxisMaxHeight;
            // 外部轴未达到最大高度
            if(std::abs(PalletGlobalValue::s_eaxisConfig.eaxisMaxHeight - g_LigtingHeight) > 5)
            {
                PalletGlobalValue::s_eaxisMove = true;
            }
            else
            {
                PalletGlobalValue::s_eaxisMove = false;
                _epose[0] = 0;
            }
        }
        else if(_epose[0] < PalletGlobalValue::s_eaxisConfig.eaxisMinHeight || std::abs(_epose[0] - g_LigtingHeight) < 0.1)
            PalletGlobalValue::s_eaxisMove = false;
        else
            PalletGlobalValue::s_eaxisMove = true;

        if(PalletGlobalValue::s_eaxisMove == false)
            PalletGlobalValue::s_adjustHeight = g_LigtingHeight - PalletGlobalValue::s_eaxisConfig.eaxisMinHeight + tcpOffset;
        else
            PalletGlobalValue::s_adjustHeight = _epose[0] - PalletGlobalValue::s_eaxisConfig.eaxisMinHeight + tcpOffset;
    }
    else
    {
        // 不启用外部轴
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            heightTarget = g_PalletCounter.leftCur_layer * g_user_station_info.leftBoxConfig.h + (g_PalletCounter.leftCur_layer - 1) * s_layerToleranceLeft;
            if(heightTarget > g_user_station_info.eaxisHeight)
            {
                PalletGlobalValue::s_adjustHeight = ceil((heightTarget - g_user_station_info.eaxisHeight) * 1.0 / g_user_station_info.leftBoxConfig.h) * g_user_station_info.leftBoxConfig.h;
            }
        }
        else
        {
            heightTarget = g_PalletCounter.rightCur_layer * g_user_station_info.rightBoxConfig.h + (g_PalletCounter.rightCur_layer - 1) * s_layerToleranceRight;
            if(heightTarget > g_user_station_info.eaxisHeight)
            {
                PalletGlobalValue::s_adjustHeight = ceil((heightTarget - g_user_station_info.eaxisHeight) * 1.0 / g_user_station_info.rightBoxConfig.h) * g_user_station_info.rightBoxConfig.h;
            }
        }
    }

    // 机械臂末端高度
    if(PalletGlobalValue::s_adjustHeight > PalletGlobalValue::s_robotInfo.maxHeight)
        PalletGlobalValue::s_adjustHeight = PalletGlobalValue::s_robotInfo.maxHeight;
}

long StackingState::getLoopTime()
{
    return s_loopTime;
}

Pose3D StackingState::computeDirPose(int dir)
{
    return PosePlanner::computeDirPose(dir);
}

Pose3D StackingState::computePutNear(const Pose3D &lisPose, const Pose3D &lisNear, const Pose3D &dirPose, double boxHeight, int layer)
{
    return PosePlanner::computePutNear(lisPose, lisNear, dirPose, boxHeight, layer,
                                       g_user_station_info.scaleOutRatio, g_user_station_info.zOffset);
}

Pose3D StackingState::computePutOffset(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer, int layerTolerance)
{
    return PosePlanner::computePutOffset(lisPose, dirPose, boxHeight, layer,
                                         g_user_station_info.putHeightRatio, layerTolerance);
}

Pose3D StackingState::computePutPose(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer, int layerTolerance)
{
    return PosePlanner::computePutPose(lisPose, dirPose, boxHeight, layer, layerTolerance);
}

Pose3D StackingState::computePutUp(const Pose3D &lisPose, const Pose3D &dirPose, double boxHeight, int layer, int layerTolerance)
{
    return PosePlanner::computePutUp(lisPose, dirPose, boxHeight, layer, layerTolerance);
}

void StackingState::setLayerTypeLeft(std::vector<int> left)
{
    s_layerTypesLeft = left;
}

void StackingState::setLayerTypeRight(std::vector<int> right)
{
    s_layerTypesRight = right;
}

int StartPos::handle(PalletInsManagement* context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        if(_isPaused)
            return 0;
        _isStopped = false;
        if(g_user_station_info.startTCP.size() == 6 && g_user_station_info.startJoint.size() == 6)
        {
            s_startTime = 0;
            s_endTime = 0;
            s_loopTime = 0;
            int moveRet = 0;
            if(PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn && !PalletGlobalValue::s_doubleLine)
            {
                std::vector<double> epose_tmp{static_cast<double>(PalletGlobalValue::s_eaxisConfig.eaxisMinHeight), 0, 0};
                moveRet = _robotPtr->movelEaxis(g_user_station_info.startTCP, epose_tmp, PalletGlobalValue::s_robotInfo.vMoveL * 0.5, PalletGlobalValue::s_eaxisConfig.eaxisSpeed,
                    PalletGlobalValue::s_robotInfo.aMoveL * 0.5, 0, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName);
                Log::info(USER_LOG, "[Robot] The left stack has been stacked, moving the lifting column result:{}", moveRet);
            }
            else
            {
                moveRet = _robotPtr->movel(g_user_station_info.startTCP, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", true, PalletGlobalValue::s_robotInfo.maxRad, g_user_station_info.startJoint);
                Log::info(USER_LOG, "[Robot] Move to initial position ({},{},{},{},{},{}) resule:{}",
                    g_user_station_info.startTCP[0], g_user_station_info.startTCP[1],
                    g_user_station_info.startTCP[2], g_user_station_info.startTCP[3],
                    g_user_station_info.startTCP[4], g_user_station_info.startTCP[5],
                    moveRet);
            }

            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move the lifting column"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG, "[Pallet] The left stack has been stacked, received {} signal",
                        SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Pallet] The left stack has been stacked, move to the initial position was successful");
                    if(PalletGlobalValue::s_doubleLine)
                        context->setState(make_shared<PickDoubleIOWait>());
                    else
                        context->setState(make_shared<PickTransitionPos1>());
                    return 0;
                }
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickTransitionPos1::handle(PalletInsManagement* context)
{
    int enable = false;
    if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
        enable = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_enable;
    else
        enable = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_enable;

    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        _isStopped = false;
        // 单箱计时
        time(&s_startTime);

        if(enable)
        {
            vector<double> tcpPos;
            vector<double> joints;

            // TODO: panduan
            if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
            {
                tcpPos = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints1;
            }
            else
            {
                tcpPos = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp1_world;
                joints = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints1;
            }

            if(tcpPos.size() == 6)
            {
                // movej_pose移动到等待过渡点 movel容易导致六关节超限
                int moveRet = _robotPtr->movejPose(tcpPos, PalletGlobalValue::s_robotInfo.vMoveJ, PalletGlobalValue::s_robotInfo.aMoveJ, 0, joints, "", "", true);
                Log::info(USER_LOG,"[Robot] movejPose({},{},{},{},{},{}) to pick-up waiting transition point result:{}",
                    tcpPos[0], tcpPos[1], tcpPos[2],
                    tcpPos[3], tcpPos[4], tcpPos[5], moveRet);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move to the pick-up waiting transition point"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] {} signal is received during the move to pick-up waiting transition point",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        // 中途被暂停或者停止
                        return 0;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Robot] The move to the pick-up waiting transition point is successful");
                        context->setState(make_shared<PickTransitionPos2>());
                        return 0;
                    }
                }
            }
            else {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to the pick-up waiting transition point"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
        }
        else {
            context->setState(make_shared<PickTransitionPos2>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickTransitionPos2::handle(PalletInsManagement* context)
{
    int enable = false;
    if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
        enable = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_enable;
    else
        enable = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_enable;

    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        _isStopped = false;

        if(enable)
        {
            vector<double> tcpPos;
            vector<double> joints;

             // TODO: panduan
            if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
            {
                tcpPos = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_leftPickWaitPoints._wayPoint_joints2;
            }
            else
            {
                tcpPos = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_tcp2_world;
                joints = PalletGlobalValue::s_rightPickWaitPoints._wayPoint_joints2;
            }

            if(tcpPos.size() == 6)
            {
                // movej_pose移动到等待过渡点 movel容易导致六关节超限
                int moveRet = _robotPtr->movejPose(tcpPos, PalletGlobalValue::s_robotInfo.vMoveJ, PalletGlobalValue::s_robotInfo.aMoveJ, 0, joints, "", "", true);
                Log::info(USER_LOG,"[Robot] movejPose({},{},{},{},{},{}) to pick-up waiting transition point result:{}",
                    tcpPos[0], tcpPos[1], tcpPos[2],
                    tcpPos[3], tcpPos[4], tcpPos[5], moveRet);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move to the pick-up waiting transition point"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] {} signal is received during the move to pick-up waiting transition point",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        // 中途被暂停或者停止
                        return 0;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Robot] The move to the pick-up waiting transition point is successful");
                        context->setState(make_shared<PickWaitPos>());
                        return 0;
                    }
                }
            }
            else {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to the pick-up waiting transition point"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
        }
        else {
            context->setState(make_shared<PickWaitPos>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickWaitPos::handle(PalletInsManagement* context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        _isStopped = false;
        vector<double> tcpPos;
        vector<double> joints;
        if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
        {
            tcpPos = g_user_station_info.leftPickWaitTCP;
            joints = g_user_station_info.leftPickWaitJoint;
            if(1 == PalletGlobalValue::s_startPalletType)
            {
                int idx = g_PalletCounter.leftCur_layer - 1;
                if(idx < 0 || idx >= (int)s_layerTypesLeft.size()) {
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                StackingState::s_layerTypeLeft = s_layerTypesLeft.at(idx);
            }
            else
            {
                int idx = g_PalletCounter.rightCur_layer - 1;
                if(idx < 0 || idx >= (int)s_layerTypesRight.size()) {
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                StackingState::s_layerTypeRight = s_layerTypesRight.at(idx);
            }
        }
        else
        {
            tcpPos = g_user_station_info.rightPickWaitTCP;
            joints = g_user_station_info.rightPickWaitJoint;
            int idx = g_PalletCounter.rightCur_layer - 1;
            if(idx < 0 || idx >= (int)s_layerTypesRight.size()) {
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            StackingState::s_layerTypeRight = s_layerTypesRight.at(idx);
        }

        if(tcpPos.size() == 6)
        {
            // movej_pose移动到等待点 movel容易导致六关节超限
            vector<double> curPos;
            double scalingFactor = 1.0;
            _robotPtr->getTcpPose(curPos);
            if(std::abs(curPos[0] - tcpPos[0]) + std::abs(curPos[1] - tcpPos[1]) + std::abs(curPos[2] - tcpPos[2]) > 0.8)
                scalingFactor = 1.5;
            else
                scalingFactor = 1.0;
            int moveRet = _robotPtr->movejPose(tcpPos,PalletGlobalValue::s_robotInfo.vMoveJ * scalingFactor, PalletGlobalValue::s_robotInfo.aMoveJ * scalingFactor, PalletGlobalValue::s_robotInfo.rad, joints, "", "", true);
            Log::info(USER_LOG,"[Robot] movejPose({},{},{},{},{},{}) to pick-up waiting point result:{}",
                tcpPos[0],tcpPos[1],tcpPos[2],tcpPos[3],tcpPos[4],tcpPos[5],moveRet);
            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move to the pick-up waiting point"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG, "[Pallet] {} signal is received during the move to pick-up waiting point",
                        SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Robot] The move to the pick-up waiting point is successful");
                    if(PalletGlobalValue::s_doubleLine)
                        context->setState(make_shared<PickPos>());
                    else
                        context->setState(make_shared<PickIOWait>());
                    return 0;
                }
            }
        }
        else{
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move to the pick-up waiting point"));
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickIOWait::handle(PalletInsManagement *context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        if(_isPaused || _isStopped)
            return 0;
        Log::info(USER_LOG, "[Pallet]Wait for the pack up signal and the pallet arrival signal ...");
        if(PalletGlobalValue::s_simulation)
        {
            context->setState(make_shared<PickPos>());
            return 0;
        }
        // 单线
        while(true)
        {
            if(_isPaused || _isStopped)
                return 0;
            int pickSignal = g_Status.io_pick_in;
            if(2 == PalletGlobalValue::s_startPalletType && g_Status.io_pickRight_in)
                pickSignal = 1;
            if(1 == pickSignal)
            {
                // 左取料信号 && 左垛板到位信号
                if((1 == PalletGlobalValue::s_startPalletType && 1 == g_Status.io_l_arrive_in)
                        || (2 == PalletGlobalValue::s_startPalletType && 1 == g_Status.io_r_arrive_in))
                {
                    Log::info(USER_LOG, "[Pallet] The reclaim signal and pallet are in place and will move to the reclaim lifting point");
                    context->setState(make_shared<PickPos>());
                    return 0;
                }
            }

            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the while waiting for the reclaiming signal",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun  = false;
                break;
            }

            usleep(100000);
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickPos::handle(PalletInsManagement* context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        _isStopped = false;
        vector<double> tcpPos;
        vector<double> joints;
        if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
        {
            tcpPos = g_user_station_info.leftPickTCP;
            joints = g_user_station_info.leftPickJoint;
        }
        else
        {
            tcpPos = g_user_station_info.rightPickTCP;
            joints = g_user_station_info.rightPickJoint;
        }

        if(tcpPos.size() == 6)
        {
            Log::info(USER_LOG, "[Robot] Move to the pack-up point");
            int moveRet = _robotPtr->movel(tcpPos, PalletGlobalValue::s_robotInfo.vMoveL * 0.6, PalletGlobalValue::s_robotInfo.aMoveL * 0.5, "", "", true, 0, joints);
            Log::info(USER_LOG, "[Robot] movel({},{},{},{},{},{}) to pack-up point result:{}",
                tcpPos[0],tcpPos[1],tcpPos[2],tcpPos[3],tcpPos[4],tcpPos[5], moveRet);

            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to move to pack-up point"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG,"[Pallet] {} signal is received during the move to pack-up point",
                        SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Robot] Move to the pack-up point was successful");
                    context->setState(make_shared<OpenPickIO>());
                    return 0;
                }
            }
        }
    }
    else if (SystemState::Runing == g_Status.system_state_current)
    {
        return 0;
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int OpenPickIO::handle(PalletInsManagement *context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        if(_isPaused || _isStopped)
            return 0;
        int rlt = 0;
        if(getSuckerState(SUCKER_ON))
        {
            Log::info(USER_LOG, "[Pallet] current sucker io is high and will set to lower");
            rlt = manualSucker(SUCKER_OFF);
            if(4 != rlt)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to set the sucker I/O"));
            }
        }

        rlt = manualSucker(SUCKER_ON);
        Log::info(USER_LOG, "[Pallet] Set sucker result:{}", rlt);
        if(4 != rlt)
        {
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Failed to open the sucker"));
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG, "[Pallet] {} signal is received during the move to pack up point and open the sucker",
                    SystemState::REDY == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else
            {
                if(PalletGlobalValue::s_simulation)
                {
                    usleep(g_user_station_info.pickWaitTime * 10);
                    context->setState(make_shared<PickUpliftPos>());
                    return 0;
                }
                else
                {
                    int count = 1;
                    while(!suckersVacuumState())
                    {
                        if(_isPaused || _isStopped)
                            return 0;
                        if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                            break;
                        usleep(1000);
                        count++;
                        if(count > g_user_station_info.pickWaitTime) { break; }
                    }

                    if(count > g_user_station_info.pickWaitTime)
                    {
                        _shouldRun = false;
                        Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Sucker timeout"));
                        _robotPtr->setOutIO(g_sucker_info.outAir, 1);
                        manualSucker(SUCKER_OFF);
                        _robotPtr->setOutIO(g_sucker_info.outAir, 0);
                    }
                    else if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        _shouldRun = false;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Pallet] The detection vacuum detection signal is high, count = {} ...", count);
                        context->setState(make_shared<PickUpliftPos>());
                        return 0;
                    }
                }
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickUpliftPos::handle(PalletInsManagement* context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        _isStopped = false;
        std::vector<double> pickUpPoint;
        if(1 == PalletGlobalValue::s_startPalletType || !PalletGlobalValue::s_doubleLine)
            pickUpPoint = {0, 0, -1.0 * g_user_station_info.leftPickUpHeight, 0, 0, 0};
        else
            pickUpPoint = {0, 0, -1.0 * g_user_station_info.rightPickUpHeight, 0, 0, 0};

        // 末端负载增加, 需要重新修改坐标系
        // 无融合
        vector<double> pay_load;
        calPayLoad(pay_load);
        _robotPtr->setLoadData(pay_load);
        int moveRet = _robotPtr->moveTcp(pickUpPoint, PalletGlobalValue::s_robotInfo.vMoveL * 0.5, PalletGlobalValue::s_robotInfo.aMoveL * 0.5, PalletGlobalValue::s_robotInfo.rad);
        Log::info(USER_LOG,"[Robot] moveTcp({},{},{},{},{},{}) to pick-up point result:{}",
            pickUpPoint[0],pickUpPoint[1],pickUpPoint[2],
            pickUpPoint[3],pickUpPoint[4],pickUpPoint[5],moveRet);

        if(4 != moveRet && 5 != moveRet)
        {
            _shouldRun = false;
            Log::error(USER_LOG,  "{} {}", Globalization("[Robot]"), Globalization("Failed to move to the pick-up lifting point"));
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the move to pick-up lifting point, sign:{}",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else if (_isPaused || _isStopped)
            {
                // 中途被暂停或者停止
                return 0;
            }
            else
            {
                Log::info(USER_LOG, "[Robot] Move to pick-up lifting point successfully");
                context->setState(make_shared<PlacedTransitionPos1>());
                return 0;
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PlacedTransitionPos1::handle(PalletInsManagement* context)
{
    int moveRet  = 0;
    bool enable = false;         // 当前点是否使能
    bool enable_lift = false;    // 当前点是否与升降轴联动
    Pose3D rpy_pose_l;
    Pose3D rpy_pose_r;
    std::vector<double> pose;    // 过渡点1

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        _isStopped = false;
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_enable;
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_lift;
            pose = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_world;
        }
        else
        {
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_enable;
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_lift;
            pose = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_world;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 1 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }

            calLiftingColumnHeight();
            Log::info(USER_LOG, "[Pallet] Way point 1 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            bool should_movel = false;
            if(enable_lift && PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
            {
                if(PalletGlobalValue::s_eaxisMove)
                {
                    std::string wobj = "";
                    if(enable_lift) { wobj = "base"; }

                    Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                    Pose3D ptemp(pose[0] / 1000, pose[1] / 1000, pose[2] / 1000,
                        pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
                    Pose3D pmove = poseTransform(pbaseT, ptemp);
                    Log::info(USER_LOG, "[Pallet] The coordinates of the way point 1 after calculation: {},{},{},{},{},{}",
                        pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                    std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                    moveRet = _robotPtr->movelEaxis(pv, _epose, PalletGlobalValue::s_robotInfo.vMoveL * 0.7, PalletGlobalValue::s_eaxisConfig.eaxisSpeed,
                                                    PalletGlobalValue::s_robotInfo.aMoveL * 0.7, PalletGlobalValue::s_robotInfo.maxRad, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName, wobj, false);
                    if(4 != moveRet && 5 != moveRet)
                    {
                        _shouldRun = false;
                        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 1"));
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    else
                    {
                        if(SystemState::ERROR == g_Status.system_state_current)
                        {
                            Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 1, sign:{}",
                                SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                            _shouldRun = false;
                        }
                        else if(SystemState::REDY == g_Status.system_state_current)
                        {
                            Log::info(USER_LOG, "[Pallet] Stop signal is received during the move to way point 1");
                            _shouldRun = false;
                        }
                        else if (_isPaused || _isStopped)
                        {
                            // 中途被暂停或者停止, 保持当前状态, 继续时重发该指令
                            return 0;
                        }
                        else
                        {
                            PalletGlobalValue::s_eaxisMove = false;
                            Log::info(USER_LOG, "[Pallet] Move to way point 1 successfully");
                            context->setState(make_shared<PlacedTransitionPos2>());
                            return 0;
                        }
                    }
                }
                else {
                    Log::info(USER_LOG, "[Pallet] Way point 1 does not require the lifting column to be moved");
                    should_movel = true;
                }
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] Way point 1 does not require the lifting column to be moved");
                should_movel = true;
            }

            if(should_movel)
            {
                Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                Pose3D ptemp(
                    pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
                Pose3D pmove = poseTransform(pbaseT, ptemp);
                Log::info(USER_LOG,"[Pallet] The coordinates of the way point 1 after calculation: {},{},{},{},{},{}",
                    pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                    pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;

                vector<double> curPos;
                double scalingFactor = 0.7;
                _robotPtr->getTcpPose(curPos);
                if(std::abs(curPos[0] - pose[0]) + std::abs(curPos[1] - pose[1]) + std::abs(curPos[2] - pose[2]) > 1.0)
                    scalingFactor = 0.9;
                else
                    scalingFactor = 0.7;

                moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL * scalingFactor, PalletGlobalValue::s_robotInfo.aMoveL * scalingFactor, "", "", false, PalletGlobalValue::s_robotInfo.maxRad);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 1"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 1, sign:{}",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        // 中途被暂停或者停止
                        return 0;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Pallet] Moved to way point 1 successfully");
                        context->setState(make_shared<PlacedTransitionPos2>());
                        return 0;
                    }
                }
            }
        }
        else {
            context->setState(make_shared<PlacedTransitionPos2>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PlacedTransitionPos2::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    bool enable = false;         // 当前点是否使能
    bool enable_lift = false;    // 当前点是否与升降轴联动
    std::vector<double> pose;    // 过渡点2
    Pose3D rpy_pose_l;
    Pose3D rpy_pose_r;

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        _isStopped = false;
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_enable;
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_lift;
            pose        = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_world;
        }
        else
        {
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_enable;
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_lift;
            pose        = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_world;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 2 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            calLiftingColumnHeight();
            Log::info(USER_LOG, "[Pallet] Way point 2 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            bool should_movel = false;
            if(enable_lift && PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
            {
                Log::info(USER_LOG,"[Pallet] Check if the current height needs to be raised, layer:{}, boxh:{}, shouldDoH:{}, g_LigtingHeight:{}",
                    PalletGlobalValue::s_layer,g_user_station_info.leftBoxConfig.h,g_user_station_info.eaxisHeight,g_LigtingHeight);
                // 先判断当前箱子码的层数的高度是否需要升降
                if(PalletGlobalValue::s_eaxisMove)
                {
                    std::string wobj = "";
                    if(enable_lift) { wobj = "base"; }
                    Log::info(USER_LOG, "[Pallet] Way point 2 requires the linkage of lifting column");
                    Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                    Pose3D ptemp(pose[0] / 1000, pose[1] / 1000, pose[2] / 1000,
                        pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
                    Pose3D pmove = poseTransform(pbaseT, ptemp);
                    Log::info(USER_LOG,"[Pallet] The coordinates of the way point 2 after calculation: {},{},{},{},{},{}",
                        pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                    std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                    moveRet = _robotPtr->movelEaxis(pv, _epose, PalletGlobalValue::s_robotInfo.vMoveL * 0.7, PalletGlobalValue::s_eaxisConfig.eaxisSpeed,
                                                    PalletGlobalValue::s_robotInfo.aMoveL * 0.7, PalletGlobalValue::s_robotInfo.maxRad, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName, wobj, false);
                    if(4 != moveRet && 5 != moveRet)
                    {
                        _shouldRun = false;
                        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 2"));
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    else
                    {
                        if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                        {
                            Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 2, sign:{}",
                                SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                            _shouldRun = false;
                        }
                        else if (_isPaused || _isStopped)
                        {
                            // 中途被暂停或者停止
                            return 0;
                        }
                        else
                        {
                            PalletGlobalValue::s_eaxisMove = false;
                            Log::info(USER_LOG, "[Pallet] Move to way point 2 successfully");
                            context->setState(make_shared<PlacedTransitionPos3>());
                            return 0;
                        }
                    }
                }
                else
                {    // 升降台高度合适，无需升降
                    Log::info(USER_LOG, "[Pallet] Way point 2 does not require the lifting column to be moved");
                    should_movel = true;
                }
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] Way point 2 does not require the lifting column to be moved");
                should_movel = true;
            }
            if(should_movel)
            {
                Log::info(USER_LOG, "[Pallet] Move to way point 2");
                Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                Pose3D ptemp(
                    pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
                Pose3D pmove = poseTransform(pbaseT, ptemp);
                Log::info(USER_LOG, "[Pallet] The coordinates of the way point 2 after calculation: {},{},{},{},{},{}",
                    pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                    pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;

                vector<double> curPos;
                double scalingFactor = 0.7;
                _robotPtr->getTcpPose(curPos);
                if(std::abs(curPos[0] - pose[0]) + std::abs(curPos[1] - pose[1]) + std::abs(curPos[2] - pose[2]) > 1.0)
                    scalingFactor = 0.9;
                else
                    scalingFactor = 0.7;

                moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL * scalingFactor, PalletGlobalValue::s_robotInfo.aMoveL * scalingFactor, "", "", false, PalletGlobalValue::s_robotInfo.maxRad);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 2"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 2",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        // 中途被暂停或者停止
                        return 0;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Pallet] Moved to way point 2 successfully");
                        context->setState(make_shared<PlacedTransitionPos3>());
                        return 0;
                    }
                }
            }
        }
        else {
            context->setState(make_shared<PlacedTransitionPos3>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PlacedTransitionPos3::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    bool enable = false;         // 当前点是否使能
    bool enable_lift = false;    // 当前点是否与升降轴联动
    std::vector<double> pose;    // 过渡点3
    Pose3D rpy_pose_l;
    Pose3D rpy_pose_r;

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        _isStopped = false;
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_enable;
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_lift;
            pose = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_world;
        }
        else if(2 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_enable;
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_lift;
            pose = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_world;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 3 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            calLiftingColumnHeight();
            Log::info(USER_LOG, "[Pallet] Way point 3 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            bool should_movel = false;
            if(enable_lift && PalletGlobalValue::s_eaxisConfig.use && g_user_station_info.enableColumn)
            {
                Log::info(USER_LOG,"[Pallet] Check if the current height needs to be raised, layer:{}, boxh:{}, shouldDoH:{}, g_LigtingHeight:{}",
                    PalletGlobalValue::s_layer,g_user_station_info.leftBoxConfig.h,g_user_station_info.eaxisHeight,g_LigtingHeight);
                // 先判断当前箱子码的层数的高度是否需要升降
                if(PalletGlobalValue::s_eaxisMove)
                {
                    std::string wobj = "";
                    if(enable_lift) { wobj = "base"; }
                    Log::info(USER_LOG, "[Pallet] Way point 3 requires the linkage of lifting column");
                    Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                    Pose3D ptemp(pose[0] / 1000,pose[1] / 1000,pose[2] / 1000,
                        pose[3] / 180 * M_PI,pose[4] / 180 * M_PI,pose[5] / 180 * M_PI);
                    Pose3D pmove = poseTransform(pbaseT, ptemp);
                    Log::info(USER_LOG,"[Pallet] The coordinates of the way point 3 after calculation: {},{},{},{},{},{}",
                        pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                    std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                    moveRet = _robotPtr->movelEaxis(
                        pv, _epose, PalletGlobalValue::s_robotInfo.vMoveL * 0.7, PalletGlobalValue::s_eaxisConfig.eaxisSpeed, PalletGlobalValue::s_robotInfo.aMoveL * 0.7, PalletGlobalValue::s_robotInfo.maxRad, PalletGlobalValue::s_eaxisConfig.eaxisSchemeName, wobj, false);
                    if(4 != moveRet && 5 != moveRet)
                    {
                        _shouldRun = false;
                        Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 3"));
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    else
                    {
                        if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                        {
                            Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 3",
                                SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                            _shouldRun = false;
                        }
                        else if (_isPaused || _isStopped)
                        {
                            // 中途被暂停或者停止
                            return 0;
                        }
                        else
                        {
                            PalletGlobalValue::s_eaxisMove = false;
                            Log::info(USER_LOG, "[Pallet] Move to way point 3 successfully");
                            context->setState(make_shared<DiagonalTransitionPos1>());
                            return 0;
                        }
                    }
                }
                else
                {
                    Log::info(USER_LOG, "[Pallet] Way point 3 does not require the lifting column to be moved");
                    should_movel = true;
                }
            }
            else
            {
                Log::info(USER_LOG, "[Pallet] Way point 3 does not require the lifting column to be moved");
                should_movel = true;
            }

            if(should_movel)
            {
                Log::info(USER_LOG, "[Pallet] Move to way point 3");
                Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
                Pose3D ptemp(
                    pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
                Pose3D pmove = poseTransform(pbaseT, ptemp);
                Log::info(USER_LOG,"[Pallet] The coordinates of the way point 3 after calculation: {},{},{},{},{},{}",
                    pmove[0],pmove[1],pmove[2],pmove[3],pmove[4],pmove[5]);
                std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
                if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                    pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;

                vector<double> curPos;
                double scalingFactor = 0.7;
                _robotPtr->getTcpPose(curPos);
                if(std::abs(curPos[0] - pose[0]) + std::abs(curPos[1] - pose[1]) + std::abs(curPos[2] - pose[2]) > 1.0)
                    scalingFactor = 0.9;
                else
                    scalingFactor = 0.7;

                moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL * scalingFactor, PalletGlobalValue::s_robotInfo.aMoveL * scalingFactor, "", "", false, PalletGlobalValue::s_robotInfo.maxRad);
                if(4 != moveRet && 5 != moveRet)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Failed to move to way point 3"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                else
                {
                    if(SystemState::ERROR == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 3",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if(SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG, "[Pallet] Stop signal is received during the move to way point 3");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        // 中途被暂停或者停止, 保持当前状态, 继续时重发该指令
                        return 0;
                    }
                    else
                    {
                        Log::info(USER_LOG, "[Pallet] Moved to way point 3 successfully");
                        context->setState(make_shared<DiagonalTransitionPos1>());
                        return 0;
                    }
                }
            }
        }
        else {
            context->setState(make_shared<DiagonalTransitionPos1>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int DiagonalTransitionPos1::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        _isStopped = false;
        /// 计算放置近进点（斜向）
        Pose3D list_pos;      // 放置点
        Pose3D list_near;     // 放置近进点（斜向）
        Pose3D putNearpose;   // 放置渐进点（斜向）
        Pose3D putOffset;     // 放置渐进点（高度）
        Pose3D putPose;       // 放置点
        Pose3D putUp;         // 放置抬升点
        Pose3D dirTrans;
        Pose3D pose_wobj;
        int boxHeight = 0;
        int layerTolerance = 0;
        int layer = 0;
        // 计算渐近点,放置点和抬升点
        // 在其他过程计算 一旦暂停会导致点位是下一个箱子的点位
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            int boxIndex = g_PalletCounter.currentLayer_box_l;
            if(1 == s_layerTypeLeft)
            {
                if(boxIndex < 0 || boxIndex >= (int)PalletGlobalValue::s_putPoseLeftA.size()
                        || boxIndex >= (int)PalletGlobalValue::s_put1PoseLeftA.size())
                {
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The placement point is out of range"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                list_pos  = PalletGlobalValue::s_putPoseLeftA[boxIndex];
                list_near = PalletGlobalValue::s_put1PoseLeftA[boxIndex];
            }
            else
            {
                if(boxIndex < 0 || boxIndex >= (int)PalletGlobalValue::s_putPoseLeftB.size()
                        || boxIndex >= (int)PalletGlobalValue::s_put1PoseLeftB.size())
                {
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The placement point is out of range"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                list_pos  = PalletGlobalValue::s_putPoseLeftB[boxIndex];
                list_near = PalletGlobalValue::s_put1PoseLeftB[boxIndex];
            }

            boxHeight = g_user_station_info.leftBoxConfig.h;
            layerTolerance = s_layerToleranceLeft;
            dirTrans = computeDirPose(g_user_station_info.leftBoxConfig.dir);
            layer = g_PalletCounter.leftCur_layer;

            for (int i = 0; i < 6; i++) {
                if(i < 3)
                    pose_wobj[i] = PalletGlobalValue::s_lWorkPiece[i] / 1000.0;
                else
                   pose_wobj[i] =  PalletGlobalValue::s_lWorkPiece[i] / 180.0 * M_PI;
            }
        }
        else
        {
            int boxIndex = g_PalletCounter.currentLayer_box_r;
            if(1 == s_layerTypeRight)
            {
                if(boxIndex < 0 || boxIndex >= (int)PalletGlobalValue::s_putPoseRightA.size()
                        || boxIndex >= (int)PalletGlobalValue::s_put1PoseRightA.size())
                {
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The placement point is out of range"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                list_pos  = PalletGlobalValue::s_putPoseRightA[boxIndex];
                list_near = PalletGlobalValue::s_put1PoseRightA[boxIndex];
            }
            else
            {
                if(boxIndex < 0 || boxIndex >= (int)PalletGlobalValue::s_putPoseRightB.size()
                        || boxIndex >= (int)PalletGlobalValue::s_put1PoseRightB.size())
                {
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The placement point is out of range"));
                    context->stop();
                    context->setPalletLoop(false);
                    return -1;
                }
                list_pos  = PalletGlobalValue::s_putPoseRightB[boxIndex];
                list_near = PalletGlobalValue::s_put1PoseRightB[boxIndex];
            }

            boxHeight = g_user_station_info.rightBoxConfig.h;
            layerTolerance = s_layerToleranceRight;
            dirTrans = computeDirPose(g_user_station_info.rightBoxConfig.dir);
            layer = g_PalletCounter.rightCur_layer;

            for (int i = 0; i < 6; i++) {
                if(i < 3)
                    pose_wobj[i] = PalletGlobalValue::s_rWorkPiece[i] / 1000;
                else
                   pose_wobj[i] =  PalletGlobalValue::s_rWorkPiece[i] / 180 * M_PI;
            }
        }
        Log::info(USER_LOG, "[Pallet] pose_wobj x:{}, y:{}, z:{} rx:{}, ry:{}, rz:{}",pose_wobj[0], pose_wobj[1], pose_wobj[2], pose_wobj[3], pose_wobj[4], pose_wobj[5]);
        // 放置渐进点（斜向）
        putNearpose = computePutNear(list_pos, list_near, dirTrans, boxHeight * 0.001, layer);
        // 放置渐进点（高度）
        putOffset   = computePutOffset(list_pos, dirTrans, boxHeight * 0.001, layer, layerTolerance);
        // 放置点
        putPose     = computePutPose(list_pos, dirTrans, boxHeight * 0.001, layer, layerTolerance);
        // 放置抬升点
        putUp       = computePutUp(list_pos, dirTrans, boxHeight * 0.001, layer, layerTolerance);
        s_putNearpose = poseTransform(pose_wobj, putNearpose);
        s_putOffset = poseTransform(pose_wobj, putOffset);
        s_putPose = poseTransform(pose_wobj, putPose);
        s_putUp = poseTransform(pose_wobj, putUp);
        // 处理翻转问题：仅对接近 ±π 的 RX 归一化为 +π，对接近 0 的 RY 归零
        auto normalizePose = [](Pose3D& pose) {
            if(std::abs(std::abs(pose[3]) - M_PI) < 0.1)
                pose[3] = M_PI;
            if(std::abs(pose[4]) < 0.1)
                pose[4] = 0;
        };
        normalizePose(s_putNearpose);
        normalizePose(s_putOffset);
        normalizePose(s_putPose);
        normalizePose(s_putUp);

        std::vector<double> pose;
        for(int j = 0; j < 6; j++)
        {
            // 渐进点赋值
            pose.push_back(s_putNearpose[j]);
        }

        /// 开始移动
        moveRet = _robotPtr->movel(pose, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", false, PalletGlobalValue::s_robotInfo.rad);
        Log::debug(USER_LOG,"[Robot] place progressive point (slant) ({},{},{},{},{},{}) result:{}",
                pose[0],pose[1],pose[2],pose[3],pose[4],pose[5],moveRet);
        if(4 != moveRet && 5 != moveRet)
        {
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to place progressive point (slant) failed"));
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the move to place progressive point (slant),",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else if (_isPaused || _isStopped)
            {
                // 中途被暂停或者停止
                return 0;
            }
            else
            {
                Log::info(USER_LOG, "[Robot] Move to place progressive point (slant) was successful");
                context->setState(make_shared<DiagonalTransitionPos2>());
                return 0;
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int DiagonalTransitionPos2::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        _isStopped = false;
        std::vector<double> pose;
        for(int j = 0; j < 6; j++)
        {
            // 偏移点赋值
            pose.push_back(s_putOffset[j]);
        }

        /// 开始移动
        moveRet = _robotPtr->movel(pose, PalletGlobalValue::s_robotInfo.vMoveL * 0.7, PalletGlobalValue::s_robotInfo.aMoveL * 0.8, "", "", false, PalletGlobalValue::s_robotInfo.minRad);
        Log::info(USER_LOG,"[Robot] place progressive point (height)({},{},{},{},{},{}) result:{}",
                pose[0],pose[1],pose[2],pose[3],pose[4],pose[5],moveRet);
        if(4 != moveRet && 5 != moveRet)
        {
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to place progressive point (height) failed"));
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the move to place progressive point (height)",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else if(SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG, "[Pallet] Stop signal is received during the move to place progressive point (height)");
                _shouldRun = false;
            }
            else if (_isPaused || _isStopped)
            {
                // 中途被暂停或者停止, 保持当前状态, 继续时重发该指令
                return 0;
            }
            else
            {
                Log::info(USER_LOG, "[Robot] Move to place progressive point (height) was successful");
                context->setState(make_shared<PlacedPos>());
                return 0;
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PlacedPos::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    _isStopped = false;
    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        /// 计算放置点
        std::vector<double> pose;
        for(int j = 0; j < 6; j++)
        {
            // 放置点赋值
            pose.push_back(s_putPose[j]);
        }

        /// 开始移动
        moveRet = _robotPtr->movel(pose, PalletGlobalValue::s_robotInfo.vMoveL * 0.5, PalletGlobalValue::s_robotInfo.aMoveL * 0.5, "", "", false, 0);
        Log::info(USER_LOG,"[Robot] place point ({},{},{},{},{},{}) result:{}",
                pose[0],pose[1],pose[2],pose[3],pose[4],pose[5],moveRet);
        if(4 != moveRet && 5 != moveRet)
        {
            _shouldRun = false;
            Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to place point failed"));
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the move to the place point",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else if (_isPaused || _isStopped)
            {
                // 中途被暂停或者停止
                return 0;
            }
            else
            {
                int releaseResult = manualSucker(SUCKER_OFF);
                int airOnResult = _robotPtr->setOutIO(g_sucker_info.outAir, 1);
                int count = 1;
                while(suckersVacuumState())
                {
                    if(_isPaused || _isStopped)
                        return 0;
                    usleep(1000);
                    count++;
                    if(count > g_user_station_info.pickWaitTime) { break; }
                }

                count = 0;
                while(count <= g_user_station_info.releaseDelayTime)
                {
                    if(_isPaused || _isStopped)
                        return 0;
                    usleep(1000);
                    count++;
                }

                int airOffResult = _robotPtr->setOutIO(g_sucker_info.outAir, 0);
                Log::info(USER_LOG, "[Pallet] Release the sucker results:{}", releaseResult);
                if(4 != releaseResult || 4 != airOnResult || 4 != airOffResult)
                {
                    _shouldRun = false;
                    Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("Sucker exhaust failure"));
                }
                else
                {
                    // 末端负载减少, 需要重新修改坐标系
                    vector<double> pay_load = {0,0,0,0};
                    _robotPtr->setLoadData(pay_load);
                    Log::info(USER_LOG, "[Pallet] Move to the place point successfully, the jet will be turned on");

                    if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                    {
                        Log::info(USER_LOG,"[Pallet] {} signal is received when the sucker is released",
                            SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                        _shouldRun = false;
                    }
                    else if (_isPaused || _isStopped)
                    {
                        return 0;
                    }
                    else
                    {
                        if(1 == PalletGlobalValue::s_startPalletType)
                        {
                            g_PalletCounter.leftCur_count++;    // 左垛当前箱 : Int
                            g_PalletCounter.leftBox_sum++;      // 左垛累箱数 : Int
                            Log::info(USER_LOG, "[Pallet] Boxes number of left stack:{}, boxes cumulative number of left stack:{}",
                                        g_PalletCounter.leftCur_count, g_PalletCounter.leftBox_sum);
                        }
                        else
                        {
                            g_PalletCounter.rightCur_count++;    // 右垛当前箱 : Int
                            g_PalletCounter.rightBox_sum++;      // 右垛累箱数 : Int
                            Log::info( USER_LOG,"[Pallet] Boxes number of right stack:{}, boxes cumulative number of right stack:{}",
                                        g_PalletCounter.rightCur_count, g_PalletCounter.rightBox_sum);
                        }
                        // 历史箱数 : Int
                        g_PalletCounter.history_box = g_PalletCounter.leftBox_sum + g_PalletCounter.rightBox_sum;
                        Log::info(USER_LOG, "[Pallet] Historical number:{}", g_PalletCounter.history_box);
                        // 每次码完将当前层当前箱(箱子序号,从0开始)加加
                        if(1 == PalletGlobalValue::s_startPalletType)
                            g_PalletCounter.currentLayer_box_l++;    // 左垛当前层的当前箱
                        else
                            g_PalletCounter.currentLayer_box_r++;    // 右垛当前层的当前箱

                        /// 保存
                        System::getInstance()->setSystemMap("current_stacking", PalletGlobalValue::s_startPalletType);
                        System::getInstance()->updateSystemMap();

                        context->setState(make_shared<PlacedUpPos>());
                        return 0;
                    }
                }
            }
        }
    }
    else if (SystemState::Pause == g_Status.system_state_current) {
        return 0;
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PlacedUpPos::handle(PalletInsManagement *context)
{
    int moveRet = 0;
    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        std::vector<double> pose;
        for(int j = 0; j < 6; j++)
        {
            // 放置抬升点赋值
            pose.push_back(s_putUp[j]);
        }
        /// 开始移动
        moveRet = _robotPtr->movel(pose, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", false, PalletGlobalValue::s_robotInfo.rad);
        Log::info(USER_LOG,"[Robot] movel({},{},{},{},{},{}) to place lifting point result:{}",
            pose[0],pose[1],pose[2],pose[3],pose[4],pose[5],moveRet);

        if(4 != moveRet && 5 != moveRet)
        {
            Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to place lifting point failed"));
            _shouldRun = false;
            context->stop();
            context->setPalletLoop(false);
            return -1;
        }
        else
        {
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the move to place lifting point",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun = false;
            }
            else if (_isPaused || _isStopped)
            {
                // 中途被暂停或者停止
                return 0;
            }
            else
            {
                Log::info(USER_LOG, "[Robot] Move to the place lifting point was successful");
                context->setState(make_shared<BackTransitionPos1>());
                return 0;
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int BackTransitionPos1::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    bool enable = false;    // 当前点是否使能
    bool enable_lift = false;    // 当前点是否与升降轴联动
    std::vector<double> pose;                   // 过渡点3_1
    _isStopped = false;

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_enable;
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_lift;
            pose = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp3_world;
        }
        else if(2 == PalletGlobalValue::s_startPalletType)
        {
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_enable;
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_lift;
            pose = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp3_world;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 3 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }

            Log::info(USER_LOG, "[Pallet] Move to way point 2_1 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
            Pose3D ptemp(pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
            Pose3D pmove = poseTransform(pbaseT, ptemp);
            Log::info(USER_LOG, "[Pallet] The coordinates of the way point 3_1 after calculation: {},{},{},{},{},{}", pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]);
            std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
            if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;
            vector<double> joints;
            for (int i = 0; i < 6; ++i) {
                joints.push_back(g_user_station_info.startJoint[i]/180*M_PI);
            }
            moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", false, PalletGlobalValue::s_robotInfo.rad);
            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to way point 3_1 failed"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 3_1",
                              SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Pallet] Moved to way point 3_1 successfully");
                    context->setState(make_shared<BackTransitionPos2>());
                    return 0;
                }
            }
        }
        else {
            context->setState(make_shared<BackTransitionPos2>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int BackTransitionPos2::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    bool enable = false;         // 当前点是否使能
    bool enable_lift = false;    // 当前点是否与升降轴联动
    std::vector<double> pose;    // 过渡点2_1
    _isStopped = false;

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_lift;
            pose = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_world;
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp2_enable;
        }
        else
        {
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_lift;
            pose = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_world;
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp2_enable;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 2 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;;
            }

            Log::info(USER_LOG, "[Robot] Move to way point 2_1 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
            Pose3D ptemp(
                        pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
            Pose3D pmove = poseTransform(pbaseT, ptemp);
            Log::info(
                        USER_LOG, "[Pallet] The coordinates of the way point 2_1 after calculation: {},{},{},{},{},{}", pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]);
            std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
            if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;
            vector<double> joints;
            for (int i = 0; i < 6; ++i) {
                joints.push_back(g_user_station_info.startJoint[i]/180*M_PI);
            }
            moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", false, PalletGlobalValue::s_robotInfo.maxRad);
            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to way point 2_1 failed"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG, "[Pallet] {} signal is received during the move to way point 2_1",
                              SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Pallet] Moved to way point 2_1 successfully");
                    context->setState(make_shared<BackTransitionPos3>());
                    return 0;
                }
            }
        }
        else {
            context->setState(make_shared<BackTransitionPos3>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int BackTransitionPos3::handle(PalletInsManagement* context)
{
    int moveRet = 0;
    bool enable = false;          // 当前点是否使能
    bool enable_lift = false;     // 当前点是否与升降轴联动
    std::vector<double> pose;     // 过渡点1_1
    _isStopped = false;

    if(SystemState::Runing == g_Status.system_state_current && _robotPtr != nullptr)
    {
        if(1 == PalletGlobalValue::s_startPalletType)
        {
            enable_lift = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_lift;
            pose = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_world;
            enable = PalletGlobalValue::s_leftWayPoints._wayPoint_tcp1_enable;
        }
        else
        {
            enable_lift = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_lift;
            pose = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_world;
            enable = PalletGlobalValue::s_rightWayPoints._wayPoint_tcp1_enable;
        }

        if(enable)
        {
            if(pose.size() == 0)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Pallet]"), Globalization("The position of way point 1 is empty"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }

            Log::info(USER_LOG, "[Robot] Move to way point 1_1 ({},{},{},{},{},{})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
            Pose3D pbaseT(0, 0, PalletGlobalValue::s_adjustHeight / 1000, 0, 0, 0);
            Pose3D ptemp(pose[0] / 1000, pose[1] / 1000, pose[2] / 1000, pose[3] / 180 * M_PI, pose[4] / 180 * M_PI, pose[5] / 180 * M_PI);
            Pose3D pmove = poseTransform(pbaseT, ptemp);
            Log::info(USER_LOG, "[Pallet] The coordinates of the way point 1_1 after calculation: {},{},{},{},{},{}", pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]);
            std::vector<double> pv{pmove[0], pmove[1], pmove[2], pmove[3], pmove[4], pmove[5]};
            if(pv[2] - g_LigtingHeight > PalletGlobalValue::s_robotInfo.maxHeight / 1000.0)
                pv[2] = PalletGlobalValue::s_robotInfo.maxHeight / 1000.0 + g_LigtingHeight;
            vector<double> joints;
            for (int i = 0; i < 6; ++i) {
                joints.push_back(g_user_station_info.startJoint[i]/180*M_PI);
            }
            moveRet = _robotPtr->movel(pv, PalletGlobalValue::s_robotInfo.vMoveL, PalletGlobalValue::s_robotInfo.aMoveL, "", "", false, PalletGlobalValue::s_robotInfo.maxRad);
            if(4 != moveRet && 5 != moveRet)
            {
                _shouldRun = false;
                Log::error(USER_LOG, "{} {}", Globalization("[Robot]"), Globalization("Move to way point 1_1 failed"));
                context->stop();
                context->setPalletLoop(false);
                return -1;
            }
            else
            {
                if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
                {
                    Log::info(USER_LOG,"[Pallet] {} signal is received during the move to way point 1_1",
                              SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                    _shouldRun = false;
                }
                else if (_isPaused || _isStopped)
                {
                    // 中途被暂停或者停止
                    return 0;
                }
                else
                {
                    Log::info(USER_LOG, "[Pallet] Moved to way point 1_1 successfully");
                    time(&s_endTime);
                    s_loopTime = s_endTime - s_startTime;
                    context->setOneLoopFin(true);
                    if(PalletGlobalValue::s_doubleLine)
                        context->setState(make_shared<StartPos>());
                    else
                        context->setState(make_shared<PickTransitionPos1>());
                    return 0;
                }
            }
        }
        else {
            time(&s_endTime);
            s_loopTime = s_endTime - s_startTime;
            context->setOneLoopFin(true);
            if(PalletGlobalValue::s_doubleLine)
                context->setState(make_shared<StartPos>());
            else
                context->setState(make_shared<PickTransitionPos1>());
            return 0;
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}

int PickDoubleIOWait::handle(PalletInsManagement *context)
{
    if(_robotPtr != nullptr && SystemState::Runing == g_Status.system_state_current)
    {
        if(_isPaused || _isStopped)
            return 0;
        Log::info(USER_LOG, "[Pallet]Wait for the pack up signal and the pallet arrival signal ...");
        // 切换顺序
        static int lastPalletType = 2;
        // 双线
        while(true)
        {
            if(_isPaused || _isStopped)
                return 0;
            if(SystemState::ERROR == g_Status.system_state_current || SystemState::REDY == g_Status.system_state_current)
            {
                Log::info(USER_LOG,"[Pallet] {} signal is received during the while waiting for the reclaiming signal",
                    SystemState::Pause == g_Status.system_state_current ? "pause" : "error");
                _shouldRun  = false;
                break;
            }

            lastPalletType = (lastPalletType == 1) ? 2 : 1;
            // 仿真
            if(PalletGlobalValue::s_simulation)
            {
                if(g_Status.enable_left && g_Status.left_state_current != SignalState::Full && g_Status.left_state_current == SignalState::Running && lastPalletType == 1)
                {
                    int idx = g_PalletCounter.leftCur_layer - 1;
                    if(idx < 0 || idx >= (int)s_layerTypesLeft.size()) {
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    PalletGlobalValue::s_startPalletType = 1;
                    StackingState::s_layerTypeLeft = s_layerTypesLeft.at(idx);
                }
                else if(g_Status.enable_right && g_Status.right_state_current != SignalState::Full && g_Status.right_state_current == SignalState::Running && lastPalletType == 2)
                {
                    int idx = g_PalletCounter.rightCur_layer - 1;
                    if(idx < 0 || idx >= (int)s_layerTypesRight.size()) {
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    PalletGlobalValue::s_startPalletType = 2;
                    StackingState::s_layerTypeRight = s_layerTypesRight.at(idx);
                }
                else
                {
                    usleep(100000);
                    continue;
                }

                context->setState(make_shared<PickTransitionPos1>());
                return 0;
            }
            else
            {
                if(1 == g_Status.io_pick_in && 1 == g_Status.io_l_arrive_in
                        && g_Status.enable_left && g_Status.left_state_current != SignalState::Full && g_Status.left_state_current == SignalState::Running && lastPalletType == 1)
                {
                    int idx = g_PalletCounter.leftCur_layer - 1;
                    if(idx < 0 || idx >= (int)s_layerTypesLeft.size()) {
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    PalletGlobalValue::s_startPalletType = 1;
                    StackingState::s_layerTypeLeft = s_layerTypesLeft.at(idx);
                }
                else if(1 == g_Status.io_pickRight_in && 1 == g_Status.io_r_arrive_in
                        && g_Status.enable_right && g_Status.right_state_current != SignalState::Full && g_Status.right_state_current == SignalState::Running && lastPalletType == 2)
                {
                    int idx = g_PalletCounter.rightCur_layer - 1;
                    if(idx < 0 || idx >= (int)s_layerTypesRight.size()) {
                        context->stop();
                        context->setPalletLoop(false);
                        return -1;
                    }
                    PalletGlobalValue::s_startPalletType = 2;
                    StackingState::s_layerTypeRight = s_layerTypesRight.at(idx);
                }
                else
                {
                    usleep(100000);
                    continue;
                }

                context->setState(make_shared<PickTransitionPos1>());
                return 0;
            }
        }
    }

    context->stop();
    context->setPalletLoop(false);
    return -2;
}











}
