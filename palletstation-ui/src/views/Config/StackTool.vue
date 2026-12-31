<template>
  <div class="stack-wrapper">
    <div class="content">
      <div class="left">
        <draw-area ref="draw" :current="current" :width="460" :height="460"></draw-area>
        <div class="hint"></div>
      </div>
      <div class="right">
        <el-tabs v-model="tab">
          <el-tab-pane :label="$t('pallet.palletType')" name="shape">
            <div class="config-title">{{ $t('pallet.stackConfig') }}</div>
            <div class="config-item stack-config">
              
              <div class="config-item-content">
                <div class="item">
                  <div class="label">D1(mm)</div>
                  <div class="value">
                    <number-input @change="stackChange" v-model="d1" :max="5000" :min="1"
                                  :input-type="1"></number-input>
                  </div>
                </div>
                <div class="item">
                  <div class="label">D2(mm)</div>
                  <div class="value">
                    <number-input @change="stackChange" v-model="d2" :max="5000" :min="1"
                                  :input-type="1"></number-input>
                  </div>
                </div>
              </div>
              <div style="margin-top: -20px;">
                <img width="180" src="../../assets/stack.jpg"/>
              </div>
            </div>
            <div class="border"></div>
            <div class="config-title">
              <div class="title">{{ $t('pallet.palletTypeConfig') }}</div>
            </div>
            <div class="input" style="margin-bottom: 15px;">
              <div class="label">{{ $t('pallet.palletGenerate') }}</div>
              <div class="value">
                <dc-button size="small" type="success" @click="openAutoPallet">{{ $t('pallet.autoPallet') }}</dc-button>
              </div>
            </div>
            <div class="input">
              <div class="label">{{ $t('pallet.currType') }}</div>
              <div class="value">
                <el-select v-model="current" @change="currentChange">
                  <el-option
                      :label="`A ${$t('pallet.pallet')}`"
                      value="a">
                  </el-option>
                  <el-option
                      :label="`B ${$t('pallet.pallet')}`"
                      value="b">
                  </el-option>
                </el-select>
              </div>
            </div>
            <div class="input">
              <div class="label">{{ $t('pallet.topMargin') }}(mm)</div>
              <div class="value">
                <number-input v-if="current==='a'" @change="borderChange"
                              v-model="stackState.stackA.border[0]"></number-input>
                <number-input v-if="current==='b'" @change="borderChange"
                              v-model="stackState.stackB.border[0]"></number-input>
              </div>
            </div>
            <div class="input">
              <div class="label">{{ $t('pallet.bottomMargin') }}(mm)</div>
              <div class="value">
                <number-input v-if="current==='a'" @change="borderChange"
                              v-model="stackState.stackA.border[2]"></number-input>
                <number-input v-if="current==='b'" @change="borderChange"
                              v-model="stackState.stackB.border[2]"></number-input>
              </div>
            </div>
            <div class="input">
              <div class="label">{{ $t('pallet.leftMargin') }}(mm)</div>
              <div class="value">
                <number-input v-if="current==='a'" @change="borderChange"
                              v-model="stackState.stackA.border[1]"></number-input>
                <number-input v-if="current==='b'" @change="borderChange"
                              v-model="stackState.stackB.border[1]"></number-input>
              </div>
            </div>
            <div class="input">
              <div class="label">{{ $t('pallet.rightMargin') }}(mm)</div>
              <div class="value">
                <number-input v-if="current==='a'" @change="borderChange"
                              v-model="stackState.stackA.border[3]"></number-input>
                <number-input v-if="current==='b'" @change="borderChange"
                              v-model="stackState.stackB.border[3]"></number-input>
              </div>
            </div>
          </el-tab-pane>
          <el-tab-pane :label="$t('pallet.palletLayer')" name="layer">
            <div class="config-title">{{ $t('pallet.layerConfig') }}</div>
            <div class="config-item">
              <!-- <div class="title">{{ $t('pallet.layerConfig') }}</div> -->
              <div class="config-item-content">
                <div class="item">
                  <div class="label">{{ $t('pallet.layerTolerance') }}(mm)</div>
                  <number-input v-model="offset" :input-type="1"></number-input>
                </div>
                <div class="item">
                  <div class="label">{{ $t('pallet.layers') }}</div>
                  <number-input v-model="layerNum" @change="layerChange" :min="1" :input-type="1"></number-input>
                </div>
              </div>
            </div>
            <div class="layer-container">
              <div class="layer-item">
                <div class="layer">{{ $t('pallet.layerNo') }}</div>
                <div class="layer">A {{ $t('pallet.palletType') }}</div>
                <div class="layer">B {{ $t('pallet.palletType') }}</div>
              </div>
              <div class="layer-item" v-for="(item, idx) in layerNum" :key="idx">
                <div class="layer">{{ layerNum - idx }}</div>
                <div class="layer">
                  <dc-radio v-model="layerTypes[layerNum-1-idx]" :label="1">&nbsp;</dc-radio>
                </div>
                <div class="layer">
                  <dc-radio v-model="layerTypes[layerNum-1-idx]" :label="2">&nbsp;</dc-radio>
                </div>
              </div>
            </div>
          </el-tab-pane>
        </el-tabs>
      </div>
    </div>
    <!-- <div class="btn-wrapper">
      <div class="left">
        <large-button type="warn" @click="cancel">{{ $t('action.cancel') }}</large-button>
      </div>
      <div class="center"></div>
      <div class="right">
        <large-button type="success" @click="confirm">{{ $t('action.confirm') }}</large-button>
      </div>
    </div> -->
  </div>
  <auto-pallet-tool ref="autoToolRef" v-if="autoPalletVisible" @cancel="closeAutoPallet" @confirm="confirmAutoPallet"></auto-pallet-tool>
</template>

<script lang="ts" setup>
import drawArea from '@/components/Canvas/index.vue'
import { ref, defineProps, defineEmits, defineExpose, onMounted, nextTick } from 'vue'
import numberInput from '@/components/number-input'
import { usePalletStore } from "@/store/palletStore";
import { GetPallectConfig, PalletParams, SetPallectConfig } from "@/comm/module/config";
import { useStackStore } from "@/store/stackStore";
import { ElMessage, ElMessageBox } from "element-plus";
import { BoxInfoListType, IntListType, IntType } from "@/comm/property";
import { Box } from "@/components/Canvas/Box";
import { useInteractionStore } from '@/store/interactionStore'
import AutoPalletTool from './AutoPalletTool.vue';
import { i18n } from '@/locales';
const { t } = i18n.global

const props = defineProps<{ modelValue: boolean }>()
const emits = defineEmits(['update:modelValue', 'confirm'])

const interactionStore = useInteractionStore()
const stackStore = useStackStore()
const stackState = stackStore.$state

const palletStore = usePalletStore()
const palletState = palletStore.left

const autoToolRef = ref(null)
const autoPalletVisible = ref(false)

const current = ref('a')
const tab = ref('shape')

const offset = ref(palletState.layerTolerance)
const layerNum = ref(palletState.layerNumber)
const layerTypes = ref<number[]>(palletState.layerTypes)
const draw = ref()
const d1 = ref(palletState.d1)
const d2 = ref(palletState.d2)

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

// 从后断获取垛型信息并显示
function init() {
  GetPallectConfig().then(res => {
    const params = res.property_out.value.params.value
    d1.value = params.d1value.value
    d2.value = params.d2value.value
    layerNum.value = params.layerNumber.value
    offset.value = params.layerTolerance.value
    layerTypes.value = params.layerTypes.value

    defaultStack.d1 = d1.value
    defaultStack.d2 = d2.value

    // console.log(defaultStack)

    palletStore.setParams('left',{ 
      d1: d1.value, d2: d1.value,
      layerNumber: layerNum.value,
      layerTolerance: offset.value,
      layerTypes: layerTypes.value
    })

    const direct = palletState.direct
    
    const borderA = [params.pallectAUpDis.value, params.pallectALeftDis.value, params.pallectADownDis.value, params.pallectARightDis.value]
    const borderB = [params.pallectBUpDis.value, params.pallectBLeftDis.value, params.pallectBDownDis.value, params.pallectBRightDis.value]
    const a = params.boxListA.value.map(item => {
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
    const b = params.boxListB.value.map(item => {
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
  console.log("stack tool init")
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
    
    palletStore.setParams('left',{d1: defaultStack.d1, d2: defaultStack.d2})
    const instance = draw.value
    instance.updateBoard(defaultStack.d1, defaultStack.d2)
    // instance.filter()
    instance.render()

    emits('update:modelValue',false)
  })
}

// 应用垛型设置
function confirm(){
  if(!checkPallet()) {
    return
  }

  ElMessageBox.confirm(t('pallet.confirmChangePallet'), t('common.hint')).then(() => {

    const params:PalletParams = {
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
    SetPallectConfig(params).then(() => {
      ElMessage.success(t('message.saveSuccess'))
      emits('update:modelValue',false)
      emits('confirm')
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
  palletStore.setParams('left',{d1:d1.value, d2:d2.value})
  const instance = draw.value
  instance.updateBoard(d1.value, d2.value)
  instance.render()
}

// 栈板大小发生变化
function stackChange() {
  palletStore.setParams('left',{d1:d1.value, d2:d2.value})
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
  console.log("boxHeight: ", boxHeight)
  const params:PalletParams = {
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
  return SetPallectConfig(params).then(() => {
    // ElMessage.success(t('message.saveSuccess'))
    emits('update:modelValue',false)
    emits('confirm')
    // 重置标志
    interactionStore.setBoxParamNeedSync(false)

    defaultStack.d1 = d1.value
    defaultStack.d2 = d2.value
  })
}

defineExpose({
  init,
  save,
  checkPallet,
  checkPalletBox
})
</script>

<style scoped lang="scss">
@import '@/scss/mixin.scss';
@include scrollbar;
.input {
  display: flex;
  margin-bottom: 5px;
  align-items: center;
  .label {
    flex: 1;
    text-align: left;
    color: #666;
  }

  .value {
    flex: 2
  }
  .el-select {
    width: 150px;
  }
}
.el-tabs {
  height: 100%;
  #pane-layer {
    height: 100%;
  }
  :deep(.el-tabs__content) {
    height: calc(100% - 50px);
  }
}

.layer-container {
  width: 100%;
  font-size: 14px;
  text-align: left;
  overflow: auto;
  height: calc(100% - 140px);
  margin-top: 10px;
  .layer-item {
    display: flex;
    height: 30px;
    line-height: 30px;
    .layer {
      width: 120px;
    }
  }
}

.stack-wrapper {
  // position: fixed;
  // top: 0;
  // bottom: 0;
  // left: 0;
  // right: 0;
  // background: #e8e9ee;
  // z-index: 100;
  width: calc(100% - 10px);
  height: 100%;
  overflow: hidden;

  .content {
    display: flex;
    height: calc(100% - 0px);
    box-sizing: border-box;
    background: white;
    // margin: 10px;

    .left {
      box-sizing: border-box;
      flex: 0 0 460px;
      padding: 10px 10px;
    }
    .right {
      flex: 1;
      .config-title {
        flex: 1;
        text-align: left;
        font-weight: 700;
        font-size: 15px;
        margin-bottom: 10px;
      }
      .border {
        height: 1px;
        background: #e8e9ee;
        margin: 15px 0;
      }

      .config-item {
        display: flex;
        .title {
          flex: 1;
          text-align: left;
          font-weight: 700;
          font-size: 15px;
        }

        &-content {
          flex: 2;

          .item {
            display: flex;
            margin-bottom: 5px;
            align-items: center;
            text-align: left;
            .label {
              flex: 1;
              color: #666;
            }

            .value {
              flex: 2
            }
          }
        }
      }
      .stack-config {
        .config-item-content {
          // margin-top: 15px;
          text-align: left;
        }
      }
    }
  }
}

.btn-wrapper {
  display: flex;
  justify-content: space-between;
  height: 94px;
  line-height: 94px;
  padding: 0 20px;
  background: white;
  &.left {
    flex: 1;
    text-align: left;
  }

  &.center {
    flex: 1;
    text-align: center;
  }

  &.right {
    flex: 1;
    text-align: right;
  }
}
</style>
