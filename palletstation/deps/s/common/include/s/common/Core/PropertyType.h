/** @file PropertyType.h
 *  @brief Class that handles properties such as UUID, name, etc
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_PROPERTYTYPE_H
#define S_COMMON_PROPERTYTYPE_H

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace s {
namespace common {

class RegisterCount
{
public:
    static std::map<int, std::string> _register_type_1;
    static std::map<std::string, int> _register_type_2;
    static std::map<std::string, int> _register_type_3;
    static std::mutex                 mu;
    static int                        id;
};

template <class T>
inline void registerType(std::string type)
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    if(RegisterCount::_register_type_3.find(typeid(T).name()) != RegisterCount::_register_type_3.end() ||
       RegisterCount::_register_type_2.find(type) != RegisterCount::_register_type_2.end() ||
       RegisterCount::_register_type_1.find(RegisterCount::id) != RegisterCount::_register_type_1.end())
    {
        // S_THROW("type already registered");
    }
    RegisterCount::_register_type_3[typeid(T).name()]  = RegisterCount::id;
    RegisterCount::_register_type_2[type]              = RegisterCount::id;
    RegisterCount::_register_type_1[RegisterCount::id] = type;
    RegisterCount::id++;
}

template <class T>
inline int traitType()
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    if(RegisterCount::_register_type_3.find(typeid(T).name()) == RegisterCount::_register_type_3.end()) return -1;
    return RegisterCount::_register_type_3[typeid(T).name()];
}

template <class T>
inline std::string traitTypeName()
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    if(RegisterCount::_register_type_3.find(typeid(T).name()) == RegisterCount::_register_type_3.end()) return "";
    return RegisterCount::_register_type_1[RegisterCount::_register_type_3[typeid(T).name()]];
}

inline std::string traitTypeName(int id)
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    return RegisterCount::_register_type_1[id];
}

inline int traitTypeId(std::string name)
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    return RegisterCount::_register_type_2[name];
}

/**
 * @brief 属性类型
 */
class PropertyType
{
public:
    /**
     * @brief 构造函数
     */
    PropertyType() : _id(-1) {}
    /**
     * @brief 构造函数
     */
    PropertyType(int id) : _id(id) {}
    // PropertyType(int id,std::string type) : _id(id),_type(type) {}
    /**
     * @brief 设置id
     */
    void setId(int id)
    {
        _id = id;
    }
    /**
     * @brief 获取id
     */
    int getId() const
    {
        return _id;
    }
    /**
     * @brief 获取类型名称
     */
    std::string getTypeName() const
    {
        return traitTypeName(_id);
    }
    /**
     * @brief 获取类型
     */
    template <class T>
    static PropertyType getType(const T& value)
    {
        return PropertyType(traitType<T>());
    }

    template <class T>
    static PropertyType getType(const std::shared_ptr<T>& value)
    {
        return PropertyType(traitType<T>());
    }

    bool operator<(const PropertyType& type) const
    {
        return getTypeName() < type.getTypeName();
    }

private:
    int _id;
    // std::string _type;
};

template <class T>
inline PropertyType traitPropertyType()
{
    std::lock_guard<std::mutex> lock(RegisterCount::mu);
    if(RegisterCount::_register_type_3.find(typeid(T).name()) == RegisterCount::_register_type_3.end()) return PropertyType();
    return PropertyType(RegisterCount::_register_type_3[typeid(T).name()]);
}

}    // namespace common
}    // namespace s

#endif    // S_COMMON_PROPERTYTYPE_H
