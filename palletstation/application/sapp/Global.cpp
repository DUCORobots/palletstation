#include "Global.h"

#include "version.h"


namespace sapp {
std::string GlobalValue::version            = "V2.1.6";  /// DucoPallect软件版本号
std::string GlobalValue::core_version       = "V5.1.4"; /// DucoCore软件版本号
std::string GlobalValue::build              = build_time + "-" + git_hash; /// DucoPallect软件构建和git提交号
std::string GlobalValue::file_version       = "2.0.0"; /// DucoPallect系统文件版本号
bool        GlobalValue::use_manage         = false;

}    // namespace sapp
