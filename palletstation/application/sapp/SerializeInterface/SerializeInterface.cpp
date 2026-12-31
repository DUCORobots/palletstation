#include "SerializeInterface.h"
#include <iostream>
#include <exception>
#include "s/common/Core/Log.h"
namespace  sapp{
using namespace rapidjson;

void SerializeInterface::saveToFile(const char *file)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    rapidjson::StringBuffer strBuf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
    writer.StartObject();
    toDom(writer);
    writer.EndObject();
    std::ofstream ofile;  //定义输出文件
    ofile.open(file);     //作为输出文件打开
    ofile<<strBuf.GetString()<<std::endl;
    ofile.flush();
    sync();
    ofile.close();
    s::common::Log::debug(USER_LOG, "[Project]SerializeInterface::saveToFile: {} end", file);
}

void SerializeInterface::saveToFile()
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    if(path!="")
    {
        rapidjson::StringBuffer strBuf;
        rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
        writer.StartObject();
        toDom(writer);
        writer.EndObject();
        std::ofstream ofile;  //定义输出文件
        ofile.open(path.c_str());     //作为输出文件打开
        ofile<<strBuf.GetString()<<std::endl;
        ofile.flush();
        sync();
        ofile.close();
        s::common::Log::debug(USER_LOG, "[Project]SerializeInterface::saveToFile: {} end", path);
    }
}

std::string SerializeInterface::toString()
{
    rapidjson::StringBuffer strBuf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(strBuf);
    writer.StartObject();
    toDom(writer);
    writer.EndObject();
    return strBuf.GetString();
}

void SerializeInterface::readFromFile(const char *file)
{
    rapidjson::Document dom;
    dom.SetObject();
    std::ifstream in(file);
    if (!in.is_open()) {
        s::common::Log::warn(USER_LOG, "[Project]SerializeInterface::readFromFile {} open failed", file);
       //std::cout<<"file open error!"<<file<<std::endl;
       return ;
    }
    std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    if (dom.Parse(json_content.c_str()).HasParseError())
    {
        s::common::Log::warn(USER_LOG, "[Project]SerializeInterface::readFromFile failed {} is not a json file", file);
        //std::cout<<"file parse error!"<<file<<std::endl;
        return ;
    }
    path=file;
    fromDom(dom);
    in.close();

}

void SerializeInterface::readFromString(const std::string & text)
{
    rapidjson::Document dom;
    dom.SetObject();
    if (dom.Parse(text.c_str()).HasParseError())
    {
        //std::cout<<"string parse error!"<<std::endl;
        return ;
    }
    fromDom(dom);
}




}


