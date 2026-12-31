import { callTask } from './task';
import {BoolType, IntType} from "@/comm/property";

/**
 * 设置示教速度
 * @param speed 速度 1-100
 * @returns 
 */
export function SetTeachSpeed(speed:number) {
    const params = {
        speed: new IntType(speed)
    }
    return callTask('SetTeachSpeed',params)
}

/**
 * 启用示教器上点动按钮
 * @param enable 
 * @returns 
 */
export function TeachEnable(enable:boolean) {
    return callTask('TeachEnable',{enable:new BoolType(enable)})
}

/**
 * 设置示教器上点动按钮的点动类型
 * @param type 1 关节   2 笛卡尔
 */
export function setTeachType(type:number) {
    const params = {
        type:new IntType(type)
    }
    return callTask('SetTeachType', params)
}

/**
 * 关节点动
 * @param dir 方向， 1 正向 2负向  
 * @param tcp 轴 1-6
 * @returns 
 */
export function teachJoint(dir:number,joint:number) {
    const params = {
        dir: new IntType(dir),
        joint:new IntType(joint)
    }
    return callTask('TeachJoint',params)
}
/**
 * 笛卡尔点动
 * @param dir  方向， 1 正向 2负向  
 * @param tcp 轴 1-6
 * @returns 
 */
export function teachTcp(dir:number,tcp:number) {
    const params = {
        dir: new IntType(dir),
        tcp:new IntType(tcp)
    }
    return callTask('TeachTcp',params)
}

/**
 * 停止移动 
 */
export function stopMove(){
    return callTask('StopMove')
}

/**
 * 末端调平 
 */
export function moveLevel(){
    return callTask('MoveLeveling')
}
