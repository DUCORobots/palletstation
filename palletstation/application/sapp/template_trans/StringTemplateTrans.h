#ifndef SAPP_STRINGTEMPLATE_H
#define SAPP_STRINGTEMPLATE_H
#include <vector>
#include <string>
#include <map>
namespace  sapp{
class StringTemplateTrans
{
public:
    std::vector<std::string> split(const std::string& str, const std::string& delim);



    std::string stringToTemplate(const std::string & s);



    std::string templateToString(const std::string & s);


private:
    std::string uuidToUtil(const std::string &data, int &index);


    std::string utilToUUID(const std::string &data, int &index);


    std::map<std::string,std::string> util;
    std::map<std::string,std::string> util_uuid;




};

}
#endif
