#include "PluginSerializeInterface.h"
using namespace rapidjson;
using namespace std;

namespace  sapp{


PluginSerializeInterface::PluginSerializeInterface(std::shared_ptr<Plugin> plug)
{
    this->_plugin=plug;
}

std::shared_ptr<Plugin> PluginSerializeInterface::getPlugin()
{
    return this->_plugin;
}







}

