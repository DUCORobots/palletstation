import { ComponentPublicInstance, createVNode, render } from 'vue';
import DuplicateDialog from './DuplicateDialog.vue'

import { useZIndex } from 'element-plus';
import { DuplicateOptions } from './type'

type ResolveFn = (res: any) => void
type RejectFn = (reason?: any) => void

export const createDuplicateDialog = (options: DuplicateOptions) => {

  const instance = new Map<any, {
    resolve: ResolveFn
    reject: RejectFn
  }>()

  const { nextZIndex } = useZIndex()
  
  return new Promise((resolve: ResolveFn, reject: RejectFn) => {
    console.log('create dialog')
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
    container.style['z-index'] = `${nextZIndex()}`;

    const propsData: Partial<DuplicateOptions> = {}

    for (const prop in options) {
      if(Object.prototype.hasOwnProperty.call(options, prop)) {
        propsData[prop] = options[prop]
      }
    }

    const callback = (action, data) => {
      if(action === 'confirm') {
        resolve(data)
        remove()
      } else {
        reject()
        remove()
      }
    }

    const vm = createVNode(DuplicateDialog, { ...propsData, callback });
    instance.set(vm, {
      resolve,
      reject
    })

    render(vm, container)

    const handleClick = (e) => {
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
