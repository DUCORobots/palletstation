#include "StringTemplateTrans.h"
#include <regex>
#include <iostream>
#include <uuid/uuid.h>
using namespace std;

namespace  sapp{

std::vector<std::string> StringTemplateTrans::split(const std::string &str, const std::string &delim)
{

    std::vector<std::string> res;
    if("" == str) return res;
    //先将要切割的字符串从string类型转换为char*类型
    char strs[str.length() + 1] ; //不要忘了
    strcpy(strs, str.c_str());

    char  d[delim.length() + 1];
    strcpy(d, delim.c_str());

    char *p = strtok(strs, d);
    while(p) {
        std::string s = p; //分割得到的字符串转换为string类型
        res.push_back(s); //存入结果数组
        p = strtok(nullptr, d);
    }
    return res;

}

std::string StringTemplateTrans::stringToTemplate(const std::string &s)
{
    int uuid_int=0;
    std::string data=s;
    std::string result="";
    smatch match;
    regex patten("uuid\":\"[0-9a-fA-F-]*\"");
    std::string remove="";
    while(regex_search(data,match,patten))
    {
        std::string temp=match[0].str();
        remove=data.substr(0,match[0].first-data.begin());
        result+=remove;
        data=data.substr(match[0].second-data.begin(),data.end()-data.begin());
        std::string ret=uuidToUtil(temp,uuid_int);
        result+=ret;

    }
    result+=data;
    return result;
}

std::string StringTemplateTrans::templateToString(const std::string &s)
{

    int uuid_int=0;
    std::string data=s;
    std::string result="";
    smatch match;
    regex patten("uuid\":\"\\$\\$[0-9]*\"");
    std::string remove="";
    while(regex_search(data,match,patten))
    {
        //std::cout<<match[0].str()<<std::endl;
        std::string temp=match[0].str();
        remove=data.substr(0,match[0].first-data.begin());
        result+=remove;
        data=data.substr(match[0].second-data.begin(),data.end()-data.begin());
        std::string ret=utilToUUID(temp,uuid_int);
        result+=ret;

    }
    result+=data;
    return result;

}

std::string StringTemplateTrans::uuidToUtil(const std::string &data, int &index)
{
    std::vector<std::string> sp=split(data,"\"");
    if(sp.size()>=3)
    {
        std::string u="";
        if(util.find(sp[2])!=util.end())
        {
            u=util[sp[2]];
        }else {
            u="$$"+to_string(index);
            util[sp[2]]=u;
            index+=1;
        }
        std::string temp="uuid\":\""+u+"\"";
        return temp;
    }
    std::string temp=data;
    return temp;

}

std::string StringTemplateTrans::utilToUUID(const std::string &data, int &index)
{
    std::vector<std::string> sp=split(data,"\"");
    if(sp.size()>=3)
    {
        std::string u="";
        if(util_uuid.find(sp[2])!=util_uuid.end())
        {
            u=util_uuid[sp[2]];
        }else {
            uuid_t uu;
            uuid_generate(uu);
            char str[40];
            uuid_unparse(uu, str);
            //std::cout<<str<<std::endl;
            u = (std::string)str;
            util_uuid[sp[2]]=u;
            index+=1;
        }
        std::string temp="uuid\":\""+u+"\"";
        return temp;
    }
    std::string temp=data;
    return temp;

}





























}
