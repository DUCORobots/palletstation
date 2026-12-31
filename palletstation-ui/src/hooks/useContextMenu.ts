import {
  createContextMenu,
  destroyContextMenu,
} from '@/components/context-menu';
import { getCurrentInstance, onUnmounted } from 'vue';

export function useContextMenu(autoRemove = true) {
  if (getCurrentInstance() && autoRemove) {
    onUnmounted(() => {
      destroyContextMenu();
    });
  }
  return [createContextMenu, destroyContextMenu];
}
