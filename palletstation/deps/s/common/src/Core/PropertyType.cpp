/** @file PropertyType.cpp
 *  @brief Class that handles properties such as UUID, name, etc
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "s/common/Core/PropertyType.h"

namespace s{
namespace common {

std::map<int,std::string> RegisterCount::_register_type_1;
std::map<std::string,int> RegisterCount::_register_type_2;
std::map<std::string,int> RegisterCount::_register_type_3;
std::mutex RegisterCount::mu;
int RegisterCount::id = 0;
}}
