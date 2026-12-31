#include "ValueType.h"

extern "C"
{
#include "lua5.3/lua.h"
#include "lua5.3/lualib.h"
#include "lua5.3/lauxlib.h"
}

using namespace rapidjson;
using namespace s::common;
using namespace std;

namespace  sapp {

namespace {
std::string domDescription(const rapidjson::Value& e)
{
    if(e.IsObject() && e.HasMember("description") && e["description"].IsString())
        return e["description"].GetString();
    return "";
}

int domInt(const rapidjson::Value& obj, const char* key, int fallback = 0)
{
    return (obj.IsObject() && obj.HasMember(key) && obj[key].IsInt()) ? obj[key].GetInt() : fallback;
}

double domDouble(const rapidjson::Value& obj, const char* key, double fallback = 0.0)
{
    return (obj.IsObject() && obj.HasMember(key) && obj[key].IsNumber()) ? obj[key].GetDouble() : fallback;
}

bool domBool(const rapidjson::Value& obj, const char* key, bool fallback = false)
{
    return (obj.IsObject() && obj.HasMember(key) && obj[key].IsBool()) ? obj[key].GetBool() : fallback;
}

std::string domString(const rapidjson::Value& obj, const char* key, const std::string& fallback = "")
{
    return (obj.IsObject() && obj.HasMember(key) && obj[key].IsString()) ? obj[key].GetString() : fallback;
}
}    // namespace

template <class T>
void moveUserData(lua_State *L, PropertyBase::Ptr type_base)
{
    std::shared_ptr<Property<T>> v_p = std::static_pointer_cast<Property<T>>(type_base);
    T *                          value;
    size_t                       iBytes = sizeof(T);
    value                               = (T *)lua_newuserdata(L, iBytes);
    new(value) T(v_p->getValue());
    //设置元表
    luaL_getmetatable(L, traitPropertyType<T>().getTypeName().data());
    lua_setmetatable(L, -2);
}

template <class T>
void moveUserDataList(lua_State *L, PropertyBase::Ptr type_base)
{
    std::shared_ptr<Property<std::vector<T>>> v_p     = std::static_pointer_cast<Property<std::vector<T>>>(type_base);
    std::shared_ptr<std::vector<T>>           v_value = v_p->getPtr();
    lua_createtable(L, 0, 0);
    for(int i = 0; i < v_value->size(); i++)
    {
        lua_pushnumber(L, i + 1);
        T *    value;
        size_t iBytes = sizeof(T);
        value         = (T *)lua_newuserdata(L, iBytes);
        new(value) T((*v_value)[i]);
        //设置元表
        luaL_getmetatable(L, traitPropertyType<T>().getTypeName().data());
        lua_setmetatable(L, -2);
        lua_settable(L, -3);
    }
}

template <class T>
PropertyBase::Ptr fromLuaUserData(lua_State *L, int index)
{
    T *                          v = (T *)luaL_checkudata(L, index, traitPropertyType<T>().getTypeName().data());
    std::shared_ptr<Property<T>> p = std::make_shared<Property<T>>("", "", *v);
    return p;
}

template <class T>
PropertyBase::Ptr fromLuaUserDataList(lua_State *L, int index)
{
    luaL_checktype(L, index, LUA_TTABLE);
    std::vector<T> v_value;
    int            size = luaL_len(L, index);
    for(int i = 1; i <= size; i++)
    {
        lua_rawgeti(L, index, i);
        T *v = (T *)luaL_checkudata(L, index, traitPropertyType<T>().getTypeName().data());
        v_value.push_back(*v);
        lua_pop(L, 1);
    }
    std::shared_ptr<Property<vector<T>>> p = std::make_shared<Property<vector<T>>>("", "", v_value);
    return p;
}

std::shared_ptr<PropertyBase> BoxInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<BoxInfo>> pro =
            std::make_shared<Property<BoxInfo>>(name, domDescription(e), std::make_shared<BoxInfo>());
    parseMetaAndUUID(pro, e);

    BoxInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& v = e["value"];
        p._uuid   = domString(v, "uuid");
        p._xc     = domDouble(v, "xc");
        p._yc     = domDouble(v, "yc");
        p._width  = domDouble(v, "width");
        p._height = domDouble(v, "height");
        p._depth  = domDouble(v, "depth");
        p._deg    = domDouble(v, "deg");
        p._checkSuccess = domBool(v, "checkSuccess", false);

        if(v.HasMember("boundingBox") && v["boundingBox"].IsArray() && v["boundingBox"].Size() >= 4) {
            if(v["boundingBox"][0].IsNumber()) p._boundingBox.xmin = v["boundingBox"][0].GetDouble();
            if(v["boundingBox"][1].IsNumber()) p._boundingBox.ymin = v["boundingBox"][1].GetDouble();
            if(v["boundingBox"][2].IsNumber()) p._boundingBox.xmax = v["boundingBox"][2].GetDouble();
            if(v["boundingBox"][3].IsNumber()) p._boundingBox.ymax = v["boundingBox"][3].GetDouble();
        }

        auto readStringList = [&v](const char* key, std::vector<std::string>& target) {
            if(!v.HasMember(key) || !v[key].IsArray())
                return;
            for(rapidjson::SizeType i = 0; i < v[key].Size(); i++) {
                if(v[key][i].IsString())
                    target.push_back(v[key][i].GetString());
            }
        };
        readStringList("xp", p._xp);
        readStringList("xn", p._xn);
        readStringList("yp", p._yp);
        readStringList("yn", p._yn);
    }
    pro->setValue(p);
    return pro;
}

void BoxInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<BoxInfo>> p = std::static_pointer_cast<Property<BoxInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();

    BoxInfo pvalue = p->getValue();
    writer.Key("uuid");
    if(pvalue._uuid.empty()) {
        pvalue._uuid = pvalue.getUUID();
    }
    writer.String(pvalue._uuid.c_str());
    writer.Key("xc");
    writer.Double(pvalue._xc);
    writer.Key("yc");
    writer.Double(pvalue._yc);
    writer.Key("width");
    writer.Double(pvalue._width);
    writer.Key("height");
    writer.Double(pvalue._height);
    writer.Key("depth");
    writer.Double(pvalue._depth);
    writer.Key("deg");
    writer.Double(pvalue._deg);
    writer.Key("checkSuccess");
    writer.Bool(pvalue._checkSuccess);

    writer.Key("boundingBox");
    writer.StartArray();
    writer.Double(pvalue._boundingBox.xmin);
    writer.Double(pvalue._boundingBox.ymin);
    writer.Double(pvalue._boundingBox.xmax);
    writer.Double(pvalue._boundingBox.ymax);
    writer.EndArray();

    writer.Key("xp");
    writer.StartArray();
    for(int i = 0; i < pvalue._xp.size(); i ++) {
        writer.String(pvalue._xp.at(i).data());
    }
    writer.EndArray();

    writer.Key("xn");
    writer.StartArray();
    for(int i = 0; i < pvalue._xn.size(); i ++) {
        writer.String(pvalue._xn.at(i).data());
    }
    writer.EndArray();

    writer.Key("yp");
    writer.StartArray();
    for(int i = 0; i < pvalue._yp.size(); i ++) {
        writer.String(pvalue._yp.at(i).data());
    }
    writer.EndArray();

    writer.Key("yn");
    writer.StartArray();
    for(int i = 0; i < pvalue._yn.size(); i ++) {
        writer.String(pvalue._yn.at(i).data());
    }
    writer.EndArray();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxInfoTypeParse::createObject() {
    return std::make_shared<Property<BoxInfo>>("", "");
}

void BoxInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<BoxInfo>> pro_l = std::static_pointer_cast<Property<BoxInfo>>(left);
    std::shared_ptr<Property<BoxInfo>> pro_r = std::static_pointer_cast<Property<BoxInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserData<BoxInfo>(L, type);
    return 1;
}

PropertyBase::Ptr BoxInfoTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<BoxInfo>(L, index);
}

std::shared_ptr<PropertyBase> BoxInfoListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<vector<BoxInfo>>> pro =
            std::make_shared<Property<vector<BoxInfo>>>(name, domDescription(e), std::make_shared<vector<BoxInfo>>());
    parseMetaAndUUID(pro, e);

    vector<BoxInfo> p;
    if(e.HasMember("value") && e["value"].IsArray()) {
        for(rapidjson::SizeType i = 0; i < e["value"].Size(); i++) {
            if(!e["value"][i].IsObject())
                continue;
            const auto& item = e["value"][i];
            BoxInfo temp;
            temp._uuid   = domString(item, "uuid");
            temp._xc     = domDouble(item, "xc");
            temp._yc     = domDouble(item, "yc");
            temp._width  = domDouble(item, "width");
            temp._height = domDouble(item, "height");
            temp._depth  = domDouble(item, "depth");
            temp._deg    = domDouble(item, "deg");
            temp._checkSuccess = domBool(item, "checkSuccess", false);

            if(item.HasMember("boundingBox") && item["boundingBox"].IsArray() && item["boundingBox"].Size() >= 4) {
                if(item["boundingBox"][0].IsNumber()) temp._boundingBox.xmin = item["boundingBox"][0].GetDouble();
                if(item["boundingBox"][1].IsNumber()) temp._boundingBox.ymin = item["boundingBox"][1].GetDouble();
                if(item["boundingBox"][2].IsNumber()) temp._boundingBox.xmax = item["boundingBox"][2].GetDouble();
                if(item["boundingBox"][3].IsNumber()) temp._boundingBox.ymax = item["boundingBox"][3].GetDouble();
            }

            auto readStringList = [&item](const char* key, std::vector<std::string>& target) {
                if(!item.HasMember(key) || !item[key].IsArray())
                    return;
                for(rapidjson::SizeType j = 0; j < item[key].Size(); j++) {
                    if(item[key][j].IsString())
                        target.push_back(item[key][j].GetString());
                }
            };
            readStringList("xp", temp._xp);
            readStringList("xn", temp._xn);
            readStringList("yp", temp._yp);
            readStringList("yn", temp._yn);
            p.push_back(temp);
        }
    }

    pro->setValue(p);
    return pro;
}

void BoxInfoListTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<vector<BoxInfo>>> p = std::static_pointer_cast<Property<vector<BoxInfo>>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartArray();
    for(int i = 0; i < p->getValue().size(); i++)
    {
        writer.StartObject();

        BoxInfo pvalue = p->getValue().at(i);
        writer.Key("uuid");
        if(pvalue._uuid.empty()) {
            pvalue._uuid = pvalue.getUUID();
        }
        writer.String(pvalue._uuid.c_str());
        writer.Key("xc");
        writer.Double(pvalue._xc);
        writer.Key("yc");
        writer.Double(pvalue._yc);
        writer.Key("width");
        writer.Double(pvalue._width);
        writer.Key("height");
        writer.Double(pvalue._height);
        writer.Key("depth");
        writer.Double(pvalue._depth);
        writer.Key("deg");
        writer.Double(pvalue._deg);
        writer.Key("checkSuccess");
        writer.Bool(pvalue._checkSuccess);

        writer.Key("boundingBox");
        writer.StartArray();
        writer.Double(pvalue._boundingBox.xmin);
        writer.Double(pvalue._boundingBox.ymin);
        writer.Double(pvalue._boundingBox.xmax);
        writer.Double(pvalue._boundingBox.ymax);
        writer.EndArray();

        writer.Key("xp");
        writer.StartArray();
        for(int i = 0; i < pvalue._xp.size(); i ++) {
            writer.String(pvalue._xp.at(i).data());
        }
        writer.EndArray();

        writer.Key("xn");
        writer.StartArray();
        for(int i = 0; i < pvalue._xn.size(); i ++) {
            writer.String(pvalue._xn.at(i).data());
        }
        writer.EndArray();

        writer.Key("yp");
        writer.StartArray();
        for(int i = 0; i < pvalue._yp.size(); i ++) {
            writer.String(pvalue._yp.at(i).data());
        }
        writer.EndArray();

        writer.Key("yn");
        writer.StartArray();
        for(int i = 0; i < pvalue._yn.size(); i ++) {
            writer.String(pvalue._yn.at(i).data());
        }
        writer.EndArray();

        writer.EndObject();
    }
    writer.EndArray();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxInfoListTypeParse::createObject() {
    return std::make_shared<Property<vector<BoxInfo>>>("", "");
}

void BoxInfoListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<vector<BoxInfo>>> pro_l = std::static_pointer_cast<Property<vector<BoxInfo>>>(left);
    std::shared_ptr<Property<vector<BoxInfo>>> pro_r = std::static_pointer_cast<Property<vector<BoxInfo>>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxInfoListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserDataList<BoxInfo>(L, type);
    return 1;
}

PropertyBase::Ptr BoxInfoListTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserDataList<BoxInfo>(L, index);
}

std::shared_ptr<PropertyBase> StationInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<StationInfo>> pro =
            std::make_shared<Property<StationInfo>>(name, domDescription(e), std::make_shared<StationInfo>());
    parseMetaAndUUID(pro, e);

    StationInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& v = e["value"];
        auto readInt = [&v](const char* key, int fallback) -> int {
            return (v.HasMember(key) && v[key].IsInt()) ? v[key].GetInt() : fallback;
        };
        if(v.HasMember("lWobj") && v["lWobj"].IsArray() && v["lWobj"].Size() >= 6) {
            for(int i = 0; i < 6; i ++) {
                if(v["lWobj"][i].IsNumber())
                    p.lWobj[i] = v["lWobj"][i].GetDouble();
            }
        }
        if(v.HasMember("rWobj") && v["rWobj"].IsArray() && v["rWobj"].Size() >= 6) {
            for(int i = 0; i < 6; i ++) {
                if(v["rWobj"][i].IsNumber())
                    p.rWobj[i] = v["rWobj"][i].GetDouble();
            }
        }
        // 实体按钮
        p.inPushButton.inContinue = readInt("inContinue", 1);
        p.inPushButton.inPause = readInt("inPause", 2);
        p.inPushButton.inStop = readInt("inStop", 3);
        p.inPushButton.inLeftStart = readInt("inLeftStart", 4);
        p.inPushButton.inRightStart = readInt("inRightStart", 5);

        p.inPalletArrive_l = readInt("inPalletArrive_l", 7);
        p.inPalletArrive_r = readInt("inPalletArrive_r", 8);
        p.inPalletClear_l  = v.HasMember("inPalletClear_l") ? readInt("inPalletClear_l", 11)
                                                           : readInt("inSuckerCheck", 11);
        p.inPalletClear_r  = readInt("inPalletClear_r", 12);
        p.inPick = readInt("inPick", 6);                        // 来料信号
        p.inPickRight = readInt("inPickRight", 9);
        p.outPalletFull_l  = readInt("outPalletFull_l", 9);
        p.outPalletFull_r  = readInt("outPalletFull_r", 10);
        p.outLightRed1 = readInt("outLightRed1", 1);
        p.outLightGreen1 = readInt("outLightGreen1", 2);
        p.outLightYellow1 = readInt("outLightYellow1", 3);
        p.outBuzzer1 = readInt("outBuzzer1", 4);
        p.outLightRed2 = readInt("outLightRed2", 5);
        p.outLightGreen2 = readInt("outLightGreen2", 6);
        p.outLightYellow2 = readInt("outLightYellow2", 7);
        p.outBuzzer2 = readInt("outBuzzer2", 8);
    }

    pro->setValue(p);
    return pro;
}

void StationInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<StationInfo>> p = std::static_pointer_cast<Property<StationInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();

    StationInfo pvalue = p->getValue();
    writer.Key("lWobj");
    writer.StartArray();
    for(int i = 0; i < 6; i++) {
        writer.Double(pvalue.lWobj[i]);
    }
    writer.EndArray();

    writer.Key("rWobj");
    writer.StartArray();
    for(int i = 0; i < 6; i++) {
        writer.Double(pvalue.rWobj[i]);
    }
    writer.EndArray();

    writer.Key("inContinue");
    writer.Int(pvalue.inPushButton.inContinue);
    writer.Key("inPause");
    writer.Int(pvalue.inPushButton.inPause);
    writer.Key("inStop");
    writer.Int(pvalue.inPushButton.inStop);
    writer.Key("inLeftStart");
    writer.Int(pvalue.inPushButton.inLeftStart);
    writer.Key("inRightStart");
    writer.Int(pvalue.inPushButton.inRightStart);
    writer.Key("inPick");
    writer.Int(pvalue.inPick);
    writer.Key("inPickRight");
    writer.Int(pvalue.inPickRight);

    writer.Key("inPalletArrive_l");
    writer.Int(pvalue.inPalletArrive_l);
    writer.Key("inPalletArrive_r");
    writer.Int(pvalue.inPalletArrive_r);
    writer.Key("inPalletClear_l");
    writer.Int(pvalue.inPalletClear_l);
    writer.Key("inPalletClear_r");
    writer.Int(pvalue.inPalletClear_r);

    writer.Key("outLightRed1");
    writer.Int(pvalue.outLightRed1);
    writer.Key("outLightGreen1");
    writer.Int(pvalue.outLightGreen1);
    writer.Key("outLightYellow1");
    writer.Int(pvalue.outLightYellow1);
    writer.Key("outBuzzer1");
    writer.Int(pvalue.outBuzzer1);

    writer.Key("outLightRed2");
    writer.Int(pvalue.outLightRed2);
    writer.Key("outLightGreen2");
    writer.Int(pvalue.outLightGreen2);
    writer.Key("outLightYellow2");
    writer.Int(pvalue.outLightYellow2);
    writer.Key("outBuzzer2");
    writer.Int(pvalue.outBuzzer2);
    writer.Key("outPalletFull_l");
    writer.Int(pvalue.outPalletFull_l);
    writer.Key("outPalletFull_r");
    writer.Int(pvalue.outPalletFull_r);

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StationInfoTypeParse::createObject()
{
    return std::make_shared<Property<StationInfo>>("", "");
}

void StationInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<StationInfo>> pro_l = std::static_pointer_cast<Property<StationInfo>>(left);
    std::shared_ptr<Property<StationInfo>> pro_r = std::static_pointer_cast<Property<StationInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StationInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<StationInfo>(L, type);
    return 1;
}

PropertyBase::Ptr StationInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<StationInfo>(L, index);
}

std::shared_ptr<PropertyBase> BoxConfigTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<BoxConfig>> pro =
            std::make_shared<Property<BoxConfig>>(name, domDescription(e), std::make_shared<BoxConfig>());
    parseMetaAndUUID(pro, e);

    BoxConfig p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& v = e["value"];
        p.l1  = domInt(v, "l1");
        p.l2  = domInt(v, "l2");
        p.h   = domInt(v, "h");
        p.w   = domDouble(v, "w");
        p.dir = domInt(v, "dir");
        p.tag = domBool(v, "tag", false);
    }
    pro->setValue(p);
    return pro;
}

void BoxConfigTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<BoxConfig>> p = std::static_pointer_cast<Property<BoxConfig>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    BoxConfig pvalue = p->getValue();
    writer.Key("l1");
    writer.Int(pvalue.l1);
    writer.Key("l2");
    writer.Int(pvalue.l2);
    writer.Key("h");
    writer.Int(pvalue.h);
    writer.Key("w");
    writer.Double(pvalue.w);
    writer.Key("dir");
    writer.Int(pvalue.dir);
    writer.Key("tag");
    writer.Bool(pvalue.tag);
    writer.EndObject();

    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> BoxConfigTypeParse::createObject() {
    return std::make_shared<Property<BoxConfig>>("", "");
}

void BoxConfigTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<BoxConfig>> pro_l = std::static_pointer_cast<Property<BoxConfig>>(left);
    std::shared_ptr<Property<BoxConfig>> pro_r = std::static_pointer_cast<Property<BoxConfig>>(right);
    pro_l->setValue(pro_r->getValue());
}

int BoxConfigTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserData<BoxConfig>(L, type);
    return 1;
}

PropertyBase::Ptr BoxConfigTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<BoxConfig>(L, index);
}

std::shared_ptr<PropertyBase> SuckerInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e) {
    std::shared_ptr<Property<SuckerInfo>> pro =
            std::make_shared<Property<SuckerInfo>>(name, domDescription(e), std::make_shared<SuckerInfo>());
    parseMetaAndUUID(pro, e);

    SuckerInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& v = e["value"];
        p.outAir = (v.HasMember("outAir") && v["outAir"].IsInt()) ? v["outAir"].GetInt() : 0;
        if(v.HasMember("autoCalGripperPart") && v["autoCalGripperPart"].IsBool())
            p.autoCalGripperPart = v["autoCalGripperPart"].GetBool();
        if(v.HasMember("suckerType") && v["suckerType"].IsString())
            p.suckerType = v["suckerType"].GetString();
        if(v.HasMember("tcpOffset") && v["tcpOffset"].IsArray() && v["tcpOffset"].Size() >= 6) {
            for(int i = 0; i < 6; i ++) {
                p.tcpOffset[i] = v["tcpOffset"][i].GetDouble();
            }
        }

        if(v.HasMember("payLoad") && v["payLoad"].IsArray() && v["payLoad"].Size() >= 4) {
            for(int i = 0; i < 4; i ++) {
                p.payLoad[i] = v["payLoad"][i].GetDouble();
            }
        }

        if(v.HasMember("outSucker") && v["outSucker"].IsArray()) {
            for (rapidjson::SizeType i = 0; i < v["outSucker"].Size(); i++) {
                if(v["outSucker"][i].IsInt())
                    p.outSucker.push_back(v["outSucker"][i].GetInt());
            }
        }

        if(v.HasMember("inSuckerCheck") && v["inSuckerCheck"].IsArray()) {
            for (rapidjson::SizeType i = 0; i < v["inSuckerCheck"].Size(); i++) {
                if(v["inSuckerCheck"][i].IsInt())
                    p.inSuckerCheck.push_back(v["inSuckerCheck"][i].GetInt());
            }
        }

        if(v.HasMember("xRange") && v["xRange"].IsArray() && v["xRange"].Size() >= 4) {
            for (unsigned int i = 0; i < 4; i++) {
                p.xRange[i] = v["xRange"][i].GetInt();
            }
        }
        if(v.HasMember("yRange") && v["yRange"].IsArray() && v["yRange"].Size() >= 4) {
            for (unsigned int i = 0; i < 4; i++) {
                p.yRange[i] = v["yRange"][i].GetInt();
            }
        }

        if(v.HasMember("inputSignal") && v["inputSignal"].IsArray() && v["inputSignal"].Size() >= 4) {
            for (unsigned int i = 0; i < 4; i++) {
                p.inputSignal[i] = v["inputSignal"][i].GetBool();
            }
        }
        if(v.HasMember("outputSignal") && v["outputSignal"].IsArray() && v["outputSignal"].Size() >= 4) {
            for (unsigned int i = 0; i < 4; i++) {
                p.outputSignal[i] = v["outputSignal"][i].GetBool();
            }
        }
    }

    pro->setValue(p);
    return pro;
}

void SuckerInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value) {
    std::shared_ptr<Property<SuckerInfo>> p = std::static_pointer_cast<Property<SuckerInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    SuckerInfo pvalue = p->getValue();

    writer.Key("tcpOffset");
    writer.StartArray();
    for(int i = 0; i< 6; i++) {
        writer.Double(pvalue.tcpOffset[i]);
    }
    writer.EndArray();

    writer.Key("payLoad");
    writer.StartArray();
    for(int i = 0; i < 4; i++) {
        writer.Double(pvalue.payLoad[i]);
    }
    writer.EndArray();

    writer.Key("outSucker");
    writer.StartArray();
    for(uint i = 0; i < pvalue.outSucker.size(); i++) {
        writer.Int(pvalue.outSucker[i]);
    }
    writer.EndArray();

    writer.Key("inSuckerCheck");
    writer.StartArray();
    for(uint i = 0; i < pvalue.inSuckerCheck.size(); i++) {
        writer.Int(pvalue.inSuckerCheck[i]);
    }
    writer.EndArray();

    writer.Key("outAir");
    writer.Int(pvalue.outAir);
    writer.Key("suckerType");
    writer.String(pvalue.suckerType.c_str());

    writer.Key("xRange");
    writer.StartArray();
    for(uint i = 0; i < 4; i++) {
        writer.Int(pvalue.xRange[i]);
    }
    writer.EndArray();
    writer.Key("yRange");
    writer.StartArray();
    for(uint i = 0; i < 4; i++) {
        writer.Int(pvalue.yRange[i]);
    }
    writer.EndArray();
    writer.Key("autoCalGripperPart");
    writer.Bool(pvalue.autoCalGripperPart);
    writer.Key("inputSignal");
    writer.StartArray();
    for(uint i = 0; i < 4; i++) {
        writer.Bool(pvalue.inputSignal[i]);
    }
    writer.EndArray();
    writer.Key("outputSignal");
    writer.StartArray();
    for(uint i = 0; i < 4; i++) {
        writer.Bool(pvalue.outputSignal[i]);
    }
    writer.EndArray();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> SuckerInfoTypeParse::createObject() {
    return std::make_shared<Property<SuckerInfo>>("", "");
}

void SuckerInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right) {
    std::shared_ptr<Property<SuckerInfo>> pro_l = std::static_pointer_cast<Property<SuckerInfo>>(left);
    std::shared_ptr<Property<SuckerInfo>> pro_r = std::static_pointer_cast<Property<SuckerInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int SuckerInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type) {
    lua_State *L = (lua_State *)state;
    moveUserData<SuckerInfo>(L, type);
    return 1;
}

PropertyBase::Ptr SuckerInfoTypeParse::fromLuaMemory(void *state, int index) {
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<SuckerInfo>(L, index);
}

std::shared_ptr<PropertyBase> WayPointInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<WayPointInfo>> pro =
            std::make_shared<Property<WayPointInfo>>(name, domDescription(e), std::make_shared<WayPointInfo>());
    parseMetaAndUUID(pro, e);

    WayPointInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& v = e["value"];
        p._wayPoint_tcp1_enable  = domBool(v, "wayPoint_tcp1_enable", false);
        p._wayPoint_tcp2_enable  = domBool(v, "wayPoint_tcp2_enable", false);
        p._wayPoint_tcp3_enable  = domBool(v, "wayPoint_tcp3_enable", false);
        p._wayPoint_tcp1_lift  = domBool(v, "wayPoint_tcp1_lift", false);
        p._wayPoint_tcp2_lift  = domBool(v, "wayPoint_tcp2_lift", false);
        p._wayPoint_tcp3_lift  = domBool(v, "wayPoint_tcp3_lift", false);
        if(e["value"].HasMember("wayPoint_tcp1_base") && e["value"]["wayPoint_tcp1_base"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp1_base"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp1_base"][i].GetDouble();
                    p._wayPoint_tcp1_base.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_tcp1_world") && e["value"]["wayPoint_tcp1_world"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp1_world"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp1_world"][i].GetDouble();
                    p._wayPoint_tcp1_world.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_joints1") && e["value"]["wayPoint_joints1"].IsArray()) {
            if(6 == e["value"]["wayPoint_joints1"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_joints1"][i].GetDouble();
                    p._wayPoint_joints1.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_tcp2_base") && e["value"]["wayPoint_tcp2_base"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp2_base"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp2_base"][i].GetDouble();
                    p._wayPoint_tcp2_base.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_tcp2_world") && e["value"]["wayPoint_tcp2_world"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp2_world"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp2_world"][i].GetDouble();
                    p._wayPoint_tcp2_world.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_joints2") && e["value"]["wayPoint_joints2"].IsArray()) {
            if(6 == e["value"]["wayPoint_joints2"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_joints2"][i].GetDouble();
                    p._wayPoint_joints2.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_tcp3_base") && e["value"]["wayPoint_tcp3_base"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp3_base"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp3_base"][i].GetDouble();
                    p._wayPoint_tcp3_base.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_tcp3_world") && e["value"]["wayPoint_tcp3_world"].IsArray()) {
            if(6 == e["value"]["wayPoint_tcp3_world"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_tcp3_world"][i].GetDouble();
                    p._wayPoint_tcp3_world.push_back(temp);
                }
            }
        }

        if(e["value"].HasMember("wayPoint_joints3") && e["value"]["wayPoint_joints3"].IsArray()) {
            if(6 == e["value"]["wayPoint_joints3"].GetArray().Size()) {
                for(int i = 0; i < 6; i ++) {
                    double temp = e["value"]["wayPoint_joints3"][i].GetDouble();
                    p._wayPoint_joints3.push_back(temp);
                }
            }
        }
    }
    pro->setValue(p);
    return pro;
}

void WayPointInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<WayPointInfo>> p = std::static_pointer_cast<Property<WayPointInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    WayPointInfo pvalue = p->getValue();

    writer.Key("wayPoint_tcp1_base");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp1_base.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp1_base[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_tcp1_world");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp1_world.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp1_world[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_joints1");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_joints1.size(); i ++) {
        writer.Double(pvalue._wayPoint_joints1[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_tcp2_base");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp2_base.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp2_base[i]);
    }
    writer.EndArray();


    writer.Key("wayPoint_tcp2_world");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp2_world.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp2_world[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_joints2");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_joints2.size(); i ++) {
        writer.Double(pvalue._wayPoint_joints2[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_tcp3_base");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp3_base.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp3_base[i]);
    }
    writer.EndArray();


    writer.Key("wayPoint_tcp3_world");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_tcp3_world.size(); i ++) {
        writer.Double(pvalue._wayPoint_tcp3_world[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_joints3");
    writer.StartArray();
    for(int i = 0;  i< pvalue._wayPoint_joints3.size(); i ++) {
        writer.Double(pvalue._wayPoint_joints3[i]);
    }
    writer.EndArray();

    writer.Key("wayPoint_tcp1_enable");
    writer.Bool(pvalue._wayPoint_tcp1_enable);
    writer.Key("wayPoint_tcp1_lift");
    writer.Bool(pvalue._wayPoint_tcp1_lift);

    writer.Key("wayPoint_tcp2_enable");
    writer.Bool(pvalue._wayPoint_tcp2_enable);
    writer.Key("wayPoint_tcp2_lift");
    writer.Bool(pvalue._wayPoint_tcp2_lift);

    writer.Key("wayPoint_tcp3_enable");
    writer.Bool(pvalue._wayPoint_tcp3_enable);
    writer.Key("wayPoint_tcp3_lift");
    writer.Bool(pvalue._wayPoint_tcp3_lift);

    writer.EndObject();

    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> WayPointInfoTypeParse::createObject()
{
    return std::make_shared<Property<WayPointInfo>>("", "");
}

void WayPointInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<WayPointInfo>> pro_l = std::static_pointer_cast<Property<WayPointInfo>>(left);
    std::shared_ptr<Property<WayPointInfo>> pro_r = std::static_pointer_cast<Property<WayPointInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

std::shared_ptr<PropertyBase> UserStationInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<UserStationInfo>> pro =
            std::make_shared<Property<UserStationInfo>>(name, domDescription(e), std::make_shared<UserStationInfo>());
    parseMetaAndUUID(pro, e);

    UserStationInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.enableColumn = domBool(value, "enableColumn", false);
        p.eaxisHeight = domInt(value, "eaxisHeight", 0);
        p.scaleOutRatio = domDouble(value, "scaleOutRatio", p.scaleOutRatio);
        p.zOffset = domDouble(value, "zOffset", p.zOffset);
        p.putHeightRatio = domDouble(value, "putHeightRatio", p.putHeightRatio);

        if(value.HasMember("lWobjOffset") && value["lWobjOffset"].IsArray() && value["lWobjOffset"].Size() >= 6)
        {
            for(uint i = 0; i < 6; i++) {
                if(value["lWobjOffset"][i].IsNumber())
                    p.lWobjOffset[i] = value["lWobjOffset"][i].GetDouble();
            }
        }

        if(value.HasMember("rWobjOffset") && value["rWobjOffset"].IsArray() && value["rWobjOffset"].Size() >= 6)
        {
            for(uint i = 0; i < 6; i++) {
                if(value["rWobjOffset"][i].IsNumber())
                    p.rWobjOffset[i] = value["rWobjOffset"][i].GetDouble();
            }
        }

        if(value.HasMember("leftPalletSize") && value["leftPalletSize"].IsArray())
        {
            for(uint i = 0; i < value["leftPalletSize"].Size() && i < p.leftPalletSize.size(); i++) {
                if(value["leftPalletSize"][i].IsArray() && value["leftPalletSize"][i].Size() >= 2
                        && value["leftPalletSize"][i][0].IsInt() && value["leftPalletSize"][i][1].IsInt()) {
                    p.leftPalletSize[i][0] = value["leftPalletSize"][i][0].GetInt();
                    p.leftPalletSize[i][1] = value["leftPalletSize"][i][1].GetInt();
                }
            }
        }

        if(value.HasMember("rightPalletSize") && value["rightPalletSize"].IsArray())
        {
            for(uint i = 0; i < value["rightPalletSize"].Size() && i < p.rightPalletSize.size(); i++) {
                if(value["rightPalletSize"][i].IsArray() && value["rightPalletSize"][i].Size() >= 2
                        && value["rightPalletSize"][i][0].IsInt() && value["rightPalletSize"][i][1].IsInt()) {
                    p.rightPalletSize[i][0] = value["rightPalletSize"][i][0].GetInt();
                    p.rightPalletSize[i][1] = value["rightPalletSize"][i][1].GetInt();
                }
            }
        }

        auto readBoolArray = [&value](const char* key, std::vector<bool>& target) {
            if(!value.HasMember(key) || !value[key].IsArray())
                return;
            for(uint i = 0; i < value[key].Size() && i < target.size(); i++) {
                if(value[key][i].IsBool())
                    target[i] = value[key][i].GetBool();
            }
        };
        readBoolArray("suckerEnable", p.suckerEnable);
        auto readNumberArray = [&value](const char* key, std::vector<double>& target) {
            if(!value.HasMember(key) || !value[key].IsArray())
                return;
            target.clear();
            for(rapidjson::SizeType i = 0; i < value[key].Size(); i++) {
                if(value[key][i].IsNumber())
                    target.push_back(value[key][i].GetDouble());
            }
        };
        readNumberArray("startTCP", p.startTCP);
        readNumberArray("startJoint", p.startJoint);
        readNumberArray("leftPickWaitTCP", p.leftPickWaitTCP);
        readNumberArray("leftPickWaitJoint", p.leftPickWaitJoint);
        readNumberArray("rightPickWaitTCP", p.rightPickWaitTCP);
        readNumberArray("rightPickWaitJoint", p.rightPickWaitJoint);
        readNumberArray("leftPickTCP", p.leftPickTCP);
        readNumberArray("leftPickJoint", p.leftPickJoint);
        readNumberArray("rightPickTCP", p.rightPickTCP);
        readNumberArray("rightPickJoint", p.rightPickJoint);
        auto readBoxConfig = [](const rapidjson::Value& obj, BoxConfig& target) {
            if(!obj.IsObject())
                return;
            target.l1 = domInt(obj, "l1", target.l1);
            target.l2 = domInt(obj, "l2", target.l2);
            target.h = domInt(obj, "h", target.h);
            target.w = domDouble(obj, "w", target.w);
            target.tag = domBool(obj, "tag", target.tag);
            target.dir = domInt(obj, "dir", target.dir);
        };
        if(value.HasMember("leftBoxConfig"))
            readBoxConfig(value["leftBoxConfig"], p.leftBoxConfig);
        if(value.HasMember("rightBoxConfig"))
            readBoxConfig(value["rightBoxConfig"], p.rightBoxConfig);

        if(value.HasMember("leftPalletIndex"))
            p.leftPalletIndex = domInt(value, "leftPalletIndex", p.leftPalletIndex);
        if(value.HasMember("rightPalletIndex"))
            p.rightPalletIndex = domInt(value, "rightPalletIndex", p.rightPalletIndex);
        p.pickWaitTime = domInt(value, "pickWaitTime", p.pickWaitTime);
        p.releaseDelayTime = domInt(value, "releaseDelayTime", p.releaseDelayTime);
        p.rightPickUpHeight = domInt(value, "rightPickUpHeight", p.rightPickUpHeight);
        p.leftPickUpHeight = domInt(value, "leftPickUpHeight", p.leftPickUpHeight);
        p.sameProduct = domBool(value, "sameProduct", p.sameProduct);

        auto parseAutoStack = [](const rapidjson::Value& src, AutoStack& dst) {
            if(!src.IsObject()) return;
            auto readInt = [](const rapidjson::Value& obj, const char* key, int fallback) -> int {
                return (obj.IsObject() && obj.HasMember(key) && obj[key].IsInt()) ? obj[key].GetInt() : fallback;
            };
            auto readBool = [](const rapidjson::Value& obj, const char* key, bool fallback) -> bool {
                return (obj.IsObject() && obj.HasMember(key) && obj[key].IsBool()) ? obj[key].GetBool() : fallback;
            };
            dst.gapA = readInt(src, "gapA", dst.gapA);
            dst.gapB = readInt(src, "gapB", dst.gapB);
            dst.selectedAB = readInt(src, "selectedAB", dst.selectedAB);
            dst.packType = static_cast<PackType>(readInt(src, "packType", static_cast<int>(dst.packType)));
            dst.alignment = static_cast<Alignment>(readInt(src, "alignment", static_cast<int>(dst.alignment)));
            dst.posDir = static_cast<PositiveDirection>(readInt(src, "posDir", static_cast<int>(dst.posDir)));
            dst.stackDeg = static_cast<StackDeg>(readInt(src, "stackDeg", static_cast<int>(dst.stackDeg)));
            dst.ab_edage_alignment = readBool(src, "ab_edage_alignment", dst.ab_edage_alignment);
            if(src.HasMember("maxHeight") && src["maxHeight"].IsObject()) {
                dst.maxHeight.mode = readInt(src["maxHeight"], "mode", dst.maxHeight.mode);
                dst.maxHeight.height = readInt(src["maxHeight"], "height", dst.maxHeight.height);
            }
            auto parsePalletParams = [&readInt](const rapidjson::Value& srcObj, PalletParams& p) {
                if(!srcObj.IsObject()) return;
                p.top = readInt(srcObj, "top", p.top);
                p.down = readInt(srcObj, "down", p.down);
                p.left = readInt(srcObj, "left", p.left);
                p.right = readInt(srcObj, "right", p.right);
            };
            if(src.HasMember("palletA")) parsePalletParams(src["palletA"], dst.palletA);
            if(src.HasMember("palletB")) parsePalletParams(src["palletB"], dst.palletB);
            auto parsePalletInfo = [&readInt](const rapidjson::Value& srcObj, PalletInfo& p) {
                if(!srcObj.IsObject()) return;
                p.top = readInt(srcObj, "top", p.top);
                p.bottom = readInt(srcObj, "bottom", p.bottom);
                p.left = readInt(srcObj, "left", p.left);
                p.right = readInt(srcObj, "right", p.right);
                p.d1 = readInt(srcObj, "d1", p.d1);
                p.d2 = readInt(srcObj, "d2", p.d2);
                p.box_length = readInt(srcObj, "box_length", p.box_length);
                p.box_width = readInt(srcObj, "box_width", p.box_width);
                p.box_height = readInt(srcObj, "box_height", p.box_height);
            };
            if(src.HasMember("palletInfoA")) parsePalletInfo(src["palletInfoA"], dst.palletInfoA);
            if(src.HasMember("palletInfoB")) parsePalletInfo(src["palletInfoB"], dst.palletInfoB);
        };
        if(value.HasMember("leftAutoStackConfig"))
            parseAutoStack(value["leftAutoStackConfig"], p.leftAutoStackConfig);
        if(value.HasMember("rightAutoStackConfig"))
            parseAutoStack(value["rightAutoStackConfig"], p.rightAutoStackConfig);
    }

    pro->setValue(p);
    return pro;
}

void UserStationInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<UserStationInfo>> p = std::static_pointer_cast<Property<UserStationInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    UserStationInfo pvalue = p->getValue();

    writer.Key("lWobjOffset");
    writer.StartArray();
    for(int i = 0; i < 6; i++) {
        writer.Double(pvalue.lWobjOffset[i]);
    }
    writer.EndArray();

    writer.Key("rWobjOffset");
    writer.StartArray();
    for(int i = 0; i < 6; i++) {
        writer.Double(pvalue.rWobjOffset[i]);
    }
    writer.EndArray();

    writer.Key("leftPalletSize");
    writer.StartArray();
    for(uint i = 0; i < pvalue.leftPalletSize.size(); i++) {
        writer.StartArray();
        writer.Int(pvalue.leftPalletSize[i][0]);
        writer.Int(pvalue.leftPalletSize[i][1]);
        writer.EndArray();
    }
    writer.EndArray();

    writer.Key("rightPalletSize");
    writer.StartArray();
    for(uint i = 0; i < pvalue.rightPalletSize.size(); i++) {
        writer.StartArray();
        writer.Int(pvalue.rightPalletSize[i][0]);
        writer.Int(pvalue.rightPalletSize[i][1]);
        writer.EndArray();
    }
    writer.EndArray();

    writer.Key("suckerEnable");
    writer.StartArray();
    for(uint i = 0; i < pvalue.suckerEnable.size(); i++) {
        writer.Bool(pvalue.suckerEnable[i]);
    }
    writer.EndArray();

    writer.Key("startTCP");
    writer.StartArray();
    for(uint i = 0; i < pvalue.startTCP.size(); i++) {
        writer.Double(pvalue.startTCP[i]);
    }
    writer.EndArray();

    writer.Key("startJoint");
    writer.StartArray();
    for(uint i = 0; i < pvalue.startJoint.size(); i++) {
        writer.Double(pvalue.startJoint[i]);
    }
    writer.EndArray();

    writer.Key("leftPickWaitTCP");
    writer.StartArray();
    for(uint i = 0; i < pvalue.leftPickWaitTCP.size(); i++) {
        writer.Double(pvalue.leftPickWaitTCP[i]);
    }
    writer.EndArray();

    writer.Key("leftPickWaitJoint");
    writer.StartArray();
    for(uint i = 0; i < pvalue.leftPickWaitJoint.size(); i++) {
        writer.Double(pvalue.leftPickWaitJoint[i]);
    }
    writer.EndArray();

    writer.Key("rightPickWaitTCP");
    writer.StartArray();
    for(uint i = 0; i < pvalue.rightPickWaitTCP.size(); i++) {
        writer.Double(pvalue.rightPickWaitTCP[i]);
    }
    writer.EndArray();

    writer.Key("rightPickWaitJoint");
    writer.StartArray();
    for(uint i = 0; i < pvalue.rightPickWaitJoint.size(); i++) {
        writer.Double(pvalue.rightPickWaitJoint[i]);
    }
    writer.EndArray();
    writer.Key("leftPickTCP");
    writer.StartArray();
    for(uint i = 0; i < pvalue.leftPickTCP.size(); i++) {
        writer.Double(pvalue.leftPickTCP[i]);
    }
    writer.EndArray();

    writer.Key("leftPickJoint");
    writer.StartArray();
    for(uint i = 0; i < pvalue.leftPickJoint.size(); i++) {
        writer.Double(pvalue.leftPickJoint[i]);
    }
    writer.EndArray();
    writer.Key("rightPickTCP");
    writer.StartArray();
    for(uint i = 0; i < pvalue.rightPickTCP.size(); i++) {
        writer.Double(pvalue.rightPickTCP[i]);
    }
    writer.EndArray();

    writer.Key("rightPickJoint");
    writer.StartArray();
    for(uint i = 0; i < pvalue.rightPickJoint.size(); i++) {
        writer.Double(pvalue.rightPickJoint[i]);
    }
    writer.EndArray();

    writer.Key("leftBoxConfig");
    writer.StartObject();
    writer.Key("l1");
    writer.Int(pvalue.leftBoxConfig.l1);
    writer.Key("l2");
    writer.Int(pvalue.leftBoxConfig.l2);
    writer.Key("h");
    writer.Int(pvalue.leftBoxConfig.h);
    writer.Key("w");
    writer.Double(pvalue.leftBoxConfig.w);
    writer.Key("tag");
    writer.Bool(pvalue.leftBoxConfig.tag);
    writer.Key("dir");
    writer.Int(pvalue.leftBoxConfig.dir);
    writer.EndObject();
    writer.Key("rightBoxConfig");
    writer.StartObject();
    writer.Key("l1");
    writer.Int(pvalue.rightBoxConfig.l1);
    writer.Key("l2");
    writer.Int(pvalue.rightBoxConfig.l2);
    writer.Key("h");
    writer.Int(pvalue.rightBoxConfig.h);
    writer.Key("w");
    writer.Double(pvalue.rightBoxConfig.w);
    writer.Key("tag");
    writer.Bool(pvalue.rightBoxConfig.tag);
    writer.Key("dir");
    writer.Int(pvalue.rightBoxConfig.dir);
    writer.EndObject();

    writer.Key("scaleOutRatio");
    writer.Double(pvalue.scaleOutRatio);
    writer.Key("zOffset");
    writer.Double(pvalue.zOffset);
    writer.Key("putHeightRatio");
    writer.Double(pvalue.putHeightRatio);
    writer.Key("eaxisHeight");
    writer.Int(pvalue.eaxisHeight);
    writer.Key("leftPalletIndex");
    writer.Int(pvalue.leftPalletIndex);
    writer.Key("rightPalletIndex");
    writer.Int(pvalue.rightPalletIndex);
    writer.Key("pickWaitTime");
    writer.Int(pvalue.pickWaitTime);
    writer.Key("releaseDelayTime");
    writer.Int(pvalue.releaseDelayTime);
    writer.Key("rightPickUpHeight");
    writer.Int(pvalue.rightPickUpHeight);
    writer.Key("leftPickUpHeight");
    writer.Int(pvalue.leftPickUpHeight);
    writer.Key("enableColumn");
    writer.Bool(pvalue.enableColumn);
    writer.Key("sameProduct");
    writer.Bool(pvalue.sameProduct);

    writer.Key("leftAutoStackConfig");
    writer.StartObject();
    writer.Key("gapA");
    writer.Int(pvalue.leftAutoStackConfig.gapA);
    writer.Key("gapB");
    writer.Int(pvalue.leftAutoStackConfig.gapB);
    writer.Key("selectedAB");
    writer.Int(pvalue.leftAutoStackConfig.selectedAB);
    writer.Key("packType");
    writer.Int(pvalue.leftAutoStackConfig.packType);
    writer.Key("alignment");
    writer.Int(pvalue.leftAutoStackConfig.alignment);
    writer.Key("posDir");
    writer.Int(pvalue.leftAutoStackConfig.posDir);
    writer.Key("stackDeg");
    writer.Int(pvalue.leftAutoStackConfig.stackDeg);
    writer.Key("ab_edage_alignment");
    writer.Bool(pvalue.leftAutoStackConfig.ab_edage_alignment);
    writer.Key("maxHeight");
    writer.StartObject();
    writer.Key("mode");
    writer.Int(pvalue.leftAutoStackConfig.maxHeight.mode);
    writer.Key("height");
    writer.Int(pvalue.leftAutoStackConfig.maxHeight.height);
    writer.EndObject();

    writer.Key("palletA");
    writer.StartObject();
    writer.Key("top");
    writer.Int(pvalue.leftAutoStackConfig.palletA.top);
    writer.Key("down");
    writer.Int(pvalue.leftAutoStackConfig.palletA.down);
    writer.Key("left");
    writer.Int(pvalue.leftAutoStackConfig.palletA.left);
    writer.Key("right");
    writer.Int(pvalue.leftAutoStackConfig.palletA.right);
    writer.EndObject();

    writer.Key("palletB");
    writer.StartObject();
    writer.Key("top");
    writer.Int(pvalue.leftAutoStackConfig.palletB.top);
    writer.Key("down");
    writer.Int(pvalue.leftAutoStackConfig.palletB.down);
    writer.Key("left");
    writer.Int(pvalue.leftAutoStackConfig.palletB.left);
    writer.Key("right");
    writer.Int(pvalue.leftAutoStackConfig.palletB.right);
    writer.EndObject();
    auto writePalletInfo = [&writer](const char* key, const PalletInfo& info) {
        writer.Key(key);
        writer.StartObject();
        writer.Key("top"); writer.Int(info.top);
        writer.Key("bottom"); writer.Int(info.bottom);
        writer.Key("left"); writer.Int(info.left);
        writer.Key("right"); writer.Int(info.right);
        writer.Key("d1"); writer.Int(info.d1);
        writer.Key("d2"); writer.Int(info.d2);
        writer.Key("box_length"); writer.Int(info.box_length);
        writer.Key("box_width"); writer.Int(info.box_width);
        writer.Key("box_height"); writer.Int(info.box_height);
        writer.EndObject();
    };
    writePalletInfo("palletInfoA", pvalue.leftAutoStackConfig.palletInfoA);
    writePalletInfo("palletInfoB", pvalue.leftAutoStackConfig.palletInfoB);
    writer.EndObject();

    writer.Key("rightAutoStackConfig");
    writer.StartObject();
    writer.Key("gapA");
    writer.Int(pvalue.rightAutoStackConfig.gapA);
    writer.Key("gapB");
    writer.Int(pvalue.rightAutoStackConfig.gapB);
    writer.Key("selectedAB");
    writer.Int(pvalue.rightAutoStackConfig.selectedAB);
    writer.Key("packType");
    writer.Int(pvalue.rightAutoStackConfig.packType);
    writer.Key("alignment");
    writer.Int(pvalue.rightAutoStackConfig.alignment);
    writer.Key("posDir");
    writer.Int(pvalue.rightAutoStackConfig.posDir);
    writer.Key("stackDeg");
    writer.Int(pvalue.rightAutoStackConfig.stackDeg);
    writer.Key("ab_edage_alignment");
    writer.Bool(pvalue.rightAutoStackConfig.ab_edage_alignment);
    writer.Key("maxHeight");
    writer.StartObject();
    writer.Key("mode");
    writer.Int(pvalue.rightAutoStackConfig.maxHeight.mode);
    writer.Key("height");
    writer.Int(pvalue.rightAutoStackConfig.maxHeight.height);
    writer.EndObject();

    writer.Key("palletA");
    writer.StartObject();
    writer.Key("top");
    writer.Int(pvalue.rightAutoStackConfig.palletA.top);
    writer.Key("down");
    writer.Int(pvalue.rightAutoStackConfig.palletA.down);
    writer.Key("left");
    writer.Int(pvalue.rightAutoStackConfig.palletA.left);
    writer.Key("right");
    writer.Int(pvalue.rightAutoStackConfig.palletA.right);
    writer.EndObject();

    writer.Key("palletB");
    writer.StartObject();
    writer.Key("top");
    writer.Int(pvalue.rightAutoStackConfig.palletB.top);
    writer.Key("down");
    writer.Int(pvalue.rightAutoStackConfig.palletB.down);
    writer.Key("left");
    writer.Int(pvalue.rightAutoStackConfig.palletB.left);
    writer.Key("right");
    writer.Int(pvalue.rightAutoStackConfig.palletB.right);
    writer.EndObject();
    writePalletInfo("palletInfoA", pvalue.rightAutoStackConfig.palletInfoA);
    writePalletInfo("palletInfoB", pvalue.rightAutoStackConfig.palletInfoB);

    writer.EndObject();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> UserStationInfoTypeParse::createObject()
{
    return std::make_shared<Property<UserStationInfo>>("", "");
}

void UserStationInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<UserStationInfo>> pro_l = std::static_pointer_cast<Property<UserStationInfo>>(left);
    std::shared_ptr<Property<UserStationInfo>> pro_r = std::static_pointer_cast<Property<UserStationInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int UserStationInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<UserStationInfo>(L, type);
    return 1;
}

PropertyBase::Ptr UserStationInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<UserStationInfo>(L, index);
}

std::shared_ptr<PropertyBase> StationInitConfigParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<InitConfig> > pro =
            std::make_shared<Property<InitConfig> >(name, domDescription(e), std::make_shared<InitConfig>());
    parseMetaAndUUID(pro, e);

    InitConfig p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.liftingColumn = domInt(value, "liftingColumn", p.liftingColumn);
        p.safetySensor = domInt(value, "safetySensor", p.safetySensor);
        p.clearPalletSignal = domInt(value, "clearPalletSignal", p.clearPalletSignal);
        p.gripper = domInt(value, "gripper", p.gripper);
        p.speedOpt = domBool(value, "speedOpt", p.speedOpt);
        p.stackAlternate = domBool(value, "stackAlternate", p.stackAlternate);
        p.tips = domBool(value, "tips", p.tips);
        p.doubleLine = domBool(value, "doubleLine", p.doubleLine);
        p.rzOffset = domDouble(value, "rzOffset", p.rzOffset);
        p.baseHeight = domInt(value, "baseHeight", p.baseHeight);             // 机器人基座到工作站底座的高度
        p.station = domString(value, "station", p.station);
    }

    pro->setValue(p);
    return pro;
}

void StationInitConfigParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<InitConfig> > p = std::static_pointer_cast<Property<InitConfig> >(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    InitConfig pvalue = p->getValue();

    writer.Key("station");
    writer.String(pvalue.station.c_str());
    writer.Key("liftingColumn");
    writer.Int(pvalue.liftingColumn);
    writer.Key("safetySensor");
    writer.Int(pvalue.safetySensor);
    writer.Key("clearPalletSignal");
    writer.Int(pvalue.clearPalletSignal);
    writer.Key("gripper");
    writer.Int(pvalue.gripper);
    writer.Key("speedOpt");
    writer.Bool(pvalue.speedOpt);
    writer.Key("stackAlternate");
    writer.Bool(pvalue.stackAlternate);
    writer.Key("tips");
    writer.Bool(pvalue.tips);
    writer.Key("doubleLine");
    writer.Bool(pvalue.doubleLine);
    writer.Key("rzOffset");
    writer.Double(pvalue.rzOffset);
    writer.Key("baseHeight");
    writer.Int(pvalue.baseHeight);

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StationInitConfigParse::createObject()
{
    return std::make_shared<Property<InitConfig>>("", "");
}

void StationInitConfigParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<InitConfig>> pro_l = std::static_pointer_cast<Property<InitConfig>>(left);
    std::shared_ptr<Property<InitConfig>> pro_r = std::static_pointer_cast<Property<InitConfig>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StationInitConfigParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<InitConfig>(L, type);
    return 1;
}

PropertyBase::Ptr StationInitConfigParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<InitConfig>(L, index);
}

std::shared_ptr<PropertyBase> StationProjectParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<StationProject> > pro =
            std::make_shared<Property<StationProject> >(name, domDescription(e), std::make_shared<StationProject>());
    parseMetaAndUUID(pro, e);

    StationProject p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.projectName = domString(value, "project", p.projectName);
        p.language = domString(value, "language", p.language);
    }

    pro->setValue(p);
    return pro;
}

void StationProjectParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<StationProject> > p = std::static_pointer_cast<Property<StationProject> >(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    StationProject pvalue = p->getValue();

    writer.Key("project");
    writer.String(pvalue.projectName.c_str());
    writer.Key("language");
    writer.String(pvalue.language.c_str());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> StationProjectParse::createObject()
{
    return std::make_shared<Property<StationProject>>("", "");
}

void StationProjectParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<StationProject>> pro_l = std::static_pointer_cast<Property<StationProject>>(left);
    std::shared_ptr<Property<StationProject>> pro_r = std::static_pointer_cast<Property<StationProject>>(right);
    pro_l->setValue(pro_r->getValue());
}

int StationProjectParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<StationProject>(L, type);
    return 1;
}

PropertyBase::Ptr StationProjectParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<StationProject>(L, index);
}

std::shared_ptr<PropertyBase> RobotInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<RobotInfo>> pro =
            std::make_shared<Property<RobotInfo>>(name, domDescription(e), std::make_shared<RobotInfo>());
    parseMetaAndUUID(pro, e);

    RobotInfo p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.vMoveJ = domInt(value, "vMoveJ", p.vMoveJ);
        p.aMoveJ = domInt(value, "aMoveJ", p.aMoveJ);
        p.vMoveL = domInt(value, "vMoveL", p.vMoveL);
        p.aMoveL = domInt(value, "aMoveL", p.aMoveL);
        p.rad    = domInt(value, "rad", p.rad);
        p.minRad = domInt(value, "minRad", p.minRad);
        p.maxRad = domInt(value, "maxRad", p.maxRad);
        p.maxHeight = domInt(value, "maxHeight", p.maxHeight);
    }

    pro->setValue(p);
    return pro;
}

void RobotInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<RobotInfo>> p = std::static_pointer_cast<Property<RobotInfo>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    RobotInfo pvalue = p->getValue();

    writer.Key("vMoveJ");
    writer.Int(pvalue.vMoveJ);
    writer.Key("aMoveJ");
    writer.Int(pvalue.aMoveJ);
    writer.Key("vMoveL");
    writer.Int(pvalue.vMoveL);
    writer.Key("aMoveL");
    writer.Int(pvalue.aMoveL);
    writer.Key("rad");
    writer.Int(pvalue.rad);
    writer.Key("minRad");
    writer.Int(pvalue.minRad);
    writer.Key("maxRad");
    writer.Int(pvalue.maxRad);
    writer.Key("maxHeight");
    writer.Int(pvalue.maxHeight);

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> RobotInfoTypeParse::createObject()
{
    return std::make_shared<Property<RobotInfo>>("", "");
}

void RobotInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<RobotInfo>> pro_l = std::static_pointer_cast<Property<RobotInfo>>(left);
    std::shared_ptr<Property<RobotInfo>> pro_r = std::static_pointer_cast<Property<RobotInfo>>(right);
    pro_l->setValue(pro_r->getValue());
}

int RobotInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<RobotInfo>(L, type);
    return 1;
}

PropertyBase::Ptr RobotInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<RobotInfo>(L, index);
}

std::shared_ptr<PropertyBase> LiftingColumnInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<EAxisConfig>> pro =
            std::make_shared<Property<EAxisConfig>>(name, domDescription(e), std::make_shared<EAxisConfig>());
    parseMetaAndUUID(pro, e);

    EAxisConfig p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.eaxisName = domString(value, "columnName", p.eaxisName);                // 外部轴名称
        p.eaxisSchemeName = domString(value, "columnSchemeName", p.eaxisSchemeName);    // 外部轴方案名称
        p.eaxisMaxHeight  = domInt(value, "columnMaxHeight", p.eaxisMaxHeight);        // 外部轴最大高度
        p.eaxisMinHeight  = domInt(value, "columnMinHeight", p.eaxisMinHeight);        // 外部轴最小高度
        p.eaxisSpeed      = domInt(value, "columnSpeed", p.eaxisSpeed);            // 外部轴速度
        p.eaxisAcc        = domInt(value, "columnAcc", 100);        // 外部轴加速度
    }

    pro->setValue(p);
    return pro;
}

void LiftingColumnInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<EAxisConfig>> p = std::static_pointer_cast<Property<EAxisConfig>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    EAxisConfig pvalue = p->getValue();

    writer.Key("columnName");
    writer.String(pvalue.eaxisName.c_str());
    writer.Key("columnSchemeName");
    writer.String(pvalue.eaxisSchemeName.c_str());
    writer.Key("columnMaxHeight");
    writer.Int(pvalue.eaxisMaxHeight);
    writer.Key("columnMinHeight");
    writer.Int(pvalue.eaxisMinHeight);
    writer.Key("columnSpeed");
    writer.Int(pvalue.eaxisSpeed);
    writer.Key("columnAcc");
    writer.Int(pvalue.eaxisAcc);

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> LiftingColumnInfoTypeParse::createObject()
{
    return std::make_shared<Property<EAxisConfig>>("", "");
}

void LiftingColumnInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<EAxisConfig>> pro_l = std::static_pointer_cast<Property<EAxisConfig>>(left);
    std::shared_ptr<Property<EAxisConfig>> pro_r = std::static_pointer_cast<Property<EAxisConfig>>(right);
    pro_l->setValue(pro_r->getValue());
}

int LiftingColumnInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<EAxisConfig>(L, type);
    return 1;
}

PropertyBase::Ptr LiftingColumnInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<EAxisConfig>(L, index);
}

std::shared_ptr<PropertyBase> SafetySensorInfoTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<LaserConfig>> pro =
            std::make_shared<Property<LaserConfig>>(name, domDescription(e), std::make_shared<LaserConfig>());
    parseMetaAndUUID(pro, e);

    LaserConfig p;
    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.num = domInt(value, "num", 0);                                // 激光传感器数量
        if(value.HasMember("inSafety") && value["inSafety"].IsArray())
        {
            for (rapidjson::SizeType i = 0; i < value["inSafety"].Size(); i++) {
                if(value["inSafety"][i].IsInt())
                    p.inSafety.push_back(value["inSafety"][i].GetInt());      // 输入IO
            }
        }
        if(value.HasMember("outEnable") && value["outEnable"].IsArray())
        {
            for (rapidjson::SizeType i = 0; i < value["outEnable"].Size(); i++) {
                if(value["outEnable"][i].IsInt())
                    p.outEnable.push_back(value["outEnable"][i].GetInt());    // 输出IO
            }
        }
    }

    pro->setValue(p);
    return pro;
}

void SafetySensorInfoTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<LaserConfig>> p = std::static_pointer_cast<Property<LaserConfig>>(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    LaserConfig pvalue = p->getValue();

    writer.Key("num");
    writer.Int(pvalue.num);
    writer.Key("inSafety");
    writer.StartArray();
    for(int i = 0;  i < pvalue.inSafety.size(); i ++) {
        writer.Int(pvalue.inSafety[i]);
    }
    writer.EndArray();

    writer.Key("outEnable");
    writer.StartArray();
    for(int i = 0;  i < pvalue.outEnable.size(); i ++) {
        writer.Int(pvalue.outEnable[i]);
    }
    writer.EndArray();

    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> SafetySensorInfoTypeParse::createObject()
{
    return std::make_shared<Property<LaserConfig>>("", "");
}

void SafetySensorInfoTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<LaserConfig>> pro_l = std::static_pointer_cast<Property<LaserConfig>>(left);
    std::shared_ptr<Property<LaserConfig>> pro_r = std::static_pointer_cast<Property<LaserConfig>>(right);
    pro_l->setValue(pro_r->getValue());
}

int SafetySensorInfoTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<LaserConfig>(L, type);
    return 1;
}

PropertyBase::Ptr SafetySensorInfoTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<LaserConfig>(L, index);
}

std::shared_ptr<PropertyBase> ProjectSettingTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<ProjectSetting> > pro =
            std::make_shared<Property<ProjectSetting> >(name, domDescription(e), std::make_shared<ProjectSetting>());
    parseMetaAndUUID(pro, e);
    ProjectSetting p;

    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.creationTime = domInt(value, "created", 0);
        p.modifiedTime = domInt(value, "modify", 0);
        p.description = domString(value, "description", "");
    }

    pro->setValue(p);
    return pro;
}

void ProjectSettingTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<ProjectSetting> > p = std::static_pointer_cast<Property<ProjectSetting> >(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    ProjectSetting pvalue = p->getValue();

    writer.Key("created");
    writer.Int(pvalue.creationTime);
    writer.Key("modify");
    writer.Int(pvalue.modifiedTime);
    writer.Key("description");
    writer.String(pvalue.description.c_str());
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> ProjectSettingTypeParse::createObject()
{
    return std::make_shared<Property<ProjectSetting> >("", "");
}

void ProjectSettingTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<ProjectSetting> > pro_l = std::static_pointer_cast<Property<ProjectSetting> >(left);
    std::shared_ptr<Property<ProjectSetting> > pro_r = std::static_pointer_cast<Property<ProjectSetting> >(right);
    pro_l->setValue(pro_r->getValue());
}

int ProjectSettingTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<ProjectSetting>(L, type);
    return 1;
}

PropertyBase::Ptr ProjectSettingTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<ProjectSetting>(L, index);
}


std::shared_ptr<PropertyBase> SystemSettingTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<SystemSetting> > pro =
            std::make_shared<Property<SystemSetting> >(name, domDescription(e), std::make_shared<SystemSetting>());
    parseMetaAndUUID(pro, e);
    SystemSetting p;

    if(e.HasMember("value") && e["value"].IsObject())
    {
        const auto& value = e["value"];
        p.currentProject = domString(value, "currentProject", p.currentProject);
        p.remoteControl = domBool(value, "remoteControl", p.remoteControl);
    }

    pro->setValue(p);
    return pro;
}

void SystemSettingTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<SystemSetting> > p = std::static_pointer_cast<Property<SystemSetting> >(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    SystemSetting pvalue = p->getValue();

    writer.Key("currentProject");
    writer.String(pvalue.currentProject.c_str());
    writer.Key("remoteControl");
    writer.Bool(pvalue.remoteControl);
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> SystemSettingTypeParse::createObject()
{
    return std::make_shared<Property<SystemSetting> >("", "");
}

void SystemSettingTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<SystemSetting> > pro_l = std::static_pointer_cast<Property<SystemSetting> >(left);
    std::shared_ptr<Property<SystemSetting> > pro_r = std::static_pointer_cast<Property<SystemSetting> >(right);
    pro_l->setValue(pro_r->getValue());
}

int SystemSettingTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<SystemSetting>(L, type);
    return 1;
}

PropertyBase::Ptr SystemSettingTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<SystemSetting>(L, index);
}

std::shared_ptr<PropertyBase> ProjectListTypeParse::propertyFromDom(const string &name, const rapidjson::GenericValue<rapidjson::UTF8<> > &e)
{
    std::shared_ptr<Property<std::vector<ProjectSetting> > > pro =
            std::make_shared<Property<std::vector<ProjectSetting> > >(name, domDescription(e), std::make_shared<std::vector<ProjectSetting> >());
    parseMetaAndUUID(pro, e);
    std::vector<ProjectSetting> p;

    if(e.HasMember("value") && e["value"].IsObject() && e["value"].HasMember("projectList") && e["value"]["projectList"].IsArray())
    {
        for (rapidjson::SizeType i = 0; i < e["value"]["projectList"].Size(); i++)
        {
            if(!e["value"]["projectList"][i].IsObject())
                continue;
            const auto& item = e["value"]["projectList"][i];
            ProjectSetting project;
            project.name = domString(item, "name", "");
            project.creationTime = domInt(item, "created", 0);
            project.modifiedTime = domInt(item, "modify", 0);
            project.description = domString(item, "description", "");
            p.push_back(project);
        }

    }

    pro->setValue(p);
    return pro;
}

void ProjectListTypeParse::propertyToDom(std::shared_ptr<PropertyBase> pro, rapidjson::Writer<StringBuffer> &writer, const bool &by_object, const bool &by_value)
{
    std::shared_ptr<Property<std::vector<ProjectSetting> > > p = std::static_pointer_cast<Property<std::vector<ProjectSetting> > >(pro);
    propertyToHead(p, writer, by_object);
    writer.Key("value");
    writer.StartObject();
    std::vector<ProjectSetting> pvalue = p->getValue();

    writer.Key("projectList");
    writer.StartArray();
    for (uint i = 0; i < pvalue.size(); i++)
    {
        writer.StartObject();
        writer.Key("name");
        writer.String(pvalue[i].name.c_str());
        writer.Key("created");
        writer.Int(pvalue[i].creationTime);
        writer.Key("modify");
        writer.Int(pvalue[i].modifiedTime);
        writer.Key("description");
        writer.String(pvalue[i].description.c_str());
        writer.EndObject();
    }

    writer.EndArray();
    writer.EndObject();
    handleMetaTable(pro, writer);
    writer.EndObject();
}

std::shared_ptr<PropertyBase> ProjectListTypeParse::createObject()
{
    return std::make_shared<Property<std::vector<ProjectSetting> > >("", "");
}

void ProjectListTypeParse::moveValue(std::shared_ptr<PropertyBase> left, std::shared_ptr<PropertyBase> right)
{
    std::shared_ptr<Property<std::vector<ProjectSetting> > > pro_l = std::static_pointer_cast<Property<std::vector<ProjectSetting> > >(left);
    std::shared_ptr<Property<std::vector<ProjectSetting> > > pro_r = std::static_pointer_cast<Property<std::vector<ProjectSetting> > >(right);
    pro_l->setValue(pro_r->getValue());
}

int ProjectListTypeParse::toLuaMemory(void *state, PropertyBase::Ptr type)
{
    lua_State *L = (lua_State *)state;
    moveUserData<std::vector<ProjectSetting> >(L, type);
    return 1;
}

PropertyBase::Ptr ProjectListTypeParse::fromLuaMemory(void *state, int index)
{
    lua_State *L = (lua_State *)state;
    return fromLuaUserData<std::vector<ProjectSetting> >(L, index);
}

} // namespace sapp
