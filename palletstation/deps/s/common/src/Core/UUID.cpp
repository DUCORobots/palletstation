#include "s/common/Core/UUID.h"

#include "s/common/Observer/ListenerInterface.h"
namespace s {
namespace common {

void UUID::setUUID(const std::string &u, const bool &transfer_own)
{
    std::string copy = this->uuid;
    this->uuid       = u;
    if(transfer_own)
        ListenerCollector::changeObjUUID(copy, u);
}

std::string UUID::genUUID()
{
    uuid_t uu;
    uuid_generate(uu);
    char str[40];
    uuid_unparse(uu, str);
    std::string uuid_str = str;
    return uuid_str;
}

}    // namespace common
}    // namespace s
