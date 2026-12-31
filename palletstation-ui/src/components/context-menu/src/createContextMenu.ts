import { createVNode, render } from 'vue';
import contextMenuVue from './ContextMenu.vue';
import type { CreateContextOptions, ContextMenuProps } from './typing';
import { useZIndex } from 'element-plus';
const { nextZIndex } = useZIndex()

const menuManager: {
  domList: Element[];
  resolve: (arg:any) => any;
} = {
  domList: [],
  resolve: () => ({}),
};

export const createContextMenu = function (options: CreateContextOptions) {
  const { event } = options || {};
  event.preventDefault()

  return new Promise((resolve) => {
    const body = document.body;

    const container = document.createElement('div');
    container.setAttribute('id', 'menu')
    const propsData: Partial<ContextMenuProps> = {};
    
    propsData.styles = {
      zIndex: `${nextZIndex()}`,
      ...options.styles
    }

    if (options.items) {
      propsData.items = options.items;
    }

    if (options.event) {
      propsData.customEvent = event;
      const ele = event.target as HTMLElement
      const rect = ele.getBoundingClientRect()
      const x = rect.left
      const y = rect.top
      propsData.axis = { x: x, y: y };
    }

    const vm = createVNode(contextMenuVue, propsData);
    render(vm, container);

    const handleClick = function (e) {
      const dom = document.getElementById('menu')

      if( dom && !dom.contains(e.target) && e.target !== event.target) {
        menuManager.resolve('');
        remove()
      }
    };

    menuManager.domList.push(container);

    const remove = function () {
      menuManager.domList.forEach((dom: Element) => {
        try {
          dom && body.removeChild(dom);
        } catch (error) {
          // console.error(error);
        }
      });
      body.removeEventListener('click', handleClick);
      //body.removeEventListener('scroll', handleClick);
    };

    menuManager.resolve = function (arg: any) {
      remove();
      resolve(arg);
    };
    remove();
    body.appendChild(container);
    body.addEventListener('click', handleClick);
    //body.addEventListener('scroll', handleClick);
  });
};

export const destroyContextMenu = function () {
  if (menuManager) {
    menuManager.resolve('');
    menuManager.domList = [];
  }
};
