<template>
  <div class="stack-config">
    <el-tabs v-model="activePallet" class="demo-tabs" @tab-change="handleChangePallet" :before-leave="handleTabLeave" v-show="!isSameProduct">
      <el-tab-pane :label="$t('common.left') + ' ' + $t('common.pallet')" name="left" />
      <el-tab-pane :label="$t('common.right') + ' ' + $t('common.pallet')" name="right" />
    </el-tabs>
    <div class="stack-title" v-show="isSameProduct">
      <span>{{ $t('pallet.pallet1') }}</span>
    </div>
    <div class="content">
      <!-- 画布区域 -->
      <div class="left">
        <draw-area ref="draw" :activePallet="activePallet" :current="current" :width="460" :height="460" @eventHandler="handleEmit"></draw-area>
        <div class="hint"></div>
      </div>
      <div class="right">
        <!-- 垛层操作 -->
        <div class="input">
          <div class="label">{{ $t('pallet.layerTypeOperation') }}</div>
          <div class="value">
            <el-select v-model="current" @change="currentChange">
              <el-option :label="`A ${$t('pallet.palletLayer')}`" value="a"></el-option>
              <el-option :label="`B ${$t('pallet.palletLayer')}`" value="b"></el-option>
            </el-select>
          </div>
        </div>
        <!-- 箱包间隙 -->
        <div class="input">
          <div class="label">{{ $t('pallet.boxesGap') }}(mm)</div>
          <div class="value">
            <number-input :input-type="1" @change="boxesGapChange" v-if="current==='a'" v-model="gapA"></number-input>
            <number-input :input-type="1" @change="boxesGapChange" v-if="current==='b'" v-model="gapB"></number-input>
          </div>
        </div>
        <!-- 一致调整间隙 & 步进调整间隙 -->
        <div class="adjust-gap">
          <!-- <dc-button class="gap-button" size="small" @click="handleAdjustGapCons">{{ $t('pallet.adjustGapConsistently') }}</dc-button> -->
          <div class="list">
            <dc-button size="small" @click="handleClickStepButton" :class="'list-button ' + (isChecked ? 'bg-highlight' : '')">{{ $t('pallet.adjustGapStepByStep') }}</dc-button>
            <div class="list-item" @click="changeGapDeg(0)">
              <svg-icon size="48" :name="gapDeg === 0 ? 'xiangshang1' : 'xiangshang'"></svg-icon>
            </div>
            <div class="list-item" @click="changeGapDeg(180)">
              <svg-icon size="48" :name="gapDeg === 180 ? 'xiangxia1' : 'xiangxia'"></svg-icon>
            </div>
            <div class="list-item" @click="changeGapDeg(90)">
              <svg-icon size="48" :name="gapDeg === 90 ? 'xiangyou1' : 'xiangyou'"></svg-icon>
            </div>
            <div class="list-item" @click="changeGapDeg(270)">
              <svg-icon size="48" :name="gapDeg === 270 ? 'xiangzuo1' : 'xiangzuo'"></svg-icon>
            </div>
          </div>
        </div>
        <!-- 托盘边距设置 -->
        <div class="margin-config">
          <div class="margin-title">{{ $t('pallet.marginConfig') }}(mm)</div>
          <div class="layer">
            <div class="item">
              <div class="label">{{ $t('pallet.topMargin') }}</div>
              <number-input class="input-number" :input-type="1" v-if="current==='a'" @change="borderChange" v-model="stackState.stackA.border[0]"></number-input>
              <number-input class="input-number" :input-type="1" v-if="current==='b'" @change="borderChange" v-model="stackState.stackB.border[0]"></number-input>
            </div>
            <div class="item">
              <div class="label">{{ $t('pallet.bottomMargin') }}</div>
              <number-input class="input-number" :input-type="1" v-if="current==='a'" @change="borderChange" v-model="stackState.stackA.border[2]"></number-input>
              <number-input class="input-number" :input-type="1" v-if="current==='b'" @change="borderChange" v-model="stackState.stackB.border[2]"></number-input>
            </div>
          </div>
          <div class="layer">
            <div class="item">
              <div class="label">{{ $t('pallet.leftMargin') }}</div>
              <number-input class="input-number" :input-type="1" v-if="current==='a'" @change="borderChange" v-model="stackState.stackA.border[1]"></number-input>
              <number-input class="input-number" :input-type="1" v-if="current==='b'" @change="borderChange" v-model="stackState.stackB.border[1]"></number-input>
            </div>
            <div class="item">
              <div class="label">{{ $t('pallet.rightMargin') }}</div>
              <number-input class="input-number" :input-type="1" v-if="current==='a'" @change="borderChange" v-model="stackState.stackA.border[3]"></number-input>
              <number-input class="input-number" :input-type="1" v-if="current==='b'" @change="borderChange" v-model="stackState.stackB.border[3]"></number-input>
            </div>
          </div>
        </div>
        <div class="border"></div>
        <!-- 层数 -->
        <div class="layer">
          <div class="item">
            <div class="label">{{ $t('pallet.layers') }}</div>
            <number-input v-model="layerNum" @change="layerChange" :min="0" :input-type="1" class="input-number"></number-input>
          </div>
          <div class="item">
            <div class="label">{{ $t('pallet.layerTolerance') }}(mm)</div>
            <number-input v-model="offset" :input-type="1" class="input-number"></number-input>
          </div>
        </div>
        <!-- 自动排垛 & 起始垛型 -->
        <div class="auto-pallet">
          <dc-button class="auto-button" size="small" type="primary" @click="openAutoPallet">{{ $t('pallet.autoPallet') }}</dc-button>
          <div class="start-type">
            <div class="type-title">{{ $t('pallet.startType') }}</div>
            <div class="type-radio">
              A&nbsp;<dc-radio v-model="beginStack" @change="beginStackChange" :label="1">&nbsp;</dc-radio>
              B&nbsp;<dc-radio v-model="beginStack" @change="beginStackChange" :label="2">&nbsp;</dc-radio>
            </div>
          </div>
        </div>
        <div class="save-button">
          <dc-button size="medium" @click="reset">{{ $t('action.reset') }}</dc-button>
          <dc-button size="medium" type="success" @click="save">{{ $t('action.save') }}</dc-button>
        </div>
      </div>
    </div>
    <auto-pallet-tool :activePallet="activePallet" ref="autoToolRef" v-if="autoPalletVisible" @cancel="closeAutoPallet" @confirm="confirmAutoPallet"></auto-pallet-tool>
    <el-dialog :title="t('pallet.confirmResetTypeConfig')" width="300px" 
      v-model="confirmResetVisible" :show-close="false" 
      :close-on-click-modal="false"
      :close-on-press-escape="false">
      <div class="reset-attention">{{ t('pallet.resetTypeConfigAttention') }}</div>
       <template #footer>
        <div class="dialog-footer">
          <dc-button size="small" @click="cancelReset">{{ $t('action.cancel') }}</dc-button>
          <dc-button size="small" type="primary" @click="confirmReset">{{ $t('action.confirm') }}</dc-button>
        </div>
      </template>
    </el-dialog>
  </div>
</template>

<script lang="ts" setup>
import drawArea from '@/components/Canvas/index.vue'
import { ref, defineProps, defineEmits, defineExpose, onMounted, nextTick } from 'vue'
import numberInput from '@/components/number-input'
import { usePalletStore } from "@/store/palletStore";
import { GetPallectConfig, PalletParams, SetPallectConfig } from "@/comm/module/config";
import { useStackStore } from "@/store/stackStore";
import { useCheckStore } from '@/store/checkStore';
import { ElMessage, ElMessageBox } from "element-plus";
import { BoxInfoListType, IntListType, IntType } from "@/comm/property";
import { Box } from "@/components/Canvas/Box";
import { useInteractionStore } from '@/store/interactionStore'
import AutoPalletTool from '../AutoPalletTool.vue';
import svgIcon from '@/components/svg-icon'
import { i18n } from '@/locales';
const { t } = i18n.global

const props = defineProps<{ modelValue: boolean }>()
const emits = defineEmits(['update:modelValue', 'confirm'])

const interactionStore = useInteractionStore()
const stackStore = useStackStore()
const stackState = stackStore.$state

const palletStore = usePalletStore()
// 产品规格是否相同
const isSameProduct = palletStore.isSameProduct
// 单线 & 双线产品相同 => 显示一个托盘（默认使用left）
// 双线产品不同 => 托盘可切换
let palletState = palletStore.left
// 当前托盘
const activePallet = ref<'left' | 'right'>('left')
const handleChangePallet = () => {
  init()
  if(activePallet.value === 'right'){
    palletState = palletStore.right
  } else {
    palletState = palletStore.left
  }
  current.value = 'a'
}

// 离开前保存当前tab数据
const handleTabLeave = () => {
  save()
}

const autoToolRef = ref(null)
const autoPalletVisible = ref(false)

const current = ref('a')
const tab = ref('shape')

const offset = ref(palletState.layerTolerance)
const layerNum = ref(palletState.layerNumber)
const beginStack = ref(palletState.beginStack)
const layerTypes = ref<number[]>(palletState.layerTypes)
const draw = ref()
const d1 = ref(palletState.d1)
const d2 = ref(palletState.d2)
const gapA = ref(palletState.gapA)
const gapB = ref(palletState.gapB)

function beginStackChange() {
  palletStore.setParams( 
    activePallet.value,
    { beginStack: beginStack.value }
  )
}

// 箱包间距
function boxesGapChange() {
  palletStore.setParams( 
    activePallet.value,
    { gapA:gapA.value,
      gapB:gapB.value
    }
  )
}
// 步进调整间隙 是否开启多选
const isChecked = ref(false)
function handleClickStepButton() {
  isChecked.value = !isChecked.value

  const instance = draw.value
  const boxList = current.value === 'b' ? stackState.stackB.list : stackState.stackA.list
  // 关闭时清除画布多选操作
  if(!isChecked.value){
    boxList.forEach(box => {
      box.multiSelected = false
    })
  } else {
    // 开启时，取消单选
    const cur = boxList.find(box => box.selected)
    if(cur){
      cur.selected = false
    }
  }
  instance.cancelChecked(isChecked.value)
  // instance.filter()
  instance.render()
}

const gapDeg = ref(-1)
function changeGapDeg(d) {
  gapDeg.value = d
  // 开启步进
  if(isChecked.value){
    const gap = current.value === 'b' ? gapB.value : gapA.value
    const boxList = current.value === 'b' ? stackState.stackB.list.filter(item => item.multiSelected) : stackState.stackA.list.filter(item => item.multiSelected)
    let xc = 0
    let yc = 0
    let boundingBox = [0, 0, 0, 0]
    const instance = draw.value
    // gap不为0 & 多选列表不为空
    if(gap && boxList.length > 0){
      // 设置 xc,yc,boundingBox
      if(gapDeg.value === 0){
        yc = -gap
        boundingBox = [0, -gap, 0, -gap]
      } else if(gapDeg.value ===90){
        xc = gap
        boundingBox = [gap, 0, gap, 0]
      } else if(gapDeg.value === 180){
        yc = gap
        boundingBox = [0, gap, 0, gap]
      } else if(gapDeg.value === 270){
        xc = -gap
        boundingBox = [-gap, 0, -gap, 0]
      } else {
        return false
      }
      boxList.forEach(box => {
        box.option.xc += xc
        box.option.yc += yc
        box.option.boundingBox = box.option.boundingBox.map((item, index) => {
          return item += boundingBox[index]
        })
        // 检测是否与其他箱子重叠
        box.option.cover = instance.isOverlapping(box, boxList)
        box.option.out = !instance.isInsideBoundary(box)
      })
      // 刷新画布
      instance.updateBoard(d1.value, d2.value)
      instance.render()
    } else {
      ElMessage(t('message.selectBoxAndGap'))
    }
  } else {
    ElMessage(t('message.selectGapMode'))
    return
  }
}

function handleEmit(newValue) {
  isChecked.value = newValue
  gapDeg.value = -1
}

// 垛层发生变化
function layerChange(v) {
  if (layerTypes.value.length > layerNum.value) {
    while(layerTypes.value.length > layerNum.value){
      layerTypes.value.pop()
    }
  } else {
    while (layerTypes.value.length < layerNum.value) {
      if(layerNum.value % 2 === 0) {
        layerTypes.value.push(2)
      } else {
        layerTypes.value.push(1)
      }
    }
  }
}

// 未保存的栈板数据
const defaultStack = {
  d1: d1.value,
  d2: d2.value
}

// 从后端获取垛型信息并显示
function init() {
  GetPallectConfig(activePallet.value).then(res => {
    const params = res.property_out.value?.params?.value
    d1.value = params?.d1value?.value
    d2.value = params?.d2value?.value
    layerNum.value = params?.layerNumber?.value
    offset.value = params?.layerTolerance?.value
    layerTypes.value = params?.layerTypes?.value
    
    gapA.value = params?.gapA?.value
    gapB.value = params?.gapB?.value
    beginStack.value = params?.beginStack?.value

    defaultStack.d1 = d1.value
    defaultStack.d2 = d2.value

    // console.log(defaultStack)
    palletStore.setParams(activePallet.value, {
        d1: d1.value, d2: d1.value,
        layerNumber: layerNum.value,
        layerTolerance: offset.value,
        layerTypes: layerTypes.value,
        beginStack: beginStack.value,
        gapA: gapA.value,
        gapB: gapB.value,
    })

    const direct = palletState.direct
    
    const borderA = [params?.pallectAUpDis?.value, params?.pallectALeftDis?.value, params?.pallectADownDis?.value, params?.pallectARightDis?.value]
    const borderB = [params?.pallectBUpDis?.value, params?.pallectBLeftDis?.value, params?.pallectBDownDis?.value, params?.pallectBRightDis?.value]
    const a = params?.boxListA?.value?.map(item => {
      const box = new Box({
        xc:item.yc,
        yc:item.xc,
        width:item.width,
        height:item.height,
        deg:item.deg,
        depth:item.depth,
        direct: direct
      })
      // box.uuid = item.uuid
      return box
    })
    const b = params?.boxListB?.value?.map(item => {
      const box = new Box({
        xc:item.yc,
        yc:item.xc,
        width:item.width,
        height:item.height,
        deg:item.deg,
        depth:item.depth,
        direct: direct
      })
      box.uuid = item.uuid
      return box
    })
    stackStore.setStack({list:a,isBorder:true,border:borderA},{list:b,isBorder:true,border:borderB})
    draw.value.init()
    draw.value.setStack()
    draw.value.updateBoard(defaultStack.d1, defaultStack.d2)
    // instance.filter()
    draw.value.render()
  })
}

onMounted(() => {
  init()
})

// 检查垛型设置是否正常
// 若A垛被使用，则A垛箱子不能为空；若B垛被使用，B垛箱子不能为空
function checkPallet() {
  const aLen = stackState.stackA.list.length
  const bLen = stackState.stackB.list.length

  if(layerTypes.value.includes(1) && aLen === 0) {
    ElMessageBox.alert(t('pallet.checkAHint'), t('common.warn'))
    return false
  }
  if(layerTypes.value.includes(2) && bLen === 0) {
    ElMessageBox.alert(t('pallet.checkBHint'), t('common.warn'))
    return false
  }
  return true
}

// 检查箱子大小是否与垛型数据对应
function checkPalletBox() {
  const lenA = stackState.stackA.list.length
  for(let i=0; i<lenA; i++) {
    const box = stackState.stackA.list[i]
    if(box.width != palletState.l1 && box.width != palletState.l2) return false
    if(box.height != palletState.l1 && box.height != palletState.l2) return false
  }

  const lenB = stackState.stackB.list.length
  for(let i=0; i<lenB; i++) {
    const box = stackState.stackB.list[i]
    if(box.width != palletState.l1 && box.width != palletState.l2) return false
    if(box.height != palletState.l1 && box.height != palletState.l2) return false
  }
  return true
}

// 取消设置
function cancel() {
  ElMessageBox.confirm(t('pallet.confirmExitPalletTool'), t('common.hint')).then(() => {
    // 恢复默认大小
    defaultStack.d1 = d1.value
    defaultStack.d2 = d2.value
    
    palletStore.setParams(activePallet.value,{d1: defaultStack.d1, d2: defaultStack.d2})
    const instance = draw.value
    instance.updateBoard(defaultStack.d1, defaultStack.d2)
    // instance.filter()
    instance.render()

    emits('update:modelValue',false)
  })
}

// 可达性检测
const checkStore = useCheckStore()
function confirmStack(){
  checkStore.detectReachability().then(res => {
    if(!checkStore.checkResult) {
      ElMessageBox.alert(t('message.detectPalletFailed'))
    }
  })
}

// 应用垛型设置
function confirm(){
  if(!checkPallet()) {
    return
  }

  ElMessageBox.confirm(t('pallet.confirmChangePallet'), t('common.hint')).then(() => {

    const params:PalletParams = {
      gapA:new IntType(gapA.value),
      gapB:new IntType(gapB.value),
      beginStack:new IntType(beginStack.value),
      d1value:new IntType(d1.value),
      d2value:new IntType(d2.value),
      pallectAUpDis:new IntType(stackState.stackA.border[0]),
      pallectALeftDis:new IntType(stackState.stackA.border[1]),
      pallectADownDis:new IntType(stackState.stackA.border[2]),
      pallectARightDis:new IntType(stackState.stackA.border[3]),
      
      pallectBUpDis:new IntType(stackState.stackB.border[0]),
      pallectBLeftDis:new IntType(stackState.stackB.border[1]),
      pallectBDownDis:new IntType(stackState.stackB.border[2]),
      pallectBRightDis:new IntType(stackState.stackB.border[3]),
      layerTolerance:new IntType(offset.value),
      layerNumber:new IntType(layerNum.value),
      layerTypes:new IntListType(layerTypes.value),
      boxListA: new BoxInfoListType(stackState.stackA.list.map((box:Box) => {
        box.computeBoundingBox()
        return {
          uuid:box.uuid,
          xc: box.option.yc,
          yc: box.option.xc,
          width:box.option.width,
          height:box.option.height,
          depth: box.option.depth,
          deg:box.option.deg,
          boundingBox:box.option.boundingBox,
          xp:[],  //
          xn:[] ,// x-方向的相邻箱子
          yp:[] ,// y+方向的箱子
          yn:[], // y-方向的箱子
          checkSuccess:true // 可达性检测是否成功,未可达性检测时可忽略
        }
      })),
      boxListB: new BoxInfoListType(stackState.stackB.list.map((box:Box) => {
        box.computeBoundingBox()
        return {
          uuid:box.uuid,
          xc:box.option.yc,
          yc:box.option.xc,
          width:box.option.width,
          height:box.option.height,
          depth: box.option.depth,
          deg:box.option.deg,
          boundingBox:box.option.boundingBox,
          xp:[],  //
          xn:[] ,// x-方向的相邻箱子
          yp:[] ,// y+方向的箱子
          yn:[], // y-方向的箱子
          checkSuccess:true // 可达性检测是否成功,未可达性检测时可忽略
        }
      })),
    }
    SetPallectConfig(params, activePallet.value).then(() => {
      ElMessage.success(t('message.saveSuccess'))
      emits('update:modelValue',false)
      // emits('confirm')
      confirmStack()
      // 重置标志
      interactionStore.setBoxParamNeedSync(false)

      defaultStack.d1 = d1.value
      defaultStack.d2 = d2.value
    }).catch(() => {
      ElMessage.error(t('message.saveFailed'))
    })
  })
}

// 边距发生变化
function borderChange() {
  palletStore.setParams(activePallet.value, {d1:d1.value, d2:d2.value})
  const instance = draw.value
  instance.updateBoard(d1.value, d2.value)
  instance.render()
}


// 栈板大小发生变化
function stackChange() {
  palletStore.setParams(activePallet.value, {d1:d1.value, d2:d2.value})
  const instance = draw.value
  instance.updateBoard(d1.value, d2.value)
  // instance.filter()
  instance.render()
}

// 当前选中的垛型发生变化
function currentChange() {
  const instance = draw.value
  instance.render()
}

// 打开自动排垛工具
function openAutoPallet() {
  autoPalletVisible.value = true
  nextTick(() => {
    if(autoToolRef.value && autoToolRef.value.init) {
      autoToolRef.value.init({d1: d1.value, d2: d2.value})
    }
  })
}

// 关闭自动排垛工具
function closeAutoPallet() {
  autoPalletVisible.value = false
}

// 自动排垛工具结果生效
function confirmAutoPallet(data) {
  autoPalletVisible.value = false
  const { listA, listB, layers } = data
  //垛型信息
  stackStore.setStack({list: listA, isBorder:true, border: stackStore.stackA.border},{list: listB, isBorder:true, border: stackStore.stackB.border})
  //垛层信息
  layerNum.value = layers
  layerTypes.value = []
  for(let i=0; i<layers; i++) {
    if(i%2 === 0) {
      layerTypes.value.push(1)
    } else {
      layerTypes.value.push(2)
    }
  }
  // 显示
  draw.value.setStack()
  draw.value.updateBoard(d1.value, d2.value)
  // instance.filter()
  draw.value.render()
}

function save() {
  const boxHeight = palletState.depth
  const params:PalletParams = {
    gapA:new IntType(gapA.value),
    gapB:new IntType(gapB.value),
    beginStack: new IntType(beginStack.value),

    d1value:new IntType(d1.value),
    d2value:new IntType(d2.value),
    pallectAUpDis:new IntType(stackState.stackA.border[0]),
    pallectALeftDis:new IntType(stackState.stackA.border[1]),
    pallectADownDis:new IntType(stackState.stackA.border[2]),
    pallectARightDis:new IntType(stackState.stackA.border[3]),
    
    pallectBUpDis:new IntType(stackState.stackB.border[0]),
    pallectBLeftDis:new IntType(stackState.stackB.border[1]),
    pallectBDownDis:new IntType(stackState.stackB.border[2]),
    pallectBRightDis:new IntType(stackState.stackB.border[3]),
    layerTolerance:new IntType(offset.value),
    layerNumber:new IntType(layerNum.value),
    layerTypes:new IntListType(layerTypes.value),
    boxListA: new BoxInfoListType(stackState.stackA.list.map((box:Box) => {
      box.computeBoundingBox()
      return {
        uuid:box.uuid,
        xc: box.option.yc,
        yc: box.option.xc,
        width:box.option.width,
        height:box.option.height,
        depth: boxHeight,
        deg:box.option.deg,
        boundingBox:box.option.boundingBox,
        xp:[],  //
        xn:[] ,// x-方向的相邻箱子
        yp:[] ,// y+方向的箱子
        yn:[], // y-方向的箱子
        checkSuccess:true // 可达性检测是否成功,未可达性检测时可忽略
      }
    })),
    boxListB: new BoxInfoListType(stackState.stackB.list.map((box:Box) => {
      box.computeBoundingBox()
      return {
        uuid:box.uuid,
        xc:box.option.yc,
        yc:box.option.xc,
        width:box.option.width,
        height:box.option.height,
        depth: boxHeight,
        deg:box.option.deg,
        boundingBox:box.option.boundingBox,
        xp:[],  //
        xn:[] ,// x-方向的相邻箱子
        yp:[] ,// y+方向的箱子
        yn:[], // y-方向的箱子
        checkSuccess:true // 可达性检测是否成功,未可达性检测时可忽略
      }
    })),
  }
  return SetPallectConfig(params, activePallet.value).then(() => {
    ElMessage.success(t('message.saveSuccess'))
    emits('update:modelValue',false)
    // emits('confirm')
    // 可达性检测
    confirmStack()
    // 箱子长宽参数和垛型匹配
    if(!checkPalletBox()) {
      ElMessageBox.alert(t('message.checkBoxParamsFailed'))
    }
    // 重置标志
    interactionStore.setBoxParamNeedSync(false)

    defaultStack.d1 = d1.value
    defaultStack.d2 = d2.value  

    confirmReset()
  })
}

// 初始化检测
const visible = ref(true)
function open(){
  visible.value = true
  // 检测第一次打开时获取垛型初始化
  if(!interactionStore.shapeInited) {
    init()
    interactionStore.setShapeInit(true)
  }
  else if(interactionStore.boxParamNeedSync) {
    init()
    interactionStore.setBoxParamNeedSync(false)
  }
}

const confirmResetVisible = ref(false)
const reset = () => {
  confirmResetVisible.value = true
}
const confirmReset = () => {
  confirmResetVisible.value = false
  // 清除画布选中操作
  // 重置多选操作
  isChecked.value = false
  gapDeg.value = -1
  draw.value.handleReset(isChecked.value)
  // 初始化
  init()
}
const cancelReset = () => {
  confirmResetVisible.value = false
}


defineExpose({
  init,
  save,
  checkPallet,
  checkPalletBox,
  open
})
</script>

<style lang="scss" scoped>
@import '@/scss/mixin.scss';
@include scrollbar;
.input {
  display: flex;
  margin-bottom:15px;
  align-items: center;
  .label {
    flex: 1;
    text-align: left;
    // color: #666;
  }
  .value {
    flex: 2
  }
  .el-select {
    width: 150px;
  }
}
.scale{
  transform: scale(0.7);
}
.stack-config {
  width: calc(100% - 10px);
  height: 100%;
  overflow: hidden;
  .demo-tabs {
    :deep(.el-tabs__item.is-top:nth-child(2)) {
        padding-left: 20px;
    }
    :deep(.el-tabs__item.is-top) {
      font-size: 18px;
    }
  }
  .stack-title{
    border-bottom: 1px solid #e8e9ee;
    text-align: left;
    padding: 0 0 10px 50px;
    font-size: 18px;
  }
  .content {
    display: flex;
    height: calc(100% - 0px);
    box-sizing: border-box;
    background: white;
    // margin: 10px;
    padding-top: 10px;
    .left {
      box-sizing: border-box;
      flex: 0 0 460px;
      padding: 10px;
    }
    .right {
      flex: 1;
      padding-top: 10px;
      .border {
        height: 1px;
        background: #e8e9ee;
        margin: 5px 0 15px 0;
      }
      .layer {
        display: flex;
        justify-content: space-between;
        .item{
          display:flex;
          align-items: center;
          margin-bottom: 10px;
          // .label{
          //   padding-right: 5px;
          // }
          .input-number{
            width: 120px;
          }
        }
      }
      .adjust-gap {
        display: flex;
        justify-content: space-between;
        height: 55px;
        .gap-button{
          height: 40px;
          width: 130px;
          font-size: 16px;
          color: #2c3e50;
          border-color: #999;
        }
        .list {
          display:flex;
          align-items: center;
          width: 370px;
          border: 1px solid #999;
          border-radius: 5px;
          .list-button{
            padding: 5px;
            margin: 15px;
            height: 36px;
          }
          .bg-highlight{
            background: yellowgreen;
            color: #fff;
          }
          .list-item {
            // vertical-align: top;
            // display: inline-block;
            width: 48px;
            height: 48px;
            margin-right: 15px;
            cursor: pointer;
            &:last-child {
              margin-right: 0;
            }
          }
        }
      }
      .margin-config {
        .margin-title {
          margin: 20px 0 15px 0;
          text-align: left;
        }
      }
      .auto-pallet{
        display: flex;
        justify-content: space-between;
        margin-top: 10px;
        .auto-button{
          width: 150px;
          font-size: 16px;
        }
        .start-type{
          display: flex;
          justify-content: center;
          align-items: center;
          border: 1px solid #999;
          border-radius: 5px;
          padding: 0 10px;
          .type-title{
            margin-right: 10px;
          }
          .type-radio{
            display: flex;
            justify-content: center;
            align-items: center;
            height: 30px;
          }
        }
      }
      .save-button{
        margin-top: 25px;
        text-align: right;
      }
    }
  }
  .reset-attention{
    color: red;
    font-size: 18px;
  }
}
</style>