#include "Algorithm.h"

#include "s/common/Core/Log.h"
#include <Eigen/Geometry>
#include <Eigen/Dense>
using namespace sapp;
using namespace std;
using namespace s::common;

namespace sapp {
#if OPENCV_USED
static cv::Mat _src;
static int     _num = 0;
bool           saveSortResultImage(
              cv::Mat                        src,
              const std::string              name_diretion,
              const std::vector<BoxInfo>     boxList,
              const std::vector<std::string> save_order_list)
{
    int    fontFace  = cv::FONT_HERSHEY_COMPLEX;
    double fontScale = 0.5;
    int    thickness = 1;

    ///绘制排序结果
    cv::Mat     BackgroundImgclone = src.clone();
    int         Number             = 0;
    std::string text;
    for(int index = 0; index < save_order_list.size(); index++)
    {
        for(auto v1 : boxList)
        {
            if(v1._uuid == save_order_list[index])
            {
                cv::putText(
                    BackgroundImgclone,
                    std::to_string(Number),
                    cv::Point2f(v1._yc - 10, v1._xc),
                    fontFace * 2,
                    fontScale * 5,
                    cv::Scalar(0, 255, 0),
                    thickness,
                    cv::LINE_8);
            }
        }
        Number++;
    }

    cv::imwrite("./" + name_diretion + ".png", BackgroundImgclone);
    _num++;
    return true;
}

std::vector<std::string> sortBox(std::vector<BoxInfo>& boxList, std::vector<double> base_pos, std::string name_diretion, cv::Mat src)
{
    std::string              pallet_x_positive = "d3";
    std::string              pallet_x_negative = "d1";
    std::string              pallet_y_positive = "d2";
    std::string              pallet_y_negitive = "d4";
    std::vector<std::string> pallet_sides      = {pallet_x_negative, pallet_y_positive, pallet_x_positive, pallet_y_negitive};

    std::vector<std::string> _save_pass_box_pos;
    std::vector<std::string> _save_order_list;
    std::vector<std::string> _save_forward_x_axis;
    std::vector<std::string> _save_forward_y_axis;

    _save_pass_box_pos.clear();
    _save_order_list.clear();
    _save_forward_x_axis.clear();
    _save_forward_y_axis.clear();
    int count = 0;

    while(count < boxList.size())
    {
        Position    max_distance_pos   = find_current_level_max_distance(boxList, base_pos, _save_order_list, _save_pass_box_pos);
        std::string current_boxes_name = max_distance_pos.box_name;

        // 无可选结果或返回哨兵值时，从尚未排序的箱子中任选一个，保证能够结束且结果完整
        if(current_boxes_name.empty() || "0" == current_boxes_name
                || std::find_if(boxList.begin(), boxList.end(), [&](const BoxInfo& box) {
                       return box._uuid == current_boxes_name;
                   }) == boxList.end())
        {
            int fallbackId = -1;
            for(int i = 0; i < (int)boxList.size(); i++)
            {
                if(!is_include(boxList.at(i)._uuid, _save_order_list))
                {
                    fallbackId = i;
                    break;
                }
            }
            if(fallbackId < 0)
                break;
            current_boxes_name = boxList.at(fallbackId)._uuid;
        }

        count = count + 1;

        // 找到最远箱子的补全信息
        bool    isFindName = false;
        BoxInfo box_information;
        int     findId = 0;
        for(int i = 0; i < boxList.size(); i++)
        {
            if(current_boxes_name == boxList.at(i)._uuid)
            {
                isFindName      = true;
                box_information = boxList.at(i);
                findId          = i;
                break;
            }
        }

        //如果找到
        if(isFindName)
        {
            find_stack_direction(
                current_boxes_name, box_information, pallet_sides, _save_pass_box_pos, _save_order_list, _save_forward_x_axis, _save_forward_y_axis);
            if(std::find(_save_order_list.begin(), _save_order_list.end(), current_boxes_name) != _save_order_list.end())
            {
                boxList.at(findId)._status = true;
                if(std::find(_save_pass_box_pos.begin(), _save_pass_box_pos.end(), current_boxes_name) != _save_pass_box_pos.end())
                {
                    std::vector<std::string> _copy_save_pass_box_pos = _save_pass_box_pos;
                    int                      _pos                    = 0;
                    for(int i = 0; i < _copy_save_pass_box_pos.size(); i++)
                    {
                        if(_copy_save_pass_box_pos[i] == current_boxes_name)
                        {
                            _pos = i;
                            break;
                        }
                    }
                    _save_pass_box_pos.erase(_save_pass_box_pos.begin() + _pos);
                }
            }
            if(_save_forward_x_axis.size() == 1 && _save_forward_y_axis.size() == 1)
            {
                if(boxList.at(findId)._status)
                {
                    // 开始计算每一个当前箱子根据朝向取出所有的面进行判断的循环
                    loop_the_boxes_into_order_lists(
                        current_boxes_name, boxList, pallet_sides, _save_order_list, _save_forward_x_axis, _save_forward_y_axis);
                }
            }
            else
            {
                std::cout << "current_boxes_name: ===== " << current_boxes_name << std::endl;
            }

        }    //如果找到

        if(count != _save_order_list.size() && !is_include(current_boxes_name, _save_order_list) && "0" != current_boxes_name)
        {
            _save_order_list.push_back(current_boxes_name);
            boxList.at(findId)._status = true;
        }
        // 确保当前箱子一定进入排序结果
        if(isFindName && !is_include(current_boxes_name, _save_order_list))
        {
            _save_order_list.push_back(current_boxes_name);
            boxList.at(findId)._status = true;
        }
        Log::debug(USER_LOG, "[Sort]count:{}, _save_order_list size:{}", count, _save_order_list.size());
    }    // while boxList.size()

    // 兜底：任何未排序的箱子按原顺序补齐
    for(const auto& box : boxList)
    {
        if(!is_include(box._uuid, _save_order_list))
            _save_order_list.push_back(box._uuid);
    }

    for(int i = 0; i < _save_order_list.size(); i++)
    {
        Log::debug(USER_LOG, "-------- _save_order_list[{}]: {}", i, _save_order_list.at(i));
    }

    saveSortResultImage(src, name_diretion, boxList, _save_order_list);
    _src = src;

    return _save_order_list;
}
#endif

/**
 * @brief 针对单个垛型的数组进行排序, A垛和B垛需要各排序一次
 * @param boxList
 * @param base_pos
 * @return 排序后的uuid数组
 */
std::vector<std::string> sortBox(std::vector<BoxInfo>& boxList, std::vector<double> base_pos)
{
    std::string              pallet_x_positive = "d3";
    std::string              pallet_x_negative = "d1";
    std::string              pallet_y_positive = "d2";
    std::string              pallet_y_negitive = "d4";
    std::vector<std::string> pallet_sides      = {pallet_x_negative, pallet_y_positive, pallet_x_positive, pallet_y_negitive};

    std::vector<std::string> _save_pass_box_pos;
    std::vector<std::string> _save_order_list;
    std::vector<std::string> _save_forward_x_axis;
    std::vector<std::string> _save_forward_y_axis;

    _save_pass_box_pos.clear();
    _save_order_list.clear();
    _save_forward_x_axis.clear();
    _save_forward_y_axis.clear();
    int count = 0;

    while(count < boxList.size())
    {
        Position    max_distance_pos   = find_current_level_max_distance(boxList, base_pos, _save_order_list, _save_pass_box_pos);
        std::string current_boxes_name = max_distance_pos.box_name;
        if(current_boxes_name.empty() || "0" == current_boxes_name
                || std::find_if(boxList.begin(), boxList.end(), [&](const BoxInfo& box) {
                       return box._uuid == current_boxes_name;
                   }) == boxList.end())
        {
            int fallbackId = -1;
            for(int i = 0; i < (int)boxList.size(); i++)
            {
                if(!is_include(boxList.at(i)._uuid, _save_order_list))
                {
                    fallbackId = i;
                    break;
                }
            }
            if(fallbackId < 0)
                break;
            current_boxes_name = boxList.at(fallbackId)._uuid;
        }
        //        std::cout << "===================================================" << std::endl;
        //        std::cout << "max_distance_pos name:  " << max_distance_pos.box_name << std::endl;
        //        std::cout << "max_distance :  " << max_distance_pos.max_distance << std::endl;

        count = count + 1;

        // 找到最远箱子的补全信息
        bool    isFindName = false;
        BoxInfo box_information;
        int     findId = 0;
        for(int i = 0; i < boxList.size(); i++)
        {
            if(current_boxes_name == boxList.at(i)._uuid)
            {
                isFindName      = true;
                box_information = boxList.at(i);
                findId          = i;
                break;
            }
        }

        //如果找到
        if(isFindName)
        {
            find_stack_direction(
                current_boxes_name, box_information, pallet_sides, _save_pass_box_pos, _save_order_list, _save_forward_x_axis, _save_forward_y_axis);
            if(std::find(_save_order_list.begin(), _save_order_list.end(), current_boxes_name) != _save_order_list.end())
            {
                boxList.at(findId)._status = true;
                if(std::find(_save_pass_box_pos.begin(), _save_pass_box_pos.end(), current_boxes_name) != _save_pass_box_pos.end())
                {
                    std::vector<std::string> _copy_save_pass_box_pos = _save_pass_box_pos;
                    int                      _pos                    = 0;
                    for(int i = 0; i < _copy_save_pass_box_pos.size(); i++)
                    {
                        if(_copy_save_pass_box_pos[i] == current_boxes_name)
                        {
                            _pos = i;
                            break;
                        }
                    }
                    _save_pass_box_pos.erase(_save_pass_box_pos.begin() + _pos);
                }
            }
            if(_save_forward_x_axis.size() == 1 && _save_forward_y_axis.size() == 1)
            {
                if(boxList.at(findId)._status)
                {
                    // 开始计算每一个当前箱子根据朝向取出所有的面进行判断的循环
                    loop_the_boxes_into_order_lists(
                        current_boxes_name, boxList, pallet_sides, _save_order_list, _save_forward_x_axis, _save_forward_y_axis);
                }
            }
            else
            {
                std::cout << "current_boxes_name: ===== " << current_boxes_name << std::endl;
            }

        }    //如果找到

        if(count != _save_order_list.size() && !is_include(current_boxes_name, _save_order_list) && "0" != current_boxes_name)
        {
            _save_order_list.push_back(current_boxes_name);
            boxList.at(findId)._status = true;
        }
        // 确保当前箱子一定进入排序结果
        if(isFindName && !is_include(current_boxes_name, _save_order_list))
        {
            _save_order_list.push_back(current_boxes_name);
            boxList.at(findId)._status = true;
        }
        Log::debug(USER_LOG, "[Sort]count:{}, _save_order_list size:{}", count, _save_order_list.size());
    }    // while boxList.size()

    // 兜底：任何未排序的箱子按原顺序补齐
    for(const auto& box : boxList)
    {
        if(!is_include(box._uuid, _save_order_list))
            _save_order_list.push_back(box._uuid);
    }

    for(int i = 0; i < _save_order_list.size(); i++)
    {
        Log::debug(USER_LOG, "-------- _save_order_list[{}]: {}", i, _save_order_list.at(i));
    }

    return _save_order_list;
}

Position find_current_level_max_distance(
    std::vector<BoxInfo>&      level_boxes,
    const std::vector<double>& origin_pos,
    std::vector<std::string>&  save_order_list,
    std::vector<std::string>&  save_pass_box_pos)
{
    double   origin_xc = origin_pos[0];
    double   origin_yc = origin_pos[1];
    double   origin_zc = origin_pos[2];
    Position tmp_save_max_pos_information;
    tmp_save_max_pos_information.max_distance = 0.0;
    tmp_save_max_pos_information.box_name     = "0";

    std::pair<bool, double> ret_comput;
    for(int i = 0; i < level_boxes.size(); i++)
    {
        BoxInfo package = level_boxes[i];

        if(!is_include(level_boxes[i]._uuid, save_order_list))
        {
            if(!is_include(level_boxes[i]._uuid, save_pass_box_pos))
            {
                ret_comput = computing_distance(package, origin_xc, origin_yc, origin_zc, tmp_save_max_pos_information.max_distance);

                if(ret_comput.first)
                {
                    tmp_save_max_pos_information.max_distance = ret_comput.second;
                    tmp_save_max_pos_information.box_name     = level_boxes[i]._uuid;
                }
            }
        }
    }

    return tmp_save_max_pos_information;
}

bool boxIsClose(const BoxInfo& rect1, const BoxInfo& rect2, char dir, int delta_x, int delta_y)
{
    //基准箱子
    int xmin = rect1._boundingBox.xmin;
    int xmax = rect1._boundingBox.xmax;
    int ymin = rect1._boundingBox.ymin;
    int ymax = rect1._boundingBox.ymax;

    //待候选箱子
    int xmin1 = rect2._boundingBox.xmin;
    int xmax1 = rect2._boundingBox.xmax;
    int ymin1 = rect2._boundingBox.ymin;
    int ymax1 = rect2._boundingBox.ymax;

    // x方向上的邻近关系：上下
    if(dir == 'x')
    {
        bool delta_x_near = (std::abs(xmin - xmax1) <= delta_x) || (std::abs(xmin1 - xmax) <= delta_x);
        bool condition1   = ymin > ymin1 && ymin < ymax1;
        bool condition2   = ymax > ymin1 && ymax < ymax1;
        //        bool condition3   = ymax == ymin1 || ymax1 == ymin;
        if(delta_x_near && (condition1 || condition2 /*|| condition3*/)) { return true; }
        else
        {
            return delta_x_near && (ymin == ymin1 || ymax == ymax1);
        }
    }
    // y方向上的邻近关系：左右
    if(dir == 'y')
    {
        bool delta_y_near = (std::abs(ymin - ymax1) <= delta_y) || (std::abs(ymin1 - ymax) <= delta_y);
        bool condition1   = xmin > xmin1 && xmin < xmax1;
        bool condition2   = xmax > xmin1 && xmax < xmax1;
        //        bool condition3   = xmax == xmin1 || xmax1 == xmin;
        if(delta_y_near && (condition1 || condition2 /* || condition3*/)) { return true; }
        else
        {
            return delta_y_near && (xmin == xmin1 || xmax == xmax1);
        }
    }
    return false;
}

/**
 * @brief A垛和B垛箱体列表查找边
 * @param stackA
 * @param stackB
 */
void findNearBox(std::vector<BoxInfo>& stack, const std::string side_direction, int delta_x, int delta_y)
{
    for(auto& rect : stack)
    {
        if(side_direction == "left")
        {
            /// xp
            {
                std::vector<BoxInfo> cur;
                for(const auto& item : stack)
                {
                    // xp对应的上下:下
                    if(boxIsClose(rect, item, 'x', delta_x, delta_y) && (rect._boundingBox.xmax <= item._boundingBox.xmin)) { cur.push_back(item); }
                }
                std::sort(cur.begin(), cur.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._xc < b._xc; });
                int length = cur.size();
                while(length)
                {
                    const auto& obj     = cur.back();
                    auto        IsClose = std::find_if(
                        cur.begin(), cur.end(), [&](const BoxInfo& item) { return (&item != &obj) && boxIsClose(item, obj, 'x', delta_x, delta_y); });
                    if(IsClose != cur.end()) { cur.pop_back(); }
                    length--;
                }
                for(int i = 0; i < cur.size(); i++)
                {
                    if(rect._uuid != cur.at(i)._uuid) { rect._xp.push_back(cur.at(i)._uuid); }
                }
                if(rect._xp.empty())
                {
                    //                    if(height - rect._boundingBox.xmax <= delta_x)    //靠下边了
                    rect._xp.push_back("d2");
                    //                    else
                    //                    {
                    //                        rect._xp.push_back("Nan");
                    //                    }
                }
            }

            /// xn
            {
                std::vector<BoxInfo> cur1;
                for(const auto& item : stack)
                {
                    // xp对应的上下:上
                    if((&item != &rect) && boxIsClose(rect, item, 'x', delta_x, delta_y) && (rect._boundingBox.xmin >= item._boundingBox.xmax))
                    { cur1.push_back(item); }
                }
                std::sort(cur1.begin(), cur1.end(), [](const BoxInfo& a, const BoxInfo& b) { return b._xc < a._xc; });
                int length1 = cur1.size();
                while(length1)
                {
                    const auto& obj     = cur1.back();
                    auto        IsClose = std::find_if(cur1.begin(), cur1.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'x', delta_x, delta_y);
                    });
                    if(IsClose != cur1.end()) { cur1.pop_back(); }
                    length1--;
                }
                for(int i = 0; i < cur1.size(); i++)
                {
                    if(rect._uuid != cur1.at(i)._uuid) { rect._xn.push_back(cur1.at(i)._uuid); }
                }
                if(rect._xn.empty())
                {
                    //                    if(rect._boundingBox.xmin <= delta_x)    //靠上边了
                    rect._xn.push_back("d4");
                    //                    else
                    //                    {
                    //                        rect._xn.push_back("Nan");
                    //                    }
                }
            }

            /// yp
            {
                std::vector<BoxInfo> cur2;
                for(const auto& item : stack)
                {
                    // yp对应的左右：右
                    if((&item != &rect) && boxIsClose(rect, item, 'y', delta_x, delta_y) && (rect._boundingBox.ymax <= item._boundingBox.ymin))
                    { cur2.push_back(item); }
                }
                std::sort(cur2.begin(), cur2.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._yc < b._yc; });

                int length2 = cur2.size();
                while(length2)
                {
                    const auto& obj     = cur2.back();
                    auto        IsClose = std::find_if(cur2.begin(), cur2.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'y', delta_x, delta_y);
                    });
                    if(IsClose != cur2.end()) { cur2.pop_back(); }
                    length2--;
                }
                for(int i = 0; i < cur2.size(); i++)
                {
                    if(rect._uuid != cur2.at(i)._uuid) { rect._yp.push_back(cur2.at(i)._uuid); }
                }
                if(rect._yp.empty())
                {
                    //                    if(width - rect._boundingBox.ymax <= delta_y)    //靠右边了
                    rect._yp.push_back("d3");
                    //                    else
                    //                    {
                    //                        rect._yp.push_back("Nan");
                    //                    }
                }
            }

            /// yn
            {
                std::vector<BoxInfo> cur3;
                for(const auto& item : stack)
                {
                    // yp对应的左右：左
                    if((&item != &rect) && boxIsClose(rect, item, 'y', delta_x, delta_y) && (rect._boundingBox.ymin >= item._boundingBox.ymax))
                    { cur3.push_back(item); }
                }
                std::sort(cur3.begin(), cur3.end(), [](const BoxInfo& a, const BoxInfo& b) { return b._yc < a._yc; });
                int length3 = cur3.size();
                while(length3)
                {
                    const auto& obj     = cur3.back();
                    auto        IsClose = std::find_if(cur3.begin(), cur3.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'y', delta_x, delta_y);
                    });
                    if(IsClose != cur3.end()) { cur3.pop_back(); }
                    length3--;
                }
                for(int i = 0; i < cur3.size(); i++)
                {
                    if(rect._uuid != cur3.at(i)._uuid) { rect._yn.push_back(cur3.at(i)._uuid); }
                }
                if(rect._yn.empty())
                {
                    //                    if(rect._boundingBox.ymin <= delta_y)    //靠左边了
                    rect._yn.push_back("d1");
                    //                    else
                    //                    {
                    //                        rect._yn.push_back("Nan");
                    //                    }
                }
            }
        }
        else if(side_direction == "right")
        {
            /// xp
            {
                std::vector<BoxInfo> cur;
                for(const auto& item : stack)
                {
                    // xp对应的上下:下
                    if(boxIsClose(rect, item, 'x', delta_x, delta_y) && (rect._boundingBox.xmax <= item._boundingBox.xmin)) { cur.push_back(item); }
                }
                std::sort(cur.begin(), cur.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._xc < b._xc; });
                int length = cur.size();
                while(length)
                {
                    const auto& obj     = cur.back();
                    auto        IsClose = std::find_if(
                        cur.begin(), cur.end(), [&](const BoxInfo& item) { return (&item != &obj) && boxIsClose(item, obj, 'x', delta_x, delta_y); });
                    if(IsClose != cur.end()) { cur.pop_back(); }
                    length--;
                }
                for(int i = 0; i < cur.size(); i++)
                {
                    if(rect._uuid != cur.at(i)._uuid) { rect._xp.push_back(cur.at(i)._uuid); }
                }
                if(rect._xp.empty())
                {
                    //                    if(height - rect._boundingBox.xmax <= delta_x)    //靠下边了
                    rect._xp.push_back("d2");
                    //                    else
                    //                    {
                    //                        rect._xp.push_back("Nan");
                    //                    }
                }
            }

            /// xn
            {
                std::vector<BoxInfo> cur1;
                for(const auto& item : stack)
                {
                    // xp对应的上下:上
                    if((&item != &rect) && boxIsClose(rect, item, 'x', delta_x, delta_y) && (rect._boundingBox.xmin >= item._boundingBox.xmax))
                    { cur1.push_back(item); }
                }
                std::sort(cur1.begin(), cur1.end(), [](const BoxInfo& a, const BoxInfo& b) { return b._xc < a._xc; });
                int length1 = cur1.size();
                while(length1)
                {
                    const auto& obj     = cur1.back();
                    auto        IsClose = std::find_if(cur1.begin(), cur1.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'x', delta_x, delta_y);
                    });
                    if(IsClose != cur1.end()) { cur1.pop_back(); }
                    length1--;
                }
                for(int i = 0; i < cur1.size(); i++)
                {
                    if(rect._uuid != cur1.at(i)._uuid) { rect._xn.push_back(cur1.at(i)._uuid); }
                }
                if(rect._xn.empty())
                {
                    //                    if(rect._boundingBox.xmin <= delta_x)    //靠上边了
                    rect._xn.push_back("d4");
                    //                    else
                    //                    {
                    //                        rect._xn.push_back("Nan");
                    //                    }
                }
            }

            /// yp
            {
                std::vector<BoxInfo> cur2;
                for(const auto& item : stack)
                {
                    if((&item != &rect) && boxIsClose(rect, item, 'y', delta_x, delta_y) && (rect._boundingBox.ymax <= item._boundingBox.ymin))
                    { cur2.push_back(item); }
                }
                std::sort(cur2.begin(), cur2.end(), [](const BoxInfo& a, const BoxInfo& b) { return a._yc > b._yc; });

                int length2 = cur2.size();
                while(length2)
                {
                    const auto& obj     = cur2.back();
                    auto        IsClose = std::find_if(cur2.begin(), cur2.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'y', delta_x, delta_y);
                    });
                    if(IsClose != cur2.end()) { cur2.pop_back(); }
                    length2--;
                }
                for(int i = 0; i < cur2.size(); i++)
                {
                    if(rect._uuid != cur2.at(i)._uuid) { rect._yp.push_back(cur2.at(i)._uuid); }
                }
                if(rect._yp.empty())
                {
                    //                    if(width - rect._boundingBox.ymax <= delta_y)    //靠右边了
                    rect._yp.push_back("d1");
                    //                    else
                    //                    {
                    //                        rect._yp.push_back("Nan");
                    //                    }
                }
            }

            /// yn
            {
                std::vector<BoxInfo> cur3;
                for(const auto& item : stack)
                {
                    // yp对应的左右：左
                    if((&item != &rect) && boxIsClose(rect, item, 'y', delta_x, delta_y) && (rect._boundingBox.ymin >= item._boundingBox.ymax))
                    { cur3.push_back(item); }
                }
                std::sort(cur3.begin(), cur3.end(), [](const BoxInfo& a, const BoxInfo& b) { return b._yc > a._yc; });
                int length3 = cur3.size();
                while(length3)
                {
                    const auto& obj     = cur3.back();
                    auto        IsClose = std::find_if(cur3.begin(), cur3.end(), [&](const BoxInfo& item) {
                        return (&item != &obj) && boxIsClose(item, obj, 'y', delta_x, delta_y);
                    });
                    if(IsClose != cur3.end()) { cur3.pop_back(); }
                    length3--;
                }
                for(int i = 0; i < cur3.size(); i++)
                {
                    if(rect._uuid != cur3.at(i)._uuid) { rect._yn.push_back(cur3.at(i)._uuid); }
                }
                if(rect._yn.empty())
                {
                    //                    if(rect._boundingBox.ymin <= delta_y)    //靠左边了
                    rect._yn.push_back("d3");
                    //                    else
                    //                    {
                    //                        rect._yn.push_back("Nan");
                    //                    }
                }
            }
        }
    }    // END of stack
}

int statistic_vector_exclude_nil(const std::vector<string>& vec)
{
    int count = 0;
    for(const std::string& item : vec)
    {
        if(!item.empty()) { count++; }
    }

    return count;
}

std::pair<bool, double> computing_distance(const BoxInfo& boxes_package, double x, double y, double z, double current_max_distance)
{
    double _xc       = boxes_package._xc;
    double _yc       = boxes_package._yc;
    double _zc       = 0;
    double _distance = std::sqrt(std::pow((_xc - x), 2) + std::pow((_yc - y), 2) + std::pow((_zc - z), 2));

    if(_distance > current_max_distance) { return std::make_pair(true, _distance); }
    else
    {
        return std::make_pair(false, _distance);
    }
}

std::vector<string> split(const string& s, char delimiter)
{
    std::vector<std::string> tokens;
    std::string              token;
    std::istringstream       tokenStream(s);
    while(std::getline(tokenStream, token, delimiter))
    {
        tokens.push_back(token);
    }
    return tokens;
}

void find_single_pallet_side(
    const BoxInfo&             box_information,
    const std::vector<string>& pallet_sides,
    std::vector<string>&       save_x_axis,
    std::vector<string>&       save_y_axis)
{
    std::vector<std::string> check_direction_list = {"X-", "Y+", "X+", "Y-"};
    for(int i = 0; i < check_direction_list.size(); i++)
    {
        std::string              _current_axis_name = check_direction_list[i];
        std::vector<std::string> single_contact_surface;
        if("X+" == check_direction_list[i]) { single_contact_surface = box_information._xp; }
        else if("X-" == check_direction_list[i])
        {
            single_contact_surface = box_information._xn;
        }
        if("Y+" == check_direction_list[i]) { single_contact_surface = box_information._yp; }
        else if("Y-" == check_direction_list[i])
        {
            single_contact_surface = box_information._yn;
        }
        int _nums = single_contact_surface.size();
        if(_nums == 1)
        {
            bool _status = std::find(pallet_sides.begin(), pallet_sides.end(), single_contact_surface[0]) != pallet_sides.end();
            if(_status)
            {
                if(_current_axis_name == "X-") { save_x_axis.push_back("X+"); }
                else if(_current_axis_name == "X+")
                {
                    save_x_axis.push_back("X-");
                }
                else if(_current_axis_name == "Y-")
                {
                    save_y_axis.push_back("Y+");
                }
                else
                {
                    save_y_axis.push_back("Y-");
                }
                return;
            }
        }
    }
}

void find_three_pallet_side(
    const BoxInfo&            boxInformation,
    std::vector<std::string>& palletSides,
    std::vector<std::string>& saveXAxis,
    std::vector<std::string>& saveYAxis)
{
    std::vector<std::string> checkDirectionList = {"X-", "Y+", "X+", "Y-"};
    for(int i = 0; i < checkDirectionList.size(); i++)
    {
        std::string              currentAxisName = checkDirectionList[i];
        std::vector<std::string> singleContactSurface;
        if("X+" == checkDirectionList[i]) { singleContactSurface = boxInformation._xp; }
        else if("X-" == checkDirectionList[i])
        {
            singleContactSurface = boxInformation._xn;
        }
        if("Y+" == checkDirectionList[i]) { singleContactSurface = boxInformation._yp; }
        else if("Y-" == checkDirectionList[i])
        {
            singleContactSurface = boxInformation._yn;
        }
        int nums = singleContactSurface.size();
        if(nums == 1)
        {
            bool status = std::find(palletSides.begin(), palletSides.end(), singleContactSurface[0]) == palletSides.end();
            if(status)
            {
                if(currentAxisName == "X+" || currentAxisName == "X-") { saveXAxis.push_back(currentAxisName); }
                else
                {
                    saveYAxis.push_back(currentAxisName);
                }
                return;
            }
        }
        else if(nums > 1)
        {
            if(currentAxisName == "X+" || currentAxisName == "X-") { saveXAxis.push_back(currentAxisName); }
            else
            {
                saveYAxis.push_back(currentAxisName);
            }
            return;
        }
    }
}

void adjust_put_two_side_into_order_list(
    const std::string&        box_name,
    const BoxInfo&            box_information,
    std::vector<std::string>& save_x_axis,
    std::vector<std::string>& save_y_axis,
    std::vector<std::string>& save_pass_box_pos,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides)
{
    std::vector<std::string> _reverse_x = check_reverse_offset_axis(save_x_axis);
    std::vector<std::string> _reverse_y = check_reverse_offset_axis(save_y_axis);
    bool                     _status    = true;

    /// _reverse_x[0]/_reverse_x[1]
    {
        std::vector<std::string> boxes_contact_surface;
        if("X+" == _reverse_x[0]) { boxes_contact_surface = box_information._xp; }
        else if("X-" == _reverse_x[0])
        {
            boxes_contact_surface = box_information._xn;
        }
        if("Y+" == _reverse_x[0]) { boxes_contact_surface = box_information._yp; }
        else if("Y-" == _reverse_x[0])
        {
            boxes_contact_surface = box_information._yn;
        }

        std::vector<std::string> single_contact_surface = boxes_contact_surface;
        for(auto v : single_contact_surface)
        {
            if(v != "")
            {
                if(std::find(pallet_sides.begin(), pallet_sides.end(), v) == pallet_sides.end())
                {
                    bool _tmp_status = std::find(save_order_list.begin(), save_order_list.end(), v) != save_order_list.end();
                    if(_tmp_status == false)
                    {
                        _status = _tmp_status;
                        break;
                    }
                }
            }
        }

        if(_status)
        {
            boxes_contact_surface.clear();
            if("X+" == _reverse_y[0]) { boxes_contact_surface = box_information._xp; }
            else if("X-" == _reverse_y[0])
            {
                boxes_contact_surface = box_information._xn;
            }
            if("Y+" == _reverse_y[0]) { boxes_contact_surface = box_information._yp; }
            else if("Y-" == _reverse_y[0])
            {
                boxes_contact_surface = box_information._yn;
            }

            std::vector<std::string> single_contact_surface = boxes_contact_surface;
            for(auto v : single_contact_surface)
            {
                if(v != "")
                {
                    if(std::find(pallet_sides.begin(), pallet_sides.end(), v) == pallet_sides.end())
                    {
                        bool _tmp_status = std::find(save_order_list.begin(), save_order_list.end(), v) != save_order_list.end();
                        if(_tmp_status == false)
                        {
                            _status = _tmp_status;
                            break;
                        }
                    }
                }
            }
        }
    }

    if(_status)
    {
        save_order_list.push_back(box_name);
        std::cout << "---------------- 1" << std::endl;
    }
    else
    {
        save_pass_box_pos.push_back(box_name);
    }
}

void adjust_put_box_into_order_list(
    std::string               box_name,
    const BoxInfo&            box_information,
    std::vector<std::string>& save_x_axis,
    std::vector<std::string>& save_y_axis,
    std::vector<std::string>& save_pass_box_pos,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis)
{
    std::vector<string> boxes_contact_surface;
    std::vector<string> _reverse_axis;
    if(save_forward_x_axis.empty() && save_forward_y_axis.empty())
    {
        if(save_x_axis.size() >= 1 && "" != save_x_axis.at(0))
        {
            _reverse_axis = check_reverse_offset_axis(save_x_axis);
            if("X+" == _reverse_axis[0]) { boxes_contact_surface = box_information._xp; }
            else if("X-" == _reverse_axis[0])
            {
                boxes_contact_surface = box_information._xn;
            }
            if("Y+" == _reverse_axis[0]) { boxes_contact_surface = box_information._yp; }
            else if("Y-" == _reverse_axis[0])
            {
                boxes_contact_surface = box_information._yn;
            }
        }
        else if(save_y_axis.size() >= 1 && "" != save_y_axis.at(0))
        {
            _reverse_axis = check_reverse_offset_axis(save_y_axis);
            if("X+" == _reverse_axis[0]) { boxes_contact_surface = box_information._xp; }
            else if("X-" == _reverse_axis[0])
            {
                boxes_contact_surface = box_information._xn;
            }
            if("Y+" == _reverse_axis[0]) { boxes_contact_surface = box_information._yp; }
            else if("Y-" == _reverse_axis[0])
            {
                boxes_contact_surface = box_information._yn;
            }
        }
        else
        {
            save_pass_box_pos.push_back(box_name);
        }

        if(!boxes_contact_surface.empty())
        {
            vector<string> single_contact_surface = boxes_contact_surface;
            bool           _status                = true;
            for(int k = 0; k < single_contact_surface.size(); k++)
            {
                string v = single_contact_surface[k];
                if(v != "")
                {
                    if(find(pallet_sides.begin(), pallet_sides.end(), v) == pallet_sides.end())
                    {
                        bool _tmp_status = find(save_order_list.begin(), save_order_list.end(), v) != save_order_list.end();
                        if(_tmp_status == false)
                        {
                            _status = _tmp_status;
                            break;
                        }
                    }
                }
            }
            if(_status)
            {
                save_order_list.push_back(box_name);
                std::cout << "---------------- 2" << std::endl;
            }
            else
            {
                save_pass_box_pos.push_back(box_name);
            }
        }
    }
    else if(save_forward_x_axis.size() >= 1)
    {
        if(save_y_axis.size() >= 1)
        {
            adjust_put_two_side_into_order_list(
                box_name, box_information, save_forward_x_axis, save_y_axis, save_pass_box_pos, save_order_list, pallet_sides);
        }
        else
        {
            std::vector<std::string> temp1;
            std::vector<std::string> temp2;
            adjust_put_box_into_order_list(
                box_name, box_information, save_forward_x_axis, save_y_axis, save_pass_box_pos, save_order_list, pallet_sides, temp1, temp2);
        }
    }
    else
    {    // save_forward_y_axis[0]
        if(save_x_axis.size() >= 1)
        {
            adjust_put_two_side_into_order_list(
                box_name, box_information, save_x_axis, save_forward_y_axis, save_pass_box_pos, save_order_list, pallet_sides);
        }
        else
        {
            std::vector<std::string> temp1;
            std::vector<std::string> temp2;
            adjust_put_box_into_order_list(
                box_name, box_information, save_x_axis, save_forward_y_axis, save_pass_box_pos, save_order_list, pallet_sides, temp1, temp2);
        }
    }
}

void find_two_pallet_sides(const std::vector<string>& save_axis_forward_lists, std::vector<string>& x_axis, std::vector<string>& y_axis)
{
    for(const std::string& axis : save_axis_forward_lists)
    {
        if(axis == "X+" || axis == "X-") { x_axis.push_back(axis); }
        else
        {
            y_axis.push_back(axis);
        }
    }
}

std::vector<string> check_reverse_offset_axis(const std::vector<string>& axis)
{
    std::vector<std::string> reverse_axis;
    if(axis[0] == "X+") { reverse_axis.push_back("X-"); }
    else if(axis[0] == "X-")
    {
        reverse_axis.push_back("X+");
    }
    else if(axis[0] == "Y+")
    {
        reverse_axis.push_back("Y-");
    }
    else if(axis[0] == "Y-")
    {
        reverse_axis.push_back("Y+");
    }

    return reverse_axis;
}

std::vector<string> split(const string& str, const string& delimiter)
{
    std::vector<std::string> result;
    size_t                   start = 0;
    size_t                   end   = str.find(delimiter);
    while(end != std::string::npos)
    {
        result.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end   = str.find(delimiter, start);
    }
    result.push_back(str.substr(start, end));
    return result;
}

void check_one_forward_names_in_ordered_and_put_into(
    std::vector<std::string>& single_contact_surface,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& reverse_first_forward_axis,
    std::vector<std::string>& reverse_second_forward_axis,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_ordered_box_name_lists,
    std::vector<std::string>& pallet_sides)
{
    for(int i = 0; i < single_contact_surface.size(); i++)
    {
        for(int j = 0; j < single_contact_surface.size(); j++)
        {
            std::string tmp_box_name             = single_contact_surface[j];
            bool        check_first_axis_status  = true;
            bool        check_second_axis_status = true;
            if(std::find(save_order_list.begin(), save_order_list.end(), tmp_box_name) == save_order_list.end())
            {
                BoxInfo _tmp_box_infor;
                for(int i = 0; i < boxList.size(); i++)
                {
                    if(tmp_box_name == boxList.at(i)._uuid) { _tmp_box_infor = boxList.at(i); }
                }

                if(!check_one_forward_names_in_ordered(_tmp_box_infor, reverse_first_forward_axis, save_order_list, pallet_sides))
                { check_first_axis_status = false; }
                if(!check_one_forward_names_in_ordered(_tmp_box_infor, reverse_second_forward_axis, save_order_list, pallet_sides))
                { check_second_axis_status = false; }
                if(check_first_axis_status && check_second_axis_status)
                {
                    save_ordered_box_name_lists.push_back(tmp_box_name);
                    save_order_list.push_back(tmp_box_name);
                    std::cout << "---------------- 3" << std::endl;
                    boxList.at(i)._status = true;
                }
            }
        }
    }
}

bool check_one_forward_names_in_ordered(
    const BoxInfo&            box_information,
    std::vector<std::string>& save_forward_axis,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides)
{
    // 用于检查某个朝向的所有接触的面的对象的名字是否都已经在列表中
    std::vector<string> boxes_contact_surface;
    if("X+" == save_forward_axis[0]) { boxes_contact_surface = box_information._xp; }
    else if("X-" == save_forward_axis[0])
    {
        boxes_contact_surface = box_information._xn;
    }
    if("Y+" == save_forward_axis[0]) { boxes_contact_surface = box_information._yp; }
    else if("Y-" == save_forward_axis[0])
    {
        boxes_contact_surface = box_information._yn;
    }

    for(auto& v : boxes_contact_surface)
    {
        if(v != "")
        {
            if(std::find(pallet_sides.begin(), pallet_sides.end(), v) == pallet_sides.end())
            {
                if(std::find(save_order_list.begin(), save_order_list.end(), v) == save_order_list.end()) { return false; }
            }
        }
    }

    return true;
}

void recursive_search_all_of_available_boxes(
    std::vector<std::string>& save_ordered_box_name_lists,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis)
{
    if(!save_ordered_box_name_lists.empty())
    {
        for(int i = 0; i < save_ordered_box_name_lists.size(); i++)
        {
            std::vector<std::string> _save_ordered_loop_box_name_list;
            std::string              _tmp_box_name = save_ordered_box_name_lists[i];
            std::vector<std::string> _x_axis_contact_surface;
            std::vector<std::string> _y_axis_contact_surface;
            std::vector<std::string> _reverse_forward_x_axis = check_reverse_offset_axis(save_forward_x_axis);
            std::vector<std::string> _reverse_forward_y_axis = check_reverse_offset_axis(save_forward_y_axis);
            BoxInfo                  box_information;
            for(int i = 0; i < boxList.size(); i++)
            {
                if(_tmp_box_name == boxList.at(i)._uuid) { box_information = boxList.at(i); }
            }
            std::vector<std::string> single_contact_surface_x;
            std::vector<std::string> single_contact_surface_y;
            if("X+" == save_forward_x_axis[0]) { single_contact_surface_x = box_information._xp; }
            else if("X-" == save_forward_x_axis[0])
            {
                single_contact_surface_x = box_information._xn;
            }
            if("Y+" == save_forward_y_axis[0]) { single_contact_surface_y = box_information._yp; }
            else if("Y-" == save_forward_y_axis[0])
            {
                single_contact_surface_y = box_information._yn;
            }

            for(auto& k : single_contact_surface_y)
            {
                if(k != "")
                {
                    if(std::find(pallet_sides.begin(), pallet_sides.end(), k) == pallet_sides.end()) { _y_axis_contact_surface.push_back(k); }
                }
            }
            for(auto& k : single_contact_surface_x)
            {
                if(k != "")
                {
                    if(std::find(pallet_sides.begin(), pallet_sides.end(), k) == pallet_sides.end()) { _x_axis_contact_surface.push_back(k); }
                }
            }
            check_one_forward_names_in_ordered_and_put_into(
                _y_axis_contact_surface,
                boxList,
                _reverse_forward_x_axis,
                _reverse_forward_y_axis,
                save_order_list,
                _save_ordered_loop_box_name_list,
                pallet_sides);
            check_one_forward_names_in_ordered_and_put_into(
                _x_axis_contact_surface,
                boxList,
                _reverse_forward_y_axis,
                _reverse_forward_x_axis,
                save_order_list,
                _save_ordered_loop_box_name_list,
                pallet_sides);
            if(!_save_ordered_loop_box_name_list.empty())
            {
                recursive_search_all_of_available_boxes(
                    _save_ordered_loop_box_name_list, boxList, pallet_sides, save_order_list, save_forward_x_axis, save_forward_y_axis);
            }
        }
    }
}

void loop_the_boxes_into_order_lists(
    const string&             current_boxes_name,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_order_list,
    std::vector<string>&      save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis)
{
    BoxInfo box_information;
    for(int i = 0; i < boxList.size(); i++)
    {
        if(current_boxes_name == boxList.at(i)._uuid) { box_information = boxList.at(i); }
    }
    std::vector<std::string> _x_axis_contact_surface;
    std::vector<std::string> _y_axis_contact_surface;
    std::vector<std::string> _reverse_forward_x_axis = check_reverse_offset_axis(save_forward_x_axis);
    std::vector<std::string> _reverse_forward_y_axis = check_reverse_offset_axis(save_forward_y_axis);

    std::vector<std::string> single_contact_surface_x;
    std::vector<std::string> single_contact_surface_y;
    if("X+" == save_forward_x_axis[0]) { single_contact_surface_x = box_information._xp; }
    else if("X-" == save_forward_x_axis[0])
    {
        single_contact_surface_x = box_information._xn;
    }
    if("Y+" == save_forward_y_axis[0]) { single_contact_surface_y = box_information._yp; }
    else if("Y-" == save_forward_y_axis[0])
    {
        single_contact_surface_y = box_information._yn;
    }

    std::vector<std::string> save_ordered_box_name_lists;
    for(std::string v : single_contact_surface_y)
    {
        if(v != "")
        {
            if(!is_include(v, pallet_sides)) { _y_axis_contact_surface.push_back(v); }
        }
    }
    for(std::string v : single_contact_surface_x)
    {
        if(v != "")
        {
            if(!is_include(v, pallet_sides)) { _x_axis_contact_surface.push_back(v); }
        }
    }
    check_one_forward_names_in_ordered_and_put_into(
        _y_axis_contact_surface,
        boxList,
        _reverse_forward_x_axis,
        _reverse_forward_y_axis,
        save_order_list,
        save_ordered_box_name_lists,
        pallet_sides);

    check_one_forward_names_in_ordered_and_put_into(
        _x_axis_contact_surface,
        boxList,
        _reverse_forward_y_axis,
        _reverse_forward_x_axis,
        save_order_list,
        save_ordered_box_name_lists,
        pallet_sides);

    if(save_ordered_box_name_lists.size() > 0)
    {
        recursive_search_all_of_available_boxes(
            save_ordered_box_name_lists, boxList, pallet_sides, save_order_list, save_forward_x_axis, save_forward_y_axis);
    }
}

void find_stack_direction(
    const string&        box_name,
    const BoxInfo&       box_information,
    std::vector<string>& pallet_sides,
    std::vector<string>& save_pass_box_pos,
    std::vector<string>& save_order_list,
    std::vector<string>& save_forward_x_axis,
    std::vector<string>& save_forward_y_axis)
{
    std::vector<std::string> check_direction_list = {"X-", "Y+", "X+", "Y-"};
    std::vector<std::string> _x_axis;
    std::vector<std::string> _y_axis;
    std::vector<std::string> _pallet_name_lists;
    std::vector<std::string> _save_axis_forward_lists;

    for(int i = 0; i < check_direction_list.size(); i++)
    {
        std::string              _current_axis_name = check_direction_list[i];
        std::vector<std::string> single_contact_surface;

        if("X+" == check_direction_list[i]) { single_contact_surface = box_information._xp; }
        else if("X-" == check_direction_list[i])
        {
            single_contact_surface = box_information._xn;
        }
        if("Y+" == check_direction_list[i]) { single_contact_surface = box_information._yp; }
        else if("Y-" == check_direction_list[i])
        {
            single_contact_surface = box_information._yn;
        }
        int _nums = single_contact_surface.size();

        if(_nums == 1)
        {
            const bool _status = std::find(pallet_sides.begin(), pallet_sides.end(), single_contact_surface[0]) != pallet_sides.end();

            if(_status)
            {
                _pallet_name_lists.push_back(single_contact_surface[0]);

                if(_current_axis_name == "X-") { _save_axis_forward_lists.push_back("X+"); }
                else if(_current_axis_name == "X+")
                {
                    _save_axis_forward_lists.push_back("X-");
                }
                else if(_current_axis_name == "Y+")
                {
                    _save_axis_forward_lists.push_back("Y-");
                }
                else
                {
                    _save_axis_forward_lists.push_back("Y+");
                }
            }
        }
    }

    if(save_forward_x_axis.empty() || save_forward_y_axis.empty())
    {
        if(std::find(save_pass_box_pos.begin(), save_pass_box_pos.end(), box_name) == save_pass_box_pos.end())
        {
            if(_pallet_name_lists.empty()) { save_pass_box_pos.push_back(box_name); }
            else if(_pallet_name_lists.size() == 1)
            {
                find_single_pallet_side(box_information, pallet_sides, _x_axis, _y_axis);
                if(save_order_list.empty()) { save_pass_box_pos.push_back(box_name); }
            }
            else if(_pallet_name_lists.size() == 3)
            {
                find_three_pallet_side(box_information, pallet_sides, _x_axis, _y_axis);
                adjust_put_box_into_order_list(
                    box_name,
                    box_information,
                    _x_axis,
                    _y_axis,
                    save_pass_box_pos,
                    save_order_list,
                    pallet_sides,
                    save_forward_x_axis,
                    save_forward_y_axis);
            }
            else if(_pallet_name_lists.size() == 4)
            {
                save_order_list.push_back(box_name);
                std::cout << "---------------- 4" << std::endl;
            }
            else
            {
                std::vector<int> _tmp_axis_list;

                for(int i = 0; i < pallet_sides.size(); i++)
                {
                    if(_pallet_name_lists[0] == pallet_sides[i]) { _tmp_axis_list.push_back(i); }
                    if(_pallet_name_lists[1] == pallet_sides[i]) { _tmp_axis_list.push_back(i); }
                }

                if(std::abs(_tmp_axis_list[1] - _tmp_axis_list[0]) > 1) { save_pass_box_pos.push_back(box_name); }
                else
                {
                    find_two_pallet_sides(_save_axis_forward_lists, _x_axis, _y_axis);
                    adjust_put_two_side_into_order_list(
                        box_name, box_information, _x_axis, _y_axis, save_pass_box_pos, save_order_list, pallet_sides);
                }
            }

            if(save_forward_x_axis.empty() && !_x_axis.empty())
            {
                for(int i = 0; i < _x_axis.size(); i++)
                {
                    save_forward_x_axis.push_back(_x_axis[i]);
                }
            }

            if(save_forward_y_axis.empty() && !_y_axis.empty())
            {
                for(int i = 0; i < _y_axis.size(); i++)
                {
                    save_forward_y_axis.push_back(_y_axis[i]);
                }
            }
        }
        else
        {
            if(_pallet_name_lists.size() == 2)
            {
                std::vector<int> _tmp_axis_list;

                for(int i = 0; i < pallet_sides.size(); i++)
                {
                    if(_pallet_name_lists[0] == pallet_sides[i]) { _tmp_axis_list.push_back(i); }
                    if(_pallet_name_lists[1] == pallet_sides[i]) { _tmp_axis_list.push_back(i); }
                }

                if(std::abs(_tmp_axis_list[1] - _tmp_axis_list[0]) > 1) { save_pass_box_pos.push_back(box_name); }
                else
                {
                    find_two_pallet_sides(_save_axis_forward_lists, _x_axis, _y_axis);
                    adjust_put_two_side_into_order_list(
                        box_name, box_information, _x_axis, _y_axis, save_pass_box_pos, save_order_list, pallet_sides);
                }

                if(save_forward_x_axis.empty() && !_x_axis.empty())
                {
                    for(int i = 0; i < _x_axis.size(); i++)
                    {
                        save_forward_x_axis.push_back(_x_axis[i]);
                    }
                }

                if(save_forward_y_axis.empty() && !_y_axis.empty())
                {
                    for(int i = 0; i < _y_axis.size(); i++)
                    {
                        save_forward_y_axis.push_back(_y_axis[i]);
                    }
                }
            }
        }
    }
    else
    {
        adjust_put_two_side_into_order_list(
            box_name, box_information, save_forward_x_axis, save_forward_y_axis, save_pass_box_pos, save_order_list, pallet_sides);
    }
}

bool is_include(const string& value, const std::vector<string>& list)
{
    return std::find(list.begin(), list.end(), value) != list.end();
}

Eigen::Matrix4d toMatrix4(Pose3D p)
{
    Eigen::Matrix4d transformation_matrix(p.toTransform3D().eigen());
    return transformation_matrix;
    //    Eigen::Vector3d euler_angles(p[3], p[4], p[5]);
    //    Eigen::Matrix3d rotation_matrix;
    //    rotation_matrix = Eigen::AngleAxisd(euler_angles[0], Eigen::Vector3d::UnitZ())
    //                    * Eigen::AngleAxisd(euler_angles[1], Eigen::Vector3d::UnitY())
    //                    * Eigen::AngleAxisd(euler_angles[2], Eigen::Vector3d::UnitX());

    //    Eigen::Matrix4d transformation_matrix = Eigen::Matrix4d::Identity();
    //    transformation_matrix.block<3, 3>(0, 0) = rotation_matrix;
    //    transformation_matrix(0, 3) = p[0];
    //    transformation_matrix(1, 3) = p[1];
    //    transformation_matrix(2, 3) = p[2];

    //    return transformation_matrix;
}

Pose3D matrixToPose(const Eigen::Matrix4d& matrix)
{
    Transform3D trans(matrix);
    Pose3D      p(trans);

    return p;
    //    Eigen::Matrix3d rotationMatrix = matrix.block<3, 3>(0, 0);
    //    Eigen::Vector3d translation = matrix.block<3, 1>(0, 3);

    //    Eigen::Vector3d euler = rotationMatrix.eulerAngles(2, 1, 0); // ZYX顺序
    //    double x = translation(0);
    //    double y = translation(1);
    //    double z = translation(2);
    //    double eulerX = euler(0) * 180 / M_PI;
    //    double eulerY = euler(1) * 180 / M_PI;
    //    double eulerZ = euler(2) * 180 / M_PI;

    //    return Pose3D(x, y, z, eulerX, eulerY, eulerZ);
}

#if OPENCV_USED
int calculatePlacePos(
    cv::Mat                         src,
    std::string                     side,
    const std::vector<BoxInfo>&     boxList,
    int                             width,
    int                             height,
    int                             delta_x,
    int                             delta_y,
    const std::vector<std::string>& sortList,
    std::vector<s::common::Pose3D>& poseList,
    std::vector<s::common::Pose3D>& nearList,
    std::vector<s::common::Pose3D>& offsetList,
    int                             currentLayer)
{
    //    Log::debug(USER_LOG, "---------- delta_x:{}, delta_y:{}", delta_x, delta_y);

    double               offset = 0.05;
    std::vector<BoxInfo> placedList;
    std::vector<BoxInfo> sortedList;
    for(int i = 0; i < sortList.size(); i++)
    {
        const std::string& uuid = sortList[i];
        for(const auto& it : boxList)
        {
            if(it._uuid == uuid && std::find_if(sortedList.begin(), sortedList.end(), [&](const BoxInfo& b) {
                   return b._uuid == uuid;
               }) == sortedList.end())
            {
                sortedList.push_back(it);
            }
        }
    }

    for(int i = 0; i < sortedList.size(); i++)
    {
        BoxInfo item = sortedList[i];
        double  xc   = item._xc / 1000;
        double  yc   = item._yc / 1000;
        //        double  width  = item._width / 1000;
        //        double  length = item._height / 1000;
        double deg     = item._deg;
        double height  = item._depth / 1000;
        int    top_x   = item._boundingBox.xmin;
        int    right_y = item._boundingBox.ymax;
        int    left_y  = item._boundingBox.ymin;
        //        Log::debug(USER_LOG, "---------- left_y:{}", left_y);

        std::vector<std::string> xn = item._xn;
        std::vector<std::string> xp = item._xp;
        std::vector<std::string> yn = item._yn;
        std::vector<std::string> yp = item._yp;
        Log::debug(USER_LOG, "---------- deg:{}, deg/:{}", deg, deg);
        Eigen::Matrix4d m_t_box   = toMatrix4(Pose3D(xc, yc, (currentLayer - 1) * height, 0, 0, 0));
        Eigen::Matrix4d m_r1_box  = toMatrix4(Pose3D(0, 0, 0, 0, 0, deg));
        Eigen::Matrix4d m_r2_box  = toMatrix4(Pose3D(0, 0, 0, 0, 180.0, 0));
        Eigen::Matrix4d endPos    = m_t_box * m_r2_box * m_r1_box;
        Eigen::Matrix4d offsetPos = endPos * toMatrix4(Pose3D(0, 0, -height / 3, 0, 0, 0));

        placedList.push_back(item);
        auto temp_offset = matrixToPose(offsetPos);
        for(int i = 3; i < 6; i++)
        {
            temp_offset[i] = temp_offset[i] / 180.0 * M_PI;
        }
        auto temp_endPos = matrixToPose(endPos);
        for(int i = 3; i < 6; i++)
        {
            temp_endPos[i] = temp_endPos[i] / 180.0 * M_PI;
        }
        offsetList.push_back(temp_offset);
        poseList.push_back(temp_endPos);

        bool hasXn = false;
        bool hasYn = false;
        bool hasXp = false;
        bool hasYp = false;
        for(int j = 0; j < placedList.size(); j++)
        {
            if(side == "left")    //左边
            {
                if(std::find(xn.begin(), xn.end(), placedList[j]._uuid) != xn.end() ||
                   (std::find(xn.begin(), xn.end(), "d4") != xn.end() && top_x <= delta_x))
                { hasXn = true; }
                if(std::find(yn.begin(), yn.end(), placedList[j]._uuid) != yn.end()) { hasYn = true; }
                if(std::find(xp.begin(), xp.end(), placedList[j]._uuid) != xp.end()) { hasXp = true; }
                if(std::find(yp.begin(), yp.end(), placedList[j]._uuid) != yp.end() ||
                   (std::find(yp.begin(), yp.end(), "d3") != yp.end() && (width - right_y) <= delta_y))
                { hasYp = true; }
            }
            else if(side == "right")    //右边
            {
                if(std::find(xn.begin(), xn.end(), placedList[j]._uuid) != xn.end() ||
                   (std::find(xn.begin(), xn.end(), "d4") != xn.end() && top_x <= delta_x))
                { hasXn = true; }
                if(std::find(yn.begin(), yn.end(), placedList[j]._uuid) != yn.end() ||
                   (std::find(yn.begin(), yn.end(), "d1") != yn.end() && left_y <= delta_y))
                { hasYn = true; }
                if(std::find(xp.begin(), xp.end(), placedList[j]._uuid) != xp.end()) { hasXp = true; }
                if(std::find(yp.begin(), yp.end(), placedList[j]._uuid) != yp.end()) { hasYp = true; }
            }
        }
        std::vector<bool> hasMap = {hasXn, hasYn, hasXp, hasYp};
        Eigen::Vector3d   v_offset(0, 0, 0);
        if(hasMap[0]) { v_offset += Eigen::Vector3d(1, 0, 0).normalized(); }
        if(hasMap[1]) { v_offset += Eigen::Vector3d(0, 1, 0).normalized(); }
        if(hasMap[2]) { v_offset += Eigen::Vector3d(-1, 0, 0).normalized(); }
        if(hasMap[3]) { v_offset += Eigen::Vector3d(0, -1, 0).normalized(); }
        // v_offset += Eigen::Vector3d(0, 0, 2).normalized();
        Eigen::Matrix4d m_rt_offset = Eigen::Matrix4d::Identity();
        m_rt_offset.block<3, 1>(0, 3) = v_offset;

        nearList.push_back(matrixToPose(m_rt_offset));

        ///绘制图
        cv::Point2f start_point(sortedList[i]._yc, sortedList[i]._xc);
        if(side == "left")
        {
            if(hasXn == true)    //上
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc, sortedList[i]._xc - 40), cv::Scalar(255, 0, 0)); }
            if(hasYn == true)    //左
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc - 40, sortedList[i]._xc), cv::Scalar(255, 0, 0)); }
            if(hasXp == true)    //下
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc, sortedList[i]._xc + 40), cv::Scalar(255, 0, 0)); }
            if(hasYp == true)    //右
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc + 40, sortedList[i]._xc), cv::Scalar(255, 0, 0)); }
        }
        else if(side == "right")
        {
            if(hasXn == true)    //上
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc, sortedList[i]._xc - 40), cv::Scalar(255, 0, 0)); }
            if(hasYn == true)    //左
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc - 40, sortedList[i]._xc), cv::Scalar(255, 0, 0)); }
            if(hasXp == true)    //下
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc, sortedList[i]._xc + 40), cv::Scalar(255, 0, 0)); }
            if(hasYp == true)    //右
            { cv::arrowedLine(src, start_point, cv::Point2f(sortedList[i]._yc + 40, sortedList[i]._xc), cv::Scalar(255, 0, 0)); }
        }
    }

    return 0;
}
#endif

/**
 * @brief calculatePlacePos
 * @param boxList    箱子列表，A垛型或B垛型箱子列表
 * @param sortList   箱子排好序后的uuid列表
 * @param poseList   放置点
 * @param nearList   近进点1（斜方向抬高1.2个箱体，外扩距离10cm）
 * @param offsetList 近进点2（放置位置上方0.3箱高）
 * @param currentLayer 当前层数
 * @return
 */
int calculatePlacePos(
    std::string                     side,
    const std::vector<BoxInfo>&     boxList,
    int                             width,
    int                             height,
    int                             delta_x,
    int                             delta_y,
    const std::vector<std::string>& sortList,
    std::vector<s::common::Pose3D>& poseList,
    std::vector<s::common::Pose3D>& nearList,
    std::vector<s::common::Pose3D>& offsetList,
    int                             currentLayer)
{
    double               offset = 0.05;
    std::vector<BoxInfo> placedList;
    std::vector<BoxInfo> sortedList;
    poseList.clear();
    nearList.clear();
    offsetList.clear();

    for(int i = 0; i < sortList.size(); i++)
    {
        const std::string& uuid = sortList[i];
        for(const auto& it : boxList)
        {
            if(it._uuid == uuid && std::find_if(sortedList.begin(), sortedList.end(), [&](const BoxInfo& b) {
                   return b._uuid == uuid;
               }) == sortedList.end())
            {
                sortedList.push_back(it);
            }
        }
    }

    for(int i = 0; i < sortedList.size(); i++)
    {
        BoxInfo item = sortedList[i];
        double  xc   = item._xc / 1000.0;
        double  yc   = item._yc / 1000.0;
        //        double  width  = item._width / 1000;
        //        double  length = item._height / 1000;
        double deg    = item._deg;
        double height = item._depth / 1000.0;

        std::vector<std::string> xn      = item._xn;
        std::vector<std::string> xp      = item._xp;
        std::vector<std::string> yn      = item._yn;
        std::vector<std::string> yp      = item._yp;
        int                      top_x   = item._boundingBox.xmin;
        int                      right_y = item._boundingBox.ymax;
        int                      left_y  = item._boundingBox.ymin;

        Log::debug(USER_LOG, "---------- deg:{}, deg/:{}", deg, deg);
        Eigen::Matrix4d m_t_box   = toMatrix4(Pose3D(xc, yc, (currentLayer - 1) * height, 0, 0, 0));
        Eigen::Matrix4d m_r1_box  = toMatrix4(Pose3D(0, 0, 0, 0, 0, deg));
        Eigen::Matrix4d m_r2_box  = toMatrix4(Pose3D(0, 0, 0, 0, 180.0, 0));
        Eigen::Matrix4d endPos    = m_t_box * m_r2_box * m_r1_box;
        Eigen::Matrix4d offsetPos = endPos * toMatrix4(Pose3D(0, 0, -height / 3.0, 0, 0, 0));

        placedList.push_back(item);
        auto temp_offset = matrixToPose(offsetPos);
        for(int i = 3; i < 6; i++)
        {
            temp_offset[i] = temp_offset[i] / 180.0 * M_PI;
        }
        auto temp_endPos = matrixToPose(endPos);
        for(int i = 3; i < 6; i++)
        {
            temp_endPos[i] = temp_endPos[i] / 180.0 * M_PI;
        }
        offsetList.push_back(temp_offset);
        poseList.push_back(temp_endPos);

        bool hasXn = false;
        bool hasYn = false;
        bool hasXp = false;
        bool hasYp = false;
        for(int j = 0; j < placedList.size(); j++)
        {
            if(side == "left")    //左边
            {
                if(std::find(xn.begin(), xn.end(), placedList[j]._uuid) != xn.end() ||
                   (std::find(xn.begin(), xn.end(), "d4") != xn.end() && top_x <= delta_x))
                { hasXn = true; }
                if(std::find(yn.begin(), yn.end(), placedList[j]._uuid) != yn.end()) { hasYn = true; }
                if(std::find(xp.begin(), xp.end(), placedList[j]._uuid) != xp.end()) { hasXp = true; }
                if(std::find(yp.begin(), yp.end(), placedList[j]._uuid) != yp.end() ||
                   (std::find(yp.begin(), yp.end(), "d3") != yp.end() && (width - right_y) <= delta_y))
                { hasYp = true; }
            }
            else if(side == "right")    //右边
            {
                if(std::find(xn.begin(), xn.end(), placedList[j]._uuid) != xn.end() ||
                   (std::find(xn.begin(), xn.end(), "d4") != xn.end() && top_x <= delta_x))
                { hasXn = true; }
                if(std::find(yn.begin(), yn.end(), placedList[j]._uuid) != yn.end() ||
                   (std::find(yn.begin(), yn.end(), "d1") != yn.end() && left_y <= delta_y))
                { hasYn = true; }
                if(std::find(xp.begin(), xp.end(), placedList[j]._uuid) != xp.end()) { hasXp = true; }
                if(std::find(yp.begin(), yp.end(), placedList[j]._uuid) != yp.end()) { hasYp = true; }
            }
        }
        std::vector<bool> hasMap = {hasXn, hasYn, hasXp, hasYp};
        Eigen::Vector3d   v_offset(0, 0, 0);
        if(hasMap[0]) { v_offset += Eigen::Vector3d(1, 0, 0).normalized(); }
        if(hasMap[1]) { v_offset += Eigen::Vector3d(0, 1, 0).normalized(); }
        if(hasMap[2]) { v_offset += Eigen::Vector3d(-1, 0, 0).normalized(); }
        if(hasMap[3]) { v_offset += Eigen::Vector3d(0, -1, 0).normalized(); }
        // v_offset += Eigen::Vector3d(0, 0, 2).normalized();
        Eigen::Matrix4d m_rt_offset = Eigen::Matrix4d::Identity();
        m_rt_offset.block<3, 1>(0, 3) = v_offset;

        nearList.push_back(matrixToPose(m_rt_offset));
    }

    return 0;
}

/**
 * @brief 两个位姿相乘, 传入的位姿必须为米和弧度
 * @param p1
 * @param p2
 * @return
 */
Pose3D poseTransform(Pose3D p1, Pose3D p2)
{
    for(int i = 0; i < 3; i++)
    {
        p1[i] = p1[i] * 1000;
        p2[i] = p2[i] * 1000;
    }
    for(int i = 3; i < 6; i++)
    {
        p1[i] = p1[i] * 180 / M_PI;
        p2[i] = p2[i] * 180 / M_PI;
    }
    auto              trans = p1.toTransform3D() * p2.toTransform3D();
    s::common::Pose3D poseResult(trans);
    for(int i = 0; i < 3; i++)
    {
        poseResult[i] = poseResult[i] / 1000;
    }
    for(int i = 3; i < 6; i++)
    {
        poseResult[i] = poseResult[i] * M_PI / 180;
    }

    return poseResult;
}

Pose3D poseInverse(Pose3D pose)
{
    Transform3D trans(pose.toTransform3D().eigen().inverse());
    Pose3D      poseResult(trans);

    return poseResult;
}

}    // namespace sapp
