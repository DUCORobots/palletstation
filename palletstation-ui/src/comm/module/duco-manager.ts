import Comm from "../comm"
import { MANAGER_TASK_PORT } from '@/constants/env'

/**
 * 使用Manager服务端口验证登录信息
 */
export function loginUseManager(name, password) {
  return new Promise((resolve, reject) => {
    const host = window.location.hostname
    // const host = '192.168.12.68'
    const managerComm = new Comm()
    managerComm.connect(host, MANAGER_TASK_PORT)
    managerComm.on('open', () => {
      managerComm.call("Login", { block: false, ret: true, req: { name, password } }).then((res) => {
        managerComm.close()
        resolve(res)
      }).catch((err) => {
        reject(err)
      })
    })
    managerComm.on('error', () => {
      reject()
    })
  })
}

/**
 * 使用Manager服务端口验证密码
 * @param {*} name 
 * @param {*} password 
 */
export function checkPasswordUseManager(name, password) {
  return new Promise((resolve, reject) => {
    const host = window.location.hostname
    const managerComm = new Comm()
    managerComm.connect(host, MANAGER_TASK_PORT)
    managerComm.on('open', () => {
      managerComm.call("CheckPassword", { block: false, ret: true, req: { name, password } }).then((res) => {
        managerComm.close()
        resolve(res)
      }).catch((err) => {
        reject(err)
      })
    })
    managerComm.on('error', () => {
      reject()
    })
  })
}
