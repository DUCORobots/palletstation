#ifndef PALLET_ALGORITHM_H
#define PALLET_ALGORITHM_H

#define OPENCV_USED 0    // OPENCV调用标志

#include "common.h"
#if OPENCV_USED
#include "opencv2/opencv.hpp"
#endif
#include "s/common/Core/Property.h"
#include "s/common/Math/Pose3D.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <Eigen/Dense>

namespace sapp {

struct Position
{
    std::string box_name;
    double      max_distance;
};
#if OPENCV_USED
std::vector<std::string> sortBox(std::vector<BoxInfo>& boxList, std::vector<double> base_pos, std::string name, cv::Mat src);
#endif
std::vector<std::string> sortBox(std::vector<BoxInfo>& boxList, std::vector<double> base_pos);

Position find_current_level_max_distance(
    std::vector<BoxInfo>&      level_boxes,
    const std::vector<double>& origin_pos,
    std::vector<std::string>&  save_order_list,
    std::vector<std::string>&  save_pass_box_pos);

bool boxIsCross(const BoxInfo& rect1, const BoxInfo& rect2, char dir = 'x');

void findNearBox(std::vector<BoxInfo>& stack, const std::string side_direction, int delta_x, int delta_y);

int statistic_vector_exclude_nil(const std::vector<std::string>& vec);

std::pair<bool, double> computing_distance(const sapp::BoxInfo& boxes_package, double x, double y, double z, double current_max_distance);

// bool is_include(const std::string& key, const std::unordered_set<std::string>& save_order_list) {
//    return save_order_list.count(key) > 0;
//}

std::vector<std::string> split(const std::string& s, char delimiter);

void find_single_pallet_side(
    const BoxInfo&                  box_information,
    const std::vector<std::string>& pallet_sides,
    std::vector<std::string>&       save_x_axis,
    std::vector<std::string>&       save_y_axis);

void find_three_pallet_side(
    const BoxInfo&            box_information,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& x_axis,
    std::vector<std::string>& y_axis);

bool is_include(const std::string& value, const std::vector<std::string>& list);

void adjust_put_two_side_into_order_list(
    const std::string&        box_name,
    const BoxInfo&            box_information,
    std::vector<std::string>& save_x_axis,
    std::vector<std::string>& save_y_axis,
    std::vector<std::string>& save_pass_box_pos,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides);

void adjust_put_box_into_order_list(
    std::string               box_name,
    const BoxInfo&            box_information,
    std::vector<std::string>& save_x_axis,
    std::vector<std::string>& save_y_axis,
    std::vector<std::string>& save_pass_box_pos,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis);

void find_two_pallet_sides(
    const std::vector<std::string>& save_axis_forward_lists,
    std::vector<std::string>&       x_axis,
    std::vector<std::string>&       y_axis);

void find_stack_direction(
    const std::string&        box_name,
    const BoxInfo&            box_information,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_pass_box_pos,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis);

std::vector<std::string> check_reverse_offset_axis(const std::vector<std::string>& axis);

std::vector<std::string> split(const std::string& str, const std::string& delimiter);

bool check_one_forward_names_in_ordered(
    const BoxInfo&            box_information,
    std::vector<std::string>& save_forward_axis,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& pallet_sides);

void check_one_forward_names_in_ordered_and_put_into(
    std::vector<std::string>& single_contact_surface,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& reverse_first_forward_axis,
    std::vector<std::string>& reverse_second_forward_axis,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_ordered_box_name_lists,
    std::vector<std::string>& pallet_sides);

void recursive_search_all_of_available_boxes(
    std::vector<std::string>& save_ordered_box_name_lists,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis);

void loop_the_boxes_into_order_lists(
    const std::string&        current_boxes_name,
    std::vector<BoxInfo>&     boxList,
    std::vector<std::string>& pallet_sides,
    std::vector<std::string>& save_order_list,
    std::vector<std::string>& save_forward_x_axis,
    std::vector<std::string>& save_forward_y_axis);

Eigen::Matrix4d toMatrix4(s::common::Pose3D p);

s::common::Pose3D matrixToPose(const Eigen::Matrix4d& matrix);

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
    int                             currentLayer = 1);
#endif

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
    int                             currentLayer = 1);

/// 位姿相乘
s::common::Pose3D poseTransform(s::common::Pose3D p1, s::common::Pose3D p2);

/// 位姿取逆
s::common::Pose3D poseInverse(s::common::Pose3D pose);
}    // namespace sapp

#endif
