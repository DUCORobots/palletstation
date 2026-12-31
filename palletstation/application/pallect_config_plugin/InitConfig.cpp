#include "InitConfig.h"
#include "FileUtil.h"
#include "s/common/Core/Log.h"
#include "sapp/system/System.h"
#include "sapp/file_operation_plugin/FileOperationPlugin.h"
#include "s/common/Core/ValueFactory.h"
#include "s/common/Core/ValueTypeParse.h"
#include "Globalization.h"
#include "s/common/Core/StringUtil.h"
#include <ctime>

using namespace s::common;
using namespace std;

namespace sapp {
InitConfigParams::InitConfigParams()
{

}

/**
 * @brief 从文件读取json到rapidjson类
 * @param dom
 * @param path
 * @return
 */
int InitConfigParams::readJsonFromFile(rapidjson::Document &dom, const std::string &path)
{
    Log::debug(USER_LOG, "[System]start read {}", path);
    dom.SetObject();
    std::ifstream in(path.data());
    if(!in.is_open())
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("Failed to read file"), path);
        return -1;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if(dom.Parse(json_content.c_str()).HasParseError())
    {
        in.close();
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), path);
        return -1;
    }

    in.close();
    return 0;
}

int InitConfigParams::readStationProject(const string &path)
{
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path) && dom.HasMember("config"))
        {
            std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("StationProject")->propertyFromDom("config", dom["config"]);
            std::shared_ptr<Property<StationProject>> params = static_pointer_cast<Property<StationProject>>(p_base);
            _station_project = *(params->getPtr().get());
            return 0;
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("station.config"));
        }
    }

    return -1;
}

int InitConfigParams::readStationConfig()
{
    //读取初始化配置
    if(!isSafeFileName(_station_project.projectName))
    {
        Log::error(USER_LOG, "[File] Invalid config name:{}", _station_project.projectName);
        return -1;
    }
    string path = System::getInstance()->getRootPath()
            + "/config/initConfig/" + _station_project.projectName + ".json";
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path) && dom.HasMember("config"))
        {
            std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("InitConfig")->propertyFromDom("config", dom["config"]);
            std::shared_ptr<Property<InitConfig>> params = static_pointer_cast<Property<InitConfig>>(p_base);
            _init_config = *(params->getPtr().get());
            return 0;
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("station config"));
        }
    }

    return -1;
}

int InitConfigParams::readGripperConfig(int index, SuckerInfo & info)
{
    //读取吸盘/夹爪配置
    string path = System::getInstance()->getRootPath()
            + "/config/gripper/gripper_" + std::to_string(index) + ".json";
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("gripper"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("GripperInfo")->propertyFromDom("gripper", dom["gripper"]);
                std::shared_ptr<Property<SuckerInfo>> params = static_pointer_cast<Property<SuckerInfo>>(p_base);
                info = *(params->getPtr().get());
                return 0;
            }
        }
        else
        {
            Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("File parse fail"), Globalization("gripper config"));
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), Globalization("gripper config"));
    }

    return -1;
}

int InitConfigParams::readLiftingColumnConfig()
{
    if(_init_config.liftingColumn < 2)
    {
        _eaxis_info.use = false;
        return 0;
    }

    string path = System::getInstance()->getRootPath()
            + "/config/liftingColumn/liftingColumn_" + std::to_string(_init_config.liftingColumn) + ".json";

    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("liftingColumn"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("LiftingColumnInfo")->propertyFromDom("liftingColumn", dom["liftingColumn"]);
                std::shared_ptr<Property<EAxisConfig>> params = static_pointer_cast<Property<EAxisConfig>>(p_base);
                _eaxis_info = *(params->getPtr().get());
                _eaxis_info.use = true;
                return 0;
            }
            else
            {
                Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), Globalization("lifting column config"));
            }
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), Globalization("lifting column config"));
    }

    return -1;
}

int InitConfigParams::readRobotConfig(const string &name)
{
    string path = System::getInstance()->getRootPath() + "/config/robot/" + name + ".json";
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("robot"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("RobotInfo")->propertyFromDom("robot", dom["robot"]);
                std::shared_ptr<Property<RobotInfo>> params = static_pointer_cast<Property<RobotInfo>>(p_base);
                _robot_info = *(params->getPtr().get());
                return 0;
            }
            else
            {
                Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), Globalization("robot config"));
            }
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), Globalization("robot config"));
    }

    return -1;
}

int InitConfigParams::readSafetySensorConfig()
{
    string path = System::getInstance()->getRootPath()
            + "/config/safetySensor/sensor_" + std::to_string(_init_config.safetySensor) + ".json";
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("safetySensor"))
            {
                std::shared_ptr<PropertyBase> p_base =
                    ValueFactory::getValueTypeParse("SensorInfo")->propertyFromDom("safetySensor", dom["safetySensor"]);
                std::shared_ptr<Property<LaserConfig>> params = static_pointer_cast<Property<LaserConfig>>(p_base);
                _laser_info = *(params->getPtr().get());
                return 0;
            }
            else
            {
                Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), Globalization("safety sensor config"));
            }
        }
    }
    else
    {
        Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File does not exist"), Globalization("safety sensor config"));
    }

    return -1;
}

int InitConfigParams::readStationInfo()
{
    const std::string stationFile = _init_config.station.empty() ? "PalletStation.json" : _init_config.station;
    if(!isSafeFileName(stationFile))
    {
        Log::error(USER_LOG, "[File] Invalid station config name:{}", stationFile);
        return -1;
    }
    string path = System::getInstance()->getRootPath() + "/config/station/" + stationFile;
    rapidjson::Document dom;
    // 判断文件是否存在
    if(0 == FileOperationPlugin::fileIsExist(path))
    {
        if(0 == readJsonFromFile(dom, path))
        {
            if(dom.HasMember("station"))
            {
                // 解析实际数据
                std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("StationInfo")->propertyFromDom("station", dom["station"]);
                std::shared_ptr<Property<StationInfo>> params = static_pointer_cast<Property<StationInfo>>(p_base);
                _station_info = *(params->getPtr().get());
                return 0;
            }
            else
            {
                Log::error(USER_LOG, "{} {}:{}",Globalization("[File]"), Globalization("File parse fail"), path);
            }
        }
    }
    else if(stationFile != "PalletStation.json")
    {
        return readStationInfoDefault();
    }

    return -1;
}

int InitConfigParams::readStationInfoDefault()
{
    string path = System::getInstance()->getRootPath() + "/config/station/PalletStation.json";
    rapidjson::Document dom;
    if(0 == FileOperationPlugin::fileIsExist(path) && 0 == readJsonFromFile(dom, path) && dom.HasMember("station"))
    {
        std::shared_ptr<PropertyBase> p_base = ValueFactory::getValueTypeParse("StationInfo")->propertyFromDom("station", dom["station"]);
        std::shared_ptr<Property<StationInfo>> params = static_pointer_cast<Property<StationInfo>>(p_base);
        _station_info = *(params->getPtr().get());
        return 0;
    }
    return -1;
}

int InitConfigParams::writeStationConfig()
{
    string path = System::getInstance()->getRootPath() + "/config/initConfig/" + _station_project.projectName + ".json";
    if(!isSafeFileName(_station_project.projectName))
    {
        Log::error(USER_LOG, "[File] Invalid config name:{}", _station_project.projectName);
        return -1;
    }

    // 保存
    rapidjson::StringBuffer                    buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<InitConfig>> station = std::make_shared<Property<InitConfig>>("config", "", _init_config);
    ValueFactory::getValueTypeParse("InitConfig")->propertyToDom(station, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), path);
        return -1;
    }

    return 0;
}

int InitConfigParams::writeStationProject()
{
    if(!isSafeFileName(_station_project.projectName))
    {
        Log::error(USER_LOG, "[File] Invalid config name:{}", _station_project.projectName);
        return -1;
    }
    string path = System::getInstance()->getRootPath() + "/config/station.config";
    // 保存
    rapidjson::StringBuffer                    buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<StationProject>> station = std::make_shared<Property<StationProject>>("config", "", _station_project);
    ValueFactory::getValueTypeParse("StationProject")->propertyToDom(station, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), path);
        return -1;
    }

    return 0;
}

int InitConfigParams::writeGripperConfig()
{
    string path = System::getInstance()->getRootPath() + "/config/gripper/gripper_" + std::to_string(_init_config.gripper) + ".json";
    // 保存
    rapidjson::StringBuffer                    buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<SuckerInfo>> station = std::make_shared<Property<SuckerInfo>>("gripper", "", g_sucker_info);
    ValueFactory::getValueTypeParse("GripperInfo")->propertyToDom(station, writer);
    writer.EndObject();

    //写到文件
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
    {
        Log::error(USER_LOG, "{} {}:{}", Globalization("[File]"), Globalization("Failed to save file"), path);
        return -1;
    }

    return 0;
}

int InitConfigParams::createStationProject(string &name)
{
    if(!isSafeFileName(name))
    {
        Log::error(USER_LOG, "[File] Invalid config name:{}", name);
        return -1;
    }
    string path = System::getInstance()->getRootPath() + "/config/initConfig/" + name + ".json";
    InitConfig config;
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    writer.StartObject();
    std::shared_ptr<Property<InitConfig>> station = std::make_shared<Property<InitConfig>>("config", "", config);
    ValueFactory::getValueTypeParse("InitConfig")->propertyToDom(station, writer);
    writer.EndObject();
    if(!writeFileAtomic(path, std::string(buffer.GetString(), buffer.GetSize())))
        return -1;
    return 0;
}

void InitConfigParams::toDom(rapidjson::Writer<rapidjson::StringBuffer> &e)
{
    std::lock_guard<std::recursive_mutex> lock(mu);
    InitConfig config;
    std::shared_ptr<Property<InitConfig> > comfigPtr = std::make_shared<Property<InitConfig> >("config", "", config);
    ValueFactory::getValueTypeParse("InitConfig")->propertyToDom(comfigPtr, e);
}

void InitConfigParams::fromDom(rapidjson::Document &e)
{
    return;
}


}
