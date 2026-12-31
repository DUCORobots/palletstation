import { defineStore } from "pinia";
import * as StationConfigAPI from '@/comm/module/station'

interface LiftConfig {
  // 连接状态
  connectStatus: boolean;
  // 升降柱最小高度
  minHeight: number;
  // 升降柱最大高度
  maxHeight: number;
  // 是否启用
  enable: boolean;
}

interface StationConfig {
  // 是否使用升降柱
  isUsedEaxis: boolean;
  // 当前工程
  project: string;
  // 升降柱配置
  lift: LiftConfig;

  // 工站配置列表
  stationList: string[];
  // 是否是用户自定义
  isCustomStation: boolean[];

  stationParams: {
    //当前使用语言
    language: string;
    //当前工站名称
    currentStation: string;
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
}

export const useStationStore = defineStore('station', {
  state: (): StationConfig => ({
    isUsedEaxis: true,
    project: '',
    lift: {
      connectStatus: false,
      minHeight: 15,
      maxHeight: 650,
      enable: true,
    },

    stationList: [],
    isCustomStation: [],

    stationParams: {
      language: "zh",
      
      currentStation: "",
      liftingColumn: 1,
      clearPalletSignal: 0,
      safetySensor: 1,                
      rzOffset: 0,
  
      speedOpt: false,                    
      doubleLine: false,                  
      stackAlternate: true,              
      tips: false, 
  
      gripper: 0, 
      tcpOffset: [],                         
      payLoad: [],                           
  
      inputSignal: [],      
      outputSignal: [],   
      
      autoCalGripperPart: false,
      xRange: [],                     
      yRange: [],
    },

  }),
  actions: {
    useLift(en) {
      this.isUsedEaxis = en
    },
    setLiftConfig(data) {
      this.lift = { ...this.$state.lift, ...data }
    },
    setConfig(config) {
      this.project = config.project
    },
    updateStationList() {
      return StationConfigAPI.GetStationConfigList()
      .then(res => {
        this.stationList = res.property_out.value.name.value
        this.isCustomStation = res.property_out.value.custom.value
      })
    },
    //更新工站配置信息
    updateStationConfig() {
      return StationConfigAPI.GetStationConfig()
      .then(res => {
        const result = res.property_out.value
        for(const key in result){
          this.stationParams[key] = result[key].value
        }
      })
    },
    //添加工站配置
    addStationConfig(name: string) {
      return StationConfigAPI.AddStationConfig(name)
      .then(() => {
        this.updateStationList()
      })
    },
    //删除工站配置
    deleteStationConfig(name: string) {
      const index = this.stationList.findIndex(x => x === name)
      return StationConfigAPI.DeleteStationConfig(name)
      .then(() => {
        this.stationList.splice(index, 1)
        this.isCustomStation.splice(index, 1)
      })
    },
    //工站配置重命名
    renameStationConfig(name: string, newName: string) {
      const index = this.stationList.findIndex(x => x === name)
      return StationConfigAPI.RenameStationConfig(name, newName)
      .then(() => {
        this.stationList[index] = newName
        this.stationParams.currentStation = newName
      })
    },

  }
})