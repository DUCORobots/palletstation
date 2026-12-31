/** @file SettingType.cpp
 *  @brief Provides warp classes of type Int, Double, etc that contain additional attributes
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#include "SettingType.h"

using namespace s;
using namespace s::common;
using namespace sapp;

std::vector<std::string> PComboString::getItems() const
{
    return _items;
}

void PComboString::setItems(const std::vector<std::string> &items)
{
    _items = items;
}

int PComboString::getIndex() const
{
    return _index;
}

void PComboString::setIndex(const int index)
{
    _index = index;
}

std::string PComboString::getString()
{
    if(_index < 0) return "";
    return _items[_index];
}

int PInt::value() const
{
    return _value;
}

void PInt::setValue(int value)
{
    _value = value;
}

int PInt::min() const
{
    return _min;
}

void PInt::setMin(int min)
{
    _min = min;
}

int PInt::max() const
{
    return _max;
}

void PInt::setMax(int max)
{
    _max = max;
}

int PInt::step() const
{
    return _step;
}

void PInt::setStep(int step)
{
    _step = step;
}

bool PInt::rangeMinClosed() const
{
    return _range_min_closed;
}

void PInt::setRangeMinClosed(bool newRange_min_closed)
{
    _range_min_closed = newRange_min_closed;
}

bool PInt::rangeMaxClosed() const
{
    return _range_max_closed;
}

void PInt::setRangeMaxClosed(bool newRange_max_closed)
{
    _range_max_closed = newRange_max_closed;
}

double PDouble::value() const
{
    return _value;
}

void PDouble::setValue(double value)
{
    _value = value;
}

double PDouble::min() const
{
    return _min;
}

void PDouble::setMin(double min)
{
    _min = min;
}

double PDouble::max() const
{
    return _max;
}

void PDouble::setMax(double max)
{
    _max = max;
}

double PDouble::step() const
{
    return _step;
}

void PDouble::setStep(double step)
{
    _step = step;
}

int PDouble::significantDigit() const
{
    return _significant_digit;
}

void PDouble::setSignificantDigit(int significant_digit)
{
    _significant_digit = significant_digit;
}

bool PDouble::rangeMinClosed() const
{
    return _range_min_closed;
}

void PDouble::setRangeMinClosed(bool newRange_min_closed)
{
    _range_min_closed = newRange_min_closed;
}

bool PDouble::rangeMaxClosed() const
{
    return _range_max_closed;
}

void PDouble::setRangeMaxClosed(bool newRange_max_closed)
{
    _range_max_closed = newRange_max_closed;
}

const std::string &PButton::getText() const
{
    return _text;
}

void PButton::setText(const std::string &newText)
{
    _text = newText;
}

PButton::TriggerMode PButton::getTriggerMode() const
{
    return _trigger_mode;
}

void PButton::setTriggerMode(TriggerMode newTrigger_mode)
{
    _trigger_mode = newTrigger_mode;
}

void PButtonColorRange::setMinValue(HSV_TYPE type, int value)
{
    if(value < 0) { value = 0; }
    if(HSV_H == type) { _hMin = value; }
    else if(HSV_S == type)
    {
        _sMin = value;
    }
    else if(HSV_V == type)
    {
        _vMin = value;
    }
}

void PButtonColorRange::setMaxValue(HSV_TYPE type, int value)
{
    if(HSV_H == type)
    {
        if(value > 360) { value = 360; }
        _hMax = value;
    }
    else if(HSV_S == type)
    {
        if(value > 100) { value = 100; }
        _sMax = value;
    }
    else if(HSV_V == type)
    {
        if(value > 100) { value = 100; }
        _vMax = value;
    }
}

int PButtonColorRange::getMinValue(HSV_TYPE type)
{
    if(HSV_H == type) { return _hMin; }
    else if(HSV_S == type)
    {
        return _sMin;
    }
    else if(HSV_V == type)
    {
        return _vMin;
    }
}

int PButtonColorRange::getMaxValue(HSV_TYPE type)
{
    if(HSV_H == type) { return _hMax; }
    else if(HSV_S == type)
    {
        return _sMax;
    }
    else if(HSV_V == type)
    {
        return _vMax;
    }
}

void PButtonColorRange::setReverse(bool reverse)
{
    _isReverse = reverse;
}

bool PButtonColorRange::getReverse()
{
    return _isReverse;
}

PButtonTool::ToolType PButtonTool::getToolType() const
{
    return _type;
}

void PButtonTool::setToolType(ToolType newType)
{
    _type = newType;
}

bool PBool::value() const
{
    return _value;
}

void PBool::setValue(bool newValue)
{
    _value = newValue;
}

const std::string &PString::value() const
{
    return _value;
}

void PString::setValue(const std::string &newValue)
{
    _value = newValue;
}

double PDoubleRange::valueMin() const
{
    return _value_min;
}

void PDoubleRange::setValueMin(double newValue_min)
{
    _value_min = newValue_min;
}

double PDoubleRange::valueMax() const
{
    return _value_max;
}

void PDoubleRange::setValueMax(double newValue_max)
{
    _value_max = newValue_max;
}

double PDoubleRange::rangeMin() const
{
    return _range_min;
}

void PDoubleRange::setRangeMin(double newRange_min)
{
    _range_min = newRange_min;
}

double PDoubleRange::rangeMax() const
{
    return _range_max;
}

void PDoubleRange::setRangeMax(double newRange_max)
{
    _range_max = newRange_max;
}

bool PDoubleRange::rangeMinClosed() const
{
    return _range_min_closed;
}

void PDoubleRange::setRangeMinClosed(bool newRange_min_closed)
{
    _range_min_closed = newRange_min_closed;
}

bool PDoubleRange::rangeMaxClosed() const
{
    return _range_max_closed;
}

void PDoubleRange::setRangeMaxClosed(bool newRange_max_closed)
{
    _range_max_closed = newRange_max_closed;
}

double PDoubleRange::step() const
{
    return _step;
}

void PDoubleRange::setStep(double newStep)
{
    _step = newStep;
}

int PDoubleRange::significantDigit() const
{
    return _significant_digit;
}

void PDoubleRange::setSignificantDigit(int newSignificant_digit)
{
    _significant_digit = newSignificant_digit;
}

int PIntRange::valueMin() const
{
    return _value_min;
}

void PIntRange::setValueMin(int newValue_min)
{
    _value_min = newValue_min;
}

int PIntRange::valueMax() const
{
    return _value_max;
}

void PIntRange::setValueMax(int newValue_max)
{
    _value_max = newValue_max;
}

int PIntRange::rangeMin() const
{
    return _range_min;
}

void PIntRange::setRangeMin(int newRange_min)
{
    _range_min = newRange_min;
}

int PIntRange::rangeMax() const
{
    return _range_max;
}

void PIntRange::setRangeMax(int newRange_max)
{
    _range_max = newRange_max;
}

bool PIntRange::rangeMinClosed() const
{
    return _range_min_closed;
}

void PIntRange::setRangeMinClosed(bool newRange_min_closed)
{
    _range_min_closed = newRange_min_closed;
}

bool PIntRange::rangeMaxClosed() const
{
    return _range_max_closed;
}

void PIntRange::setRangeMaxClosed(bool newRange_max_closed)
{
    _range_max_closed = newRange_max_closed;
}

int PIntRange::step() const
{
    return _step;
}

void PIntRange::setStep(int newStep)
{
    _step = newStep;
}

const std::string &PText::value() const
{
    return _value;
}

void PText::setValue(const std::string &newValue)
{
    _value = newValue;
}

PButtonPath::PBPathMode PButtonPath::mode() const
{
    return _mode;
}

void PButtonPath::setMode(PBPathMode newMode)
{
    _mode = newMode;
}

PButtonPath::PBPathRoot PButtonPath::root() const
{
    return _root;
}

void PButtonPath::setRoot(PBPathRoot newRoot)
{
    _root = newRoot;
}

const std::string &PButtonPath::path() const
{
    return _path;
}

void PButtonPath::setPath(const std::string &newPath)
{
    _path = newPath;
}

std::vector<PButtonPath::PBPathFilter> PButtonPath::filter() const
{
    return _filter;
}

void PButtonPath::setFilter(std::vector<PBPathFilter> newFilter)
{
    _filter = newFilter;
}

const s::common::Pose2D &PPose2D::value() const
{
    return _value;
}

void PPose2D::setValue(const s::common::Pose2D &newValue)
{
    _value = newValue;
}

const s::common::Vector3D &PPoint3D::value() const
{
    return _value;
}

void PPoint3D::setValue(const s::common::Vector3D &newValue)
{
    _value = newValue;
}

const s::common::RPY &PRpy::value() const
{
    return _value;
}

void PRpy::setValue(const s::common::RPY &newValue)
{
    _value = newValue;
}

const s::common::Pose3D &PPose3D::value() const
{
    return _value;
}

void PPose3D::setValue(const s::common::Pose3D &newValue)
{
    _value = newValue;
}
