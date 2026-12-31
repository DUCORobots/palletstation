<template>
  <div class="wrapper">
    <div class="content" v-show="step===0">
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.palletTypes') }}
        </div>
        <div class="config-content">
          <div class="item-option" v-for="(item, index) in PacketTypes" :key="index">
            <div class="icon-wrapper" :class="{'checked': palletType === item.value }" @click="palletType=item.value">
              <svg-icon :name="item.icon" size="85"/>
            </div>
            <div class="item-label">{{ item.label }}</div>
          </div>
        </div>
      </div>
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.boxDistribution') }}
        </div>
        <div class="config-content">
          <div class="item-option" v-for="(item, index) in AlignmentTypes" :key="index">
            <div class="icon-wrapper" :class="{'checked': alignment === item.value }" @click="alignment=item.value">
              <svg-icon :name="item.icon" size="85"/>
            </div>
            <div class="item-label">{{ item.label }}</div>
          </div>
        </div>
      </div>
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.positiveDir') }}
        </div>
        <div class="config-content">
          <div class="item-option" v-for="(item, index) in PositiveDirection" :key="index">
            <div class="icon-wrapper" :class="{'checked': positive === item.value }" @click="positive=item.value">
              <svg-icon :name="item.icon" size="85"/>
            </div>
            <div class="item-label">{{ item.label }}</div>
          </div>
        </div>
      </div>

      <div class="config-item">
        <div class="label">
          {{ $t('pallet.palletTypeAlign') }}
        </div>
        <div :class="'config-content config-height' + (alignment ? ' disabled' : '')">
          <dc-radio :label="1" v-model="isAlign">{{$t('common.true')}}</dc-radio>
          <dc-radio :label="0" v-model="isAlign" style="margin-left: 25px;">{{$t('common.false')}}</dc-radio>
        </div>
      </div>
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.selectPalletType')}}
        </div>
        <div class="config-content config-height">
          <dc-radio :label="0" v-model="isSameStack">{{$t('pallet.abAlternately')}}</dc-radio>
          <dc-radio :label="1" v-model="isSameStack" style="margin-left: 25px;">{{$t('pallet.wholeAType')}}</dc-radio>
          <dc-radio :label="2" v-model="isSameStack" style="margin-left: 25px;">{{$t('pallet.wholeBType')}}</dc-radio>
        </div>
      </div>
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.maxHeight') }}
        </div>
        <div class="config-content config-height">
          <dc-radio :label="0" v-model="heightMode">{{$t('pallet.auto')}}</dc-radio>
          <dc-radio :label="1" v-model="heightMode" style="margin-left: 25px;">{{$t('pallet.custom')}}</dc-radio>
          <number-input :min="0" :max="3000" v-model="maxHeight" :disabled="heightMode !== 1" style="margin-left: 10px;"></number-input><span style="margin-left: 10px;">mm</span>
        </div>
      </div>
      <div class="config-item">
        <div class="label">
          {{ $t('pallet.autoGap') }}
        </div>
        <div class="config-content config-height">
          <number-input :min="0" :max="3000" v-model="autoGap"></number-input><span style="margin-left: 10px;">mm</span>
        </div>
      </div>
    </div>
    <div class="content result" v-show="step===1">
      <div class="result-label">
        {{ $t('pallet.autoResult') }}
      </div>
      <div>
        <div class="result-stack">
          <div>
            <view-canvas v-if="canvasVisible" :width="400" :height="400" :box="listA" current="a" :d1="d1" :d2="d2" ref="leftCanvas"></view-canvas>
            <div class="label">{{ $t('pallet.typeA') }}</div>
          </div>
          <div style="margin-left: 20px;">
            <view-canvas v-if="canvasVisible" :width="400" :height="400" :box="listB" current="b" :d1="d1" :d2="d2" ref="rightCanvas"></view-canvas>
            <div class="label">{{ $t('pallet.typeB') }}</div>
          </div>
        </div>
        <div class="result-layer">
          <div class="item">
            <div class="item-label">{{ $t('pallet.layers') }}</div>
            <number-input :min="0" :max="maxLayers" v-model="layers"></number-input>
            <div class="desc">({{$t('pallet.max')}} {{maxLayers}} {{$t('pallet.layer')}})</div>
          </div>
          <div class="item">
            <div class="item-label">{{$t('pallet.palletHeight')}}</div>
            <div>{{ height }}mm</div>
          </div>
          <div class="item">
            <div class="item-label">{{ $t('pallet.boxPerPallet') }}</div>
            <div>{{ boxNum }}</div>
          </div>
        </div>
      </div>
    </div>
    <div class="btn-wrapper">
      <div class="left">
        <large-button type="warn" @click="cancel">{{$t('action.cancel')}}</large-button>
        <large-button type="warn"  v-show="step===1" @click="preStep">{{$t('action.prev')}}</large-button>
      </div>
      <div class="center"></div>
      <div class="right">
        <large-button v-show="step===0" type="success" @click="nextStep">{{$t('action.next')}}</large-button>
        <large-button v-show="step===1" type="success" @click="confirm">{{$t('action.confirm')}}</large-button>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import ViewCanvas from '@/components/Canvas/View.vue'
import { ref, defineProps, withDefaults, defineEmits, defineExpose, watch } from 'vue'
import { Box } from "@/components/Canvas/Box";
import { autoStack, GetAutoStrackConfig } from '@/comm/module/config'
import { usePalletStore } from "@/store/palletStore";
import { useStackStore } from "@/store/stackStore";
import { ElMessageBox } from 'element-plus';
import { i18n } from '@/locales';
const { t } = i18n.global

interface Props {
  activePallet: string
}

const props = withDefaults(defineProps<Props>(), {
  activePallet: 'left'
})

const palletStore = usePalletStore()
let palletState = palletStore.left
const stackStore = useStackStore()


// 垛型种类
const PacketTypes = [
  { label: t('pallet.chessboardPattern'), icon: 'chessboard-pattern', value: 0 },
  { label: t('pallet.rotaryPattern'), icon: 'rotary-pattern', value: 1 },
  { label: t('pallet.crosswisePattern'), icon: 'crosswise-pattern', value: 2 },
]

// 对齐模式
const AlignmentTypes = [
  { label: t('pallet.alignmentCenter'), icon: 'center', value: 0 },
  { label: t('pallet.alignmentStretch'), icon: 'stretch', value: 1 },
]

// 正面方向
const PositiveDirection = [
  { label: t('pallet.positiveUniform'), icon: 'uniform', value: 0 },
  { label: t('pallet.positiveOutward'), icon: 'outward', value: 1 },
]

const emits = defineEmits(['cancel', 'confirm'])

const step = ref(0)
const canvasVisible = ref(false)

const generated = ref(false)

const d1 = ref(1000)
const d2 = ref(1000)

const palletType = ref(0)
const alignment = ref(0)
const positive = ref(0)
const heightMode = ref(0)
const maxHeight = ref(1900)

// A、B垛型是否相同：0不同、1全是A、2全是B
const isSameStack = ref(0)
// 边缘是否对齐：0否、1是
const isAlign = ref(0)
// 自动排垛间隙
const autoGap = ref(0)

// A垛箱子
const listA = ref<Box[]>([])
// B垛箱子
const listB = ref<Box[]>([])
// 层数
const layers = ref(0)
// 最大层数
const maxLayers = ref(0)
// 垛高度
const height = ref(0)
// 每垛箱数
const boxNum = ref(0)
// A垛个数
const layerACount = ref(0)
// B垛个数
const layerBCount = ref(0)

const cancel = () => {
  emits('cancel')
}

watch(() => layers.value, () => {
  height.value =  layers.value * palletState.depth
  // b垛型层数
  const bLayers = Math.floor(layers.value / 2)
  boxNum.value =  bLayers * layerBCount.value + (layers.value - bLayers) * layerACount.value
})

const getInitConfig = () => {
  GetAutoStrackConfig().then(res => {
    const stackConfig = res?.property_out?.value
    palletType.value = stackConfig?.pack_type?.value || 0
    alignment.value = stackConfig?.alignment?.value || 0
    positive.value = stackConfig?.positive_direction?.value || 0
    autoGap.value = stackConfig?.auto_gap?.value || 0
    isAlign.value = stackConfig?.is_align?.value || 0
    isSameStack.value = stackConfig?.is_same_stack?.value || 0
    heightMode.value = stackConfig?.mode?.value || 0
    maxHeight.value = stackConfig?.height?.value || 1900
  })
}

const nextStep = () => {
  step.value = step.value + 1

  const params = {
    palletType: props.activePallet,
    type: palletType.value,
    alignment: alignment.value,
    positive: positive.value,
    maxHeight: {
      mode: heightMode.value,
      height: maxHeight.value
    },
    isSameStack: isSameStack.value,
    isAlign: isAlign.value,
    autoGap: autoGap.value,
    d1: d1.value,
    d2: d2.value,
    palletA: stackStore.stackA.border,
    palletB: stackStore.stackB.border
  }
  autoStack(params).then(res => {
    const result = res.property_out.value.stack_result.value
    layers.value = result.layers.value
    maxLayers.value = result.layers.value
    height.value = result.height.value
    boxNum.value = result.box_num.value

    const direct = palletState.direct

    const transform = direct === 3 || direct === 4

    listA.value = result.boxListA.value.map(item =>  {
      const box = new Box({
        xc:item.yc,
        yc:item.xc,
        width:transform? item.height : item.width,
        height:transform? item.width :  item.height,
        deg:item.deg,
        depth:item.depth,
        direct: direct
      })
      box.uuid = item.uuid
      return box
    })

    listB.value = result.boxListB.value.map(item => {
      const box = new Box({
        xc:item.yc,
        yc:item.xc,
        width:transform?item.height : item.width,
        height:transform? item.width :  item.height,
        deg:item.deg,
        depth:item.depth,
        direct: direct
      })
      box.uuid = item.uuid
      return box
    })

    layerACount.value = listA.value.length
    layerBCount.value = listB.value.length

    generated.value = true

    // 若最大层数为0，表示生成的垛型均不可达，提示用户，手动做修改
    if(maxLayers.value === 0) {
      ElMessageBox.alert(t('pallet.layoutApproachHint'))
    }
  })
}

const preStep = () => {
  if(step.value> 0) step.value = step.value - 1
}

const confirm = () => {
  if(!generated.value) return
  ElMessageBox.confirm(t('pallet.confirmApplyLayout'), t('common.hint')).then(() => {
    emits('confirm', { listA: listA.value, listB: listB.value, layers: layers.value })
  })
}

const init = (params) => {
  d1.value = params.d1
  d2.value = params.d2
  canvasVisible.value = true

  palletState = props.activePallet === 'right' ? palletStore.right : palletStore.left

  getInitConfig()
}

defineExpose({
  init
})

</script>

<style lang="scss" scoped>
.wrapper {
  position: fixed;
  top: 0;
  bottom: 0;
  left: 0;
  right: 0;
  background: #e8e9ee;
  z-index: 100;
  overflow: hidden;
  .content {
    height: calc(100% - 114px);
    box-sizing: border-box;
    background: white;
    margin: 10px;
    padding: 10px 20px;
    border-radius: 4px;
    .config-item {
      display: flex;
      margin-bottom: 8px;
      &:last-child {
        margin-bottom: 0;
      }
      .label {
        width: 160px;
        margin-top: 10px;
        font-size: 20px;
        font-weight: 500;
        text-align: left;
        color: #333333;
      }
      .config-content {
        display: flex;
        &.disabled{
          pointer-events: none;
          opacity: 0.5;
        }
        .item-option {
          margin-left: 60px;
          &:first-child {
            margin-left: 0;
          }
          .icon-wrapper {
            width: 95px;
            height: 95px;
            cursor: pointer;
            &.checked {
              background-color: #00c700;
              border-radius: 8px;
            }
            .svg-icon {
              margin: 5px;
            }
          }
          .item-label {
            font-size: 11px;
            font-weight: 400;
            color: #0c0b22;
          }
        }
      }
      .config-height {
        margin-top: 10px;
      }
    }
  }
  .result {
    display: flex;
    .result-label {
      width: 100px;
      font-size: 20px;
      font-weight: 500;
      text-align: left;
      color: #333333;
    }
    .result-stack {
      display: flex;
      .label {
        margin-top: 5px;
        font-size: 14px;
        font-weight: 400;
        text-align: left;
        color: #0c0b22;
        text-align: center;
      }
    }
    .result-layer {
      margin-top: 20px;
    }
    .item {
      display: flex;
      align-items: center;
      margin-bottom: 10px;
      .item-label {
        width: 120px;
        font-size: 14px;
        font-weight: 700;
        text-align: left;
        color: #0c0b22;
      }
      .desc {
        margin-left: 10px;
        font-size: 14px;
        font-weight: 400;
        text-align: left;
        color: #666666;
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