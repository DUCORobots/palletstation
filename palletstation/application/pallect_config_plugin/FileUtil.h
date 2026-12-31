#ifndef PALLET_FILE_UTIL_H
#define PALLET_FILE_UTIL_H

#include <string>

namespace sapp {

/**
 * @brief 将文件名限制为单个安全名称（禁止路径分隔符和相对路径）
 */
bool isSafeFileName(const std::string& name);

/**
 * @brief 将内容原子写入文件：先写临时文件、fsync，再 rename 覆盖目标文件
 */
bool writeFileAtomic(const std::string& path, const std::string& content);

/**
 * @brief 删除文件（不调用 shell，忽略不存在）
 */
bool removeFileQuiet(const std::string& path);

/**
 * @brief 递归删除目录或文件（不调用 shell，不跟随符号链接）
 */
bool removePathRecursive(const std::string& path);

/**
 * @brief 递归复制目录或文件（不调用 shell，不跟随符号链接）
 */
bool copyPathRecursive(const std::string& src, const std::string& dst);

/**
 * @brief 更新文件修改时间（不调用 shell）
 */
bool touchFile(const std::string& path);

}    // namespace sapp

#endif    // PALLET_FILE_UTIL_H
