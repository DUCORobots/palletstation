/** @file S.h
 *  @brief Global singleton class for logging and other configurations
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_S_H
#define S_S_H

#include "s/common/Core/Log.h"
#include "s/common/Core/PropertyMap.h"

/**
 * @brief s
 * 基础库
 */
namespace s {

/**
 * @brief 全局单例负责Log等功能
 *
 */
class S
{
public:
    typedef std::shared_ptr<S> Ptr;

    /**
     * @brief 构造函数
     *
     */
    S(void);

    /**
     * @brief 析构函数
     *
     */
    ~S(void);

    /**
     * @brief 获得Log
     *
     */
    s::common::Log& getLog();

    /**
     * @brief 获得Log
     *
     */
    s::common::Log::Ptr getLogPtr();

    /**
     * @brief 设置Log
     *
     */
    void setLog(s::common::Log::Ptr log);

    /**
     * @brief 初始化
     *
     */
    void initialize();

    /**
     * @brief 析构前的收尾工作
     *
     */
    void finalize();

    /**
     * @brief 析构前的收尾工作
     *
     */
    bool isInitialized() const;

    /**
     * @brief 获取单例
     *
     */
    static S::Ptr getInstance();

    /**
     * @brief 无参数初始化
     *
     */
    static void init() {}

    /**
     * @brief 带参数初始化
     *
     */
    static void init(int argc, const char* const* argv);

    /**
     * @brief 带名字初始化
     *
     */
    static void init(const std::string &name);

    /**
     * @brief 结束
     *
     */
	static void finish();

    /**
     * @brief 设置单例
     *
     */
    static void setInstance(S::Ptr s);

    /**
     * @brief 获取名字
     *
     */
    std::string getName() const;
    /**
     * @brief 登出加密
     *
     */
    void logOut(unsigned int slm_handle);
    /**
     * @brief 登录加密
     *
     */
    void logIn();
    /**
     * @brief 验证模块许可
     *
     */
    bool verifyModuleLicense(int id);

    unsigned int getSlmHandle() { return _slm_handle; }


private:
    s::common::PropertyMap _settings;
    bool _initialized;
    std::string _name;
    unsigned int _slm_handle;
};

}

#endif //S_S_H
