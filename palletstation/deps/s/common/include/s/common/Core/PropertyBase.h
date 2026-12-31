/** @file PropertyBase.h
 *  @brief An interface class for Property base
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_PROPERTYBASE_H
#define S_COMMON_PROPERTYBASE_H

#include "PropertyType.h"
#include "s/common/Core/UUID.h"

#include <functional>
#include <memory>
#include <mutex>
#include <string>
namespace s {
namespace common {

class PropertyMap;
class ListenerInterface;
class Observer;
/**
 * @brief 属性基类
 */
class PropertyBase :  public UUID,public std::enable_shared_from_this<PropertyBase>
{
public:
    typedef std::shared_ptr<PropertyBase> Ptr;
    /**
     * @brief 构造函数
     */
    PropertyBase(const std::string& name, const std::string& description);
    /**
     * @brief 构造函数
     */
    PropertyBase(const std::string& name, const std::string& description, const PropertyType& type);
    /**
     * @brief 析构函数
     */
    virtual ~PropertyBase();
    /**
     * @brief 获取名字
     */
    const std::string& getName() const;

    void setName(const std::string& name)
    {
        this->_name = name;
    }

    /**
     * @brief 获取描述
     */
    const std::string& getDescription() const;
    /**
     * @brief 设置描述
     */
    void setDescription(const std::string& desc)
    {
        _description = desc;
    }
    /**
     * @brief 复制
     */
    virtual PropertyBase* clone() = 0;

    virtual PropertyBase* cloneByValue()  = 0;


    typedef std::function<void(PropertyBase*)> PropertyListener;

    /**
     * @brief 获取类型
     */
    const PropertyType& getType() const;

    void lock();

    void unlock();

    bool try_lock();

    std::shared_ptr<s::common::PropertyMap> getMetaTable();

    void setMetaTable(std::shared_ptr<s::common::PropertyMap> table);

    void attach(std::shared_ptr<Observer> observer);

    void removeObserver(const std::string &name);

    void notify(std::shared_ptr<void> self,std::shared_ptr<s::common::PropertyMap> params);


protected:
    std::shared_ptr<s::common::PropertyMap> _meta_table;

    mutable std::recursive_mutex _mu;


private:
    std::string _name;

    std::string _description;

    PropertyType _propertyType;


    std::shared_ptr<ListenerInterface>  _listeners;


private:
    PropertyBase(const PropertyBase&);
    PropertyBase& operator=(const PropertyBase&);
};

}    // namespace common
}    // namespace s

#endif    // S_COMMON_PROPERTYBASE_H
