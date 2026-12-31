/** @file RecgisterConverter.h
 *  @brief Recgister Converter according to TypeIDPair
 *  @author PANSHUAI
 *  @date 2021.06.01
 *  @version
 *  @copyright Copyright(C)2021,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_REGISTERCONVERTER_H
#define S_COMMON_REGISTERCONVERTER_H


#include "s/common/S.h"
#include "s/common/Core/PropertyMap.h"
namespace s{
namespace common {

typedef std::pair<int,int> TypeIDPair;
typedef std::function<PropertyBase::Ptr(PropertyBase::Ptr)> ConverterFunc;
typedef std::map<TypeIDPair, ConverterFunc> ConverterMap;
static ConverterMap _converters;



/**
 * @brief 属性类型
 */
class RegisterConverter
{
public:

    /**
     * @brief 构造函数
     */
    RegisterConverter();

    static void init_register_pair();
    static ConverterFunc getstdfunction(TypeIDPair type_pair);
    static ConverterMap findConverter(int type_id);
    static void registerConverter(TypeIDPair type_pair, ConverterFunc func);





private:
    //ConverterMap _converters;
    //std::string _type;
};

}}

#endif // S_COMMON_REGISTERCONVERTER_H
