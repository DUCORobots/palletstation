/** @file　SerializeInterface.h
 *  @brief serialize interface
 *  @author hansonglin
 *  @date 2019
 *  @version 0.1.0
 *  @copyright Copyright(C)2019,SIASUN CO.,LTD.
 */
#ifndef FILESERIALIZEINTERFACE
#define FILESERIALIZEINTERFACE
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>

#include <rapidjson/writer.h>
#include <fstream>
#include <memory>
#include <vector>
#include <mutex>

namespace  sapp{
class Plugin;
/**
 * @brief serialize interface class
 *
 */
class SerializeInterface
{
public:

    /**
     * @brief obj to json dom
     *
     * @return rapidjson::Document
     */
    virtual void toDom(rapidjson::Writer<rapidjson::StringBuffer> &e)=0;

    /**
     * @brief dom to obj
     *
     * @param e
     */
    virtual void fromDom(rapidjson::Document &e)=0;

    /**
     * @brief save to file
     *
     * @param file file path
     */
    virtual void saveToFile(const char*file);


    virtual void saveToFile();
    /**
     * @brief obj to string
     *
     * @return std::string
     */
    virtual std::string toString();

    /**
     * @brief obj construct from file
     *
     * @param file file path
     */
    virtual void readFromFile(const char* file);

    void readFromString(const std::string &text);
protected:
    rapidjson::Document dom;
    std::string path="";
    std::weak_ptr<void> _plugin;
    std::recursive_mutex _mu;


};


}
#endif
