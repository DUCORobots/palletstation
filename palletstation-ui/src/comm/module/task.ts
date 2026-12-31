import { PropertyMap } from '../property';
import { taskComm } from '../websocket';

export interface Result<T> {
  success: boolean;
  error: string;
  property_out: PropertyMap<T>;
}

export type Ret<T> = Promise<Result<T>>

export function callTask<T=any>(type: string, params?: any, option? :any): Ret<T> {
  const p = params ? params : {};
  const o = { property_in: new PropertyMap(p) };

  return taskComm.call(type, { block: false, req: o }, option);
}
