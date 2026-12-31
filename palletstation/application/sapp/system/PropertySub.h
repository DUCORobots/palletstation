#ifndef SAPP_PROPERTY_SUB_H
#define SAPP_PROPERTY_SUB_H
#include <string>
#include <set>
#include "plugin/Plugin.h"
#include "s/common/Observer/Observer.h"
namespace sapp {
/**
 * @brief
 *
 */
class PropertySub:public s::common::Observer
{
public:
    /**
     * @brief
     *
     * @param name
     */
    PropertySub(const std::string & name);

    /**
     * @brief
     *
     * @return std::shared_ptr<PropertySub>
     */
    static std::shared_ptr<PropertySub> getInstance();

    /**
     * @brief
     *
     * @param self
     * @param params
     */
    virtual void update(std::shared_ptr<void> self,std::shared_ptr<s::common::PropertyMap> params);

    /**
     * @brief
     *
     * @param uuid
     */
    void subProperty(const std::string& uuid);

    /**
     * @brief
     *
     * @param uuid
     */
    void unsubProperty(const std::string& uuid);

    /**
     * @brief
     *
     * @return std::set<std::string>
     */
    std::set<std::string> getPropertySub();

    /**
     * @brief
     *
     * @param uuid
     * @return bool
     */
    bool findPropertySub(const std::string& uuid);

protected:
    std::set<std::string> _property_sub; /**< TODO: describe */
    static std::shared_ptr<PropertySub> _self; /**< TODO: describe */
    std::recursive_mutex _mu; /**< TODO: describe */


};





}



#endif
