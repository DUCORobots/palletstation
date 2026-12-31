#ifndef STACKINGSTATE_H
#define STACKINGSTATE_H

#include "RobotManager.h"
#include "common.h"
#include "RobotManager.h"
#include <string>
#include <memory>
#include <vector>

namespace sapp {

class PalletInsManagement;

class StackingState
{
public:
    StackingState();

    // 行为接口
    virtual int handle(PalletInsManagement* context) = 0;

    // 暂停接口
    void pause();
    /**
     * @brief 重发指令(继续)
     */
    void resume(PalletInsManagement* context);

    // 停止接口
    void stop();

    inline void setRobotPointer(std::shared_ptr<s::device::RobotManager> &ptr){_robotPtr = ptr;}

    bool getSuckerState(int value);
    /**
     * @brief 吸盘参数-手动取料/手动放料(释放吸盘)
     * @param io 0-放料, 1-取料
     */
    int manualSucker(int io);

    bool suckersVacuumState();

    void calPayLoad(std::vector<double> &pay_load);

    void calLiftingColumnHeight();

    long getLoopTime();

    s::common::Pose3D computeDirPose(int dir);

    s::common::Pose3D computePutNear(const s::common::Pose3D &lisPose, const s::common::Pose3D &lisNear,
                                     const s::common::Pose3D &dirPose, double boxHeight, int layer);

    s::common::Pose3D computePutOffset(const s::common::Pose3D &lisPose,
                                       const s::common::Pose3D &dirPose, double boxHeight, int layer, int layerTolerance);

    s::common::Pose3D computePutPose(const s::common::Pose3D &lisPose,
                                     const s::common::Pose3D &dirPose, double boxHeight, int layer, int layerTolerance);

    s::common::Pose3D computePutUp(const s::common::Pose3D &lisPose,
                                   const s::common::Pose3D &dirPose, double boxHeight, int layer, int layerTolerance);

    void setLayerTypeLeft(std::vector<int> left);

    void setLayerTypeRight(std::vector<int> right);
public:
    std::shared_ptr<StackingState> _context = nullptr;
    static std::shared_ptr<s::device::RobotManager> _robotPtr;

    std::vector<double> _cartPos;
    std::vector<double> _joints;
    bool _isPaused = false;
    bool _isStopped = false;
    /// 计算放置点相关
    static s::common::Pose3D s_putNearpose;    // 放置渐进点（斜向）
    static s::common::Pose3D s_putOffset;      // 放置渐进点（高度）
    static s::common::Pose3D s_putPose;        // 放置点
    static s::common::Pose3D s_putUp;          // 放置抬升点
    static std::vector<double> _epose;
    static int s_layerToleranceLeft;
    static int s_layerToleranceRight;
    static bool _shouldRun;
    static int s_layerTypeLeft;
    static int s_layerTypeRight;
    static time_t s_startTime;
    static time_t s_endTime;
    static long s_loopTime;
    static std::vector<int> s_layerTypesRight;
    static std::vector<int> s_layerTypesLeft;

};
// 起始位置 双线等待取料位置
class StartPos : public StackingState
{
public:
    StartPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 双线箱子到位IO信号
class PickDoubleIOWait : public StackingState
{
public:
    PickDoubleIOWait(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 取料过渡点位1
class PickTransitionPos1 : public StackingState
{
public:
    PickTransitionPos1(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 取料过渡点位2
class PickTransitionPos2 : public StackingState
{
public:
    PickTransitionPos2(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 取料等待位置
class PickWaitPos : public StackingState
{
public:
    PickWaitPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 单线箱子到位IO信号
class PickIOWait : public StackingState
{
public:
    PickIOWait(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};
// 取料位置
class PickPos : public StackingState
{
public:
    PickPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class OpenPickIO : public StackingState
{
public:
    OpenPickIO(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};


class PickUpliftPos : public StackingState
{
public:
    PickUpliftPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class PlacedTransitionPos1 : public StackingState
{
public:
    PlacedTransitionPos1(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class PlacedTransitionPos2 : public StackingState
{
public:
    PlacedTransitionPos2(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class PlacedTransitionPos3 : public StackingState
{
public:
    PlacedTransitionPos3(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class DiagonalTransitionPos1 : public StackingState
{
public:
    DiagonalTransitionPos1(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class DiagonalTransitionPos2 : public StackingState
{
public:
    DiagonalTransitionPos2(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class PlacedPos : public StackingState
{
public:
    PlacedPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class PlacedUpPos : public StackingState
{
public:
    PlacedUpPos(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};


class BackTransitionPos1 : public StackingState
{
public:
    BackTransitionPos1(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class BackTransitionPos2 : public StackingState
{
public:
    BackTransitionPos2(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};

class BackTransitionPos3 : public StackingState
{
public:
    BackTransitionPos3(){}
    /**
     * @brief 执行动作
     * @return
     */
    int handle(PalletInsManagement* context) override;
};


// 环境类（Context）
class PalletInsManagement {
private:
    std::shared_ptr<StackingState> _currentState = nullptr;
    bool _stopPalletLoop = false;
    bool _oneLoopFin = false;
    bool _isPaused = false;

public:
    PalletInsManagement() : _currentState(std::make_shared<StartPos>()),_isPaused(false) {}

    void setState(std::shared_ptr<StackingState> newState) {
        _currentState = newState;
    }

    int request() {
        return _currentState->handle(this);
    }

    void pause() {
        _isPaused = true;
        _currentState->pause();
    }

    bool isPaused(){
        return _isPaused;
    }

    // 仅清理暂停/停止标记，不向机器人发送恢复指令；用于重新开始码垛或完成复位
    void clearPauseState() {
        _isPaused = false;
        if(_currentState != nullptr)
        {
            _currentState->_isPaused = false;
            _currentState->_isStopped = false;
        }
    }

    void resume() {
        if(_currentState != nullptr)
            _currentState->resume(this);
        _isPaused = false;
    }

    void stop() {
        _isPaused = false;
        _currentState->stop();
    }

    void setPalletLoop(bool loop){
        _stopPalletLoop = loop;
    }

    bool getPalletLoop(){
        return _stopPalletLoop;
    }

    void setOneLoopFin(bool value){
        _oneLoopFin = value;
    }

    bool getOneLoopFin(){
        return _oneLoopFin;
    }

    long getLoopTime()
    {
        return _currentState->getLoopTime();
    }

    void setLayerTypeRight(std::vector<int> right)
    {
        _currentState->setLayerTypeRight(right);
    }

    void setLayerTypeLeft(std::vector<int> left)
    {
        _currentState->setLayerTypeLeft(left);
    }

};

}

#endif // STACKINGSTATE_H
