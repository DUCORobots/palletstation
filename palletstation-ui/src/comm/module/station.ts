import { 
  BoolListType,
  BoolType, 
  StringListType,
  StringType, 
  DoubleListType,
  IntListType,
  IntType, 
  DoubleType,
  Pose3DType
} from '../property';
import { callTask } from './task';

export interface InitStationRes {
  //当前使用语言
  language: StringType;
  //当前工站名称
  currentStation: StringType;
  // 当前立柱型号索引
  liftingColumn: IntType;                 
  // 当前安全传感器索引
  safetySensor: IntType;                  
  // 当前清垛检测索引
  clearPalletSignal: IntType;
  // RZ方向修正值
  rzOffset: DoubleType;
  // 当前吸盘/手爪索引
  gripper: IntType; 
  // 速度优化
  speedOpt: BoolType;                    
  // 双线码垛
  doubleLine: BoolType;                  
  // 垛型交替
  stackAlternate: BoolType;              
  // 运行配置信息提示
  tips: BoolType; 
  // tcp偏移
  tcpOffset: DoubleListType;                          
  // 负载和质心
  payLoad: DoubleListType;                           
  // 吸盘、夹爪输入信号
  inputSignal: BoolListType;      
  // 吸盘、夹爪输出信号
  outputSignal: BoolListType;   
  // 自动计算吸盘分区
  autoCalGripperPart: BoolType;
  // 分区面积TCP的X范围
  xRange: IntListType;                     
  // 分区面积TCP的Y范围
  yRange: IntListType; 
}

/**
* 获取启动页配置
*/
export function GetStationConfig() {
  return callTask<InitStationRes>('GetStationConfig')
}

interface stationParams {
  // 当前立柱型号索引
  liftingColumn: number;                 
  // 当前清垛检测索引
  clearPalletSignal: number;
  // 当前安全传感器索引
  safetySensor: number;                  
  // RZ方向修正值
  rzOffset: number;

  // 速度优化
  speedOpt: boolean;                    
  // 双线码垛
  doubleLine: boolean;                  
  // 垛型交替
  stackAlternate: boolean;              
  // 运行配置信息提示
  tips: boolean; 

  // 当前吸盘/手爪索引
  gripper: number; 
  // tcp偏移
  tcpOffset: number[];                          
  // 负载和质心
  payLoad: number[];                           

  // 吸盘、夹爪输入信号
  inputSignal: boolean[];      
  // 吸盘、夹爪输出信号
  outputSignal: boolean[];   

  // 自动计算吸盘分区
  autoCalGripperPart: boolean;
  // 分区面积TCP的X范围
  xRange: number[];                     
  // 分区面积TCP的Y范围
  yRange: number[];
}

/**
* 设置初始化配置
* @param params 
*/
export function SetStationConfig(params: stationParams) {
  const o = {
      liftingColumn: new IntType(params.liftingColumn),
      safetySensor: new IntType(params.safetySensor),
      clearPalletSignal: new IntType(params.clearPalletSignal),
      rzOffset: new DoubleType(params.rzOffset),
      gripper: new IntType(params.gripper),
      speedOpt: new BoolType(params.speedOpt),
      doubleLine: new BoolType(params.doubleLine),
      stackAlternate: new BoolType(params.stackAlternate),
      tips: new BoolType(params.tips),
      tcpOffset: new DoubleListType(params.tcpOffset),
      payLoad: new DoubleListType(params.payLoad),
      inputSignal: new BoolListType(params.inputSignal),
      outputSignal: new BoolListType(params.outputSignal),
      autoCalGripperPart: new BoolType(params.autoCalGripperPart),
      xRange: new IntListType(params.xRange),
      yRange: new IntListType(params.yRange),
  }
  return callTask('SetStationConfig', o)
}

/**
* 新增工站配置
* @param name 工站配置名称
*/
export function AddStationConfig(name:string){
  const o = {
    name: new StringType(name)
  }
  return callTask('AddStationConfig',o)
}

/**
* 删除工站配置
* @param name 工站配置名称
*/
export function DeleteStationConfig(name:string){
  const o = {
    name: new StringType(name)
  }
  return callTask('DeleteStationConfig',o)
}

/**
* 工站配置重命名
* @param name 工站配置当前名称
* @param newName 工站配置新名称
*/
export function RenameStationConfig(name:string, newName:string){
  const o = {
    name: new StringType(name),
    newName: new StringType(newName)
  }
  return callTask('RenameStationConfig',o)
}

/**
* 切换工站配置
* @param name 工站配置名称
*/
export function SwitchStationConfig(name:string){
  const o = {
    name: new StringType(name)
  }
  return callTask('SwitchStationConfig',o)
}

interface StationListRes {
  // 工站配置列表
  name: StringListType;
  // 是否是用户自定义
  custom: BoolListType;
}
/**
* 获取工站配置列表及用户是否自定义信息
* @returns 
*/
export function GetStationConfigList(){
  return callTask<StationListRes>('GetStationConfigList')
}

/**
* 导入工站配置
* @param name 工站配置名称
* @param path 路径
*/
export function ImportStationConfig(name:string, path:string){
  const o = {
    name: new StringType(name),
    path: new StringType(path)
  }
  return callTask('ImportStationConfig',o)
}

/**
* 导出工站配置
* @param name 工站配置名称
* @param path 路径
*/
export function ExportStationConfig(name:string, path:string){
  const o = {
    name: new StringType(name),
    path: new StringType(path)
  }
  return callTask('ExportStationConfig',o)
}

interface GripperConfigRes {
  // tcp偏移
  tcpOffset: DoubleListType;                          
  // 负载和质心
  payLoad: DoubleListType;                           
  // 吸盘、夹爪输入信号
  inputSignal: BoolListType;      
  // 吸盘、夹爪输出信号
  outputSignal: BoolListType;   
  // 自动计算吸盘分区
  autoCalGripperPart: BoolType;
  // 分区面积TCP的X范围
  xRange: IntListType;                     
  // 分区面积TCP的Y范围
  yRange: IntListType;
}
/**
 * 获取手抓配置
 * @param index 手抓型号索引
 * @returns 
 */
 export function GetGripperConfig(index: number) {
  return callTask<GripperConfigRes>('GetGripperConfig',{ index: new IntType(index) })
}