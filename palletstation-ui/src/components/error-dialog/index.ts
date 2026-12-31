import ErrorDialogConstructor from "./ErrorDialog.vue";
import { ComponentPublicInstance, h, render } from "vue";

const initInstance = (props: any, container: HTMLElement) => {
  const vnode = h(ErrorDialogConstructor, props);
  render(vnode, container);
  document.body.appendChild(container);
  return vnode.component;
};

const getContainer = () => {
  return document.createElement("div");
};

let vm:
  | ComponentPublicInstance<{
      visible: boolean;
      msgList: string[];
    }>
  | undefined;

const init = (options: any) => {
  const container = document.createElement("div");
  const vnode = h(ErrorDialogConstructor);
  render(vnode, container);
  if (container.firstElementChild)
    document.body.appendChild(container.firstElementChild);

  const instance = vnode.component;
  const opt: any = {};
  Object.assign(opt, options);
  for (const prop in opt) {
    if (Object.prototype.hasOwnProperty.call(opt, prop)) {
      if (instance?.props) instance.props[prop] = opt[prop];
    }
  }

  vm = instance?.proxy as ComponentPublicInstance<{
    visible: boolean;
    msgList: string[];
  }>;
  return vm;
};

const show = (options: any) => {
  if (!vm) {
    vm = init(options);
  }
  vm.visible = true;
  if (vm && vm.visible) {
    if (vm.msgList.length < 100) vm.msgList.push(options.message);
  }
  return vm;
};

function ErrorDialog(options: any) {
  options.callback = defaultCallback;
  show(options);
}

const defaultCallback = (action: string) => {
  if (action == "close") {
    vm = undefined;
  }
};

ErrorDialog.error = (message: any) => {
  return ErrorDialog({ message });
};

export default ErrorDialog;
