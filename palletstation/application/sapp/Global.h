#ifndef SAPP_GLOBALVALUE_H
#define SAPP_GLOBALVALUE_H
#include <memory>
namespace sapp {
class GlobalValue
{
public:
    static std::string version;
    static std::string core_version;
    static std::string build;
    static std::string file_version;
    static bool use_manage;
};
}    // namespace sapp

#endif    // SAPP_GLOBALVALUE_H
