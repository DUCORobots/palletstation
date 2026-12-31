import { defineStore } from "pinia";
import { StationStatus, StackState, RobotState } from "@/constants/state";

export enum Mode {
    Config = 1,
    Run
}

export enum IOStatus {
    Disable,
    Enable
}

export interface Status {
    // 系统状态
    system_status: StationStatus
    // 左垛状态
    left_status: StackState
    // 右垛状态
    right_status: StackState
    // 系统模式
    system_model: Mode
    // 机器人当前笛卡尔位姿
    robot_tcp: number[]
    // 机器人当前关节位姿
    robot_joints: number[]
    // 机器人状态
    robot_status: RobotState
    // 吸盘状态
    sucker_status: IOStatus
    //吸盘分区使能
    sucker_enable: boolean[]
    // 升降柱高度
    lifting_height: number
    // 取料信号/左取料信号
    pick_status: IOStatus
    // 右取料信号
    right_pick_status: IOStatus
    // 急停
    eStop_status: IOStatus
    // 左满垛
    leftFull_status: IOStatus
    // 右满垛
    rightFull_status: IOStatus
    // 左清垛
    leftClear_status: IOStatus
    // 右清垛
    rightClear_status: IOStatus
    leftBoard_status: IOStatus//右垛板到位信号(0/1) : Int
    rightBoard_status: IOStatus//右垛板到位信号(0/1) : Int
    safe_status: IOStatus //安全传感器连接状态(0/1) : Int
    safe_left: IOStatus// 右垛侵入信号(0/1) : Int
    safe_right: IOStatus// 右垛侵入信号(0/1) : Int
    leftCur_layer: number //左垛当前层 : Int
    leftCur_count: number// 左垛当前箱 : Int
    rightCur_layer: number //右垛当前层 : Int
    rightCur_count: number // 右垛当前箱 : Int
    leftBox_sum: number //左垛累箱数 : Int
    leftPallect_sum: number //左垛累垛数 : Int
    leftAvg_beat: number //左垛平均节拍 : Int
    leftAvg_time: number  //左垛平均耗时 : Int
    rightBox_sum: number //右垛累箱数 : Int
    rightPallect_sum: number  //右垛累垛数 : Int
    rightAvg_beat: number//右垛平均节拍 : Int
    rightAvg_time: number  //右垛平均耗时 : Int
    history_box: number //历史箱数 : Int
    history_pallect: number //历史垛数 : Int
    speed_box: number  //平均速度-箱 : Int
    speed_pallect: number//平均速度-垛 : Int
    password: string  //密码 : String
    pallect_software: string //当前软件版本 : String
    duco_core_software: string//DUCOCore软件版本 : String
    robot_mode: IOStatus //机器人模式(0表示手动， 1表示自动) : Int
    robot_speed: number //机器人全局运行速度 : Int
    robot_teachSpeed: number//机器人示教速度 : Int
    left_enable: IOStatus// 左垛启用状态
    right_enable: IOStatus//右垛启用状态
    lifting_isLinkage?: IOStatus//右垛启用状态
    left_layerSum          : number//  左垛总共层 : Int
    right_layerSum         : number//  右垛总共层 : Int
    root_path:string
    start_tcp?:number[],

    pick_tcp?:number[],
    pickWait_tcp?:number[],
    
    left_overPoint_tcp?:number[]
    right_overPoint_tcp?:number[]
    pickUpHeight?:number
    left_Boxcount?:number   // 左垛总箱数
    right_Boxcount?:number  // 右垛总箱数
    pickDelayTime?:number
    currentLayer_box_l?: number
    currentLayer_box_r?: number
    sort_box_uuid_a_l: string[]  // 左垛A垛顺序
    sort_box_uuid_a_r: string[]  // 右垛A垛顺序
    sort_box_uuid_b_l: string[]  // 左垛B垛顺序
    sort_box_uuid_b_r: string[]  // 右垛B垛顺序
    io_inSuckerCheck: IOStatus
}

export const useStatusStore = defineStore('status', {
    state: (): Status => {
        return {
            system_status: StationStatus.ERROR,
            left_status: StackState.Ready,
            right_status: StackState.Ready,
            system_model: Mode.Run,
            robot_tcp: [0, 0, 0, 0, 0, 0],
            robot_joints: [0, 0, 0, 0, 0, 0],
            robot_status: RobotState.Initialize,
            sucker_status: IOStatus.Disable,
            sucker_enable: [true, false, false, false],
            lifting_height: 0,
            pick_status: IOStatus.Disable,
            right_pick_status: IOStatus.Disable,
            eStop_status: IOStatus.Disable,
            leftFull_status: IOStatus.Disable,
            rightFull_status: IOStatus.Disable,
            leftClear_status: IOStatus.Disable,
            rightClear_status: IOStatus.Disable,
            leftBoard_status: IOStatus.Disable,//左垛板到位信号(0/1) : Int
            rightBoard_status: IOStatus.Disable,//左垛板到位信号(0/1) : Int
            safe_status: IOStatus.Disable, //安全传感器连接状态(0/1) : Int
            safe_left: IOStatus.Disable,//左垛侵入信号(0/1) : Int
            safe_right: IOStatus.Disable,//左垛侵入信号(0/1) : Int
            leftCur_layer: 0, //左垛当前层 : Int
            leftCur_count: 0,// 左垛当前箱 : Int
            rightCur_layer: 0, //右垛当前层 : Int
            rightCur_count: 0, // 右垛当前箱 : Int
            leftBox_sum: 0, //左垛累箱数 : Int
            leftPallect_sum: 0, //左垛累垛数 : Int
            leftAvg_beat: 0, //左垛平均节拍 : Int
            leftAvg_time: 0,  //左垛平均耗时 : Int
            rightBox_sum: 0, //右垛累箱数 : Int
            rightPallect_sum: 0,  //右垛累垛数 : Int
            rightAvg_beat: 0,//右垛平均节拍 : Int
            rightAvg_time: 0,  //右垛平均耗时 : Int
            history_box: 0, //历史箱数 : Int
            history_pallect: 0, //历史垛数 : Int
            speed_box: 0,  //平均速度-箱 : Int
            speed_pallect: 0,//平均速度-垛 : Int
            password: 'abc123',  //密码 : String
            pallect_software: '1.0.0', //当前软件版本 : String
            duco_core_software: "2.10.0",//DUCOCore软件版本 : String
            robot_mode: IOStatus.Disable,//机器人模式(0表示手动， 1表示自动) : Int
            robot_speed: 100, //机器人全局运行速度 : Int
            robot_teachSpeed: 100,//机器人示教速度 : Int
            left_enable: IOStatus.Enable,//左垛启用状态
            right_enable: IOStatus.Disable,//右垛启用状态
            left_layerSum          : 0,//  左垛总共层 : Int
            right_layerSum:0,
            root_path:'/home',
            left_Boxcount: 0,
            right_Boxcount: 0,
            start_tcp:[0,0,0,0,0,0],
            currentLayer_box_l: 0,
            currentLayer_box_r: 0,
            sort_box_uuid_a_l: [],
            sort_box_uuid_a_r: [],
            sort_box_uuid_b_l: [],
            sort_box_uuid_b_r: [],
            io_inSuckerCheck: IOStatus.Disable,
            // isUsedEaxis: true,
            // project: ''
        }
    },
    actions: {
        setStatus(status: Partial<Status>) {
            // console.log(status)
            this.$state = {...this.$state,...status}
        }
    }
})
