/*
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-27 17:20:39
 * @FilePath: /palletstation-ui/src/store/palletStore.ts
 * @Description: 箱体参数，托盘参数
 */
import { defineStore } from "pinia";

export interface Stack {
  //托盘尺寸选项索引
  sizeIndex: number
  d1: number
  d2: number

  l1: number
  l2: number
  depth: number
  weight: number
  // 方向
  direct: number
  // 标签方向是否启用
  isTagEnable: boolean

  isBorder: boolean
  // 层数
  layerNumber: number
  // 层间公差
  layerTolerance: number
  // 垛层配置
  layerTypes: number[]
  // 起始垛型
  beginStack: number
  // 箱包间隙
  gapA: number
  gapB: number
}

interface Pallet {
  isSameProduct: boolean
  left: Stack
  right: Stack
}

export const usePalletStore = defineStore('pallet', {
  state: (): Pallet => ({
    isSameProduct: true,
    left: {
      sizeIndex: 0,
      d1: 1200,
      d2: 1200,
      l1: 0,
      l2: 0,
      depth: 0,
      weight: 0,
      direct: 1,
      isTagEnable: false,
      isBorder: false,
      layerNumber: 0,
      layerTolerance: 0,
      layerTypes: [1, 2],
      beginStack: 1,
      gapA: 0,
      gapB: 0
    },
    right: {
      sizeIndex: 0,
      d1: 1200,
      d2: 1200,
      l1: 0,
      l2: 0,
      depth: 0,
      weight: 0,
      direct: 1,
      isTagEnable: false,
      isBorder: false,
      layerNumber: 0,
      layerTolerance: 0,
      layerTypes: [1, 2],
      beginStack: 1,
      gapA: 0,
      gapB: 0
    }
  }),
  actions: {
    setParams(stackKey: 'left' | 'right', params: Partial<Stack>) {
      this[stackKey] = { ...this[stackKey], ...params };
    },
    setProductType(type: boolean) {
      this.isSameProduct = type
    },
    reset() {
      this.$state = {
        left: {
          sizeIndex: 0,
          d1: 1200,
          d2: 1200,
          l1: 0,
          l2: 0,
          depth: 0,
          weight: 0,
          direct: 1,
          isBorder: false,
          layerNumber: 0,
          layerTolerance: 0,
          layerTypes: [1, 2],
          beginStack: 1,
          gapA: 0,
          gapB: 0
        },
        right: {
          sizeIndex: 0,
          d1: 1200,
          d2: 1200,
          l1: 0,
          l2: 0,
          depth: 0,
          weight: 0,
          direct: 1,
          isBorder: false,
          layerNumber: 0,
          layerTolerance: 0,
          layerTypes: [1, 2],
          beginStack: 1,
          gapA: 0,
          gapB: 0
        }
      }
    }
  }
  // getters:{
  //     d1(state){
  //         return state.d1
  //     },
  //     d2(state){
  //         return state.d2
  //     }
  // }
})

