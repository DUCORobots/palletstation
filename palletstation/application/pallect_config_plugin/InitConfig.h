/** @file　InitConfig.h
 *  @brief 初始化配置
 *  @author chenyuwei
 *  @date 2024
 *  @version 0.1.0
 *  @copyright Copyright(C)2023,SIASUN CO.,LTD.
 */
#ifndef INITCONFIGPARAMS_H
#define INITCONFIGPARAMS_H
#include <string>
#include "task/ShortTask.h"
#include "s/common/Core/Property.h"
#include "s/common/Core/Log.h"
#include "common.h"
#include "SerializeInterface/SerializeInterface.h"
#include <mutex>

namespace  sapp {

class InitConfigParams : SerializeInterface
{
public:
    InitConfigParams();
    ~InitConfigParams(){}
    int readJsonFromFile(rapidjson::Document &dom, const std::string &path);
    /**
     * @brief 解析当前工站配置名称和语言种类
     * @param path
     * @return
     */
    int readStationProject(const std::string &path);
    /**
     * @brief 解析当前工站配置的信息
     * @return
     */
    int readStationConfig();
    /**
     * @brief 解析吸盘/夹爪的配置信息
     * @return
     */
    int readGripperConfig(int index, SuckerInfo & info);
    /**
     * @brief 解析外部轴配置信息
     * @return
     */
    int readLiftingColumnConfig();
    /**
     * @brief 解析机器人配置信息
     * @param name
     * @return
     */
    int readRobotConfig(const std::string &name);
    /**
     * @brief 解析安全传感器配置信息
     * @return
     */
    int readSafetySensorConfig();
    /**
     * @brief 解析工站IO配置信息
     * @return
     */
    int readStationInfo();
    int readStationInfoDefault();
    /**
     * @brief 保存工站配置信息
     * @return
     */
    int writeStationConfig();
    /**
     * @brief 保存工站工程名称
     * @return
     */
    int writeStationProject();
    /**
     * @brief 保存吸盘/夹爪的配置信息
     * @return
     */
    int writeGripperConfig();
    /**
     * @brief 创建新的工站配置
     * @param name
     * @return
     */
    int createStationProject(std::string &name);

    virtual void toDom(rapidjson::Writer<rapidjson::StringBuffer> &e);
    virtual void fromDom(rapidjson::Document &e);

    StationProject& getStationProject()
    {
        return _station_project;
    }

    InitConfig& getStationInitConfig()
    {
        return _init_config;
    }

    RobotInfo  getRobotInfo()
    {
        return _robot_info;
    }

    StationInfo getStationInfo()
    {
        return _station_info;
    }

    LaserConfig getSafetySensorInfo()
    {
        return _laser_info;
    }

    EAxisConfig getEAxisInfo()
    {
        return _eaxis_info;
    }

private:
    // 当前工站配置名称和语言种类
    StationProject _station_project;
    // 工站配置
    InitConfig _init_config;
    // 机器人配置
    RobotInfo _robot_info;
    // 工站IO配置
    StationInfo _station_info;
    // 安全传感器配置
    LaserConfig _laser_info;
    // 升降柱配置
    EAxisConfig _eaxis_info;
    std::recursive_mutex mu;
};

}
#endif // INITCONFIGPARAMS_H

