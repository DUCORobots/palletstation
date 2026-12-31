#ifndef PARAMMANAGER_H
#define PARAMMANAGER_H

#include "s/common/Core/PropertyBase.h"
#include "s/common/Core/PropertyList.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Core/PropertyType.h"
#include "s/common/Macro.h"


#include <rapidjson/rapidjson.h>

using JsonDom = std::string;

namespace s {
namespace common {

class ReactOpt
{
public:
    typedef std::shared_ptr<ReactOpt> Ptr;
    enum OptComponent
    {
        OPT_C_INPUT = 0,
        OPT_C_OUTPUT,
        OPT_C_DEBUG,
        OPT_C_PARAM,
        OPT_C_GROUP,
        OPT_C_GROUP_PARAM
    };
    enum OptType
    {
        OPT_T_VISIBLE = 0,
        OPT_T_VISIBLE_ALL,
        OPT_T_INVISIBLE,
        OPT_T_INVISIBLE_ALL,
        OPT_T_ENABLE,
        OPT_T_ENABLE_ALL,
        OPT_T_DISABLE,
        OPT_T_DISABLE_ALL
    };
    ReactOpt(OptType type, OptComponent comp) : comp(comp), type(type) {}
    ReactOpt(OptType type, OptComponent comp, std::string name1) : comp(comp), type(type), name1(name1) {}
    ReactOpt(OptType type, OptComponent comp, std::string name1, std::string name2) : comp(comp), type(type), name1(name1), name2(name2) {}
    virtual ~ReactOpt() {}

    OptComponent comp;
    OptType      type;
    std::string  name1 = "";
    std::string  name2 = "";
};

class React
{
public:
    enum ReactionType
    {
        REACT_NONE,
        REACT_SELETC
    };
    typedef std::shared_ptr<React> Ptr;
    React(ReactionType type) : type(type) {}
    virtual ~React() {}

    ReactionType type;
};

class ReactNone : public React
{
public:
    ReactNone() : React(ReactionType::REACT_NONE) {}
    virtual ~ReactNone() {}
};

class ReactSelect : public React
{
public:
    enum ReactSelectType
    {
        INPUT_TYPE = 0,
        COMBO_SELECT,
        BOOL_SELECT
    };
    ReactSelect(ReactSelectType type) : React(ReactionType::REACT_SELETC), _type(type) {}
    void add(std::string key, ReactOpt opt)
    {
        auto it = _opts.find(key);
        if(it != _opts.end()) { _opts[key].push_back(opt); }
        else
        {
            _opts[key] = std::vector<ReactOpt>();
            _opts[key].push_back(opt);
        }
    }
    ReactSelectType getType()
    {
        return _type;
    }
    std::map<std::string, std::vector<ReactOpt>> getOpts()
    {
        return _opts;
    }
    virtual ~ReactSelect(){};

private:
    ReactSelectType                              _type;
    std::map<std::string, std::vector<ReactOpt>> _opts;
};

// class ReactInput : public Reaction
//{
// public:
//    ReactInput() {}
//    virtual ~ReactInput(){};
//    virtual JsonDom toJson() = 0;
//};

// class ReactInType2OutVisible : public ReactInput
//{
// public:
//    ReactInType2OutVisible() {}
//    void add(s::common::PropertyType type, std::vector<std::string> visible)
//    {
//        _visible[type] = visible;
//    }
//    JsonDom toJson() override
//    {
//        return "";
//    }

// private:
//    std::map<s::common::PropertyType, std::vector<std::string>> _visible;
//};

class BlockInputInfo
{
public:
    BlockInputInfo(std::string name, s::common::PropertyType type, bool visible = true, std::vector<React::Ptr> reacts = std::vector<React::Ptr>()) :
        name(name), show_name(name), visible(visible), reacts(reacts)
    {
        type_list.push_back(type);
    }

    BlockInputInfo(
        std::string                          name,
        std::vector<s::common::PropertyType> type_list,
        bool                                 visible,
        std::vector<React::Ptr>              reacts = std::vector<React::Ptr>()) :
        name(name),
        show_name(name), type_list(type_list), visible(visible), reacts(reacts)
    {
    }

    BlockInputInfo(
        std::string                          name,
        std::string                          show_name,
        std::vector<s::common::PropertyType> type_list,
        bool                                 visible,
        std::vector<React::Ptr>              reacts = std::vector<React::Ptr>()) :
        name(name),
        show_name(show_name), type_list(type_list), visible(visible), reacts(reacts)
    {
    }

    std::string                          name;
    std::string                          show_name;
    std::vector<s::common::PropertyType> type_list;
    bool                                 visible;
    std::vector<React::Ptr>              reacts;
};

class BlockROIInfo
{
public:
    enum ROIOutMode
    {
        ROIInMode=0,
        ROIOutMode=1,
        ROIFullMode=2
    };
    BlockROIInfo(std::string name, s::common::PropertyType type, bool visible = true) : name(name), show_name(name), visible(visible)
    {
        type_list.push_back(type);
    }

    BlockROIInfo(std::string name, std::vector<s::common::PropertyType> type_list, bool visible) :
        name(name), show_name(name), type_list(type_list), visible(visible)
    {
    }

    BlockROIInfo(std::string name, std::string show_name, std::vector<s::common::PropertyType> type_list, bool visible) :
        name(name), show_name(show_name), type_list(type_list), visible(visible)
    {
    }

    std::string                          name;
    std::string                          show_name;
    std::vector<s::common::PropertyType> type_list;
    bool                                 visible;
};

class BlockOutputInfo
{
public:
    BlockOutputInfo(std::string name, s::common::PropertyType type, bool visible = true, bool update = true, bool watch = false) :
        name(name), show_name(name), type(type), visible(visible),update(update)
    {
        uuid = UUID::genUUID();
    }

    BlockOutputInfo(
        std::string             name,
        std::string             show_name,
        s::common::PropertyType type,
        bool                    visible = false,
        bool                    update  = true,
        bool                    watch   = false) :
        name(name),
        show_name(show_name), type(type), visible(visible),update(update)
    {
        uuid = UUID::genUUID();
    }

    std::string             name;
    std::string             show_name;
    s::common::PropertyType type;
    bool                    visible;
    bool                    update;
    bool                    watch;
    std::string             uuid;
};

class BlockDebugInfo
{
public:
    BlockDebugInfo(std::string name, s::common::PropertyType type, bool visible, bool update = false, bool watch = false) :
        name(name), show_name(name), type(type), visible(visible),update(update),watch(watch)
    {
        uuid = UUID::genUUID();
    }
    BlockDebugInfo(std::string name, std::string show_name, s::common::PropertyType type, bool visible, bool update = false, bool watch = false) :
        name(name), show_name(show_name), type(type), visible(visible),update(update),watch(watch)
    {
        uuid = UUID::genUUID();
    }
    std::string             name;
    std::string             show_name;
    s::common::PropertyType type;
    bool                    visible;
    bool                    update;
    bool                    watch;
    std::string             uuid;
};

class ParamManager
{
public:
    S_PTR(ParamManager)

    enum PARAM_MODE_TYPE {
        ESAY_MODE   = 0x0001, // 简易模式
        EXPERT_MODE = 0X0010, // 专家模式
        //EXPERT_MODE = 0X0100
    };

    ParamManager() : _plist(std::make_shared<s::common::PropertyList>())
    {
        _inputs  = std::make_shared<PropertyList>();
        _rois    = std::make_shared<PropertyList>();
        _outputs = std::make_shared<PropertyList>();
        _debugs  = std::make_shared<PropertyList>();
    }

    ParamManager(s::common::PropertyMap::Ptr pmap)
    {
        _plist   = pmap->findProperty<PropertyList>("params")->getPtr();
        _inputs  = pmap->findProperty<PropertyList>("inputs")->getPtr();
        _rois    = pmap->findProperty<PropertyList>("rois")->getPtr();
        _outputs = pmap->findProperty<PropertyList>("outputs")->getPtr();
        _debugs  = pmap->findProperty<PropertyList>("debugs")->getPtr();
        if(pmap->findProperty<PropertyList>("inputs")->getMetaTable()->findPropertyBase("custom"))
        {
            _custom_input=true;
        }
        if(pmap->findProperty<PropertyList>("outputs")->getMetaTable()->findPropertyBase("custom"))
        {
            _custom_output=true;
        }
    }

    template <typename T>
    s::common::PropertyBase::Ptr add(const std::string& name, const std::string& description, const T& value, PARAM_MODE_TYPE model = ESAY_MODE)
    {
        auto p      = _plist->add(name, description, value);
        auto p_meta = p->getMetaTable();
        p_meta->add("visible", "", true);
        int modelInt = 1;
        if(ESAY_MODE == model) {
            modelInt = 1;
        }
        else if(EXPERT_MODE == model) {
            modelInt = 2;
        }
        else if(ESAY_MODE | EXPERT_MODE == model) {
            modelInt = 3;
        }
        p_meta->add("model", "", modelInt);
        return static_cast<s::common::PropertyBase::Ptr>(p);
    }

    template <typename T>
    s::common::PropertyBase::Ptr add(
        const std::string&      name,
        const std::string&      description,
        const T&                value,
        bool                    visible,
        std::vector<React::Ptr> reacts = std::vector<React::Ptr>(),
        PARAM_MODE_TYPE model = ESAY_MODE)
    {
        auto p      = _plist->add(name, description, value);
        auto p_meta = p->getMetaTable();
        p_meta->add("visible", "", visible);
        p_meta->add("reaction", "", reacts);
        int modelInt = 1;
        if(ESAY_MODE == model) {
            modelInt = 1;
        }
        else if(EXPERT_MODE == model) {
            modelInt = 2;
        }
        else if(ESAY_MODE | EXPERT_MODE == model) {
            modelInt = 3;
        }
        p_meta->add("model", "", modelInt);
        return static_cast<s::common::PropertyBase::Ptr>(p);
    }

    template <typename T>
    s::common::PropertyBase::Ptr add(
        const std::string&      group,
        const std::string&      name,
        const std::string&      description,
        const T&                value,
        bool                    visible,
        std::vector<React::Ptr> reacts = std::vector<React::Ptr>())
    {
        if(!_plist->has(group)) return nullptr;
        if(_plist->findPropertyBase(group)->getType().getTypeName() != traitTypeName<s::common::PropertyList>()) return nullptr;
        PropertyList::Ptr p_l = _plist->getPtr<s::common::PropertyList>(group);
        auto p_group = _plist->findPropertyBase(group)->getMetaTable();
        int GroupModel = p_group->get<int>("model");
        auto p      = p_l->add(name, description, value);
        auto p_meta = p->getMetaTable();
        p_meta->add("visible", "", visible);
        p_meta->add("reaction", "", reacts);
        p_meta->add("model", "", GroupModel);
        return static_cast<s::common::PropertyBase::Ptr>(p);
    }

    template <class T>
    T& get(const std::string& name)
    {
        return _plist->get<T>(name);
    }

    /**
     * @brief 更改指针
     */
    template <class T>
    bool setValue(const std::string& name, const T& value)
    {
        return _plist->setValue<T>(name,value);
    }

    void clearInputInfos()
    {
        _inputs->clear();
    }

    void clearROIInfos()
    {
        _rois->clear();
    }

    void clearOutputInfos()
    {
        _outputs->clear();
    }

    void clearDebugInfos()
    {
        _debugs->clear();
    }

    void addInputInfo(BlockInputInfo info)
    {
        auto p      = _inputs->add(info.name, "", info.type_list);
        auto p_meta = p->getMetaTable();
        p_meta->add("show_name", "", info.show_name);
        p_meta->add("visible", "", info.visible);
        p_meta->add("reaction", "", info.reacts);
    }

    template <typename T>
    void addROIInfo(BlockROIInfo info,const T& default_roi)
    {
        PropertyMap::Ptr l=std::make_shared<PropertyMap>("info.name");
        auto p =_rois->add(info.name,"",l);
        l->add("type_list", "", info.type_list);
        auto p_meta = p->getMetaTable();
        p_meta->add("show_name", "", info.show_name);
        p_meta->add("visible", "", info.visible);
        l->add("roi","",default_roi);
        l->add("mode","",(int)BlockROIInfo::ROIFullMode);

    }

    void addOutputInfo(BlockOutputInfo info)
    {
        auto p      = _outputs->add(info.name, "", info.type);
        auto p_meta = p->getMetaTable();
        p_meta->add("show_name", "", info.show_name);
        p_meta->add("visible", "", info.visible);
        p_meta->add("update", "", info.update);
        p_meta->add("watch", "", info.watch);
    }

    void addDebugInfo(BlockDebugInfo info)
    {
        auto p      = _debugs->add(info.name, "", info.type);
        auto p_meta = p->getMetaTable();
        p_meta->add("show_name", "", info.show_name);
        p_meta->add("visible", "", info.visible);
        p_meta->add("update", "", info.update);
        p_meta->add("watch", "", info.watch);
    }

    s::common::PropertyList::Ptr getInputInfos();

    s::common::PropertyList::Ptr getROIInfos();

    s::common::PropertyList::Ptr getOutputInfos();

    s::common::PropertyList::Ptr getDebugInfos();

    s::common::PropertyMap::Ptr toPropertyMap();

    s::common::PropertyList::Ptr getParams();

    void enableCustomInput();
    void enableCustomOutput();

    void setInput(PropertyList::Ptr input);

    void setOutPut(PropertyList::Ptr outPut);

    void setParams(PropertyList::Ptr params);

    void setDebugs(PropertyList::Ptr debugs);

    void setROIs(PropertyList::Ptr ROIs);

private:
    void parsePropertyMap(s::common::PropertyList::Ptr pmap)
    {
        _plist = pmap;
    }

private:
    s::common::PropertyList::Ptr _plist;
    s::common::PropertyList::Ptr _inputs;
    s::common::PropertyList::Ptr _rois;
    s::common::PropertyList::Ptr _outputs;
    s::common::PropertyList::Ptr _debugs;

    bool _custom_input=false;
    bool _custom_output=false;
};

}    // namespace common
}    // namespace s
#endif    // PARAMMANAGER_H
