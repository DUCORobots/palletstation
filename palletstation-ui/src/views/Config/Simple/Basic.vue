<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-21 14:09:14
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2025-01-17 10:08:16
 * @FilePath: /palletstation-ui/src/views/Config/Simple/Basic.vue
 * @Description: 基本配置
-->
<template>
  <!-- 示意图 -->
  <div class="img">
    <img width="510" height="560" src="@/assets/station.jpg"/>
    <div class="box-figure">
      <span class="side-label">{{ $t('common.side') }}1(mm) {{ side1Show }}</span>
      <div class="figure" 
        :class="{ 'l1Longer': isL1Longer, 'square': isSquare, 'l2Longer': isL2Longer }">
        <div class="side">
          <span class="label">{{ $t('common.side') }}2(mm)</span>
          <span class="value">{{ side2Show }}</span>
        </div>
        <svg-icon size="40" name="arrow"
          :style="{ transform: `rotate(${rotation}deg)` }">
        </svg-icon>
      </div>
    </div>
    <div class="bottom-wrapper">
      <!-- Y边设置 -->
      <div class="field side">
        <div class="field-item">
          <div class="label box">Y{{ $t('common.side') }}</div>
          <div class="value" v-if="leftPalletType !== 3">{{ leftSideShow }}</div>
          <number-input v-else class="input" v-model="customLeftSideY" 
            :min="900" :max="1400"
            @change="changeSideY($event, 1)"></number-input>
        </div>
        <div class="field-item">
          <div class="label box">Y{{ $t('common.side') }}</div>
          <div class="value" v-if="rightPalletType !== 3">{{ rightSideShow }}</div>
          <number-input v-else class="input" v-model="customRightSideY" 
            :min="900" :max="1400" :disabled="!isDoubleLine || isSameProduct"
            @change="changeSideY($event, 2)"></number-input>
        </div>
      </div>

      <!-- X边设置 -->
      <div class="field x">
        <div class="field-item side">
          <div class="label box">X{{ $t('common.side') }}</div>
          <div class="value x" v-if="leftPalletType !== 3">{{ leftSideShow }}</div>
          <number-input v-else class="input" v-model="customLeftSideX" 
            :min="900" :max="1400"
            @change="changeSideX($event, 1)"></number-input>
        </div>
        <div class="field-item side">
          <div class="label box">X{{ $t('common.side') }}</div>
          <div class="value" v-if="rightPalletType !== 3">{{ rightSideShow }}</div>
          <number-input v-else class="input" v-model="customRightSideX" 
            :min="900" :max="1400" :disabled="!isDoubleLine || isSameProduct"
            @change="changeSideX($event, 2)"></number-input>
        </div>
      </div>

      <!-- 按住回原点 按钮 -->
      <div class="field btn">
        <div class="field-item">
          <press-button class="btn" plain type="primary" @press="moveToStart" @release="stop">{{ $t('action.pressToStart') }}</press-button>
        </div>
      </div>

      <!-- 托盘大小选择 -->
      <div class="field box">
        <!-- 左托盘 -->
        <el-select v-model="leftPalletType" @change="changePalletType($event,1)">
          <el-option v-for="(item, index) in palletSizeOptions"
            :key="index" :value="item.value" :label="item.label">
          </el-option>
        </el-select>
        <!-- 右托盘 (双线产品规格不同时显示)-->
        <el-select v-if="isDoubleLine && !isSameProduct" v-model="rightPalletType" @change="changePalletType($event,2)">
          <el-option v-for="(item, index) in palletSizeOptions"
            :key="index" :value="item.value" :label="item.label">
          </el-option>
        </el-select>
      </div>
    </div>
  </div>
  
  <div class="config-item">
    <div class="group">
      <!-- 双线产品规格 -->
      <div class="content-item" v-if="isDoubleLine">
        <div class="label">{{ $t('pallet.doubleLineProduct') }}</div>
        <el-select v-model="isSameProduct" @change="changeProductType">
          <el-option v-for="(item, index) in productOptions"
            :key="index" :value="item.value" :label="item.label">
          </el-option>
        </el-select>
      </div>
      <div class="content-item" v-else></div>
      <div class="content-item l1"></div>
      <!-- 标签方向启用 左线/右线-->
      <div class="content-item">
        <div class="label">{{ $t('common.labelDirection') }}{{ $t('action.enable') }}</div>
        <dm-switch v-if="lineType === 1" v-model="boxParams.left.value.tag" @change="tagEnableChange($event, 1)"></dm-switch>
        <dm-switch v-else v-model="boxParams.right.value.tag" @change="tagEnableChange($event, 2)"></dm-switch>
      </div>
      <!-- 左托盘启用 -->
      <div class="content-item">
        <div class="label">{{ $t('common.left') }}{{ $t('common.pallet') }}{{ $t('action.enable') }}</div>
        <dm-switch v-model="leftPalletEnable" @change="palletEnableChange($event,1)"></dm-switch>
      </div>
      <!-- 右托盘启用 -->
      <div class="content-item">
        <div class="label">{{ $t('common.right') }}{{ $t('common.pallet') }}{{ $t('action.enable') }}</div>
        <dm-switch v-model="rightPalletEnable" @change="palletEnableChange($event,2)"></dm-switch>
      </div>
      <!-- 左取料点 -->
      <div class="content-item">
        <div class="label">{{ !isDoubleLine ? $t('pallet.pickPoint') : $t('pallet.leftPickPoint') }}</div>
        <el-button class="btn" @click="openTeach(1)" >{{ $t('action.teach') }}</el-button>
        <press-button class="btn" @press="movePick(1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
        <status-icon class="icon" :is-able="leftPickTeach"></status-icon>
      </div>
    </div>

    <!-- 标签换向 按钮 -->
    <div class="group">
      <div class="content-item">
        <el-button class="btn" v-if="lineType === 1" :disabled="!boxParams.left.value.tag" @click="tagChanged(1)">{{ $t('action.labelRedirection') }}</el-button>
        <el-button class="btn" v-else :disabled="!boxParams.right.value.tag" @click="tagChanged(2)">{{ $t('action.labelRedirection') }}</el-button>
      </div>
    </div>

    <!-- 箱体参数设置 / 右取料点 -->
    <div class="group">
      <!-- 左线 / 右线 标签 -->
      <div class="content-item" v-if="isDoubleLine && !isSameProduct">
        <div class="menu-item" :key="1"
          :class="{ active:lineType === 1}"
          @click="handleClick(1)">{{ $t('common.left') }}{{ $t('common.line') }}</div>
        <div class="menu-item" :key="2"
          :class="{ active:lineType === 2}"
          @click="handleClick(2)">{{ $t('common.right') }}{{ $t('common.line') }}</div>
      </div>
      <div class="content-item" v-else></div>
      <!-- 左线 箱体参数 -->
      <div class="box_config" v-if="lineType === 1">
        <!-- 边1 -->
        <div class="content-item l1">
          <div class="label box">{{ $t('common.side') }}1(mm)</div>
          <number-input @change="l1Change($event,1)" v-model="boxParams.left.value.l1" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 边2 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.side') }}2(mm)</div>
          <number-input @change="l2Change($event,1)" v-model="boxParams.left.value.l2" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 高度 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.height') }}(mm)</div>
          <number-input @change="hChange($event,1)" v-model="boxParams.left.value.h" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 重量 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.mass') }}(kg)</div>
          <number-input @change="wChange($event,1)" v-model="boxParams.left.value.w" :max="24" :min="0"></number-input>
        </div>
      </div>
      <!-- 右线 箱体参数 -->
      <div class="box_config" v-else>
        <!-- 边1 -->
        <div class="content-item l1">
          <div class="label box">{{ $t('common.side') }}1(mm)</div>
          <number-input @change="l1Change($event,2)" v-model="boxParams.right.value.l1" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 边2 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.side') }}2(mm)</div>
          <number-input @change="l2Change($event,2)" v-model="boxParams.right.value.l2" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 高度 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.height') }}(mm)</div>
          <number-input @change="hChange($event,2)" v-model="boxParams.right.value.h" :max="1400" :min="0" :input-type="1"></number-input>
        </div>
        <!-- 重量 -->
        <div class="content-item">
          <div class="label box">{{ $t('common.mass') }}(kg)</div>
          <number-input @change="wChange($event,2)" v-model="boxParams.right.value.w" :max="24" :min="0"></number-input>
        </div>
      </div>
      
      <!-- 右取料点 -->
      <div class="content-item" v-if="isDoubleLine">
        <div class="label box">{{ $t('pallet.rightPickPoint') }}</div>
        <el-button class="btn" @click="openTeach(2)" >{{ $t('action.teach') }}</el-button>
        <press-button class="btn" @press="movePick(2)" @release="stop">{{ $t('action.moveHere') }}</press-button>
        <status-icon class="icon" :is-able="rightPickTeach"></status-icon>
      </div>

    </div>
  </div>

  

  <!-- 示教点位弹框 -->
  <teach v-model="teachVisible" @confirm="confirmTeach"></teach>
</template>

<script lang='ts' setup>
import Teach from '@/components/Teach.vue';
import { ref, computed, onMounted } from 'vue';
import { useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { BoolType, PropertyMap } from "@/comm/property";
import { 
  SetProductType, SetTagEnable,
  GetCurrentStackConfig, SetStackEnable, SetBoxDirection, 
  MoveToPick, GetPickPoints, SaveCurrentPick, MoveToStart,
  GetBoxConfig, BoxParams, 
  SetBoxL1, SetBoxL2, SetBoxH, SetBoxW,
  GetPalletSize, SelectPalletSize, GetCustomPalletSize
} from "@/comm/module/config";
import { stopMove } from '@/comm/module/teach';
import { isEmptyPoint } from "@/utils";

import { i18n } from '@/locales';
import { fa } from 'element-plus/es/locale';
import { usePalletStore } from '@/store/palletStore';
import { transform } from 'lodash';
const { t } = i18n.global

const statusStore = useStatusStore()
const stationStore = useStationStore()

const palletStore = usePalletStore()
const palletState = palletStore.$state

//单双线标识
const isDoubleLine = computed(() => stationStore.stationParams.doubleLine)
const lineType = ref(1)   //左/右线标识

//双线产品规格   true：相同   false：不同
const isSameProduct = computed(() => palletState.isSameProduct)   
const productOptions = ref([
  {
    label: t('pallet.same'),
    value: true
  },
  {
    label: t('pallet.different'),
    value: false
  }
])

//左/右托盘启用
const leftPalletEnable = ref(true)
const rightPalletEnable = ref(true)

const boxParams = ref<BoxParams>({
  isSameProduct: new BoolType(true),
  left: new PropertyMap({
    l1: 0,
    l2: 0,
    h: 0,
    w: 0,
    tag: false,
    dir: 1,
  }),
  right: new PropertyMap({
    l1: 0,
    l2: 0,
    h: 0,
    w: 0,
    tag: false,
    dir: 1,
  })
})

const side1Show = computed(() => {
  if(lineType.value === 1){
    return boxParams.value.left.value.l1
  }
  else if(lineType.value === 2){
    return boxParams.value.right.value.l1
  }
  return 0
})

const side2Show = computed(() => {
  if(lineType.value === 1){
    return boxParams.value.left.value.l2
  }
  else if(lineType.value === 2){
    return boxParams.value.right.value.l2
  }
  return 0
})

const teachVisible = ref(false)   //示教弹框是否显示标志
const teachType = ref(1)          //1：左     2：右
const leftPickTeach = ref(false)  //左取料点是否示教标识
const rightPickTeach = ref(false) //右取料点是否示教标识

const leftPalletType = ref(0)   //左托盘尺寸选项
const rightPalletType = ref(0)  //右托盘尺寸选项

const customLeftSideY = ref(900)  //左托盘 自定义Y边
const customLeftSideX = ref(900)  //左托盘 自定义X边
const customRightSideY = ref(900)  //右托盘 自定义Y边
const customRightSideX = ref(900)  //右托盘 自定义X边

const palletSizeOptions = ref([
  {
    label: `${t('common.pallet')}1.2*1.2`,
    value: 0
  },
  {
    label: `${t('common.pallet')}1.1*1.1`,
    value: 1
  },
  {
    label: `${t('common.pallet')}1.0*1.0`,
    value: 2
  },
  {
    label: t('pallet.custom'),
    value: 3
  },
])

//左托盘 Y边/X边尺寸显示
const leftSideShow = computed(() => {
  if(leftPalletType.value === 0) return "1200mm"
  else if(leftPalletType.value === 1) return "1100mm"
  else if(leftPalletType.value === 2) return "1000mm"
  return ""
})

//右托盘 Y边尺寸显示
const rightSideShow = computed(() => {
    if(rightPalletType.value === 0) return "1200mm"
    else if(rightPalletType.value === 1) return "1100mm"
    else if(rightPalletType.value === 2) return "1000mm"
  return ""
})


//切换双线产品规格
function changeProductType(val: boolean){
  //相同时，切换至设置左线箱体参数，同步箱体参数、左右托盘尺寸大小
  if(val){
    // lineType.value = 1
    //同步箱体参数
    boxParams.value.right.value.l1 = boxParams.value.left.value.l1
    boxParams.value.right.value.l2 = boxParams.value.left.value.l2
    boxParams.value.right.value.h = boxParams.value.left.value.h
    boxParams.value.right.value.w = boxParams.value.left.value.w
    boxParams.value.right.value.tag = boxParams.value.left.value.tag
    // boxParams.value.right.value.dir = boxParams.value.left.value.dir
    compareBoxSide(boxParams.value.left.value.l1, boxParams.value.left.value.l2)
    rightTagIndex.value = leftTagIndex.value
    if(lineType.value === 2) rotation.value = rotationTemp.value
    //同步托盘尺寸
    rightPalletType.value = leftPalletType.value
    customRightSideX.value = customLeftSideX.value
    customRightSideY.value = customLeftSideY.value
    //切换至左线标签
    lineType.value = 1
  }
  SetProductType(val)
  palletStore.setProductType(val)
}

//标签方向启用
function tagEnableChange(val: boolean, type: number){
  if(isSameProduct.value){
    boxParams.value.right.value.tag = val
  }
  SetTagEnable(type,val)

  if(type === 1){
    palletStore.setParams("left", { isTagEnable: val })
  }
  else if(type === 2) {
    palletStore.setParams("right", { isTagEnable: val })
  }
}

//是否启用左/右托盘
function palletEnableChange(val: boolean, type: number){
  SetStackEnable(val,type)
}

// 示教
function openTeach(type) {
  teachType.value = type
  teachVisible.value = true
}

//按住 移动到此点 (取料点)  type: 1 左取料 2 右取料
function movePick(type: number) {
  MoveToPick(type)
}

//松开 移动到此点，停止移动
function stop() {
  stopMove()
}

const tagArr = ref([4,2,3,1])
//左/右箱体标签方向数值索引
const leftTagIndex = ref(0)
const rightTagIndex = ref(0)

const rotationArr = ref([0,-90,-180,90])
const rotation = ref(0)  
const rotationTemp = ref(0)  
// 标签换向
function tagChanged(type: number){
  //左线
  if(type === 1){
    if(leftTagIndex.value === 3){
      leftTagIndex.value = 0
    }
    else {
      leftTagIndex.value++
    }
    if(isSameProduct.value){
      rightTagIndex.value = leftTagIndex.value
    }
    SetBoxDirection(type, tagArr.value[leftTagIndex.value])
    palletStore.setParams("left", { direct:  tagArr.value[leftTagIndex.value] })

    rotation.value = rotationArr.value[leftTagIndex.value]
  }
  //右线
  else if(type === 2){
    if(rightTagIndex.value === 3){
      rightTagIndex.value = 0
    }
    else {
      rightTagIndex.value++
    }
    SetBoxDirection(type, tagArr.value[rightTagIndex.value])
    palletStore.setParams("right", { direct:  tagArr.value[rightTagIndex.value] })
    
    rotation.value = rotationArr.value[rightTagIndex.value]
  }

}

const isL1Longer = ref(false)
const isSquare = ref(true)
const isL2Longer = ref(false)

const isL1LongerTemp = ref(false)
const isSquareTemp = ref(false)
const isL2LongerTemp = ref(false)
//切换左/右线标签
function handleClick(val){
  lineType.value = val
  if(val === 1) {
    isL1Longer.value = isL1LongerTemp.value
    isSquare.value = isSquareTemp.value
    isL2Longer.value = isL2LongerTemp.value

    rotation.value = rotationTemp.value
  }
  else if(val === 2){
    isL1LongerTemp.value = isL1Longer.value
    isSquareTemp.value = isSquare.value
    isL2LongerTemp.value = isL2Longer.value
    compareBoxSide(boxParams.value.right.value.l1, boxParams.value.right.value.l2)

    rotationTemp.value = rotation.value
    rotation.value = rotationArr.value[rightTagIndex.value]
  }
}

//箱体长宽比较
function compareBoxSide(l1: number, l2: number) {
  if(l1 > l2) {
    isL1Longer.value = true
    isSquare.value = false
    isL2Longer.value = false
  }
  else if(l1 === l2) {
    isSquare.value = true
    isL1Longer.value = false
    isL2Longer.value = false
  }
  else {
    isL2Longer.value = true
    isL1Longer.value = false
    isSquare.value = false
  }
}

//修改箱体参数 边1
function l1Change(value: number, type: number){
  if(isSameProduct.value){
    boxParams.value.right.value.l1 = value
  }
  SetBoxL1(type, value)

  //左线
  if(type === 1) {
    palletStore.setParams("left", { l1: value })
    compareBoxSide(value , boxParams.value.left.value.l2)
  }
  else if(type === 2) {
    palletStore.setParams("right", { l1: value })
    compareBoxSide(value , boxParams.value.right.value.l2)
  }

}

//修改箱体参数 边2
function l2Change(value: number, type: number){
  if(isSameProduct.value){
    boxParams.value.right.value.l2 = value
  }
  SetBoxL2(type, value)

  //左线
  if(type === 1) {
    palletStore.setParams("left", { l2: value })
    compareBoxSide(boxParams.value.left.value.l1 , value)
  }
  else if(type === 2) {
    palletStore.setParams("right", { l2: value })
    compareBoxSide(boxParams.value.right.value.l1 , value)
  }
}

//修改箱体参数 高度
function hChange(value: number, type: number){
  if(isSameProduct.value){
    boxParams.value.right.value.h = value
  }
  SetBoxH(type, value)

  //左线
  if(type === 1) {
    palletStore.setParams("left", { depth: value })
  }
  else if(type === 2) {
    palletStore.setParams("right", { depth: value })
  }
}

//修改箱体参数 质量
function wChange(value: number, type: number){
  if(isSameProduct.value){
    boxParams.value.right.value.w = value
  }
  SetBoxW(type, value)

  //左线
  if(type === 1) {
    palletStore.setParams("left", { weight: value })
  }
  else if(type === 2) {
    palletStore.setParams("right", { weight: value })
  }
}

//左/右托盘 自定义尺寸Y设置
function changeSideY(val: number, type: number){
  let xLen = customLeftSideX.value
  if(type === 2){
    xLen = customRightSideX.value
  }
  if(!isDoubleLine.value || isSameProduct.value) {
    customRightSideY.value = val
  }
  SelectPalletSize(type, 3, {
    xLen: xLen,
    yLen: val
  })

  //左托盘
  if(type === 1){
    palletStore.setParams("left", {
      d1: xLen,
      d2: val
    })
  }
  //右托盘
  else if(type === 2) {
    palletStore.setParams("right", {
      d1: xLen,
      d2: val
    })
  }
}

//左/右托盘 自定义尺寸X设置
function changeSideX(val: number, type: number){
  let yLen = customLeftSideY.value
  if(type === 2){
    yLen = customRightSideY.value
  }
  if(!isDoubleLine.value || isSameProduct.value) {
    customRightSideX.value = val
  }
  SelectPalletSize(type, 3, {
    xLen: val,
    yLen: yLen
  })

  //左托盘
  if(type === 1){
    palletStore.setParams("left", {
      d1: val,
      d2: yLen
    })
  }
  //右托盘
  else if(type === 2) {
    palletStore.setParams("right", {
      d1: val,
      d2: yLen
    })
  }
}

//按住回原点
function moveToStart(){
  MoveToStart()
}

//左/右托盘 尺寸选择，右托盘仅在双线产品规格不同时可设置
function changePalletType(val: number, type: number){
  if(!isDoubleLine.value || isSameProduct.value){
    rightPalletType.value = val
    customRightSideX.value = customLeftSideX.value
    customRightSideY.value = customLeftSideY.value
  }
  //非自定义尺寸
  if(val !== 3) {
    const params = {
      xLen: Number(leftSideShow.value.slice(0,-2)),
      yLen: Number(leftSideShow.value.slice(0,-2)),
    }
    if(type === 2 && !isSameProduct.value) {
      params.xLen = Number(rightSideShow.value.slice(0,-2))
      params.yLen = Number(rightSideShow.value.slice(0,-2))
    }
    SelectPalletSize(type, val, {
      xLen: params.xLen,
      yLen: params.yLen
    })

    //左托盘
    if(type === 1){
      palletStore.setParams("left", {
        d1: params.xLen,
        d2: params.yLen
      })
    }
    //右托盘
    else if(type === 2) {
      palletStore.setParams("right", {
        d1: params.xLen,
        d2: params.yLen
      })
    }
  }
  //自定义尺寸
  else {
    GetCustomPalletSize()
    .then(res => {
      const customConfig = res.property_out.value

      customLeftSideX.value = customConfig.leftXLen.value
      customLeftSideY.value = customConfig.leftYLen.value
      customRightSideX.value = customConfig.rightXLen.value
      customRightSideY.value = customConfig.rightYLen.value

      const params = {
        xLen: customConfig.leftXLen.value,
        yLen: customConfig.leftYLen.value
      }
      if(type === 2 && !isSameProduct.value){
        params.xLen = customConfig.rightXLen.value
        params.yLen = customConfig.rightYLen.value
      }
      SelectPalletSize(type, val, {
        xLen: params.xLen,
        yLen: params.yLen
      })

      //左托盘
      if(type === 1){
        palletStore.setParams("left", {
          d1: params.xLen,
          d2: params.yLen
        })
      }
      //右托盘
      else if(type === 2) {
        palletStore.setParams("right", {
          d1: params.xLen,
          d2: params.yLen
        })
      }
    })
  }
}

//示教弹框，确认示教点位
function confirmTeach(){
  SaveCurrentPick(teachType.value)
  if(teachType.value === 1){
    leftPickTeach.value = true
  }
  else if(teachType.value === 2){
    rightPickTeach.value = true
  }
}

function initData(){
  initStackConfig()
  initPickPoint()
  initBoxConfig()
  initPalletSize()
}

//获取当前垛板是否启用配置
function initStackConfig(){
  GetCurrentStackConfig()
  .then(res => {
    leftPalletEnable.value = res.property_out.value.leftEnable.value
    rightPalletEnable.value = res.property_out.value.rightEnable.value
  })
}

//获取取料点位姿信息
function initPickPoint(){
  GetPickPoints()
  .then(res => {
    const leftPickPoint = res.property_out.value.leftTCP.value
    const rightPickPoint = res.property_out.value.rightTCP.value
    leftPickTeach.value = isEmptyPoint(leftPickPoint)
    rightPickTeach.value = isEmptyPoint(rightPickPoint)
  })
}

//初始化箱体参数
function initBoxConfig(){
  // const { 
  //   l1: leftL1, 
  //   l2: leftL2, 
  //   depth: leftH, 
  //   weight: leftW, 
  //   direct: leftDir,
  //   isTagEnable: leftTag 
  // } = palletState.left
  // const { 
  //   l1: rightL1,
  //   l2: rightL2, 
  //   depth: rightH, 
  //   weight: rightW, 
  //   direct: rightDir,
  //   isTagEnable: rightTag  
  // } = palletState.right
  // //左线
  // boxParams.value.left.value.l1 = leftL1
  // boxParams.value.left.value.l2 = leftL2
  // boxParams.value.left.value.h = leftH
  // boxParams.value.left.value.w = leftW
  // boxParams.value.left.value.tag = leftTag
  // boxParams.value.left.value.dir = leftDir
  // //右线
  // boxParams.value.right.value.l1 = rightL1
  // boxParams.value.right.value.l2 = rightL2
  // boxParams.value.right.value.h = rightH
  // boxParams.value.right.value.w = rightW
  // boxParams.value.right.value.tag = rightTag
  // boxParams.value.right.value.dir = rightDir

  // leftTagIndex.value = tagArr.value.findIndex(num => num === leftDir)
  // rightTagIndex.value = tagArr.value.findIndex(num => num === rightDir)

  // compareBoxSide(leftL1, leftL2)  
  // rotation.value = rotationArr.value[leftTagIndex.value]

  GetBoxConfig()
  .then(res => {
    const leftBox = res.property_out.value.left.value
    const rightBox = res.property_out.value.right.value

    boxParams.value.left.value = leftBox
    boxParams.value.right.value = rightBox

    leftTagIndex.value = tagArr.value.findIndex(num => num === leftBox.dir)
    rightTagIndex.value = tagArr.value.findIndex(num => num === rightBox.dir)

    //初始化时, 显示左线箱体尺寸大小，及标签方向
    compareBoxSide(leftBox.l1, leftBox.l2)
    rotation.value = rotationArr.value[leftTagIndex.value]

    palletStore.setParams("left", { 
      l1:  leftBox.l1,
      l2:  leftBox.l2,
      depth:  leftBox.h,
      weight:  leftBox.w,
      direct:  leftBox.dir,
      isTagEnable: leftBox.tag
    })
    palletStore.setParams("right", { 
      l1:  rightBox.l1,
      l2:  rightBox.l2,
      depth:  rightBox.h,
      weight:  rightBox.w,
      direct:  rightBox.dir,
      isTagEnable: rightBox.tag
    })
  })
}

//获取托盘尺寸配置信息
function initPalletSize(){
  GetPalletSize()
  .then(res => {
    const config = res.property_out.value

    leftPalletType.value = config.leftIndex.value
    rightPalletType.value = config.rightIndex.value
    if(leftPalletType.value === 3) {
      customLeftSideX.value = config.leftXLen.value
      customLeftSideY.value = config.leftYLen.value
    }
    if(rightPalletType.value === 3) {
      customRightSideX.value = config.rightXLen.value
      customRightSideY.value = config.rightYLen.value
    }
    if(!isDoubleLine.value || isSameProduct.value){
      rightPalletType.value = leftPalletType.value
      customRightSideX.value = customLeftSideX.value
      customRightSideY.value = customLeftSideY.value
    }
  })
}

onMounted(() => {
  initData()
})

</script>

<style lang="scss" scoped>
.img {
  position: relative;
  width: 510px;
  margin: 45px auto 0;
  padding-right: 50px;
  .box-figure {
    position: absolute;
    left: 49.5%;
    top: 14%;
    transform: translate(-50%, -50%);
    display: flex;
    flex-direction: column;
    align-items: center;    
    .side-label {
      color: #c8b18b;
      // &.side2 {
      //   position: absolute;
      //   left: -40px;
      // }
    }
    .svg-icon {
      position: relative;
    }
    .figure {
      position: relative;
      background-color: #c8b18b;
      display: flex;
      align-items: center;
      justify-content: center;
      &.l1Longer {
        width: 120px;
        height: 80px;
      }
      &.square {
        width: 120px;
        height: 120px;
      }
      &.l2Longer {
        width: 80px;
        height: 120px;
      }
      .side {
        position: absolute;
        left: -80px;
        display: flex;
        flex-direction: column;
        color: #c8b18b;
      }
    }
  }
}
.config-item {
  position: absolute;
  top: 30px;
  display: flex;
  justify-content: space-between;
  width: calc(100% - 141px);
  box-sizing: border-box;
  padding: 0 15px;
  .group {
    &:last-child {
      margin-right: 15px;
    }
  }
  .content-item {
    display: flex;
    align-items: center;
    height: 40px;
    line-height: 40px;
    margin-bottom: 5px;
    &.l1 {
      margin-top: 20px;
    }
    .label {
      display: inline-block;
      font-size: 14px;
      text-align: left;
      width: 120px;
      margin-right: 10px;
      line-height: 24px;
      &.box {
        width: 100px;
      }
    }
    .el-select {
      width: 100px;
    }
    .btn {
      height: 40px;
      color: $text-color;
      border: 1px solid #d3d3d3;
      border-radius: 8px;
      // &:active {
      //   background-color: #00a7ff;
      //   color: #fff;
      // }
    }
    .icon {
      margin-left: 10px;
    }
    .menu-item {
      flex: 1;
      &.active{
        color: $main-color;
        border-bottom: 4px solid $main-color;
      }
    }
  }
}
.bottom-wrapper {
  position: absolute;
  left: -34px;
  top: 254px;
  width: 600px;
  height: 280px;
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  align-items: center;
  .field {
    box-sizing: border-box;
    width: 100%;
    display: flex;
    justify-content: space-between;
    &.x {
      width: 740px;
    }
    .field-item {
      display: flex;
      align-items: center;
      height: 40px;
      line-height: 40px;
      &.side {
        width: 120px;
        flex-direction: column;
        &:first-child {
          align-items: flex-end;
        }
        &:last-child {
          align-items: flex-start;
        }
      }
      .label {
        display: inline-block;
        font-size: 14px;
        text-align: left;
        width: 38px;
        // margin-right: 10px;
      }
      .value {
        text-align: left;
        width: 120px;
        &.x {
          text-align: right;
          // writing-mode: vertical-lr;
        }
      }
      .input {
        width: 120px;
        height: 32px;
      }
      .btn {
        height: 40px;
        border-radius: 8px;
      }
    }
    .el-select {
      width: 120px;
    }
    &.side {
      justify-content: flex-start;
      padding-left: 55px;
      .field-item {
        &:last-child {
          margin-left: 200px;
        }
      }
    }
    &.btn {
      justify-content: center;
      margin-bottom: -60px;
      margin-left: 22px;
    }
    &.box {
      padding: 0 55px;
    }
  }
}

</style>