#include "common.h"



namespace  sapp {

PalletCounter g_PalletCounter; /// 码垛各种计数器
StatusInfo    g_Status;        /// 全局状态体现实例
//RobotData     g_RobotData;     /// 机器人位姿/状态/速度等
double        g_LigtingHeight = 0; /// 升降台当前高度  : Int
int           g_LiftingStatus = 0; /// 升降轴状态  0:NONE,1:DISABLE,2:OPERATIONAL,3:ERROR
SystemModel   g_SystemModel;
UserStationInfo   g_user_station_info;      // 用户配置参数
SuckerInfo        g_sucker_info;            // 吸盘信息
SystemSetting     g_system_setting;         // 系统设置

} // namespace sapp
