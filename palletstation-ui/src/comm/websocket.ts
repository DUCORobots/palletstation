// @ts-ignore
import Comm from './comm.js';
// @ts-ignore
import { InfoWebsocket } from '@/comm/info';
import { TASK_PORT, INFO_PORT } from '@/constants'

export const taskComm = new Comm();

export const infoComm = new InfoWebsocket();

export const subscribeComm = new InfoWebsocket();

//任务发送端口
export function taskSocketConnect(host:string) {
  taskComm.connect(host, TASK_PORT);
  return taskComm;
}

export function infoSocketConnect(host:string) {
  infoComm.connect(host, INFO_PORT);
  return infoComm;
}
