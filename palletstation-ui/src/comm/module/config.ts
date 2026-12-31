import {
    BoolListType,
    BoolType,
    BoxInfoListType,
    DoubleListType,
    DoubleType,
    IntListType,
    IntType,
    Pose3DType,
    PropertyList,
    PropertyMap,
    StringListType,
    StringType
} from "@/comm/property";

import {callTask} from "@/comm/module/task";

/**
 * @deprecated
 *  设置工站型号
 * @param type 
 * @returns 
 */
export function SetStationType(type:string){
    const params = {
        type:new StringType(type)
    }
    return callTask('SetStationType',params)
}

/**
 * @deprecated
 *  设置机器人型号
 * @param type 
 * @returns 
 */
export function SetRobotType(type:string) {
    const params = {
        type:new StringType(type)
    }
    return callTask('SetRobotType',params)
}

/**
 * @deprecated
 *  设置吸盘型号
 * @param type 
 * @returns 
 */
export function SetSuckerType(type:string) {
    const params = {
        type:new StringType(type)
    }
    return callTask('SetSuckerType',params)
}


export function SaveCurrentStart() {
    return callTask<{tcpPose:Pose3DType,jointPose:Pose3DType}>('SaveCurrentStart')
}

/**
 * 移动到初始位置 
 */
export function MoveToStart(){
    return callTask('MoveToStart')
}

/**
 * 设置工站速度 
 */
export function SetStationSpeed(speed:number){
    return callTask('SetStationSpeed',{speed:new IntType(speed)})
}

/**
 * 记录取料等待点
 * @param type 1 左取料   2 右取料 
 * @returns 
 */
export function SaveCurrentWaitPick(type: number){
    return callTask('SaveCurrentWaitPick', { type: new IntType(type) })
}

/**
 * 记录取料点
 * @param type 1 左取料   2 右取料 
 */
export function SaveCurrentPick(type: number){
    return callTask('SaveCurrentPick', { type: new IntType(type) })
}

/**
 * 移动到取料点
 * @param type 1 左取料   2 右取料
 */
export function MoveToPick(type: number){
    return callTask('MoveToPick', { type: new IntType(type) })
}

/**
 * 移动到取料等待点
 * @param type 1 左取料   2 右取料 
 */
export function MoveToWaitPick(type: number){
    return callTask('MoveToWaitPick', { type: new IntType(type) })
}

/**
 * 设置左/右取料抬升高度
 * @param heightLeft 左取料抬升高度（mm）
 * @param heightRight 右取料抬升高度（mm）
 * @returns 
 */
export function SetPickHeight(heightLeft:number, heightRight:number) {
    const params = {
        heightLeft: new IntType(heightLeft),
        heightRight: new IntType(heightRight) || 0
    }
    return callTask('SetPickHeight',params)
}

/**
 * 设置取料最大真空等待时间和真空释放延时
 * @param waitTime 最大真空等待时间 （ms）
 * @param delayTime 真空释放延时 （ms）
 * @returns 
 */
export function SetWaitTime(waitTime:number, delayTime:number) {
    const params = {
        pickWaitTime: new IntType(waitTime),
        releaseDelayTime: new IntType(delayTime)
    }
    return callTask('SetWaitTime', params)
}

/**
 * 设置自动升降高度
 * @param height 高度（mm）
 * @returns 
 */
 export function SetAutoLiftHeight(height:number) {
    return callTask('SetAutoLiftHeight',{ height:new IntType(height) })
}

export function SetScaleOutRatio(ratio:number) {
    return callTask('SetScaleOutRatio', {ratio: new IntType(ratio)})
}

/**
 * 设置吸盘使能信息
 * @param enabled 
 * @returns 
 */
export function SetSuckerEnabled(enabled) {
    return callTask('SetSuckerEnabled', { enabled: new BoolListType(enabled) })
}

/**
 * 获取吸盘使能信息
 * @returns 
 */
export function GetSuckerEnabled() {
    return callTask('GetSuckerEnabled')
}

/**
 * 取料
 */
export function ManualPick(){
    return callTask('ManualPick')
}

/**
 * 放料
 */
export function ManualPut(){
    return callTask('ManualPut')
}

/**
 * 设置箱体L1方向长度
 * @param type 类型  1：left  2：right
 * @param value 长度（mm）
 * @returns
 */
export function SetBoxL1(type: number, value:number) {
    const o = {
        type: new IntType(type),
        value: new IntType(value),
    }
    return callTask('SetBoxL1',o)
}

/**
 * 设置箱体L2方向长度
 * @param type 类型  1：left  2：right
 * @param value 长度（mm）
 * @returns
 */
export function SetBoxL2(type: number, value:number) {
    const o = {
        type: new IntType(type),
        value: new IntType(value),
    }
    return callTask('SetBoxL2',o)
}

/**
 * 设置箱体高度
 * @param type 类型  1：left  2：right
 * @param value 高度（mm）
 * @returns
 */
export function SetBoxH(type: number, value:number) {
    const o = {
        type: new IntType(type),
        value: new IntType(value),
    }
    return callTask('SetBoxH',o)
}

/**
 * 设置箱体质量
 * @param type 类型  1：left  2：right
 * @param value 质量（kg）
 * @returns
 */
export function SetBoxW(type: number, value:number) {
    const o = {
        type: new IntType(type),
        value: new DoubleType(value),
    }
    return callTask('SetBoxW',o)
}
export interface BoxParams {
    //双线产品规格
    isSameProduct: BoolType;
    //左箱体 参数
    left: PropertyMap<{
        l1: number;
        l2: number;
        h: number;
        w: number;
        tag: boolean;
        dir: number;
    }>;
    //右箱体 参数
    right: PropertyMap<{
        l1: number;
        l2: number;
        h: number;
        w: number;
        tag: boolean;
        dir: number;
    }>;
}
/**
 * 获取箱体信息
 */
 export function GetBoxConfig() {
    return callTask<BoxParams>('GetBoxConfig')
}

/**
 * 设置双线产品是否相同
 * @param value   true：相同   false：不同
 * @returns 
 */
 export function SetProductType(value: boolean){
    return callTask('SetProductType', { value: new BoolType(value) })
}

/**
 * 设置标签方向是否启用
 * @param type  类型  1：left  2：right
 * @param value true：启用   false：不启用
 * @returns
 */
 export function SetTagEnable(type: number, value:boolean) {
    const o = {
        type: new IntType(type),
        value: new BoolType(value),
    }
    return callTask('SetTagEnable',o)
}
/**
 * 设置箱体正面方向
 * @param type 类型  1：left  2：right
 * @param value 1 TCPX+  2 TCPX-  3 TCPY+  4 TCPY-  (逆时针切换)
 * @returns
 */
export function SetBoxDirection(type: number, value:number) {
    const o = {
        type: new IntType(type),
        value: new IntType(value),
    }
    return callTask('SetBoxDirection',o)
}
export interface PalletParams {
    // d1长度
    d1value:IntType
    // d2长度
    d2value:IntType
    // A垛上边距
    pallectAUpDis:IntType
    // A垛下边距
    pallectADownDis:IntType
    // A垛左边距
    pallectALeftDis:IntType
    // A垛右边距
    pallectARightDis:IntType
    // B垛上边距
    pallectBUpDis:IntType
    // B垛下边距
    pallectBDownDis:IntType
    // B垛左边距
    pallectBLeftDis:IntType
    // B垛右边距
    pallectBRightDis:IntType
    // 层间公差
    layerTolerance:IntType
    // 层数
    layerNumber:IntType
    //每层垛型的配置(1:A垛，2:B垛)
    //例如: {1,2,1} 表示第1层A垛,第2层B垛,第3层A垛
    layerTypes:IntListType
    // A垛型箱子信息
    boxListA: BoxInfoListType
    // B垛型箱子信息
    boxListB: BoxInfoListType
    // A垛型间隙
    gapA: IntType
    // B垛型间隙
    gapB: IntType
    // 起始垛型
    beginStack: IntType
}

/**
 * 切换模式
 * @param password 密码
 * @param model 1： config模式  2： 运行模式
 * @returns 
 */
export function SwitchModel(password:string,model:number) {
    const params = {
        password:new StringType(password),
        model:new IntType(model)
    }
    return callTask('SwitchModel', params)
}

/**
 * 获取垛型配置信息
 * @returns 
 */
export function GetPallectConfig(palletType: 'left' | 'right' = 'left'){
    return callTask<{params:PropertyMap<PalletParams>}>('GetPallectConfig', {palletType: new StringType(palletType)})
}

/**
 * 设置垛型配置
 */
export function SetPallectConfig(config:PalletParams, palletType: 'left' | 'right' = 'left' ) {

    return callTask('SetPallectConfig', {params:new PropertyMap(config), palletType: new StringType(palletType)})
}

/**
 * 获取左右垛启用情况
 */
export function GetCurrentStackConfig(){
    return callTask<{leftEnable:BoolType;rightEnable:BoolType}>('GetCurrentStackConfig')
}

/**
 * 设置左右垛启用
 * @param enable true 启用  false 禁用
 * @param type 1 左垛 2右垛
 * @returns 
 */
export function SetStackEnable(enable:boolean,type:number) {
    return callTask('SetStackEnable',{enable:new BoolType(enable),type:new IntType(type)})
}

interface PalletSize {
    //X边
    xLen: number;
    //Y边
    yLen: number;
}
/**
 * 选择托盘大小
 * @param type     1 左托盘   2 右托盘
 * @param index   选项索引，0：1.2    1：1.1    2：1.0   3：自定义
 * @param params 
 * @returns 
 */
 export function SelectPalletSize(type: number, index: number, params: PalletSize) {
    const o = {
        type: new IntType(type),
        index: new IntType(index),
        xLen: new IntType(params.xLen),
        yLen: new IntType(params.yLen)
    }
    return callTask('SelectPalletSize', o)
}

interface PalletConfigRes {
    //左托盘 
    leftIndex?: IntType;  //尺寸选项索引
    leftXLen: IntType;   //X边
    leftYLen: IntType;   //Y边
    //右托盘
    rightIndex?: IntType;  //尺寸选项索引
    rightXLen: IntType;   //X边
    rightYLen: IntType;   //Y边
}
/**
 * 获取当前托盘配置信息
 */
 export function GetPalletSize() {
    return callTask<PalletConfigRes>('GetPalletSize')
}

/**
 * 获取自定义托盘配置信息
 */
 export function GetCustomPalletSize() {
    return callTask<PalletConfigRes>('GetCustomPalletSize')
}

interface LiftConfig {
    // 连接状态
    connectStatus: BoolType;
    // 最小高度
    minHeight: IntType;
    // 最大高度
    maxHeight: IntType;
    // 当前高度
    currentHeight: IntType;
    // 是否启用
    enable: BoolType;
}
/**
 * 获取升降柱配置信息
 * @returns 
 */
export function GetLiftingConfig(){
    return callTask<LiftConfig>('GetLiftingConfig',{})
}

/**
 * 设置过渡点位
 * @param type 1 左垛   2 右垛  3 左取料  4 右取料
 * @param index 点位序号 1-3
 * @returns 笛卡尔及关节坐标下的位姿
 */
export function SaveCurrentOverPoint(type: number, index: number){
    const o = {
        type: new IntType(type),
        index: new IntType(index)
    }
    return callTask<{tcpPose:Pose3DType;jointPose:Pose3DType}>('SaveCurrentOverPoint', o)
}

/**
 * 移动到过渡点位
 * @param type 1 左垛   2 右垛  3 左取料  4 右取料
 * @param index 点位序号 1-3
 */
export function MoveToOverPoint(type:  number, index: number){
    const o = {
        type: new IntType(type),
        index: new IntType(index)
    }
    return callTask('MoveToOverPoint', o)
}

/**
 * 点动升降柱
 * @param moveHeight 
 * @param moveDirection 1 向上 2 向下
 * @returns 
 */
export function ManualMoveLifting(moveHeight:number,moveDirection:number) {
    return callTask('ManualMoveLifting',{moveHeight:new IntType(moveHeight),moveDirection:new IntType(moveDirection)})
}

/**
 * 移动升降柱到位置
 * @param pos 位置 mm
 * @returns 
 */
export function MoveEaxisToPose(pos) {
    return callTask('MoveEaxisToPose', { pose: new DoubleListType([pos, 0, 0]) })
}

/**
 * @deprecated
 */
export function SetLiftingLinkage(enable:boolean) {
    return callTask('SetLiftingLinkage',{enable:BoolType})
}

/**
 * @deprecated
 */
export function GetSafeConfig(){
    return callTask<{safeType:StringType}>('GetSafeConfig')
}

/**
 * 可达性检查
 * @returns result: 检查结果   left: 左垛不可达层序列   right：右垛不可达层序列
 */
export function ReachabilityDetect(){
    return callTask<{result:BoolType, left:StringListType, right: StringListType}>('ReachabilityDetect',{})
}

/**
 * 
 * @param layer 不可达层名称
 * @returns 箱子信息
 */
export function ReachabilityViewData(pallet:string, layer: number){
    return callTask<{boxList: BoxInfoListType}>('ReachabilityViewData',{pallet:new StringType(pallet), layer:new IntType(layer)})
}

/**
 * 清空系统配置
 */
export function ResetSystemConfig(){
    return callTask('ResetSystemConfig')
}

/**
 * 重置密码
 * @param newPassword 密码
 */
export function ResetPassword(newPassword:string){
    return callTask('ResetPassword',{newPassword:new StringType(newPassword)})
}

/**
 * 初始化
 */
export function InitPallectSystem(){
    return callTask('InitPallectSystem')
}

/**
 * 手动清垛
 * @param type 1 左垛   2 右垛
 * @returns 
 */
export function ManualClearPallect(type:number) {
    return callTask('ManualClearPallect',{type:new IntType(type)})
}

/**
 * 重置计数
 * @param type 1 左垛   2 右垛
 * @returns 
 */
export function ResetPallectCount(type: number){
    return callTask('ResetPallectCount', { type: new IntType(type) })
}

/**
 * 开始码垛
 * @param type 1 左垛   2 右垛
 * @returns 
 */
export function StartPallectSystem(type:number) {
    return callTask('StartPallectSystem',{type:new IntType(type)})
}

/**
 * 停止码垛
 */
export function StopPallect(){
    return callTask('StopPallect')
}

/**
 * 暂停码垛
 */
export function PausePallect(){
    return callTask('PausePallect')
}

/**
 * 继续码垛
 */
export function ContinuePallect(type:number) {
    return callTask('ContinuePallect',{type:new IntType(type)})
}

/**
 * 获取错误日志
 */
export function ViewErrorInfos() {
    return callTask<{errorInfos:StringListType}>('ViewErrorInfos')
}

/**
 * 机器人重上电
 */
export function RestRobot(){
    return callTask('RestRobot')
}

/**
 * 整站复位
 */
export function ResetStation(){
    return callTask('ResetStation')
}

/**
 * 复位完成
 */
export function FinishReset(){
    return callTask('FinishReset')
}

/**
 * 关机
 */
export function Shutdown() {
    return callTask('Shutdown')
}

/**
 * 退出复位状态
 */
export function ExitRestore() {
    return callTask('ExitRestore')
}

interface WayPointParams {
    // 启用
    enable: boolean;
    // 升降联动
    followLift: boolean;
    // 姿态联动
    // followRPY: boolean;
}
/**
 * 设置过渡点信息
 * @param type 1 左垛   2 右垛  3 左取料  4 右取料
 * @param index 点位序号 1-3
 * @param params 
 * @returns 
 */
export function SetWayPoint(type: number, index: number, params: WayPointParams) {
    const o = {
        type: new IntType(type),
        index: new IntType(index),
        enable: new BoolType(params.enable),
        followLift: new BoolType(params.followLift) || false,
        // followRPY: new BoolType(params.followRPY)
    }
    return callTask('SetWayPoint', o)
}

interface WaypointRes {
    //取料过渡点
    pickWayPointConfig: PropertyMap<{
        leftWayPoint: any;
        rightWayPoint: any;
    }>;
    //码垛过渡点
    wayPointConfig:  PropertyMap<{
        leftWayPoint: any;
        rightWayPoint: any;
    }>;
}
/**
 * 获取过渡点信息
 */
export function GetWayPoint() {
    return callTask<WaypointRes>('GetWayPoint')
}

interface PickWaypointRes {
    //左取料等待点
    leftTCP: DoubleListType;
    leftJoints: DoubleListType;
    //右取料等待点
    rightTCP: DoubleListType;
    rightJoints: DoubleListType;
}
/**
 * 获取取料等待点信息
 */
 export function GetPickWaitPoints() {
    return callTask<PickWaypointRes>('GetPickWaitPoints')
}

/**
 * 获取取料点信息
 */
 export function GetPickPoints() {
    return callTask<PickWaypointRes>('GetPickPoints')
}

interface PalletCoordConfig {
    // 左垛工件坐标系偏移 mm °
    leftOffset: number[];
    // 右垛工件坐标系偏移 mm °
    rightOffset: number[];
}

/**
 * 左/右垛坐标系偏置
 * @param params 
 */
export function SetConfig(params: PalletCoordConfig) {
    const o = {
        leftOffset: new Pose3DType(params.leftOffset),
        rightOffset: new Pose3DType(params.rightOffset),
    }
    return callTask('SetConfig', o)
}

/**
 * 获取后台参数信息
 */
export function GetConfig() {
    return callTask('GetConfig')
}

interface AutoStackParams {
    // 垛型种类
    type: number;
    // 对齐模式
    alignment: number;
    // 正面方向
    positive: number;
    // 最大高度 0： 自动  1：自定义
    maxHeight: {mode: number, height: number};
    // d1长度
    d1: number;
    // d2长度
    d2: number;
    // A垛边距
    palletA: number[];
    // B垛边距
    palletB: number[];
    isSameStack: number;
    isAlign: number;
    autoGap: number;
    palletType?: string;
}

/**
 * 生成自动排版的垛型
 * @param params 
 * @returns 
 */
export function autoStack(params: AutoStackParams) {
    const o = {
        pallet_type: new StringType(params.palletType),
        pack_type: new IntType(params.type),
        alignment: new IntType(params.alignment),
        positive_direction: new IntType(params.positive),
        max_height: new PropertyMap({
            mode: new IntType(params.maxHeight.mode),
            height: new IntType(params.maxHeight.height)
        }),
        is_same_stack: new IntType(params.isSameStack),
        is_align: new IntType(params.isAlign),
        auto_gap: new IntType(params.autoGap),
        d1: new IntType(params.d1),
        d2: new IntType(params.d2),
        pallet_A: new PropertyMap({
            top: new IntType(params.palletA[0]),
            down: new IntType(params.palletA[2]),
            right: new IntType(params.palletA[3]),
            left: new IntType(params.palletA[1]),
        }),
        pallet_B: new PropertyMap({
            top: new IntType(params.palletB[0]),
            down: new IntType(params.palletB[2]),
            right: new IntType(params.palletB[3]),
            left: new IntType(params.palletB[1]),
        })
    }
    // console.log(o)
    return callTask('AutoStack', o)
}

/**
 * 获取垛型配置信息
 * @returns 
 */
export function GetAutoStrackConfig(){
    return callTask('GetAutoStrackConfig')
}

interface InitConfigRes {
    initConfig: PropertyMap<{
        // 工站型号
        station: string;
        // 吸盘型号
        gripper: string;
        // 机器人型号
        robot: string;
        // 版本信息
        version: string;
        // 升降柱型号
        liftingColumn: string;
        // 安全传感器
        safetySensor: string;
    }>
}

/**
 * 获取初始化配置
 * @returns 
 */
export function GetInitConfig() {
    return callTask<InitConfigRes>('GetInitConfig')
}

interface ConfigParams {
    // 工站型号
    station: string;
    // 吸盘型号
    gripper: string;
    // 机器人型号
    robot: string;
    // 升降柱型号
    lift: string;
    // 安全传感器
    safety: string;
}

/**
 * 设置初始化配置
 * @param config 
 */
export function SetInitConfig(config: ConfigParams) {
    const o = {
        gripper: new StringType(config.gripper),
        station: new StringType(config.station),
        robot: new StringType(config.robot),
        liftingColumn: new StringType(config.lift),
        safetySensor: new StringType(config.safety)
    }
    return callTask('SetInitConfig', o)
}

/**
 * 是否启用升降柱
 * @param enable 启用
 */
export function UseLiftingColumn(enable: boolean) {
    const o = {
        use: new BoolType(enable)
    }
    return callTask('UseLiftingColumn', o)
}

/**
 * 设置系统语言
 * @param lang 
 */
export function ChangeLanguage(lang: string) {
    const o = {
        lang: new StringType(lang)
    }
    return callTask('ChangeLanguage', o)
}
