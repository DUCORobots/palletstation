import { createVNode, render } from 'vue';

import FileExplorer from './FileExplorer.vue'
import { FileExplorerOptions, FileMode } from './type';
import { useZIndex } from 'element-plus';
import {i18n} from "@/locales";
const t = i18n.global.t

interface Res {
  name: string;
  path: string;
  fullPath: string;
}
type ResolveFn = (res: Res) => void
type RejectFn = (reason?: any) => void

export const createFileExplorer = (options: FileExplorerOptions) => {

  const instance = new Map<any, {
    resolve: ResolveFn
    reject: RejectFn
  }>()

  const { nextZIndex } = useZIndex()
  
  return new Promise((resolve: ResolveFn, reject: RejectFn) => {
    const body = document.body;
    const container = document.createElement('div');

    container.style['display'] = 'flex';
    container.style['position'] = 'fixed';
    container.style['top'] = '0';
    container.style['right'] = '0';
    container.style['bottom'] = '0';
    container.style['left'] = '0';
    container.style['overflow'] = 'auto';
    container.style['background'] = 'rgba(0,0,0,0.5)';
    container.style['zIndex'] = `${nextZIndex()}`;

    const propsData: Partial<FileExplorerOptions> = { root: '/home/fanshuchao/visionV3/'}

    const mode = options.mode
    propsData.cancelButtonText = t('action.cancel')
    if(mode === FileMode.General) {
      propsData.showCancelButton = true
      propsData.showConfirmButton = false
      propsData.rwMode = 'r'
    }
    if(mode === FileMode.FileRead) {
      propsData.showCancelButton = true
      propsData.showConfirmButton = true
      propsData.confirmButtonText = '打开'
      propsData.dirOnly = false
      propsData.rwMode = 'r'
    }
    if(mode === FileMode.FileWrite) {
      propsData.showCancelButton = true
      propsData.showConfirmButton = true
      propsData.confirmButtonText = '保存'
      propsData.dirOnly = false
      propsData.rwMode = 'w'
    }
    if(mode === FileMode.FolderRead) {
      propsData.showCancelButton = true
      propsData.showConfirmButton = true
      propsData.confirmButtonText = '打开'
      propsData.dirOnly = true
      propsData.rwMode = 'r'
    }
    if(mode === FileMode.FolderWrite) {
      propsData.showCancelButton = true
      propsData.showConfirmButton = true
      propsData.confirmButtonText = '保存'
      propsData.dirOnly = true
      propsData.rwMode = 'w'
    }

    for (const prop in options) {
      if(Object.prototype.hasOwnProperty.call(options, prop)) {
        propsData[prop] = options[prop]
      }
    }

    const callback = (action:string, data:any) => {
      if(action === 'confirm') {
        resolve(data)
        remove()
      } else {
        reject()
        remove()
      }
    }

    const vm = createVNode(FileExplorer, { ...propsData, callback });
    instance.set(vm, {
      resolve,
      reject
    })

    render(vm, container)

    const handleClick = () => {
      //
    }

    const remove = () => {
      if(container && container.parentNode === body) {
        body.removeChild(container)
      }

      body.removeEventListener('click', handleClick);
      body.removeEventListener('scroll', handleClick);
    }

    remove();
    body.appendChild(container);
    body.addEventListener('click', handleClick);
    body.addEventListener('scroll', handleClick);
  })
}
