#ifndef PLUGSERIALIZEINTERFACE_H
#define PLUGSERIALIZEINTERFACE_H
#include "SerializeInterface/SerializeInterface.h"
#include <map>
namespace  sapp{
class  Plugin;
/**
 * @brief
 *
 */
class PluginSerializeInterface:public SerializeInterface
{
public:
   PluginSerializeInterface(std::shared_ptr<Plugin> plug);

   std::shared_ptr<Plugin>getPlugin();

   virtual void toDom(rapidjson::Writer<rapidjson::StringBuffer> &e){};

   virtual void fromDom(rapidjson::Document &e){};
protected:
    std::shared_ptr<Plugin> _plugin;


};




}

#endif




