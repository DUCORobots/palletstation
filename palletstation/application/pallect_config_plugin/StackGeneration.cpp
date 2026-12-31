#include "StackGeneration.h"

using namespace sapp;
const double _eps = 1.0e-9;

#define OPENCV_USED 0    // OPENCV调用标志「提交代码时，置为0;调试时，置为1」
#if OPENCV_USED
#include "opencv2/opencv.hpp"
#endif
#if OPENCV_USED

int  iii = 0;
void imageShow(const std::vector<std::pair<int, BoxInfo>> src, const BoundingBox box1, const BoundingBox box2, const PalletInfo& pallet_info)
{
    cv::Mat ground_img;    // ground_imgSRC:原图
    //  构造一张背景画布: 用于绘制箱子
    ground_img = cv::Mat(pallet_info.d1, pallet_info.d2, CV_8UC3, cv::Scalar(255, 255, 255));    //白色背景
    // 绘制原图
    cv::rectangle(ground_img, cv::Point2f(box1.xmin, box1.ymin), cv::Point2f(box1.xmax, box1.ymax), cv::Scalar(122, 122, 0), 4);    // 浅蓝色边框
    cv::rectangle(ground_img, cv::Point2f(box2.xmin, box2.ymin), cv::Point2f(box2.xmax, box2.ymax), cv::Scalar(0, 0, 255), 4);      // 红色边框

    for(auto box : src)
    {
        cv::Point2f lt(box.second._boundingBox.xmin, box.second._boundingBox.ymin);
        cv::Point2f rb(box.second._boundingBox.xmax, box.second._boundingBox.ymax);
        cv::rectangle(ground_img, lt, rb, cv::Scalar(0, 0, 0), 1);    // 黑色边框
        //        cv::rectangle(ground_img, lt, rb, cv::Scalar(124, 193, 240), -1);    // 黄色填充

        int         len = 20;
        cv::Point2f end_point(
            box.second._xc + len * std::sin(box.second._deg * CV_PI / 180), box.second._yc - len * std::cos(box.second._deg * CV_PI / 180));
        cv::arrowedLine(ground_img, cv::Point2f(box.second._xc, box.second._yc), end_point, cv::Scalar(0, 0, 255), 3, cv::FILLED, 0, 0.5);

        cv::namedWindow("SRC" + std::to_string(iii), cv::WINDOW_NORMAL);
        //        cv::moveWindow("SRC"+std::to_string(ii), 300, 200);    // 将窗口移动到指定的位置(100, 100)
        cv::imshow("SRC" + std::to_string(iii), ground_img);
        cv::waitKey(10);
    }
    cv::waitKey(0);
    iii++;
}

int  jjjj = 0;
void imageShow(const std::vector<std::pair<int, BoxInfo>> src, const PalletInfo& pallet_info)
{
    cv::Mat ground_img;    // ground_imgSRC:原图
    //  构造一张背景画布: 用于绘制箱子
    ground_img = cv::Mat(pallet_info.d1, pallet_info.d2, CV_8UC3, cv::Scalar(255, 255, 255));    //白色背景
    // 绘制原图
    for(auto box : src)
    {
        cv::Point2f lt(box.second._boundingBox.xmin, box.second._boundingBox.ymin);
        cv::Point2f rb(box.second._boundingBox.xmax, box.second._boundingBox.ymax);
        cv::rectangle(ground_img, lt, rb, cv::Scalar(0, 0, 0), 1);    // 黑色边框
        cv::Point2f lt1(box.second._boundingBox.xmin + 2, box.second._boundingBox.ymin + 2);
        cv::Point2f rb1(box.second._boundingBox.xmax - 2, box.second._boundingBox.ymax - 2);
        cv::rectangle(ground_img, lt1, rb1, cv::Scalar(124, 193, 240), -1);    // 黄色填充

        int         len = 20;
        cv::Point2f end_point(
            box.second._xc + len * std::sin(box.second._deg * CV_PI / 180), box.second._yc - len * std::cos(box.second._deg * CV_PI / 180));
        cv::arrowedLine(ground_img, cv::Point2f(box.second._xc, box.second._yc), end_point, cv::Scalar(0, 0, 255), 3, cv::FILLED, 0, 0.5);

        cv::namedWindow("SRC" + std::to_string(jjjj), cv::WINDOW_NORMAL);
        //        cv::moveWindow("SRC"+std::to_string(ii), 300, 200);    // 将窗口移动到指定的位置(100, 100)
        cv::imshow("SRC" + std::to_string(jjjj), ground_img);
        cv::waitKey(10);
    }
    cv::imwrite("/home/zja/桌面/22/"+std::to_string(jjjj)+".png",ground_img);
    cv::waitKey(0);
    jjjj++;
}

int  jjj = 0;
void imageShow(const std::vector<std::pair<int, BoxInfo>> src,const BoundingBox outside_bbox,  const PalletInfo& pallet_info)
{
    cv::Mat ground_img;    // ground_imgSRC:原图
    //  构造一张背景画布: 用于绘制箱子
    ground_img = cv::Mat(pallet_info.d1, pallet_info.d2, CV_8UC3, cv::Scalar(255, 255, 255));    //白色背景
    // 绘制原图
    for(auto box : src)
    {
        cv::Point2f lt(box.second._boundingBox.xmin, box.second._boundingBox.ymin);
        cv::Point2f rb(box.second._boundingBox.xmax, box.second._boundingBox.ymax);
        cv::rectangle(ground_img, lt, rb, cv::Scalar(0, 0, 0), 1);    // 黑色边框
        cv::Point2f lt1(box.second._boundingBox.xmin + 2, box.second._boundingBox.ymin + 2);
        cv::Point2f rb1(box.second._boundingBox.xmax - 2, box.second._boundingBox.ymax - 2);
        cv::rectangle(ground_img, lt1, rb1, cv::Scalar(124, 193, 240), -1);    // 黄色填充

        int         len = 20;
        cv::Point2f end_point(
            box.second._xc + len * std::sin(box.second._deg * CV_PI / 180), box.second._yc - len * std::cos(box.second._deg * CV_PI / 180));
        cv::arrowedLine(ground_img, cv::Point2f(box.second._xc, box.second._yc), end_point, cv::Scalar(0, 0, 255), 3, cv::FILLED, 0, 0.5);
        cv::rectangle(ground_img, cv::Point2f(outside_bbox.xmin,outside_bbox.ymin), cv::Point2f(outside_bbox.xmax,outside_bbox.ymax), cv::Scalar(255, 0, 0), 1);

        cv::namedWindow("SRC" + std::to_string(jjj), cv::WINDOW_NORMAL);
        //        cv::moveWindow("SRC"+std::to_string(ii), 300, 200);    // 将窗口移动到指定的位置(100, 100)
        cv::imshow("SRC" + std::to_string(jjj), ground_img);
        cv::waitKey(10);
    }
    cv::imwrite("/home/zja/Develop/result/"+std::to_string(jjj)+".png",ground_img);
    cv::waitKey(0);
    jjj++;
}

#endif


bool isEqual(double a, double b)
{
    const double epsilon = 1e-9;    // 自定义的阈值
    return std::abs(a - b) < epsilon;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::StackGenerationSolvePrepare(
    const PalletInfo&        pallet_info,
    const PackType&          pack_type,
    const Alignment&         alignment,
    const StackDeg&          stack_deg,
    int                      tcp_dir,
    int gap)
{
    // 根据上下左/右边界调整新的起始点坐标
    sapp::PalletInfo palletInfo = pallet_info;

    // 根据TCP设置参数 1-TCP_X轴正;2-TCP_X轴负;3-TCP_Y轴正;4-TCP_Y轴负
    int length = palletInfo.box_length + gap;
    int width  = palletInfo.box_width + gap;
    if(tcp_dir == 3 || tcp_dir == 4)
    {
        palletInfo.box_width  = width;
        palletInfo.box_length = length;
    }
    else if(tcp_dir == 1 || tcp_dir == 2)
    {
        palletInfo.box_width  = length;
        palletInfo.box_length = width;
    }

    // 基于上下左右边界裁出新的垛板大小，在此画布上码箱子[后续转移前端需处理结果箱子]
    palletInfo.d1 = (pallet_info.d1 - pallet_info.top - pallet_info.bottom);
    palletInfo.d2 = (pallet_info.d2 - pallet_info.left - pallet_info.right);

    int limit_y = palletInfo.d1;
    int limit_x = palletInfo.d2;
    sapp::PalletInfo palletInfo_old = palletInfo;
    if(gap>0)
    {
        palletInfo.d1 = (pallet_info.d1 - pallet_info.top - pallet_info.bottom) + (pallet_info.box_width >= pallet_info.box_length ? pallet_info.box_width : pallet_info.box_length);
        palletInfo.d2 = (pallet_info.d2 - pallet_info.left - pallet_info.right) + (pallet_info.box_width >= pallet_info.box_length ? pallet_info.box_width : pallet_info.box_length);
    }


    // S1:初始化生成
    std::vector<std::pair<int, BoxInfo>> init_boxes;
    switch(stack_deg)
    {
        case StackDeg::Deg0:
            init_boxes  = stackGenerator(palletInfo, palletInfo_old, pack_type, StackDeg::Deg0);
            break;
        case StackDeg::Deg90:
            init_boxes = stackGenerator(palletInfo, palletInfo_old, pack_type, StackDeg::Deg90);
            break;
    }

    // S1.1:移除超界部分的箱子
    if(gap>0)
    {
        auto new_endDeg0 = std::remove_if(init_boxes.begin(), init_boxes.end(),
            [limit_y, limit_x](const auto& item) {
                return item.second._boundingBox.ymax > limit_y || item.second._boundingBox.xmax > limit_x;
            });
        init_boxes.erase(new_endDeg0, init_boxes.end());
    }

    if(init_boxes.empty())
        return {};

    // S2:寻找A,B垛最大包围盒
    BoundingBox                          outer_box;
    std::vector<std::pair<int, BoxInfo>> center_shifted_allboxes;

    center_shifted_allboxes  = CenterShift(init_boxes, palletInfo_old, pack_type);

    // S3:对齐设置
    std::vector<std::pair<int, BoxInfo>> alignment_boxes;
    switch(alignment)
    {
        case Alignment::Center:
            std::sort(center_shifted_allboxes.begin(), center_shifted_allboxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
            });
            outer_box.xmin = center_shifted_allboxes[0].second._boundingBox.xmin;
            std::sort(center_shifted_allboxes.begin(), center_shifted_allboxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.xmax > b.second._boundingBox.xmax;
            });
            outer_box.xmax = center_shifted_allboxes[0].second._boundingBox.xmax;
            std::sort(center_shifted_allboxes.begin(), center_shifted_allboxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
            });
            outer_box.ymin = center_shifted_allboxes[0].second._boundingBox.ymin;
            std::sort(center_shifted_allboxes.begin(), center_shifted_allboxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
            });
            outer_box.ymax = center_shifted_allboxes[0].second._boundingBox.ymax;
            if(pack_type == PackType::LengthAndBreadth || pack_type == PackType::Chessboard)
                alignment_boxes = stackCenterShift(center_shifted_allboxes, outer_box);
            else if(pack_type == PackType::Convoluted)
                alignment_boxes = convolutedStackCenterShift(center_shifted_allboxes, outer_box);
            break;
        case Alignment::Tension:
            outer_box.xmin = 0;
            outer_box.ymin = 0;
            outer_box.xmax = palletInfo_old.d2;
            outer_box.ymax = palletInfo_old.d1;
            if(pack_type == PackType::LengthAndBreadth || pack_type == PackType::Chessboard)
                alignment_boxes = stackCenterShift(center_shifted_allboxes, outer_box);
            else if(pack_type == PackType::Convoluted)
                alignment_boxes = convolutedStackCenterShift(center_shifted_allboxes, outer_box);
            break;
    }

    return alignment_boxes;
}

FinalBoxesAB StackGeneration::StackGenerationSolve(
        const PalletInfo&        pallet_infoA,
        const PalletInfo&        pallet_infoB,
        const PackType&          pack_type,
        const Alignment&         alignment,
        const PositiveDirection& dir,
        int                      tcp_dir,
        int gapA,
        int gapB,
        bool ab_edage_alignment)
{
    // S1:生成垛型A
    std::vector<std::pair<int, BoxInfo>> alignment_boxesA = StackGenerationSolvePrepare(pallet_infoA,pack_type,alignment,StackDeg::Deg0,tcp_dir,gapA);
    // S2:生成垛型B
    std::vector<std::pair<int, BoxInfo>> alignment_boxesB = StackGenerationSolvePrepare(pallet_infoB,pack_type,alignment,StackDeg::Deg90,tcp_dir,gapB);

    std::vector<std::pair<int, BoxInfo>> alignment_boxes_finalA,alignment_boxes_finalB;
    // S3:A,B边缘生成对齐
    if(ab_edage_alignment == true && !alignment_boxesA.empty() && !alignment_boxesB.empty())
    {
        // S3.1:寻找A,B垛最大包围盒
        BoundingBox                          max_bbxAB;

        std::vector<std::pair<int, BoxInfo>> alignment_boxesA_copy = alignment_boxesA;
        std::vector<std::pair<int, BoxInfo>> alignment_boxesB_copy = alignment_boxesB;

        std::sort(alignment_boxesA_copy.begin(), alignment_boxesA_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
            });
        std::sort(alignment_boxesB_copy.begin(), alignment_boxesB_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
        });
        max_bbxAB.xmin = std::min(alignment_boxesA_copy[0].second._boundingBox.xmin, alignment_boxesB_copy[0].second._boundingBox.xmin);
        std::sort(alignment_boxesA_copy.begin(), alignment_boxesA_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.xmax > b.second._boundingBox.xmax;
        });
        std::sort(alignment_boxesB_copy.begin(), alignment_boxesB_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.xmax > b.second._boundingBox.xmax;
        });
        max_bbxAB.xmax = std::max(alignment_boxesA_copy[0].second._boundingBox.xmax, alignment_boxesB_copy[0].second._boundingBox.xmax);
        std::sort(alignment_boxesA_copy.begin(), alignment_boxesA_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
        });
        std::sort(alignment_boxesB_copy.begin(), alignment_boxesB_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
        });
        max_bbxAB.ymin = std::min(alignment_boxesA_copy[0].second._boundingBox.ymin, alignment_boxesB_copy[0].second._boundingBox.ymin);
        std::sort(alignment_boxesA_copy.begin(), alignment_boxesA_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
        });
        std::sort(alignment_boxesB_copy.begin(), alignment_boxesB_copy.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
        });
        max_bbxAB.ymax = std::max(alignment_boxesA_copy[0].second._boundingBox.ymax, alignment_boxesB_copy[0].second._boundingBox.ymax);

        // S3.2:边缘对齐设置
        if(pack_type == PackType::LengthAndBreadth || pack_type == PackType::Chessboard)
        {
            alignment_boxes_finalA = stackCenterShiftEdge(alignment_boxesA, max_bbxAB);
            alignment_boxes_finalB = stackCenterShiftEdge(alignment_boxesB, max_bbxAB);
        }
        else if(pack_type == PackType::Convoluted)
        {
            alignment_boxes_finalA = convolutedStackCenterShift(alignment_boxesA, max_bbxAB);
            alignment_boxes_finalB = convolutedStackCenterShift(alignment_boxesB, max_bbxAB);
//            alignment_boxes_finalA = alignment_boxesA;
//            alignment_boxes_finalB = alignment_boxesB;
        }
    }
    else {
        alignment_boxes_finalA = alignment_boxesA;
        alignment_boxes_finalB = alignment_boxesB;
    }

    // 数据类型调整
    std::vector<BoxInfo> alignment_boxes_finalA_results,alignment_boxes_finalB_results;
    for (auto& item : alignment_boxes_finalA) {
        alignment_boxes_finalA_results.push_back(item.second);
    }
    for (auto& item : alignment_boxes_finalB) {
        alignment_boxes_finalB_results.push_back(item.second);
    }


    // S4:方向调整设置
    FinalBoxesAB all_box_results;
    all_box_results.boxes_A = orientAdjust(alignment_boxes_finalA_results, dir);
    all_box_results.boxes_B = orientAdjust(alignment_boxes_finalB_results, dir);

    // S5:像素坐标系转换为物理坐标系x,y - > y,x
    for(auto& item : all_box_results.boxes_A)
    {
        double c_x = item._xc;
        double c_y = item._yc;

        item._xc = c_y;
        item._yc = c_x;
    }
    for(auto& item : all_box_results.boxes_B)
    {
        double c_x = item._xc;
        double c_y = item._yc;

        item._xc = c_y;
        item._yc = c_x;
    }

    // S6:根据垛板的上下左右边距，来调整会Web端显示的坐标
    for(auto& item : all_box_results.boxes_A)
    {
        if(pallet_infoA.top != 0)
        {
            item._xc += pallet_infoA.top; 
        }
        if(pallet_infoA.left != 0)
        {
            item._yc += pallet_infoA.left;
        }

        item._width -= gapA;
        item._height -= gapA;
    }
    for(auto& item : all_box_results.boxes_B)
    {
        if(pallet_infoB.top != 0)
        {
            item._xc += pallet_infoB.top;
        }
        if(pallet_infoB.left != 0)
        {
            item._yc += pallet_infoB.left;
        }

        item._width -= gapB;
        item._height -= gapB;
    }

    return all_box_results;
}

/**
 * @brief 棋盘式生成-初始化
 * @param pallet_info
 * @param stack_deg
 * @return
 */
std::vector<std::pair<int, BoxInfo>> StackGeneration::ChessboardGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg)
{
    // A垛型：以图像坐标系（0,0）点作为起始点，以长边在下，向右贴边生成，直至最后一个不能生成（即超出白色垛板右边界）
    // 下一行则以次类推，继续生成，直至下底边不能在放置箱子为止（即超出白色垛板下边界）
    // B垛型：长边/短边互换

    std::vector<std::pair<int, BoxInfo>> Allbox;
    std::vector<std::string>             _xp;                      // x+方向的相邻箱子
    std::vector<std::string>             _xn;                      // x-方向的相邻箱子
    std::vector<std::string>             _yp;                      // y+方向的箱子
    std::vector<std::string>             _yn;                      // y-方向的箱子
    bool                                 _checkSuccess = false;    // 可达性检测是否成功
    bool                                 _status       = false;    //

    int  x        = 0;       // 当前矩形的x坐标
    int  y        = 0;       // 当前矩形的y坐标
    bool finished = true;    // 终止条件

    ///------------------- S1视垛型转换 -------------------
    int h, w;
    h = (stack_deg == StackDeg::Deg0) ? pallet_info.box_length : pallet_info.box_width;
    w = (stack_deg == StackDeg::Deg0) ? pallet_info.box_width : pallet_info.box_length;

    BoundingBox bounding_box;
    while(y < pallet_info.d1 && finished)
    {
        // 计算矩形的右下角点
        int rect_br_x = x + w;
        int rect_br_y = y + h;

        // 检查矩形是否超出画布边界
        if(rect_br_x <= pallet_info.d2 && rect_br_y <= pallet_info.d1)
        {
            bounding_box.xmin = x;
            bounding_box.ymin = y;
            bounding_box.xmax = x + w;
            bounding_box.ymax = y + h;
            //制作箱子uuid标识
            s::common::UUID uuid;
            auto            box_uuid = uuid.getUUID();
            //装入所有的箱子
            std::pair<int, BoxInfo> boxes;
            boxes.first                = 0;
            boxes.second._uuid         = box_uuid;
            boxes.second._xc           = x + w / 2;
            boxes.second._yc           = y + h / 2;
            boxes.second._width        = pallet_info.box_width;
            boxes.second._height       = pallet_info.box_length;
            boxes.second._depth        = pallet_info.box_height;
            boxes.second._deg          = (stack_deg == StackDeg::Deg0) ? 0 : 90;
            boxes.second._boundingBox  = bounding_box;
            boxes.second._xp           = _xp;
            boxes.second._xn           = _xn;
            boxes.second._yp           = _yp;
            boxes.second._yn           = _yn;
            boxes.second._checkSuccess = _checkSuccess;
            boxes.second._status       = _status;
            Allbox.push_back(boxes);
        }

        // 更新x坐标，继续沿X轴平移
        x += w;

        // 如果超过画布宽度，换行继续摆放
        if(x + w > pallet_info.d2)
        {
            x = 0;
            y += h;
        }

        // y轴方向无法再放置一个矩形了，则终止
        if(y + h > pallet_info.d1) { finished = false; }
    }    // END of While
    return Allbox;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::LengthAndBreadthGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg)
{
    // A垛型：
    //奇数行：以图像坐标系（0,0）点作为起始点，以长边在下，向右贴边生成，直至最后一个不能生成（即超出白色垛板边界）
    //偶数行：以上一次生成点作为参考，以短边在下，向右贴边生成，直至最后一个不能生成（即超出白色垛板边界）
    //下一行则以次类推，继续生成，直至下底边不能在放置箱子为止
    // B垛型：长边/短边互换

    std::vector<std::pair<int, BoxInfo>> Allbox;
    std::vector<std::string>             _xp;                      // x+方向的相邻箱子
    std::vector<std::string>             _xn;                      // x-方向的相邻箱子
    std::vector<std::string>             _yp;                      // y+方向的箱子
    std::vector<std::string>             _yn;                      // y-方向的箱子
    bool                                 _checkSuccess = false;    // 可达性检测是否成功
    bool                                 _status       = false;    //

    int  x        = 0;        // 当前矩形的x坐标
    int  y        = 0;        // 当前矩形的y坐标
    bool rotate   = false;    // 是否旋转矩形
    bool finished = true;     // 终止条件

    ///------------------- S1视垛型转换 -------------------
    int h, w;
    h = (stack_deg == StackDeg::Deg0) ? pallet_info.box_length : pallet_info.box_width;
    w = (stack_deg == StackDeg::Deg0) ? pallet_info.box_width : pallet_info.box_length;

    BoundingBox bounding_box;
    while(y < pallet_info.d1 && finished)
    {
        //装入所有的箱子
        bounding_box.xmin = x;
        bounding_box.ymin = y;
        bounding_box.xmax = x + (rotate ? h : w);
        bounding_box.ymax = y + (rotate ? w : h);
        int deg           = (stack_deg == StackDeg::Deg0) ? (rotate ? 90 : 0) : (rotate ? 0 : 90);
        //制作箱子uuid标识
        s::common::UUID uuid;
        auto            box_uuid = uuid.getUUID();

        std::pair<int, BoxInfo> boxes;
        boxes.first                = 0;
        boxes.second._uuid         = box_uuid;
        boxes.second._xc           = x + (rotate ? h / 2 : w / 2);
        boxes.second._yc           = y + (rotate ? w / 2 : h / 2);
        boxes.second._width        = pallet_info.box_width;
        boxes.second._height       = pallet_info.box_length;
        boxes.second._depth        = pallet_info.box_height;
        boxes.second._deg          = deg;
        boxes.second._boundingBox  = bounding_box;
        boxes.second._xp           = _xp;
        boxes.second._xn           = _xn;
        boxes.second._yp           = _yp;
        boxes.second._yn           = _yn;
        boxes.second._checkSuccess = _checkSuccess;
        boxes.second._status       = _status;
        Allbox.push_back(boxes);

        // 更新x和y坐标
        x += (rotate ? h : w);
        bool x_limit_condition = x + (rotate ? h : w) > pallet_info.d2;
        bool y_Limit_condition = y <= (pallet_info.d1 - (rotate ? w : h));
        if(x_limit_condition && y_Limit_condition)
        {
            x = 0;
            y += (rotate ? w : h);
            rotate = !rotate;
        }

        // y轴方向无法再放置一个矩形了，则终止
        if(y + (rotate ? w : h) > pallet_info.d1) { finished = false; }
    }    // END of While
    return Allbox;
}

bool isReallyOverlapping(const std::pair<int, BoxInfo>& box1, const std::pair<int, BoxInfo>& box2) {
    return (box1.second._boundingBox.xmax > box2.second._boundingBox.xmin && // box1 的右边超过 box2 的左边
            box1.second._boundingBox.xmin < box2.second._boundingBox.xmax && // box1 的左边在 box2 的右边之前
            box1.second._boundingBox.ymax > box2.second._boundingBox.ymin && // box1 的上边超过 box2 的下边
            box1.second._boundingBox.ymin < box2.second._boundingBox.ymax);  // box1 的下边在 box2 的上边之前
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::ConvolutedGenerator(const PalletInfo& pallet_info, const StackDeg& stack_deg)
{
    _isGeneratorDEBUG = false;
    // A垛型：以图像坐标系（0,0）点作为起始点，根据垛板大小，求解红色区域范围：(w,h为箱子的长宽，width,height为垛板的长宽)
    // 第1次：
    //  (X,Y)=(width−2hw∗w+2h,heightw∗w)
    // 第n次：
    //  (n∗height+(X−4∗h)/w∗w+2∗h,n∗h+(Y−2∗h)/w∗w)
    // 再根据红色区域，对红色区域内边左/右/上/下按长边贴边生成，n则停止原则：此次生成的红色区域右下点出现在上一次生成的箱子上

    // B垛型：长边/短边互换
    std::vector<std::pair<int, BoxInfo>> ResultBoxes;
    std::vector<std::string>             _xp;                      // x+方向的相邻箱子
    std::vector<std::string>             _xn;                      // x-方向的相邻箱子
    std::vector<std::string>             _yp;                      // y+方向的箱子
    std::vector<std::string>             _yn;                      // y-方向的箱子
    bool                                 _checkSuccess = false;    // 可达性检测是否成功
    bool                                 _status       = false;    //

    ///------------------- S1视垛型转换 -------------------
    int h, w;
    h = (stack_deg == StackDeg::Deg0) ? pallet_info.box_length : pallet_info.box_width;
    w = (stack_deg == StackDeg::Deg0) ? pallet_info.box_width : pallet_info.box_length;

    ///------------------- S2初始化外接矩形边界框 -------------------
    BoundingBox nextout_bounding_box;
    nextout_bounding_box.xmin = 0;
    nextout_bounding_box.xmax = 0;
    nextout_bounding_box.ymin = 0;
    nextout_bounding_box.ymax = 0;

    for(int i = 0; i < 999; i++)    // 设置循环次数
    {
        std::vector<std::pair<int, BoxInfo>> Allbox, result;
        BoundingBox                          bounding_box;

        int outerRectLeft   = 0;
        int outerRectTop    = 0;
        int outerRectRight  = 0;
        int outerRectBottom = 0;

        if(i == 0)
        {
            outerRectLeft   = 0;
            outerRectTop    = 0;
            outerRectRight  = (pallet_info.d2 - 2 * h) / w * w + 2 * h;
            outerRectBottom = pallet_info.d1 / w * w;
        }
        if(i != 0)
        {
            // 下一层箱子要扩散到外边界的区域 [nextout_bounding_box]：提前计算
            nextout_bounding_box.xmin = i * h;
            nextout_bounding_box.ymin = i * h;
            nextout_bounding_box.xmax = (pallet_info.d2 - 2 * h) / w * w + 2 * h - i * h;
            nextout_bounding_box.ymax = pallet_info.d1 / w * w - i * h;

            // 计算下一层要摆放箱子的外接矩形的边界 [(outerRectLeft,outerRectTop)->(outerRectRight,outerRectBottom)]
            outerRectLeft  = nextout_bounding_box.xmin;
            outerRectTop   = nextout_bounding_box.ymin;
            outerRectRight = nextout_bounding_box.xmin +
                (static_cast<int>(nextout_bounding_box.xmax) - static_cast<int>(nextout_bounding_box.xmin) - 2 * h) / w * w + 2 * h;
            outerRectBottom =
                nextout_bounding_box.ymin + (static_cast<int>(nextout_bounding_box.ymax) - static_cast<int>(nextout_bounding_box.ymin)) / w * w;

            // 停止摆放箱子：条件
            int inside_width  = std::abs(nextout_bounding_box.xmax - nextout_bounding_box.xmin);
            int inside_height = std::abs(nextout_bounding_box.ymax - nextout_bounding_box.ymin);
            if(inside_width < h || inside_height < w) { break; }
        }

        // 在外接矩形的「左边」贴边放置一列短边朝上的矩形块
        for(int y = outerRectTop; y < outerRectBottom; y += w)
        {
            bounding_box.xmin = outerRectLeft;
            bounding_box.ymin = y;
            bounding_box.xmax = outerRectLeft + h;
            bounding_box.ymax = y + w;
            //制作箱子uuid标识
            s::common::UUID uuid;
            auto            box_uuid = uuid.getUUID();

            std::pair<int, BoxInfo> boxes;
            boxes.first                = i;
            boxes.second._uuid         = box_uuid;
            boxes.second._xc           = outerRectLeft + h / 2;
            boxes.second._yc           = y + w / 2;
            boxes.second._width        = pallet_info.box_width;
            boxes.second._height       = pallet_info.box_length;
            boxes.second._depth        = pallet_info.box_height;
            boxes.second._deg          = (stack_deg == StackDeg::Deg0) ? 90 : 0;
            boxes.second._boundingBox  = bounding_box;
            boxes.second._xp           = _xp;
            boxes.second._xn           = _xn;
            boxes.second._yp           = _yp;
            boxes.second._yn           = _yn;
            boxes.second._checkSuccess = _checkSuccess;
            boxes.second._status       = _status;
            Allbox.push_back(boxes);
        }

        // 在外接矩形的「右边」贴边放置一列短边朝上的矩形块
        for(int y = outerRectTop; y < outerRectBottom; y += w)
        {
            //左右放置的箱子若有重叠，则跳出这个for循环
            if(outerRectRight - outerRectLeft < 2 * h) { break; }

            bounding_box.xmin = outerRectRight - h;
            bounding_box.ymin = y;
            bounding_box.xmax = outerRectRight;
            bounding_box.ymax = y + w;
            //制作箱子uuid标识
            s::common::UUID         uuid;
            auto                    box_uuid = uuid.getUUID();
            std::pair<int, BoxInfo> boxes;
            boxes.first                = i;
            boxes.second._uuid         = box_uuid;
            boxes.second._xc           = outerRectRight - h / 2;
            boxes.second._yc           = y + w / 2;
            boxes.second._width        = pallet_info.box_width;
            boxes.second._height       = pallet_info.box_length;
            boxes.second._depth        = pallet_info.box_height;
            boxes.second._deg          = (stack_deg == StackDeg::Deg0) ? 90 : 0;
            boxes.second._boundingBox  = bounding_box;
            boxes.second._xp           = _xp;
            boxes.second._xn           = _xn;
            boxes.second._yp           = _yp;
            boxes.second._yn           = _yn;
            boxes.second._checkSuccess = _checkSuccess;
            boxes.second._status       = _status;
            Allbox.push_back(boxes);
        }

        // 在外接矩形的「上边」贴边放置一行长边朝上的矩形块
        for(int x = outerRectLeft + h; x < outerRectRight - h; x += w)
        {
            bounding_box.xmin = x;
            bounding_box.ymin = outerRectTop;
            bounding_box.xmax = x + w;
            bounding_box.ymax = outerRectTop + h;
            //制作箱子uuid标识
            s::common::UUID         uuid;
            auto                    box_uuid = uuid.getUUID();
            std::pair<int, BoxInfo> boxes;
            boxes.first                = i;
            boxes.second._uuid         = box_uuid;
            boxes.second._xc           = x + w / 2;
            boxes.second._yc           = outerRectTop + h / 2;
            boxes.second._width        = pallet_info.box_width;
            boxes.second._height       = pallet_info.box_length;
            boxes.second._depth        = pallet_info.box_height;
            boxes.second._deg          = (stack_deg == StackDeg::Deg0) ? 0 : 90;
            boxes.second._boundingBox  = bounding_box;
            boxes.second._xp           = _xp;
            boxes.second._xn           = _xn;
            boxes.second._yp           = _yp;
            boxes.second._yn           = _yn;
            boxes.second._checkSuccess = _checkSuccess;
            boxes.second._status       = _status;
            Allbox.push_back(boxes);
        }

        // 在外接矩形的「下边」贴边放置一行长边朝下的矩形块
        for(int x = outerRectLeft + h; x < outerRectRight - h; x += w)
        {
            bounding_box.xmin = x;
            bounding_box.ymin = outerRectBottom - h;
            bounding_box.xmax = x + w;
            bounding_box.ymax = outerRectBottom;
            //制作箱子uuid标识
            s::common::UUID         uuid;
            auto                    box_uuid = uuid.getUUID();
            std::pair<int, BoxInfo> boxes;
            boxes.first                = i;
            boxes.second._uuid         = box_uuid;
            boxes.second._xc           = x + w / 2;
            boxes.second._yc           = outerRectBottom - h / 2;
            boxes.second._width        = pallet_info.box_width;
            boxes.second._height       = pallet_info.box_length;
            boxes.second._depth        = pallet_info.box_height;
            boxes.second._deg          = (stack_deg == StackDeg::Deg0) ? 0 : 90;
            boxes.second._boundingBox  = bounding_box;
            boxes.second._xp           = _xp;
            boxes.second._xn           = _xn;
            boxes.second._yp           = _yp;
            boxes.second._yn           = _yn;
            boxes.second._checkSuccess = _checkSuccess;
            boxes.second._status       = _status;

//            auto last_boxe = Allbox.back();
//            bool condition1 = std::abs(last_boxe.second._xc - boxes.second._xc)<_eps;
//            if(!(condition1 && (last_boxe.second._boundingBox.ymax > boxes.second._boundingBox.ymin)))
//            {
            Allbox.push_back(boxes);
//            }

        }

//        imageShow(Allbox,pallet_info);

        //异常处理
        if(Allbox.size() == 0) { break; }
        // 除了第1层：每层摆放完毕的箱子都要向扩散外边界区域扩散
        if(i == 0)
            result = Allbox;
        else if(i != 0)
        {
            result = ConvolutedDistributeXY(Allbox, nextout_bounding_box);
        }


        for (auto it = result.begin(); it != result.end(); ) {
            bool hasOverlap = false;
            for (auto other_it = result.begin(); other_it != result.end(); ++other_it) {
                if (it != other_it && isReallyOverlapping(*it, *other_it)) {
                    // 计算合并后的边界框
                    double new_x_min = std::min(it->second._boundingBox.xmin, other_it->second._boundingBox.xmin);
                    double new_y_min = std::min(it->second._boundingBox.ymin, other_it->second._boundingBox.ymin);
                    double new_x_max = std::max(it->second._boundingBox.xmax, other_it->second._boundingBox.xmax);
                    double new_y_max = std::max(it->second._boundingBox.ymax, other_it->second._boundingBox.ymax);
                    double cx = (new_x_min + new_x_max) / 2;
                    double cy = (new_y_min + new_y_max) / 2;
                    // 重叠的箱子重新赋值
                    other_it->second._xc = cx;
                    other_it->second._yc = cy;
                    other_it->second._boundingBox.xmin = new_x_min;
                    other_it->second._boundingBox.ymin = new_y_min;
                    other_it->second._boundingBox.xmax = new_x_max;
                    other_it->second._boundingBox.ymax = new_y_max;

                    hasOverlap = true;
                    break;
                }
            }
            if (hasOverlap) {
                it = result.erase(it); // erase 返回下一个有效的迭代器
            } else {
                ++it; // 只有当没有重叠时才前进迭代器
            }
        }
//        imageShow(result,pallet_info);

#if 0
        BoundingBox bbox1, bbox2;    //浅蓝 & 红色
        bbox1.xmin = outerRectLeft;
        bbox1.ymin = outerRectTop;
        bbox1.xmax = outerRectRight;
        bbox1.ymax = outerRectBottom;

        bbox2.xmin = nextout_bounding_box.xmin;
        bbox2.ymin = nextout_bounding_box.ymin;
        bbox2.xmax = nextout_bounding_box.xmax;
        bbox2.ymax = nextout_bounding_box.ymax;
        imageShow(result, bbox1, bbox2);
#endif
        ResultBoxes.insert(ResultBoxes.end(), result.begin(), result.end());

    }    // END of 内缩循环次数
#if 0
    imageShow(ResultBoxes, pallet_info);
#endif
    return ResultBoxes;
}

//回转式单圈扩散策略
std::vector<std::pair<int, BoxInfo>> StackGeneration::ConvolutedDistributeXY(
    const std::vector<std::pair<int, BoxInfo>>& boxes,
    const sapp::BoundingBox                     outside_bbox)
{
    std::vector<std::pair<int, BoxInfo>> boxes_tmp = boxes;
    if(boxes_tmp.empty())
        return boxes_tmp;

    /// ***************************(S1：水平等距调整)***************************
    //左外接边界对齐
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._xc < b.second._xc;
    });
    double left_min_xc = boxes_tmp[0].second._xc;
    double left_bias_x = outside_bbox.xmin - boxes_tmp[0].second._boundingBox.xmin;
    for(auto& box : boxes_tmp)
    {
        if(isEqual(box.second._xc, left_min_xc))
        {
            box.second._xc += left_bias_x;
            box.second._boundingBox.xmin += left_bias_x;
            box.second._boundingBox.xmax += left_bias_x;
        }
    }

    //右外接边界对齐
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._xc > b.second._xc;
    });
    double right_max_xc = boxes_tmp[0].second._xc;
    double right_bias_x = outside_bbox.xmax - boxes_tmp[0].second._boundingBox.xmax;
    for(auto& box : boxes_tmp)
    {
        if(isEqual(box.second._xc, right_max_xc))
        {
            box.second._xc += right_bias_x;
            box.second._boundingBox.xmin += right_bias_x;
            box.second._boundingBox.xmax += right_bias_x;
        }
    }

    // 特殊情况：当回字型为4个时，上下左右各1个
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._yc < b.second._yc;
    });
    bool isFourLoop = (boxes_tmp.size() == 4 && std::abs(boxes_tmp[0].second._deg - boxes_tmp[1].second._deg) == 90.0);
    if(isFourLoop)
    {
        double x_center      = (boxes_tmp[1].second._xc + boxes_tmp[2].second._xc) / 2;
        double bias_x_center = x_center - boxes_tmp[0].second._xc;
        boxes_tmp[0].second._xc = x_center;
        boxes_tmp[0].second._boundingBox.xmin += bias_x_center;
        boxes_tmp[0].second._boundingBox.xmax += bias_x_center;

        boxes_tmp[3].second._xc = x_center;
        boxes_tmp[3].second._boundingBox.xmin += bias_x_center;
        boxes_tmp[3].second._boundingBox.xmax += bias_x_center;
    }
    // 正常情况：回字型
    else
    {
        //@brief: 提前计算出水平放置与垂直放置的箱子的长 & 宽  | 用于计算箱子紧密排布的宽度
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
        });
        double min_top_y            = boxes_tmp[0].second._boundingBox.ymin;
        double all_boxes_x_distance = 0;
        for(const auto& box : boxes_tmp)
        {
            if(isEqual(box.second._boundingBox.ymin, min_top_y))
            {
                double add_width = (isEqual(box.second._deg, 0) || isEqual(box.second._deg, 180)) ? box.second._width : box.second._height;
                all_boxes_x_distance += add_width;
            }
        }

        // A1剔除掉左右两边界上的箱子 | A2计算介于左右边界中间的箱子 | A3计算箱体之间要调整的水平间距
        // A1
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._xc < b.second._xc;
        });
        std::vector<std::pair<int, BoxInfo>> boxes_tmp1, boxes_tmp1_0;    // boxes_tmp1:除去左右边界箱子外的箱子 | boxes_tmp1_0:左右边界的箱子
        for(const auto& it : boxes_tmp)
        {
            if(!isEqual(it.second._xc, boxes_tmp[0].second._xc) && !isEqual(it.second._xc, boxes_tmp[boxes_tmp.size() - 1].second._xc))
                boxes_tmp1.push_back(it);
            else
            {
                boxes_tmp1_0.push_back(it);
            }
        }
        // A2
        std::set<double> s;
        for(const auto& box : boxes_tmp1)
        {
            s.insert(box.second._xc);
        }
        int x_number = s.size();    //剔除左右边界上的箱子的个数
        // A3
        double x_step = static_cast<double>(std::abs(outside_bbox.xmax - outside_bbox.xmin) - all_boxes_x_distance) / (x_number + 1);

        // 在水平方向上调整每个箱子使得等距
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._xc < b.second._xc;
        });
        double init_x = boxes_tmp[0].second._boundingBox.xmax;
        for(auto i = s.begin(); i != s.end(); i++)
        {
            double xc_index = *i;
            double prev_x = init_x;
            for(auto& item : boxes_tmp)
            {
                if(isEqual(item.second._xc, xc_index))
                {
                    double move_x = init_x + x_step - item.second._boundingBox.xmin;

                    item.second._xc += move_x;
                    item.second._boundingBox.xmin += move_x;
                    item.second._boundingBox.xmax += move_x;

                    prev_x = item.second._boundingBox.xmax;
                }
            }
            init_x = prev_x;
        }
    }

    /// ***************************(S2：垂直等距调整)***************************
    //上外接边界对齐
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
    });
    double bottom_min_y = boxes_tmp[0].second._boundingBox.ymin;
    double top_bias_y   = outside_bbox.ymin - boxes_tmp[0].second._boundingBox.ymin;
    for(auto& box : boxes_tmp)
    {
        if(isEqual(box.second._boundingBox.ymin, bottom_min_y))
        {
            box.second._yc += top_bias_y;
            box.second._boundingBox.ymin += top_bias_y;
            box.second._boundingBox.ymax += top_bias_y;
        }
    }

    //下外接边界对齐
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
    });
    double bottom_max_y  = boxes_tmp[0].second._boundingBox.ymax;
    double bottom_bias_y = outside_bbox.ymax - boxes_tmp[0].second._boundingBox.ymax;
    for(auto& box : boxes_tmp)
    {
        if(isEqual(box.second._boundingBox.ymax, bottom_max_y))
        {
            box.second._yc += bottom_bias_y;
            box.second._boundingBox.ymin += bottom_bias_y;
            box.second._boundingBox.ymax += bottom_bias_y;
        }
    }

    // 特殊情况：当回字型为4个时，上下左右各1个
    std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._xc < b.second._xc;
    });
    if(boxes_tmp.size() == 4 && std::abs(boxes_tmp[0].second._deg - boxes_tmp[1].second._deg) == 90.0)
    {
        double y_center      = (boxes_tmp[1].second._yc + boxes_tmp[2].second._yc) / 2;
        double bias_y_center = y_center - boxes_tmp[0].second._yc;
        boxes_tmp[0].second._yc = y_center;
        boxes_tmp[0].second._boundingBox.ymin += bias_y_center;
        boxes_tmp[0].second._boundingBox.ymax += bias_y_center;

        boxes_tmp[3].second._yc = y_center;
        boxes_tmp[3].second._boundingBox.ymin += bias_y_center;
        boxes_tmp[3].second._boundingBox.ymax += bias_y_center;
    }
    // 正常情况：回字型
    else
    {
        //@brief: 提前计算出水平放置与垂直放置的箱子的长 & 宽  | 用于计算箱子紧密排布的宽度
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
        });
        double min_left_x           = boxes_tmp[0].second._boundingBox.xmin;
        double all_boxes_y_distance = 0;
        for(const auto& box : boxes_tmp)
        {
            if(isEqual(box.second._boundingBox.xmin, min_left_x))
            {
                double add_height = (isEqual(box.second._deg, 0) || isEqual(box.second._deg, 180)) ? box.second._height : box.second._width;
                all_boxes_y_distance += add_height;
            }
        }

        // A1剔除掉上下两边界上的箱子 | A2计算介于上下边界中间的箱子 | A3计算箱体之间要调整的垂直间距
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
        });
        auto top_ymin = boxes_tmp[0].second._boundingBox.ymin;
        std::sort(boxes_tmp.begin(), boxes_tmp.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
            return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
        });
        auto bottom_ymax = boxes_tmp[0].second._boundingBox.ymax;
        // A1
        std::vector<std::pair<int, BoxInfo>> boxes_tmp2, boxes_tmp2_0;    // boxes_tmp2:除去上下边界箱子外的箱子 | boxes_tmp2_0:上下边界的箱子
        for(const auto& it : boxes_tmp)
        {
            if(!isEqual(it.second._boundingBox.ymin, top_ymin) && !isEqual(it.second._boundingBox.ymax, bottom_ymax))
                boxes_tmp2.push_back(it);
            else
            {
                boxes_tmp2_0.push_back(it);
            }
        }
        // A2
        std::set<double> s1;
        for(const auto& box : boxes_tmp2)
        {
            s1.insert(box.second._yc);
        }
        int y_number = s1.size();    //剔除上下边界上的箱子的个数
        // A3
        double y_step = static_cast<double>(std::abs(outside_bbox.ymax - outside_bbox.ymin) - all_boxes_y_distance) / (y_number + 1);

        // 在垂直方向上调整每个箱子使得等距
        // 通过欧式距离计算出左上的箱子的 ymax
        double max_y = 0;
        double tmpl = 999999;
        for(int i = 0; i < boxes_tmp.size(); ++i)
        {
            double result = std::sqrt(
                boxes_tmp[i].second._boundingBox.xmin * boxes_tmp[i].second._boundingBox.xmin +
                boxes_tmp[i].second._boundingBox.ymin * boxes_tmp[i].second._boundingBox.ymin);
            if(result < tmpl)
            {
                tmpl  = result;
                max_y = boxes_tmp[i].second._boundingBox.ymax;
            }
        }

        double init_y = max_y;
        for(auto i = s1.begin(); i != s1.end(); i++)
        {
            double yc_index = *i;
            double prev_y = init_y;
            for(auto& item : boxes_tmp2)
            {
                if(isEqual(yc_index, item.second._yc))
                {
                    double move_y = init_y + y_step - item.second._boundingBox.ymin;

                    item.second._yc += move_y;
                    item.second._boundingBox.ymin += move_y;
                    item.second._boundingBox.ymax += move_y;

                    prev_y = item.second._boundingBox.ymax;
                }
            }
            init_y = prev_y;
        }
        boxes_tmp.clear();
        boxes_tmp.insert(boxes_tmp.end(), boxes_tmp2_0.begin(), boxes_tmp2_0.end());
        boxes_tmp.insert(boxes_tmp.end(), boxes_tmp2.begin(), boxes_tmp2.end());
    }

#if 0
    if(_isDistributeDEBUG || _isGeneratorDEBUG) imageShow(boxes_tmp);
#endif
    return boxes_tmp;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::distributeXY(std::vector<std::pair<int, BoxInfo>>& boxes, bool is_vertical, const BoundingBox outside_bbox)
{
    // S1：最左边，最右边列箱子分别贴最近边（左边界，右边界）
    // S2：所有箱子的x坐标值按水平居中计算并替换
    // S3：最上边，最下边行箱子分别贴最近边（上边界，下边界）
    // S4：所有箱子的y坐标值按垂直居中计算

    std::vector<std::pair<int, BoxInfo>> result_boxes = boxes;
    if(boxes.empty())
        return boxes;

    // 箱子在垂直方向上进行等距分布
    if(is_vertical)
    {
        std::sort(boxes.begin(), boxes.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._yc < b.second._yc; });
        // 垂直方向上，从小到大排列
        std::sort(result_boxes.begin(), result_boxes.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._yc < b.second._yc; });
        // 提前计算出所有箱子的高度,供后面计算平均高度使用
        int box_sumH = std::abs(boxes[0].second._boundingBox.ymin - boxes[boxes.size() - 1].second._boundingBox.ymax);

        double yc_top    = boxes.front().second._yc;
        double yc_bottom = boxes.back().second._yc;
        // S1-最大外接区域内: 调整最上侧和最下侧的箱子各到其临近的上下边界
        if(!boxes.empty())
        {
            for(auto& box : result_boxes)
            {
                // 最上面的箱子
                if(std::abs(box.second._yc - yc_top) < _eps)
                {
                    int delta_y           = outside_bbox.ymin - box.second._boundingBox.ymin;
                    box.second._boundingBox.ymin = outside_bbox.ymin;
                    box.second._boundingBox.ymax += delta_y;
                    box.second._yc += delta_y;
                }
                // 最下面的箱子
                if(std::abs(box.second._yc - yc_bottom) < _eps)
                {
                    int delta_y           = outside_bbox.ymax - box.second._boundingBox.ymax;
                    box.second._boundingBox.ymax = outside_bbox.ymax;
                    box.second._boundingBox.ymin += delta_y;
                    box.second._yc += delta_y;
                }
            }
        }

        // 计算 boxes 中 y_c 不一样值的个数：s.size()
        std::set<int> s;
        for(const auto& box : result_boxes)
        {
            s.insert(box.second._yc);
        }

        // S2-找到最上侧和最下侧的箱子间距 && 计算垂直平均间距
        int    distance        = std::abs(result_boxes[0].second._boundingBox.ymin - result_boxes[result_boxes.size() - 1].second._boundingBox.ymax);
//        double near_dis = std::abs(result_boxes[0].second._boundingBox.ymax - result_boxes[1].second._boundingBox.ymin);
        double average_spacing = (s.size() > 1) ? static_cast<double>(distance - box_sumH) / ((int)s.size() - 1) : 0.0;

        // S3-调整每个矩形的位置
        double current_y = outside_bbox.ymin;
        for(int index = 0; index < boxes.size(); index++)
        {
            int box_addheight = (boxes[index].second._deg == 0.0 || boxes[index].second._deg == 180.0) ? boxes[index].second._height : boxes[index].second._width;

            result_boxes[index].second._boundingBox.ymin = current_y;
            result_boxes[index].second._boundingBox.ymax = current_y + box_addheight;
            result_boxes[index].second._yc               = current_y + static_cast<double>(box_addheight) / 2;

            if(index + 1 < boxes.size() && !isEqual(boxes[index + 1].second._yc, boxes[index].second._yc)) { current_y += box_addheight + average_spacing; }
        }
    }
    // 在水平方向上进行等距分布
    else
    {
        // 拆成两部分:横着的箱子 && 竖着的箱子
        std::vector<std::pair<int,BoxInfo>> boxesH, boxesW, result_boxesH, result_boxesW;
        for(const auto& box : result_boxes)
        {
            if(box.second._deg == 0.0 || box.second._deg == 180.0) { boxesW.push_back(box); }
            else if(box.second._deg == 90.0 || box.second._deg == 270.0)
            {
                boxesH.push_back(box);
            }
        }

        // Part1:横着的箱子
        if(!boxesW.empty())
        {
            std::vector<std::pair<int,BoxInfo>> result_boxesW_cp         = boxesW;
            result_boxesW = boxesW;
            std::sort(result_boxesW_cp.begin(), result_boxesW_cp.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });
            // 水平方向上，从小到大排列
            std::sort(result_boxesW.begin(), result_boxesW.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });

            // 提前计算出所有箱子的高度,供后面计算平均宽度使用
            int box_sumW = std::abs(result_boxesW_cp[0].second._boundingBox.xmin - result_boxesW_cp[result_boxesW_cp.size() - 1].second._boundingBox.xmax);

            double xc_left  = result_boxesW_cp.front().second._xc;
            double xc_right = result_boxesW_cp.back().second._xc;
            // S1-最大外接区域内: 调整最左侧和最右侧的箱子各到其临近的左右边界
            if(!result_boxesW_cp.empty())
            {
                for(auto& box : result_boxesW)
                {
                    // 最左面的箱子
                    if(std::abs(box.second._xc - xc_left) < _eps)
                    {
                        int delta_x           = outside_bbox.xmin - box.second._boundingBox.xmin;
                        box.second._boundingBox.xmin = outside_bbox.xmin;
                        box.second._boundingBox.xmax += delta_x;
                        box.second._xc += delta_x;
                    }
                    // 最右面的箱子
                    if(std::abs(box.second._xc - xc_right) < _eps)
                    {
                        int delta_x           = outside_bbox.xmax - box.second._boundingBox.xmax;
                        box.second._boundingBox.xmax = outside_bbox.xmax;
                        box.second._boundingBox.xmin += delta_x;
                        box.second._xc += delta_x;
                    }
                }
            }
            // 计算 boxes 中 x_c 不一样值的个数：s.size()
            std::set<int> s;
            for(const auto& box : result_boxesW)
            {
                s.insert(box.second._xc);
            }

            // S2-找到最左侧和最右侧的箱子间距 && 计算水平平均间距
            int    distance        = std::abs(result_boxesW[0].second._boundingBox.xmin - result_boxesW[result_boxesW.size() - 1].second._boundingBox.xmax);
//            double near_dis = std::abs(result_boxesW[0].second._boundingBox.xmax - result_boxesW[1].second._boundingBox.xmin);
            double average_spacing = (s.size() > 1) ? static_cast<double>(distance - box_sumW) / ((int)s.size() - 1) : 0.0;
            // S3-调整每个矩形的位置
            double current_x = outside_bbox.xmin;
            for(int index = 0; index < result_boxesW_cp.size(); index++)
            {
                int box_addwidth = (result_boxesW_cp[index].second._deg == 0.0 || result_boxesW_cp[index].second._deg == 180.0) ? result_boxesW_cp[index].second._width : result_boxesW_cp[index].second._height;

                result_boxesW[index].second._boundingBox.xmin = current_x;
                result_boxesW[index].second._boundingBox.xmax = current_x + box_addwidth;
                result_boxesW[index].second._xc               = current_x + static_cast<double>(box_addwidth) / 2;

                if(index + 1 < result_boxesW_cp.size() && !isEqual(result_boxesW_cp[index + 1].second._xc, result_boxesW_cp[index].second._xc)) { current_x += box_addwidth + average_spacing; }
            }
        }    // END Part1

        // Part2:竖着的箱子
        if(!boxesH.empty())
        {
            std::vector<std::pair<int,BoxInfo>> result_boxesH_cp         = boxesH;
            result_boxesH = boxesH;
            std::sort(result_boxesH_cp.begin(), result_boxesH_cp.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });
            // 水平方向上，从小到大排列
            std::sort(result_boxesH.begin(), result_boxesH.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });

            // 提前计算出所有箱子的高度,供后面计算平均宽度使用
            int box_sumW = std::abs(result_boxesH_cp[0].second._boundingBox.xmin - result_boxesH_cp[result_boxesH_cp.size() - 1].second._boundingBox.xmax);

            double xc_left  = result_boxesH_cp.front().second._xc;
            double xc_right = result_boxesH_cp.back().second._xc;
            // S1-最大外接区域内: 调整最左侧和最右侧的箱子各到其临近的左右边界
            if(!result_boxesH_cp.empty())
            {
                for(auto& box : result_boxesH)
                {
                    // 最左面的箱子
                    if(std::abs(box.second._xc - xc_left) < _eps)
                    {
                        int delta_x           = outside_bbox.xmin - box.second._boundingBox.xmin;
                        box.second._boundingBox.xmin = outside_bbox.xmin;
                        box.second._boundingBox.xmax += delta_x;
                        box.second._xc += delta_x;
                    }
                    // 最右面的箱子
                    if(std::abs(box.second._xc - xc_right) < _eps)
                    {
                        int delta_x           = outside_bbox.xmax - box.second._boundingBox.xmax;
                        box.second._boundingBox.xmax = outside_bbox.xmax;
                        box.second._boundingBox.xmin += delta_x;
                        box.second._xc += delta_x;
                    }
                }
            }

            // 计算 boxes 中 x_c 不一样值的个数：s.size()
            std::set<int> s;
            for(const auto& box : result_boxesH)
            {
                s.insert(box.second._xc);
            }

            // S2-找到最左侧和最右侧的箱子间距 && 计算水平平均间距
            int    distance        = std::abs(result_boxesH[0].second._boundingBox.xmin - result_boxesH[result_boxesH.size() - 1].second._boundingBox.xmax);
//            double near_dis = std::abs(result_boxesH[0].second._boundingBox.xmax - result_boxesH[1].second._boundingBox.xmin);
            double average_spacing = (s.size() > 1) ? static_cast<double>(distance - box_sumW) / ((int)s.size() - 1) : 0.0;

            // S3-调整每个矩形的位置
            double current_x = outside_bbox.xmin;
            for(int index = 0; index < result_boxesH_cp.size(); index++)
            {
                int box_addwidth = (result_boxesH_cp[index].second._deg == 0.0 || result_boxesH_cp[index].second._deg == 180.0) ? result_boxesH_cp[index].second._width : result_boxesH_cp[index].second._height;

                result_boxesH[index].second._boundingBox.xmin = current_x;
                result_boxesH[index].second._boundingBox.xmax = current_x + box_addwidth;
                result_boxesH[index].second._xc               = current_x + static_cast<double>(box_addwidth / 2);

                if(index + 1 < result_boxesH_cp.size() && !isEqual(result_boxesH_cp[index + 1].second._xc, result_boxesH_cp[index].second._xc)) { current_x += box_addwidth + average_spacing; }
            }
        }    // END Part2

        result_boxes.clear();
        result_boxes.insert(result_boxes.end(), result_boxesW.begin(), result_boxesW.end());
        result_boxes.insert(result_boxes.end(), result_boxesH.begin(), result_boxesH.end());
    }    // 水平等距分布
    return result_boxes;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::distributeXYEdge(std::vector<std::pair<int, BoxInfo>>& boxes, bool is_vertical, const BoundingBox outside_bbox)
{
    // S1：最左边，最右边列箱子分别贴最近边（左边界，右边界）
    // S2：所有箱子的x坐标值按水平居中计算并替换
    // S3：最上边，最下边行箱子分别贴最近边（上边界，下边界）
    // S4：所有箱子的y坐标值按垂直居中计算

    std::vector<std::pair<int, BoxInfo>> result_boxes = boxes;
    if(boxes.empty())
        return boxes;

    // 箱子在垂直方向上进行等距分布
    if(is_vertical)
    {
        std::sort(boxes.begin(), boxes.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._yc < b.second._yc; });
        // 垂直方向上，从小到大排列
        std::sort(result_boxes.begin(), result_boxes.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._yc < b.second._yc; });

        // 遍历获取水平方向上的箱子间隙 near_dis
        double first_cy = result_boxes[0].second._yc;
        double first_ymax = result_boxes[0].second._boundingBox.ymax;
        double second_ymin = first_ymax;
        for (int i=0;i<result_boxes.size();i++) {
            if(first_cy != result_boxes[i].second._yc)
            {
                second_ymin = result_boxes[i].second._boundingBox.ymin;
                break;
            }
        }
        double near_dis = std::abs(first_ymax - second_ymin);

        // 提前计算出所有箱子的高度,供后面计算平均高度使用
        int box_sumH = std::abs(boxes[0].second._boundingBox.ymin - boxes[boxes.size() - 1].second._boundingBox.ymax);

        double yc_top    = boxes.front().second._yc;
        double yc_bottom = boxes.back().second._yc;
        // S1-最大外接区域内: 调整最上侧和最下侧的箱子各到其临近的上下边界
        if(!boxes.empty())
        {
            for(auto& box : result_boxes)
            {
                // 最上面的箱子
                if(std::abs(box.second._yc - yc_top) < _eps)
                {
                    int delta_y           = outside_bbox.ymin - box.second._boundingBox.ymin;
                    box.second._boundingBox.ymin = outside_bbox.ymin;
                    box.second._boundingBox.ymax += delta_y;
                    box.second._yc += delta_y;
                }
                // 最下面的箱子
                if(std::abs(box.second._yc - yc_bottom) < _eps)
                {
                    int delta_y           = outside_bbox.ymax - box.second._boundingBox.ymax;
                    box.second._boundingBox.ymax = outside_bbox.ymax;
                    box.second._boundingBox.ymin += delta_y;
                    box.second._yc += delta_y;
                }
            }
        }

        // 计算 boxes 中 y_c 不一样值的个数：s.size()
        std::set<int> s;
        for(const auto& box : result_boxes)
        {
            s.insert(box.second._yc);
        }

        // S2-找到最上侧和最下侧的箱子间距 && 计算垂直平均间距
        int    distance        = std::abs(result_boxes[0].second._boundingBox.ymin - result_boxes[result_boxes.size() - 1].second._boundingBox.ymax);
        double average_spacing = (s.size() > 1)
                                     ? static_cast<double>(distance - box_sumH + near_dis * ((int)s.size() - 1)) / ((int)s.size() - 1)
                                     : 0.0;

        // S3-调整每个矩形的位置
        double current_y = outside_bbox.ymin;
        for(int index = 0; index < boxes.size(); index++)
        {
            int box_addheight = (boxes[index].second._deg == 0.0 || boxes[index].second._deg == 180.0) ? boxes[index].second._height : boxes[index].second._width;

            result_boxes[index].second._boundingBox.ymin = current_y;
            result_boxes[index].second._boundingBox.ymax = current_y + box_addheight;
            result_boxes[index].second._yc               = current_y + static_cast<double>(box_addheight) / 2;

            if(index + 1 < boxes.size() && !isEqual(boxes[index + 1].second._yc, boxes[index].second._yc)) { current_y += box_addheight + average_spacing; }
        }
    }
    // 在水平方向上进行等距分布
    else
    {
        // 拆成两部分:横着的箱子 && 竖着的箱子
        std::vector<std::pair<int,BoxInfo>> boxesH, boxesW, result_boxesH, result_boxesW;
        for(const auto& box : result_boxes)
        {
            if(box.second._deg == 0.0 || box.second._deg == 180.0) { boxesW.push_back(box); }
            else if(box.second._deg == 90.0 || box.second._deg == 270.0)
            {
                boxesH.push_back(box);
            }
        }

        // Part1:横着的箱子
        if(!boxesW.empty())
        {
            std::vector<std::pair<int,BoxInfo>> result_boxesW_cp         = boxesW;
            result_boxesW = boxesW;
            std::sort(result_boxesW_cp.begin(), result_boxesW_cp.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });
            // 水平方向上，x_c从小到大排列
            std::sort(result_boxesW.begin(), result_boxesW.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });

            // 遍历获取水平方向上的箱子间隙 near_dis
            double first_cx = result_boxesW[0].second._xc;
            double first_xmax = result_boxesW[0].second._boundingBox.xmax;
            double second_xmin = first_xmax;
            for (int i=0;i<result_boxesW.size();i++) {
                if(first_cx != result_boxesW[i].second._xc)
                {
                    second_xmin = result_boxesW[i].second._boundingBox.xmin;
                    break;
                }
            }
            double near_dis = std::abs(first_xmax - second_xmin);

            // 提前计算出所有箱子的高度,供后面计算平均宽度使用
            int box_sumW = std::abs(result_boxesW_cp[0].second._boundingBox.xmin - result_boxesW_cp[result_boxesW_cp.size() - 1].second._boundingBox.xmax);

            double xc_left  = result_boxesW_cp.front().second._xc;
            double xc_right = result_boxesW_cp.back().second._xc;
            // S1-最大外接区域内: 调整最左侧和最右侧的箱子各到其临近的左右边界
            if(!result_boxesW_cp.empty())
            {
                for(auto& box : result_boxesW)
                {
                    // 最左面的箱子
                    if(std::abs(box.second._xc - xc_left) < _eps)
                    {
                        int delta_x           = outside_bbox.xmin - box.second._boundingBox.xmin;
                        box.second._boundingBox.xmin = outside_bbox.xmin;
                        box.second._boundingBox.xmax += delta_x;
                        box.second._xc += delta_x;
                    }
                    // 最右面的箱子
                    if(std::abs(box.second._xc - xc_right) < _eps)
                    {
                        int delta_x           = outside_bbox.xmax - box.second._boundingBox.xmax;
                        box.second._boundingBox.xmax = outside_bbox.xmax;
                        box.second._boundingBox.xmin += delta_x;
                        box.second._xc += delta_x;
                    }
                }
            }
            // 计算 boxes 中 x_c 不一样值的个数：s.size()
            std::set<int> s;
            for(const auto& box : result_boxesW)
            {
                s.insert(box.second._xc);
            }

            // S2-找到最左侧和最右侧的箱子间距 && 计算水平平均间距
            int    distance        = std::abs(result_boxesW[0].second._boundingBox.xmin - result_boxesW[result_boxesW.size() - 1].second._boundingBox.xmax);
            double average_spacing = (s.size() > 1)
                                         ? static_cast<double>(distance - box_sumW + near_dis * ((int)s.size() - 1)) / ((int)s.size() - 1)
                                         : 0.0;
            // S3-调整每个矩形的位置
            double current_x = outside_bbox.xmin;
            for(int index = 0; index < result_boxesW_cp.size(); index++)
            {
                int box_addwidth = (result_boxesW_cp[index].second._deg == 0.0 || result_boxesW_cp[index].second._deg == 180.0) ? result_boxesW_cp[index].second._width : result_boxesW_cp[index].second._height;

                result_boxesW[index].second._boundingBox.xmin = current_x;
                result_boxesW[index].second._boundingBox.xmax = current_x + box_addwidth;
                result_boxesW[index].second._xc               = current_x + static_cast<double>(box_addwidth) / 2;

                if(index + 1 < result_boxesW_cp.size() && !isEqual(result_boxesW_cp[index + 1].second._xc, result_boxesW_cp[index].second._xc)) { current_x += box_addwidth + average_spacing; }
            }
        }    // END Part1

        // Part2:竖着的箱子
        if(!boxesH.empty())
        {
            std::vector<std::pair<int,BoxInfo>> result_boxesH_cp         = boxesH;
            result_boxesH = boxesH;
            std::sort(result_boxesH_cp.begin(), result_boxesH_cp.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });
            // 水平方向上，从小到大排列
            std::sort(result_boxesH.begin(), result_boxesH.end(), [](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });

            // 遍历获取水平方向上的箱子间隙 near_dis
            double first_cx = result_boxesH[0].second._xc;
            double first_xmax = result_boxesH[0].second._boundingBox.xmax;
            double second_xmin = first_xmax;
            for (int i=0;i<result_boxesH.size();i++) {
                if(first_cx != result_boxesH[i].second._xc)
                {
                    second_xmin = result_boxesH[i].second._boundingBox.xmin;
                    break;
                }
            }
            double near_dis = std::abs(first_xmax - second_xmin);

            // 提前计算出所有箱子的高度,供后面计算平均宽度使用
            int box_sumW = std::abs(result_boxesH_cp[0].second._boundingBox.xmin - result_boxesH_cp[result_boxesH_cp.size() - 1].second._boundingBox.xmax);

            double xc_left  = result_boxesH_cp.front().second._xc;
            double xc_right = result_boxesH_cp.back().second._xc;
            // S1-最大外接区域内: 调整最左侧和最右侧的箱子各到其临近的左右边界
            if(!result_boxesH_cp.empty())
            {
                for(auto& box : result_boxesH)
                {
                    // 最左面的箱子
                    if(std::abs(box.second._xc - xc_left) < _eps)
                    {
                        int delta_x           = outside_bbox.xmin - box.second._boundingBox.xmin;
                        box.second._boundingBox.xmin = outside_bbox.xmin;
                        box.second._boundingBox.xmax += delta_x;
                        box.second._xc += delta_x;
                    }
                    // 最右面的箱子
                    if(std::abs(box.second._xc - xc_right) < _eps)
                    {
                        int delta_x           = outside_bbox.xmax - box.second._boundingBox.xmax;
                        box.second._boundingBox.xmax = outside_bbox.xmax;
                        box.second._boundingBox.xmin += delta_x;
                        box.second._xc += delta_x;
                    }
                }
            }

            // 计算 boxes 中 x_c 不一样值的个数：s.size()
            std::set<int> s;
            for(const auto& box : result_boxesH)
            {
                s.insert(box.second._xc);
            }

            // S2-找到最左侧和最右侧的箱子间距 && 计算水平平均间距
            int    distance        = std::abs(result_boxesH[0].second._boundingBox.xmin - result_boxesH[result_boxesH.size() - 1].second._boundingBox.xmax);
            double average_spacing = (s.size() > 1)
                                         ? static_cast<double>(distance - box_sumW + near_dis * ((int)s.size() - 1)) / ((int)s.size() - 1)
                                         : 0.0;

            // S3-调整每个矩形的位置
            double current_x = outside_bbox.xmin;
            for(int index = 0; index < result_boxesH_cp.size(); index++)
            {
                int box_addwidth = (result_boxesH_cp[index].second._deg == 0.0 || result_boxesH_cp[index].second._deg == 180.0) ? result_boxesH_cp[index].second._width : result_boxesH_cp[index].second._height;

                result_boxesH[index].second._boundingBox.xmin = current_x;
                result_boxesH[index].second._boundingBox.xmax = current_x + box_addwidth;
                result_boxesH[index].second._xc               = current_x + static_cast<double>(box_addwidth / 2);

                if(index + 1 < result_boxesH_cp.size() && !isEqual(result_boxesH_cp[index + 1].second._xc, result_boxesH_cp[index].second._xc)) { current_x += box_addwidth + average_spacing; }
            }
        }    // END Part2

        result_boxes.clear();
        result_boxes.insert(result_boxes.end(), result_boxesW.begin(), result_boxesW.end());
        result_boxes.insert(result_boxes.end(), result_boxesH.begin(), result_boxesH.end());
    }    // 水平等距分布
    return result_boxes;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::CenterShift(
    const std::vector<std::pair<int, BoxInfo>> boxes,
    const PalletInfo&                          pallet_info,
    const PackType&                            pack_type)
{
    //在区域 full_roi 内扩散所有箱体
    std::vector<std::pair<int, BoxInfo>> center_boxes;
    center_boxes = boxes;
    if(center_boxes.empty())
        return center_boxes;

    ///******************************* S0: 将所以箱体移动至居中位置  *******************************
    // 图像画布中心
    int center_x = pallet_info.d2 / 2;
    int center_y = pallet_info.d1 / 2;
    /*if(pack_type == PackType::Chessboard)
    {
        // 所有箱子的中心
        float boxes_cx = 0.0f, boxes_cy = 0.0f;
        // 所有中心点坐标累加
        for(const auto box : center_boxes)
        {
            boxes_cx += box.second._xc;
            boxes_cy += box.second._yc;
        }
        boxes_cx = boxes_cx / center_boxes.size();
        boxes_cy = boxes_cy / center_boxes.size();

        // 向中心移动偏置值
        int bias_x = center_x - boxes_cx;
        int bias_y = center_y - boxes_cy;

        // 中心偏移后赋值[中心点&外包围盒偏移]
        for(auto& box : center_boxes)
        {
            box.second._xc += bias_x;
            box.second._yc += bias_y;
            box.second._boundingBox.xmin += bias_x;
            box.second._boundingBox.ymin += bias_y;
            box.second._boundingBox.xmax += bias_x;
            box.second._boundingBox.ymax += bias_y;
        }
    }
    else */
    if(pack_type == PackType::Chessboard || pack_type == PackType::LengthAndBreadth)
    {
        // 整体移动至中心位置
        std::sort(center_boxes.begin(),center_boxes.end(),[](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._xc < b.second._xc; });
        double lt_x = center_boxes[0].second._boundingBox.xmin;
        double rb_x = center_boxes[center_boxes.size()-1].second._boundingBox.xmax;
        std::sort(center_boxes.begin(),center_boxes.end(),[](const std::pair<int,BoxInfo>& a, const std::pair<int,BoxInfo>& b) { return a.second._yc < b.second._yc; });
        double lt_y = center_boxes[0].second._boundingBox.ymin;
        double rb_y = center_boxes[center_boxes.size()-1].second._boundingBox.ymax;

        double origin_cx = (lt_x + rb_x)/2;
        double origin_cy = (lt_y + rb_y)/2;

        int bias_x = center_x - origin_cx;
        int bias_y = center_y - origin_cy;

        for (auto& box : center_boxes) {
            box.second._xc += bias_x;
            box.second._yc += bias_y;
            box.second._boundingBox.xmin += bias_x;
            box.second._boundingBox.ymin += bias_y;
            box.second._boundingBox.xmax += bias_x;
            box.second._boundingBox.ymax += bias_y;
        }
    }
    else if(pack_type == PackType::Convoluted)
    {
        // 中心偏移后赋值
        std::vector<std::pair<int, BoxInfo>> ShiftBoxVector;
        int maxLayer = 0;
        for(const auto& item : center_boxes)
            maxLayer = std::max(maxLayer, item.first);
        for(int layerNumber = 0; layerNumber <= maxLayer; layerNumber++)
        {
            double                               boxes_cx = 0, boxes_cy = 0;    // 每层回字型所有箱子的中心
            std::vector<std::pair<int, BoxInfo>> newBoxVector;

            for(const auto& item : center_boxes)
            {
                if(item.first == layerNumber) { newBoxVector.push_back(item); }
            }
            if(newBoxVector.empty())
                continue;

            // 所有中心点坐标累加
            for(const auto& box : newBoxVector)
            {
                boxes_cx += box.second._xc;
                boxes_cy += box.second._yc;
            }
            boxes_cx = boxes_cx / newBoxVector.size();
            boxes_cy = boxes_cy / newBoxVector.size();

            double bias_x = center_x - boxes_cx;
            double bias_y = center_y - boxes_cy;

            // 向中心移动偏置值
            for(auto& box : newBoxVector)
            {
                box.second._xc += bias_x;
                box.second._yc += bias_y;
                box.second._boundingBox.xmin += bias_x;
                box.second._boundingBox.ymin += bias_y;
                box.second._boundingBox.xmax += bias_x;
                box.second._boundingBox.ymax += bias_y;
            }
            ShiftBoxVector.insert(ShiftBoxVector.end(), newBoxVector.begin(), newBoxVector.end());
        }
        center_boxes = ShiftBoxVector;
    }
//    imageShow(center_boxes,pallet_info);

    return center_boxes;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::stackGenerator(
    const PalletInfo& pallet_info,
    const PalletInfo& palletInfo_old,
    const PackType&   pack_type,
    const StackDeg&   stack_deg)
{
    std::vector<std::pair<int, BoxInfo>> Allbox;
    switch(pack_type)
    {
        case PackType::Chessboard:
            Allbox = ChessboardGenerator(pallet_info, stack_deg);
            break;
        case PackType::LengthAndBreadth:
            Allbox = LengthAndBreadthGenerator(pallet_info, stack_deg);
            break;
        case PackType::Convoluted:
            Allbox = ConvolutedGenerator(palletInfo_old, stack_deg);
            break;
    }
    return Allbox;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::stackCenterShift(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx)
{
    std::vector<std::pair<int, BoxInfo>> center_boxes, result_boxesX, result_boxesY;

    center_boxes = Allbox;

    ///******************************* S1: 水平等距离分布调整 *******************************
    result_boxesX = distributeXY(center_boxes, false, bbx);

    ///******************************* S2: 垂直等距离分布调整 *******************************
    result_boxesY = distributeXY(result_boxesX, true, bbx);

    return result_boxesY;
}


std::vector<std::pair<int, BoxInfo>> StackGeneration::stackCenterShiftEdge(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx)
{
    std::vector<std::pair<int, BoxInfo>> center_boxes, result_boxesX, result_boxesY;

    center_boxes = Allbox;

    ///******************************* S1: 水平等距离分布调整 *******************************
    result_boxesX = distributeXYEdge(center_boxes, false, bbx);

    ///******************************* S2: 垂直等距离分布调整 *******************************
    result_boxesY = distributeXYEdge(result_boxesX, true, bbx);

    return result_boxesY;
}

std::vector<std::pair<int, BoxInfo>> StackGeneration::convolutedStackCenterShift(const std::vector<std::pair<int, BoxInfo>> Allbox, const BoundingBox& bbx)
{
    _isDistributeDEBUG = false;

    std::vector<std::pair<int, BoxInfo>> center_boxes, result_pair_boxes;
    std::vector<std::pair<int, BoxInfo>>                 result_boxes;

    center_boxes = Allbox;
    if(center_boxes.empty())
        return result_boxes;

    std::sort(center_boxes.begin(), center_boxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
    });
    double lt_x = center_boxes[0].second._boundingBox.xmin;
    std::sort(center_boxes.begin(), center_boxes.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
        return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
    });
    double lt_y = center_boxes[0].second._boundingBox.ymin;

    // 计算 boxes 中 pair 不一样值的个数：s.size()
    std::set<int> s;
    for(const auto& box : center_boxes)
    {
        s.insert(box.first);
    }

    double delta_x = (s.size() > 1) ? std::abs(lt_x - bbx.xmin) / ((int)s.size() - 1) : 0.0;
    double delta_y = (s.size() > 1) ? std::abs(lt_y - bbx.ymin) / ((int)s.size() - 1) : 0.0;

    BoundingBox nextout_bounding_box = bbx;
    int rank = 0;
    for(const int layerKey : s)
    {
        std::vector<std::pair<int, BoxInfo>> result_boxes_batch, result_boxes_trans;
        for(const auto& item : Allbox)
        {
            if(item.first == layerKey) result_boxes_batch.push_back(item);
        }
        if(result_boxes_batch.empty())
        {
            rank++;
            continue;
        }

        if(rank != 0)
        {
            // 获取每个回字圈的左上 右下坐标
            std::sort(result_boxes_batch.begin(), result_boxes_batch.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.xmin < b.second._boundingBox.xmin;
            });
            double lt_x_batch = result_boxes_batch[0].second._boundingBox.xmin;
            std::sort(result_boxes_batch.begin(), result_boxes_batch.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.ymin < b.second._boundingBox.ymin;
            });
            double lt_y_batch = result_boxes_batch[0].second._boundingBox.ymin;
            std::sort(result_boxes_batch.begin(), result_boxes_batch.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.xmax > b.second._boundingBox.xmax;
            });
            double rb_x_batch = result_boxes_batch[0].second._boundingBox.xmax;
            std::sort(result_boxes_batch.begin(), result_boxes_batch.end(), [](const std::pair<int, BoxInfo>& a, const std::pair<int, BoxInfo>& b) {
                return a.second._boundingBox.ymax > b.second._boundingBox.ymax;
            });
            double rb_y_batch = result_boxes_batch[0].second._boundingBox.ymax;

            nextout_bounding_box.xmin = lt_x_batch - ((int)s.size() - 1 - rank) * delta_x;
            nextout_bounding_box.ymin = lt_y_batch - ((int)s.size() - 1 - rank) * delta_y;
            nextout_bounding_box.xmax = rb_x_batch + ((int)s.size() - 1 - rank) * delta_x;
            nextout_bounding_box.ymax = rb_y_batch + ((int)s.size() - 1 - rank) * delta_y;
        }

#if 0
        imageShow(result_boxes_batch,nextout_bounding_box,nextout_bounding_box);
#endif
        result_boxes_trans = ConvolutedDistributeXY(result_boxes_batch, nextout_bounding_box);
#if 0
        imageShow(result_boxes_trans);
#endif

        result_pair_boxes.insert(result_pair_boxes.end(), result_boxes_trans.begin(), result_boxes_trans.end());
        rank++;
    }

    result_boxes = result_pair_boxes;

    //#if 1
    //    imageShow(center_boxes);
    //#endif
    //    ///******************************* S1: 水平等距离分布调整 *******************************
    //    result_boxesX = DistributeShift(center_boxes, false, bbx);
    //    imageShow(result_boxesX);
    //
    //    ///******************************* S2: 垂直等距离分布调整 *******************************
    //    result_boxesY = DistributeShift(result_boxesX, true, bbx);
    //
    //#if 0
    //    imageShow(result_boxesY);
    //#endif
    return result_boxes;
}

std::vector<BoxInfo> BoxOutward(const std::vector<BoxInfo> Allbox)
{
    // 找到所有箱子的中心
    std::vector<BoxInfo> result = Allbox;
    if(result.empty())
        return result;
    std::sort(result.begin(), result.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._boundingBox.xmin < b._boundingBox.xmin; });
    int temp_xmin = result[0]._boundingBox.xmin;
    std::sort(result.begin(), result.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._boundingBox.xmax > b._boundingBox.xmax; });
    int temp_xmax = result[0]._boundingBox.xmax;
    std::sort(result.begin(), result.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._boundingBox.ymin < b._boundingBox.ymin; });
    int temp_ymin = result[0]._boundingBox.ymin;
    std::sort(result.begin(), result.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._boundingBox.ymax > b._boundingBox.ymax; });
    int temp_ymax = result[0]._boundingBox.ymax;

    double c_x = (temp_xmin + temp_xmax) / 2;
    double c_y = (temp_ymin + temp_ymax) / 2;
    // 根据箱子中心来调整方向
    for(auto& box : result)
    {
        // 落在中心迪卡尔X轴上
        if(std::abs(box._yc - c_y) < _eps)
        {
            if(box._xc < c_x) { box._deg = (box._deg == 90.0) ? 270 : box._deg; }
            else if(box._xc > c_x)
            {
                box._deg = (box._deg == 270.0) ? 90 : box._deg;
            }
        }
        // 落在中心迪卡尔Y轴上
        else if(std::abs(box._xc - c_x) <= _eps)
        {
            if(box._yc < c_y) { box._deg = (box._deg == 180.0) ? 0 : box._deg; }
            else if(box._yc > c_y)
            {
                box._deg = (box._deg == 0.0) ? 180 : box._deg;
            }
        }
        // 落在迪卡尔坐标系第II象限
        else if(box._xc < c_x && box._yc < c_y)
        {
            box._deg = (box._deg == 270.0) ? 0 : box._deg;     //朝下的调整为朝上
            box._deg = (box._deg == 90.0) ? 270 : box._deg;    //朝右的调整为朝左
        }
        // 落在迪卡尔坐标系第III象限
        else if(box._xc < c_x && box._yc > c_y)
        {
            box._deg = (box._deg == 0.0) ? 180 : box._deg;     //朝上的调整为朝下
            box._deg = (box._deg == 90.0) ? 270 : box._deg;    //朝右的调整为朝左
        }
        // 落在迪卡尔坐标系第IV象限
        else if(box._xc > c_x && box._yc > c_y)
        {
            box._deg = (box._deg == 0.0) ? 180 : box._deg;     //朝上的调整为朝下
            box._deg = (box._deg == 270.0) ? 90 : box._deg;    //朝左的调整为朝右
        }
        // 落在迪卡尔坐标系第I象限
        else if(box._xc > c_x && box._yc < c_y)
        {
            box._deg = (box._deg == 180.0) ? 0 : box._deg;     //朝下的调整为朝上
            box._deg = (box._deg == 270.0) ? 90 : box._deg;    //朝左的调整为朝右
        }
    }

    return result;
}

std::vector<BoxInfo> StackGeneration::orientAdjust(const std::vector<BoxInfo> Allbox, const PositiveDirection& dir)
{
    //角度调整策略
    // dir: 一致，1-向外
    //一致：生成时箱子角度（默认）
    //向外：以垛板为中心，虚拟出迪卡尔坐标系（蓝色），在每个象限中的箱子的方向角度变为如图的方向（视中心点落在位置判断在哪个象限）
    std::vector<BoxInfo> result;
    switch(dir)
    {
        case PositiveDirection::Consistent:
            result = Allbox;
            break;
        case PositiveDirection::Outward:
            result = BoxOutward(Allbox);
            break;
    }
    return result;
}

std::vector<BoxInfo> BombShift(const std::vector<BoxInfo>& Allbox, const PalletInfo& pallet_info)
{
    std::vector<BoxInfo> results;
    results = Allbox;
    if(results.empty())
        return results;

    ///以画布为中心，各矩形中心至画布中心的距离 distance，x 坐标以 k 倍扩散
    int center_x = pallet_info.d2 / 2;
    int center_y = pallet_info.d1 / 2;

    ///自动计算ks值
    int     max_distance = 0;
    BoxInfo one_max_box;
    for(const auto item : results)
    {
        int dis = std::sqrt((item._xc - center_x) * (item._xc - center_x) + (item._yc - center_y) * (item._yc - center_y));
        if(dis > max_distance)
        {
            max_distance = dis;
            one_max_box  = item;
        }
    }

    float angle = std::atan2(std::abs(one_max_box._yc - center_y), std::abs(one_max_box._xc - center_x));

    float shift_dis1 = 0.0f;
    float shift_dis2 = 0.0f;
    if(one_max_box._deg == 0.0 || one_max_box._deg == 180.0)
    {
        if(std::abs(std::cos(angle)) > 1e-6) shift_dis1 = 1.0f * (one_max_box._xc - one_max_box._width / 2) / std::cos(angle);
        if(std::abs(std::sin(angle)) > 1e-6) shift_dis2 = 1.0f * (one_max_box._yc - one_max_box._height / 2) / std::sin(angle);
    }
    else if(one_max_box._deg == 90.0 || one_max_box._deg == 270.0)
    {
        if(std::abs(std::cos(angle)) > 1e-6) shift_dis1 = 1.0f * (one_max_box._xc - one_max_box._height / 2) / std::cos(angle);
        if(std::abs(std::sin(angle)) > 1e-6) shift_dis2 = 1.0f * (one_max_box._yc - one_max_box._width / 2) / std::sin(angle);
    }

    double distance = std::sqrt((one_max_box._xc - center_x) * (one_max_box._xc - center_x)
                                + (one_max_box._yc - center_y) * (one_max_box._yc - center_y));
    float k1 = (distance > 1e-6) ? (1 + shift_dis1 / distance) : 1.0f;
    float k2 = (distance > 1e-6) ? (1 + shift_dis2 / distance) : 1.0f;

    float ks = std::min(k1, k2);
    for(auto& item : results)
    {
        int delta_x = item._xc - center_x;
        int delta_y = item._yc - center_y;

        item._xc = center_x + delta_x * ks;
        item._yc = center_y + delta_y * ks;

        int w = item._width / 2;
        int h = item._height / 2;

        if(item._deg == 0.0 || item._deg == 180.0)
        {
            item._boundingBox.xmin = item._xc - w;
            item._boundingBox.xmax = item._xc + w;
            item._boundingBox.ymin = item._yc - h;
            item._boundingBox.ymax = item._yc + h;
        }
        else if(item._deg == 90.0 || item._deg == 270.0)
        {
            item._boundingBox.xmin = item._xc - h;
            item._boundingBox.xmax = item._xc + h;
            item._boundingBox.ymin = item._yc - w;
            item._boundingBox.ymax = item._yc + w;
        }
    }
    return results;
}

std::vector<BoxInfo> StackGeneration::DistributeShift(const std::vector<BoxInfo>& Allbox, bool is_vertical, const BoundingBox& bbx)
{
    std::vector<BoxInfo> results;
    results = Allbox;

    ///以最大外包围边界 bbx的几何中心,来扩散箱子
    double center_x = static_cast<double>(bbx.xmin + bbx.xmax) / 2;
    double center_y = static_cast<double>(bbx.ymin + bbx.ymax) / 2;

    /// 垂直方向，扩散开
    if(is_vertical)
    {
        // 自动计算ks值
        int     max_distance = 0;
        BoxInfo yMax_box;
        for(const auto item : results)
        {
            int y_dis = std::abs(item._yc - center_y);
            if(y_dis > max_distance)
            {
                max_distance = y_dis;
                yMax_box     = item;
            }
        }

        // 如果最远的箱子在最大外接框中心的上侧
        float ks = 0.0f;
        if(yMax_box._yc >= bbx.ymin && yMax_box._yc < center_y)
        {
            ks = static_cast<double>(bbx.ymin - center_y) / std::abs(yMax_box._boundingBox.ymin - center_y);
            ks = std::round(ks * std::pow(10, 3)) / std::pow(10, 3) - 0.01;    // deal lost double precision
        }
        // 如果最远的箱子在最大外接框中心的下侧
        else if(yMax_box._yc > center_y && yMax_box._yc <= bbx.ymax)
        {
            ks = static_cast<double>(bbx.ymax - center_y) / std::abs(yMax_box._boundingBox.ymax - center_y);
            ks = std::round(ks * std::pow(10, 3)) / std::pow(10, 3) + 0.01;    // deal lost double precision
        }

        // 根据ks调整每个箱子
        for(auto& item : results)
        {
            int delta_y = item._yc - center_y;
            item._yc    = center_y + delta_y * ks;

            int w_half = item._width / 2;
            int h_half = item._height / 2;

            if(item._deg == 0.0 || item._deg == 180.0)
            {
                item._boundingBox.ymin = item._yc - h_half;
                item._boundingBox.ymax = item._yc + h_half;
            }
            else if(item._deg == 90.0 || item._deg == 270.0)
            {
                item._boundingBox.ymin = item._yc - w_half;
                item._boundingBox.ymax = item._yc + w_half;
            }
        }
    }
    /// 水平方向，扩散开
    else
    {
        // 自动计算ks值
        int     max_distance = 0;
        BoxInfo xMax_box;
        for(const auto item : results)
        {
            int x_dis = std::abs(item._xc - center_x);
            if(x_dis > max_distance)
            {
                max_distance = x_dis;
                xMax_box     = item;
            }
        }

        // 如果最远的箱子在最大外接框中心的左侧
        double ks = 0;
        if(xMax_box._boundingBox.xmin >= bbx.xmin && xMax_box._xc < center_x)
        {
            ks = static_cast<double>(bbx.xmin - center_x) / std::abs(xMax_box._boundingBox.xmin - center_x);
            ks = std::round(ks * std::pow(10, 3)) / std::pow(10, 3) - 0.01;    // deal lost double precision
        }
        // 如果最远的箱子在最大外接框中心的右侧
        else if(xMax_box._xc > center_x && xMax_box._boundingBox.xmax <= bbx.xmax)
        {
            ks = static_cast<double>(bbx.xmax - center_x) / std::abs(xMax_box._boundingBox.xmax - center_x);
            ks = std::round(ks * std::pow(10, 3)) / std::pow(10, 3) + 0.01;    // deal lost double precision
        }

        // 根据ks调整每个箱子
        for(auto& item : results)
        {
            double delta_x = item._xc - center_x;
            item._xc       = center_x + static_cast<double>(delta_x * ks);

            double w_half = item._width / 2;
            double h_half = item._height / 2;

            if(item._deg == 0.0 || item._deg == 180.0)
            {
                item._boundingBox.xmin = item._xc - w_half;
                item._boundingBox.xmax = item._xc + w_half;
            }
            else if(item._deg == 90.0 || item._deg == 270.0)
            {
                item._boundingBox.xmin = item._xc - h_half;
                item._boundingBox.xmax = item._xc + h_half;
            }
        }
    }
    return results;
}

float StackGeneration::GetCoverRate(const std::vector<BoxInfo>& boxes, const sapp::PalletInfo& pallet_info)
{
    if(boxes.empty())
        return 0.0f;
    int   allboxes_area   = (boxes[0]._height * boxes[0]._width) * boxes.size();
    int   background_area = (pallet_info.d1 - pallet_info.bottom - pallet_info.top) * (pallet_info.d2 - pallet_info.left - pallet_info.right);
    if(background_area <= 0)
        return 0.0f;
    float rate            = static_cast<float>(allboxes_area) / static_cast<float>(background_area);
    return rate;
}
