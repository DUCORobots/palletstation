/** @file SettingType.h
 *  @brief Provides warp classes of type Int, Double, etc that contain additional attributes
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef SETTINGTYPE_H
#define SETTINGTYPE_H

#include <float.h>
#include <limits.h>
#include <s/common/Core/PropertyBase.h>
#include <s/common/Macro.h>
#include <s/common/Math/Pose2D.h>
#include <s/common/Math/Pose3D.h>
#include <string>
#include <vector>

namespace sapp {

/**
 * @brief 带属性Int
 */
class PInt
{
public:
    PInt() = default;
    PInt(int value, int min, int max, int step) : _value(value), _min(min), _max(max), _range_min_closed(true), _range_max_closed(true), _step(step)
    {
    }
    PInt(int value, int min, int max, bool range_min_closed, bool range_max_closed, int step) :
        _value(value), _min(min), _max(max), _range_min_closed(range_min_closed), _range_max_closed(range_max_closed), _step(step)
    {
    }
    int  value() const;
    void setValue(int value);
    int  min() const;
    void setMin(int min);
    int  max() const;
    void setMax(int max);
    int  step() const;
    void setStep(int step);
         operator double()
    {
        return _value;
    }

    bool rangeMinClosed() const;
    void setRangeMinClosed(bool newRange_min_closed);

    bool rangeMaxClosed() const;
    void setRangeMaxClosed(bool newRange_max_closed);

private:
    int  _value            = 0;
    int  _min              = INT_MIN;
    int  _max              = INT_MAX;
    bool _range_min_closed = true;
    bool _range_max_closed = true;
    int  _step             = 1;
};

/**
 * @brief 带属性double
 */
class PDouble
{
public:
    PDouble() = default;

    PDouble(double value, double min, double max, double step, int significant_digit = 4) :
        _value(value), _min(min), _max(max), _range_min_closed(true), _range_max_closed(true), _step(step), _significant_digit(significant_digit)
    {
    }

    PDouble(double value, double min, double max, bool range_min_closed, bool range_max_closed, double step, int significant_digit = 4) :
        _value(value), _min(min), _max(max), _range_min_closed(range_min_closed), _range_max_closed(range_max_closed), _step(step),
        _significant_digit(significant_digit)
    {
    }

    double value() const;
    void   setValue(double value);
    double min() const;
    void   setMin(double min);
    double max() const;
    void   setMax(double max);
    double step() const;
    void   setStep(double step);
    int    significantDigit() const;
    void   setSignificantDigit(int significant_digit);
           operator double()
    {
        return _value;
    }

    bool rangeMinClosed() const;
    void setRangeMinClosed(bool newRange_min_closed);

    bool rangeMaxClosed() const;
    void setRangeMaxClosed(bool newRange_max_closed);

private:
    double _value             = 0;
    double _min               = DBL_MIN;
    double _max               = DBL_MAX;
    bool   _range_min_closed  = true;
    bool   _range_max_closed  = true;
    double _step              = 0.1;
    int    _significant_digit = 4;
};

class PBool
{
public:
    PBool() : _value(false) {}
    PBool(bool value) : _value(value) {}

    bool value() const;
    void setValue(bool value);

private:
    bool _value;
};

class PString
{
public:
    PString() : _value("") {}
    PString(std::string value) : _value(value) {}

    const std::string &value() const;
    void               setValue(const std::string &newValue);

private:
    std::string _value;
};

/**
 * @brief 选项列表类型
 */
class PComboString
{
public:
    PComboString() : _items(std::vector<std::string>()), _index(-1) {}

    PComboString(std::vector<std::string> items, int index) : _items(items), _index(index) {}

    std::vector<std::string> getItems() const;
    void                     setItems(const std::vector<std::string> &items);

    int  getIndex() const;
    void setIndex(const int index);

    std::string getString();

private:
    std::vector<std::string> _items;
    int                      _index = -1;
};

class PIntRange
{
public:
    PIntRange() = default;
    PIntRange(int value_min, int value_max, int range_min, int range_max, int step = 1) :
        _value_min(value_min), _value_max(value_max), _range_min(range_min), _range_max(range_max), _range_min_closed(true), _range_max_closed(true),
        _step(step)
    {
    }
    PIntRange(int value_min, int value_max, int range_min, int range_max, bool range_min_closed, bool range_max_closed, int step = 1) :
        _value_min(value_min), _value_max(value_max), _range_min(range_min), _range_max(range_max), _range_min_closed(range_min_closed),
        _range_max_closed(range_max_closed), _step(step)
    {
    }

    int  valueMin() const;
    void setValueMin(int newValue_min);

    int  valueMax() const;
    void setValueMax(int newValue_max);

    int  rangeMin() const;
    void setRangeMin(int newRange_min);

    int  rangeMax() const;
    void setRangeMax(int newRange_max);

    bool rangeMinClosed() const;
    void setRangeMinClosed(bool newRange_min_closed);

    bool rangeMaxClosed() const;
    void setRangeMaxClosed(bool newRange_max_closed);

    int  step() const;
    void setStep(int newStep);

private:
    int  _value_min        = INT_MIN;
    int  _value_max        = INT_MAX;
    int  _range_min        = INT_MIN;
    int  _range_max        = INT_MAX;
    bool _range_min_closed = true;
    bool _range_max_closed = true;
    int  _step             = 1;
};

class PDoubleRange
{
public:
    PDoubleRange() = default;
    PDoubleRange(double value_min, double value_max, double range_min, double range_max, double step, int significant_digit = 4) :
        _value_min(value_min), _value_max(value_max), _range_min(range_min), _range_max(range_max), _range_min_closed(true), _range_max_closed(true),
        _step(step), _significant_digit(significant_digit)
    {
    }
    PDoubleRange(
        double value_min,
        double value_max,
        double range_min,
        double range_max,
        bool   range_min_closed,
        bool   range_max_closed,
        double step,
        int    significant_digit = 4) :
        _value_min(value_min),
        _value_max(value_max), _range_min(range_min), _range_max(range_max), _range_min_closed(range_min_closed), _range_max_closed(range_max_closed),
        _step(step), _significant_digit(significant_digit)
    {
    }

    double valueMin() const;
    void   setValueMin(double newValue_min);

    double valueMax() const;
    void   setValueMax(double newValue_max);

    double rangeMin() const;
    void   setRangeMin(double newRange_min);

    double rangeMax() const;
    void   setRangeMax(double newRange_max);

    bool rangeMinClosed() const;
    void setRangeMinClosed(bool newRange_min_closed);

    bool rangeMaxClosed() const;
    void setRangeMaxClosed(bool newRange_max_closed);

    double step() const;
    void   setStep(double newStep);

    int  significantDigit() const;
    void setSignificantDigit(int newSignificant_digit);

private:
    double _value_min         = DBL_MIN;
    double _value_max         = DBL_MAX;
    double _range_min         = DBL_MIN;
    double _range_max         = DBL_MAX;
    bool   _range_min_closed  = true;
    bool   _range_max_closed  = true;
    int    _step              = 0.1;
    int    _significant_digit = 4;
};

class PText
{
public:
    PText() : _value("") {}
    PText(std::string value) : _value(value) {}

    const std::string &value() const;
    void               setValue(const std::string &newValue);

private:
    std::string _value;
};

class PPose2D
{
public:
    PPose2D() {}
    PPose2D(s::common::Pose2D value) : _value(value) {}

    const s::common::Pose2D &value() const;
    void                     setValue(const s::common::Pose2D &newValue);

private:
    s::common::Pose2D _value;
};

class PPoint3D
{
public:
    PPoint3D() {}
    PPoint3D(s::common::Vector3D value) : _value(value) {}

    const s::common::Vector3D &value() const;
    void                       setValue(const s::common::Vector3D &newValue);

private:
    s::common::Vector3D _value;
};

class PRpy
{
public:
    PRpy() {}
    PRpy(s::common::RPY value) : _value(value) {}

    const s::common::RPY &value() const;
    void                  setValue(const s::common::RPY &newValue);

private:
    s::common::RPY _value;
};

class PPose3D
{
public:
    PPose3D() {}
    PPose3D(s::common::Pose3D value) : _value(value) {}

    const s::common::Pose3D &value() const;
    void                     setValue(const s::common::Pose3D &newValue);

private:
    s::common::Pose3D _value;
};

class PButton
{
public:
    enum TriggerMode
    {
        NORMAL  = 0,
        CLICKED = 1
    };
    PButton() {}
    PButton(std::string text) : _text(text), _trigger_mode(TriggerMode::NORMAL) {}

    const std::string &getText() const;
    void               setText(const std::string &newText);

    TriggerMode getTriggerMode() const;
    void        setTriggerMode(TriggerMode newTrigger_mode);

private:
    std::string _text;
    TriggerMode _trigger_mode;
};

class PButtonColorRange : public PButton
{
public:
    enum HSV_TYPE
    {
        HSV_H = 0,    // 表示色调
        HSV_S = 1,    // 表示饱和度
        HSV_V = 2     // 表示亮度
    };

    PButtonColorRange() {}

    PButtonColorRange(int h_min, int s_min, int v_min, int h_max, int s_max, int v_max, bool reverse = false) :
        _hMin(h_min), _sMin(s_min), _vMin(v_min), _hMax(h_max), _sMax(s_max), _vMax(v_max), _isReverse(reverse)
    {
    }

    ~PButtonColorRange() {}

    void setMinValue(HSV_TYPE type, int value);
    void setMaxValue(HSV_TYPE type, int value);

    int getMinValue(HSV_TYPE type);
    int getMaxValue(HSV_TYPE type);

    void setReverse(bool reverse);
    bool getReverse();

private:
    bool _isReverse = false;    // 是否反转色调
    int  _hMin      = 0;        // H色调 最小值
    int  _hMax      = 360;      // H色调 最大值
    int  _sMin      = 0;        // S饱和度 最小值
    int  _sMax      = 100;      // S饱和度 最大值,百分比
    int  _vMin      = 0;        // V亮度 最小值
    int  _vMax      = 100;      // V亮度 最大值,百分比
};

class PButtonTool : public PButton
{
public:
    enum ToolType
    {
        TOOL_ROI_2D  = 0x00010000,
        TOOL_TEMP_3D = 0x00020000
    };
    PButtonTool() {}
    PButtonTool(std::string text, ToolType type) : PButton(text), _type(type) {}

    ToolType getToolType() const;
    void     setToolType(ToolType type);

private:
    ToolType _type;
};

class PButtonPath : public PButton
{
public:
    enum PBPathMode
    {
        PBPATH_MODE_ALL,
        PBPATH_FILE_OPEN,
        PBPATH_FILE_SAVE,
        PBPATH_DIR_OPEN,
        PBPATH_DIR_SAVE
    };
    enum PBPathRoot
    {
        PBPATH_PROJ_ROOT,
        PBPATH_PROJ_RESOURCE,
        PBPATH_PROJ_DATA
    };
    enum PBPathFilter
    {
        PBPATH_FILTER_ALL = 0x00000000,
        PBPATH_IMAGE_BMP  = 0x00010001,
        PBPATH_IMAGE_JPG  = 0x00010002,
        PBPATH_IMAGE_PNG  = 0x00010004,
        PBPATH_CLOUD_PLY  = 0x00020001,
        PBPATH_CLOUD_PCD  = 0x00020002,
        PBPATH_DM_TEMP    = 0x00030001,
        PBPATH_DM_CALIB   = 0x00030002,
        PBPATH_DM_MODEL   = 0x00030003,
    };

    PButtonPath() : PButton(""), _mode(PBPATH_MODE_ALL), _root(PBPATH_PROJ_ROOT), _filter({PBPATH_FILTER_ALL}) {}
    PButtonPath(std::string text, PBPathMode mode, PBPathRoot root, PBPathFilter filter = PBPathFilter::PBPATH_FILTER_ALL) :
        PButton(text), _mode(mode), _root(root), _filter({filter})
    {
    }

    PButtonPath(std::string text, PBPathMode mode, PBPathRoot root, std::vector<PBPathFilter> filter = {PBPathFilter::PBPATH_FILTER_ALL}) :
        PButton(text), _mode(mode), _root(root), _filter(filter)
    {
    }

    PBPathMode mode() const;
    void       setMode(PBPathMode newMode);

    PBPathRoot root() const;
    void       setRoot(PBPathRoot newRoot);

    const std::string &path() const;
    void               setPath(const std::string &newPath);

    std::vector<PBPathFilter> filter() const;
    void                      setFilter(std::vector<PBPathFilter> newFilter);

private:
    PBPathMode                _mode;
    std::string               _title;
    std::string               _path = "";
    PBPathRoot                _root;
    std::vector<PBPathFilter> _filter;
};

class PButtonFunc : public PButton
{
public:
    PButtonFunc() {}
    PButtonFunc(std::string text) : PButton(text) {}
};

class PCode
{
public:
    PCode() {}
    PCode(const std::string &data) : data(data) {}
    std::string data = "";
};

}    // namespace sapp

#endif    // SETTINGTYPE_H
