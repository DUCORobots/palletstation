/** @file　Globalization.h
 *  @brief Globalization serialization
 *  @author chenyuwei
 *  @date 2024
 *  @version 0.1.0
 *  @copyright Copyright(C)2024,SIASUN CO.,LTD.
 */
#ifndef GLOBALIZATION_H
#define GLOBALIZATION_H
#include <map>
#include <mutex>
#include <rapidjson/document.h>

namespace  sapp {

#define Globalization(s) Globalization::T(s).data()

class Globalization
{
public:
    /**
     * @brief toDom
     * @param dom
     */
    void toDom(rapidjson::Document &dom);
    /**
     * @brief fromDom
     * @param e
     */
    void fromDom(rapidjson::Document &e);
    /**
     * @brief operator ()
     * @param content
     * @return
     */
    std::string &operator()(const std::string &content);
    /**
     * @brief clearLanguageMap
     */
    void clearLanguageMap();
    /**
     * @brief T
     * @param content
     * @return
     */
    static std::string T(const std::string &content);

private:
    static std::map<std::string,std::string> s_language_map;
    static std::string default_string;
};
}
#endif
