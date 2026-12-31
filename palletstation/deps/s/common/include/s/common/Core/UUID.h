#ifndef S_COMMON_UUID_H
#define S_COMMON_UUID_H
#include <iostream>
#include <string>
#include <uuid/uuid.h>
namespace s {
namespace common {
class UUID
{
public:
    UUID()
    {
        uuid_t uu;
        uuid_generate(uu);
        char str[40];
        uuid_unparse(uu, str);
        uuid = str;
    }
    UUID(const UUID& u) : UUID() {}

    void setUUID(const std::string& u,const bool &transfer_own=true);

    std::string getUUID()
    {
        return uuid;
    }

    static std::string genUUID();

protected:
    std::string uuid;
};

}    // namespace common
}    // namespace s

#endif
