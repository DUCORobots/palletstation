#pragma once
#include "cmath"
#include "common.h"

#include <iostream>
#include <memory>
#include <vector>

namespace sapp {


struct FinalBoxesAB
{
    std::vector<BoxInfo> boxes_A;
    std::vector<BoxInfo> boxes_B;
};

// 垛型生成类
class StackGeneration
{
public:
    using Ptr = std::shared_ptr<StackGeneration>;

    StackGeneration() {}
    ~StackGeneration() {}

    /**
     * 垛型生成入口(Prepare)
     * @param pallet_info 前端设置的一些垛板,箱子参数
     * @param pack_type 垛型种类
     * @param alignment 对齐模式
     * @param dir 正面方向
     * @param tcp_dir tcp方向: 0-TCP_X轴正;1-TCP_X轴负;2-TCP_Y轴正;3-TCP_Y轴负
     * @param gap: 间隙
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> StackGenerationSolvePrepare(
        const PalletInfo&        pallet_info,
        const PackType&          pack_type,
        const Alignment&         alignment,
        const StackDeg&          stack_deg,
        int                      tcp_dir,
        int gap);

    /**
     * 垛型生成入口
     * @param pallet_info 前端设置的一些垛板,箱子参数
     * @param pack_type A垛型种类
     * @param pack_type B垛型种类
     * @param alignment 对齐模式
     * @param dir 正面方向
     * @param tcp_dir tcp方向: 0-TCP_X轴正;1-TCP_X轴负;2-TCP_Y轴正;3-TCP_Y轴负
     * @param gapA: A间隙
     * @param gapB: B间隙
     * @param ab_edage_alignment: A,B边缘生成对齐
     * @return
     */
    FinalBoxesAB StackGenerationSolve(
        const PalletInfo&        pallet_infoA,
        const PalletInfo&        pallet_infoB,
        const PackType&          pack_type,
        const Alignment&         alignment,
        const PositiveDirection& dir,
        int                      tcp_dir,
        int gapA,
        int gapB,
        bool ab_edage_alignment);

    /**
     * 垛板利用率查询
     * @param boxes 垛型自动生成的所有箱子
     * @param pallet_info  前端设置的一些垛板,箱子参数
     * @return
     */
    float GetCoverRate(const std::vector<BoxInfo>& boxes, const PalletInfo& pallet_info);

private:
    /**
     * 垛型[初始化]生成
     * @param stack_deg 垛型A,B
     * @param pallet_info 垛板,箱子参数
     * @param palletInfo_old 垛板,箱子参数[old]
     * @param pack_type 垛型种类
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> stackGenerator(const PalletInfo& pallet_info, const PalletInfo& palletInfo_old,const PackType& pack_type, const StackDeg& stack_deg);

    /**
     * 纵横式/棋盘式垛型[居中|拉伸]生成
     * @param Allbox
     * @param pallet_info 垛板,箱子参数
     * @param pack_type 垛型种类
     * @param bbx 最大外接边框
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> stackCenterShift(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx);


    std::vector<std::pair<int, BoxInfo>> stackCenterShiftEdge(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx);

    /**
     * 回转式垛型用[居中|拉伸]生成
     * @param Allbox
     * @param bbx
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> convolutedStackCenterShift(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx);

    std::vector<std::pair<int, BoxInfo>> convolutedStackCenterShiftEdge(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx);

    /**
     * 箱子正面方向朝向调整
     * @param Allbox
     * @param dir
     */
    std::vector<BoxInfo> orientAdjust(const std::vector<BoxInfo> Allbox, const PositiveDirection& dir);

private:
    /**
     * @brief 棋盘式生成-初始化
     * @param pallet_info  垛板,箱子参数
     * @param stack_deg 垛型A,B
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> ChessboardGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg);
    /**
     * @brief 纵横式生成-初始化
     * @param pallet_info 垛板,箱子参数
     * @param stack_deg 垛型A,B
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> LengthAndBreadthGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg);
    /**
     * @brief 回转式生成-初始化
     * @param pallet_info 垛板,箱子参数
     * @param stack_deg 垛型A,B
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> ConvolutedGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg);
    /**
     * @brief 所有箱体居中
     * @param boxes 所有箱体
     * @param pallet_info 垛板,箱子参数
     * @param pack_type 垛型A,B
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> CenterShift(
        const std::vector<std::pair<int, BoxInfo>> boxes,
        const PalletInfo&                          pallet_info,
        const PackType&                            pack_type);

    /**
     * @brief 回转式使用，居中/拉伸中心扩散分布
     * @param Allbox
     * @param is_vertical 水平或垂直扩散标志
     * @param bbx
     * @return
     */
    std::vector<BoxInfo> DistributeShift(const std::vector<BoxInfo>& Allbox, bool is_vertical, const BoundingBox& bbx);

    /**
     * 纵横式|棋盘式水平与垂直最大分布调整
     * @param boxes
     * @param is_vertical 垂直或水平标志
     * @param outside_bbox 要扩散到的外边界区域
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> distributeXY(std::vector<std::pair<int, BoxInfo>>& boxes, bool is_vertical, const BoundingBox outside_bbox);

    std::vector<std::pair<int, BoxInfo>> distributeXYEdge(std::vector<std::pair<int, BoxInfo>>& boxes, bool is_vertical, const BoundingBox outside_bbox);

    /**
     * 回转式水平与垂直最大分布调整
     * @param boxes
     * @param outside_bbox 要扩散到的外边界区域
     * @return
     */
    std::vector<std::pair<int, BoxInfo>> ConvolutedDistributeXY(const std::vector<std::pair<int, BoxInfo>>& boxes, const BoundingBox outside_bbox);
    bool                                 _isGeneratorDEBUG  = false;
    bool                                 _isDistributeDEBUG = false;

    int _num=0;
};
}    // namespace sapp
