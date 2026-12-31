import { defineStore } from "pinia";

interface Interaction {
  // 箱子参数是否发生变化，但未重新设置垛型
  boxParamNeedSync: boolean;
  // 第一次打开垛型
  shapeInited: boolean;
  // 参数发生修改
  paramsChanged: boolean;
}

export const useInteractionStore = defineStore('interaction', {
  state: (): Interaction => ({
    boxParamNeedSync: false,
    shapeInited: false,
    paramsChanged: false
  }),
  actions: {
    setBoxParamNeedSync(sync) {
      this.boxParamNeedSync = sync
    },
    setShapeInit(init: boolean) {
      this.shapeInited = init
    },
    setParamsChanged(changed: boolean) {
      this.paramsChanged = changed
    }
  }
})