import { callTask } from './task';
import {IntType, StringListType, StringType} from "@/comm/property";

/**
 * 获取报错信息
 * @returns 
 */
export function getErrorList(){
    return callTask<{errorInfos:StringListType}>('ViewErrorInfos',{})
}

/**
 * 获取日志列表
 * @returns 
 */
export function getLogList() {
    return callTask('GetLogList')
}

/**
 * 获取日志大小
 * @param name 日志名称
 * @returns lines 总行数
 * @returns size 总大小
 */
export function GetLogSize(name) {
    const params = {
        name: new StringType(name)
    }
    return callTask<{lines: IntType, size: IntType}>('GetLogSize',params)
}

/**
 * 查看日志内容
 * @param name 日志名称
 * @param start 开始行
 * @param lines 行数
 * @returns 
 */
export function ViewLogData(name:string,start:number,lines) {
    const params = {
        name: new StringType(name,''),
        start:new IntType(start),
        lines:new IntType(lines)
    }
    return callTask<{data:StringListType}>('ViewLogData',params)
}

/**
 * 导出日志
 * @param target 导出目标位置
 * @returns 
 */
export function ExportLogs(target) {
    return callTask('ExportLogs', {target:new StringType(target)})
}

