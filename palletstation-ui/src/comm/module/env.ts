import { IntType } from '../property'
import { callTask } from './task'
import { loginUseManager } from './duco-manager'
import { login as loginUseMind } from './login'
import { UserLevelMap } from '@/constants/env'

/**
 * 是否存在Manager服务
 * @returns exist
 * 0: 不存在
 * 1： 存在未启动
 * 2： 存在且启动
 */
export function hasManager() {
  return callTask<{exist: IntType}>("HasManager")
}

export function login(name, password) {
  return new Promise((resolve, reject) => {
    hasManager().then(res => {
      if(res.property_out.value.exist.value === 2) {
        loginUseManager(name, password).then(res => {
          resolve({ role: UserLevelMap[(res as any).level] })
        })
      } else {
        loginUseMind(name, password).then((res) => {
          // const role = res.property_out.value.role.value
          resolve({ role: name })
        })
      }
    }).catch(() => {
      loginUseMind(name, password).then((res) => {
        // const role = res.property_out.value.role.value
        resolve({ role: name })
      })
    })
  })
}