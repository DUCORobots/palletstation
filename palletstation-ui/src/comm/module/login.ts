import { BoolType, StringType } from '../property';
import { callTask } from './task';

export function login(role: string, password: string) {
  const params = {
    role: new StringType(role),
    password: new StringType(password)
  }
  return callTask('Login', params)
}

export function handshake(clientId: string) {
  return callTask('Handshake', { uuid: clientId })
}