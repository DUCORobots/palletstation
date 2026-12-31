/** @file RecgisterConverter.h
 *  @brief Recgister Converter according to TypeIDPair
 *  @author PANSHUAI
 *  @date 2021.06.01
 *  @version
 *  @copyright Copyright(C)2021,SIASUN CO.,LTD.
 */

#include "s/common/RegisterConverter.h"

#include "s/common/Core/Exception.h"
#include "s/common/Core/PropertyMap.h"
#include "s/common/Macro.h"
#include "s/common/S.h"

namespace s {
namespace common {

typedef std::pair<int, int>                                 TypeIDPair;
typedef std::function<PropertyBase::Ptr(PropertyBase::Ptr)> ConverterFunc;
typedef std::map<TypeIDPair, ConverterFunc>                 ConverterMap;
// using namespace s::vision;
RegisterConverter::RegisterConverter() {}
void RegisterConverter::registerConverter(TypeIDPair type_pair, ConverterFunc func)
{
    _converters[type_pair] = func;
}
ConverterMap RegisterConverter::findConverter(int type_id)
{
    ConverterMap map;
    try
    {
        for(auto c : _converters)
        {
            auto pair = c.first;
            if(pair.second == type_id) { map.insert(c); }
        }
        return map;
    }
    catch(const Exception &e)
    {
        S_THROW(e.what());
        // return true;
    }
}
ConverterFunc RegisterConverter::getstdfunction(TypeIDPair type_pair)
{
    ConverterFunc converterfun = _converters[type_pair];
    return converterfun;
}
void RegisterConverter::init_register_pair()
{
    //    registerConverter(TypeIDPair(traitType<s::vision::Circle>(), traitType<s::vision::Pose2D>()),
    //    [](PropertyBase::Ptr in)
    //    {
    //        s::vision::Circle circle = toProperty<s::vision::Circle>(in)->getValue();
    //        s::vision::Pose2D pose(circle.getcenterx(),circle.getcentery(),0);
    //        PropertyBase::Ptr out(new Property<s::vision::Pose2D>("", "", pose));
    //        return out;
    //    });
    //    registerConverter(TypeIDPair(traitType<s::vision::ROI>(), traitType<s::vision::Rect>()), [](PropertyBase::Ptr
    //    in)
    //    {
    //        s::vision::ROI roi2d = toProperty<s::vision::ROI>(in)->getValue();
    //        if (roi2d.type()==s::vision::ROI::ROI_ROTATERECT)
    //        {
    //            s::math::Vector2D pcenter=roi2d.getcerterpoint();
    //            double width=roi2d.getroiwidth();
    //            double height=roi2d.getroiheight();
    //            double angle=roi2d.getroiangle();
    //            double roiangle;
    //            if(fabs(angle)<90)
    //            {
    //                roiangle=-angle;
    //            }
    //            else
    //            {
    //                roiangle=360-angle;
    //            }
    //            s::vision::Rect outrect;
    //            outrect.setangle(roiangle);
    //            outrect.setwidth(width);
    //            outrect.setheight(height);
    //            outrect.setendmidx(pcenter(0));
    //            outrect.setendmidy(pcenter(1));
    //            PropertyBase::Ptr out(new Property<s::vision::Rect>("", "", outrect));
    //            return out;
    //        }
    //        else if (roi2d.type()==s::vision::ROI::ROI_RECT)
    //        {
    //            s::math::Vector2D ltpoint=roi2d.getlefttoppoint();
    //            s::math::Vector2D rbpoint=roi2d.getrightbottompoint();
    //            int roi_lt_x=(int)ltpoint.operator[](0);
    //            int roi_lt_y=(int)ltpoint.operator[](1);
    //            int roi_rb_x=(int)rbpoint.operator[](0);
    //            int roi_rb_y=(int)rbpoint.operator[](1);
    //            double pcenter_x=(roi_lt_x+roi_rb_x)/2;
    //            double pcenter_y=(roi_lt_y+roi_rb_y)/2;
    //            double width=roi_rb_x-roi_lt_x;
    //            double height=roi_lt_y-roi_rb_y;
    //            double roiangle=0;
    //            s::vision::Rect outrect;
    //            outrect.setangle(roiangle);
    //            outrect.setwidth(width);
    //            outrect.setheight(height);
    //            outrect.setendmidx(pcenter_x);
    //            outrect.setendmidy(pcenter_y);
    //            PropertyBase::Ptr out(new Property<s::vision::Rect>("", "", outrect));
    //            return out;
    //        }
    //        else
    //        {
    //              S_THROW("ROI type is error,Only the rotate rect ROI and rect ROI are supported.");
    //        }

    //    });
}

}    // namespace common
}    // namespace s
