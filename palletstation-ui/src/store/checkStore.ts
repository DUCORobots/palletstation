import { defineStore } from "pinia";
import { ReachabilityDetect } from '@/comm/module/config'


interface CheckStoreData {
  checkFinish: boolean;
  checkResult: boolean;
  leftErrorList: number[];
  rightErrorList: number[];
}

export const useCheckStore = defineStore('check', {
  state: (): CheckStoreData => ({
    checkFinish: false,
    checkResult: false,
    leftErrorList: [],
    rightErrorList: []
  }),
  actions: {
    detectReachability() {
      return ReachabilityDetect().then(res => {
        this.checkFinish = true
        this.checkResult = res.property_out.value.result.value
        this.leftErrorList = res.property_out.value.left.value
        this.rightErrorList = res.property_out.value.right.value
      })
    },
    // 返回配置列表或者切换配置时清空该信息
    clearDetectReachInfo() {
      this.checkFinish = false
      this.checkResult = false
      this.leftErrorList = []
      this.rightErrorList = []
    }
  }
})