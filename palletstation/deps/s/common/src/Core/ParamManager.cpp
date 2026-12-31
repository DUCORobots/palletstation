#include "s/common/Core/ParamManager.h"

using namespace s::common;

PropertyList::Ptr ParamManager::getInputInfos()
{
    return _inputs;
}

PropertyList::Ptr ParamManager::getROIInfos()
{
    return _rois;
}

PropertyList::Ptr ParamManager::getOutputInfos()
{
    return _outputs;
}

PropertyList::Ptr ParamManager::getDebugInfos()
{
    return _debugs;
}

PropertyMap::Ptr ParamManager::toPropertyMap()
{
    auto pmap = std::make_shared<PropertyMap>();

    auto input=pmap->add("inputs", "", _inputs);
    if(_custom_input)
    {
       input->getMetaTable()->add("custom","",true);
    }
    pmap->add("rois", "", _rois);
    auto output=pmap->add("outputs", "", _outputs);
    if(_custom_output)
    {
       output->getMetaTable()->add("custom","",true);
    }
    pmap->add("debugs", "", _debugs);
    pmap->add("params", "", _plist);

    return pmap;
}

PropertyList::Ptr ParamManager::getParams()
{
    return _plist;
}

void ParamManager::enableCustomInput()
{
    _custom_input=true;
}

void ParamManager::enableCustomOutput()
{
    _custom_output=true;
}

/**
 * @brief ParamManager::setInput
 *        设置输入(覆盖)
 * @param input
 */
void ParamManager::setInput(PropertyList::Ptr input) {
    if(input) {
        _inputs->clear();
        _inputs.swap(input);
    }
}

/**
 * @brief ParamManager::setOutPut
 *        设置输出(覆盖)
 * @param outPut
 */
void ParamManager::setOutPut(PropertyList::Ptr outPut) {
    if(outPut) {
        _outputs->clear();
        _outputs.swap(outPut);
    }
}

/**
 * @brief ParamManager::setParams
 *        设置参数(覆盖)
 * @param params
 */
void ParamManager::setParams(PropertyList::Ptr params) {
    if(params) {
        _plist->clear();
        _plist.swap(params);
    }
}

/**
 * @brief ParamManager::setDebugs
 *        设置debug(覆盖)
 * @param debugs
 */
void ParamManager::setDebugs(PropertyList::Ptr debugs) {
    if(debugs) {
        _debugs->clear();
        _debugs.swap(debugs);
    }
}

/**
 * @brief ParamManager::setROIs
 *        设置ROI(覆盖)
 * @param ROIs
 */
void ParamManager::setROIs(PropertyList::Ptr ROIs) {
    if(ROIs) {
        _rois->clear();
        _rois.swap(ROIs);
    }
}
