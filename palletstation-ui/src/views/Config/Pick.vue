<template>
  <div class="config-item">
    <div class="title">{{ $t('pallet.pickWorkstation') }}</div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.pickWaitPoint') }}</div>
        <el-button class="btn"  @click="openTeach(1)">{{ $t('action.teach') }}</el-button>
        <press-button class="btn" @press="moveWait" @release="stop">{{ $t('action.moveHere') }}</press-button>
        <status-icon style="margin-left: 10px;" :is-able="pickWaitTeach"></status-icon>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.pickPoint') }}</div>
        <el-button class="btn" @click="openTeach(2)" >{{ $t('action.teach') }}</el-button>
        <press-button class="btn" @press="movePick" @release="stop">{{ $t('action.moveHere') }}</press-button>
        <status-icon style="margin-left: 10px;"  :is-able="pickTeach"></status-icon>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.pickLiftHeight') }}(mm)</div>
        <number-input v-model="pickHeight" :input-type="1" @change="setPickHeight"></number-input>
      </div>
    </div>
  </div>
  <div class="divide"></div>
  <div class="config-item">
    <div class="title">{{ $t('pallet.suckerConfig') }}</div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.maxWaitingTime') }}(ms)</div>
        <number-input :step="100" :max="10000" :min="0" v-model="pickDelay" :input-type="1"
          @change="setPickWait"></number-input>
      </div>
      <div class="content-item" v-if="suckerEnabled.length>1">
        <div class="desc">{{ $t('pallet.suckerPartition') }}</div>
        <span class="partition" v-for="(o, index) in suckerEnabled" :key="index">
          <span class="label">{{ `${$t('pallet.partition')}： ${suckerTags[index]}` }}</span>
          <dm-switch class="dm-switch"  v-model="suckerEnabled[index]" @change="changeSuckerEnabled(index)"></dm-switch>
        </span>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.manualOperation') }}</div>
        <el-button class="btn" @click="pick">{{ $t('pallet.pick') }}</el-button>
        <el-button class="btn" @click="release">{{ $t('pallet.release') }}</el-button>
      </div>
    </div>
  </div>
  <div class="divide"></div>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.boxConfig') }}
    </div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('common.length') }} L1[{{ $t('pallet.tcpXAxis') }}](mm)</div>
        <number-input @change="l1Change" v-model="l1" :max="5000" :min="1" :input-type="1"></number-input>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('common.length') }} L2[{{ $t('pallet.tcpYAxis') }}](mm)</div>
        <number-input @change="l2Change" v-model="l2" :max="5000" :min="1" :input-type="1"></number-input>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('common.height') }} H[{{ $t('pallet.tcpZAxis') }}](mm)</div>
        <number-input @change="hChange" v-model="depth" :max="5000" :min="1" :input-type="1"></number-input>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('common.mass') }}(kg)</div>
        <number-input @change="wChange" v-model="weight" :max="24" :min="1" :input-type="1"></number-input>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.positiveDirLabel') }}</div>
        <el-select v-model="direct" @change="dChange">
          <el-option :value="1" :label="$t('pallet.tcpXPositive')"></el-option>
          <el-option :value="2" :label="$t('pallet.tcpXNegative')"></el-option>
          <el-option :value="3" :label="$t('pallet.tcpYPositive')"></el-option>
          <el-option :value="4" :label="$t('pallet.tcpYNegative')"></el-option>
        </el-select>
      </div>
    </div>
    <div class="chart">
      <div class="left">
        <img width="130" height="130" src="../../assets/box.png"/>
        <div>{{ $t('pallet.suckerDirectionHint') }}</div>
      </div>
      <div style="margin-left:10px;">
        <img src="../../assets/box2.png"/>
        <div>{{ $t('pallet.suckerPosHint') }}</div>
      </div>
    </div>
  </div>

  <teach v-model="dialogVisible" @confirm="setTeach"></teach>
</template>

<script lang="ts" setup>
import numberInput from '@/components/number-input'
import teach from '@/components/Teach.vue'
import { useStatusStore } from "@/store/status";
import { ref, computed, onMounted } from 'vue'
import {
  ManualPick,
  ManualPut,
  MoveToPick,
  MoveToWaitPick,
  SaveCurrentPick,
  SaveCurrentWaitPick, SetBoxDirection,
  SetBoxH,
  SetBoxL1,
  SetBoxL2, SetBoxW,
  SetWaitPickHeight, SetWaitPickTime,
  SetSuckerEnabled, GetSuckerEnabled
} from "@/comm/module/config";
import { usePalletStore } from "@/store/palletStore";
import { useInteractionStore } from '@/store/interactionStore'
import { isEmptyPoint } from "@/utils";
import { stopMove } from '@/comm/module/teach';
import DmSwitch from '@/components/DSwitch.vue'
import { ElMessage } from 'element-plus';

const statusStore = useStatusStore()
const palletStore = usePalletStore()
const interactionStore = useInteractionStore()

const pallet = palletStore.$state
const state = statusStore.$state

const l1 = ref(palletStore.l1)
const l2 = ref(palletStore.l2)
const depth = ref(palletStore.depth)
const weight = ref(palletStore.weight)
const direct = ref(palletStore.direct)
const pickHeight = ref(state.pickUpHeight)
const pickDelay = ref(state.pickDelayTime)
const dialogVisible = ref(false)
const currentTeach = ref(1)

const suckerEnabled = ref([true])
const suckerTags = ref(['小', '中', '大'])

const pickWaitTeach = computed(() => {
  const point = statusStore.$state.pickWait_tcp
  return isEmptyPoint(point)
})
const pickTeach = computed(() => {
  const point = statusStore.$state.pick_tcp
  return isEmptyPoint(point)
})

function movePick() {
  MoveToPick()
}
function moveWait() {
  MoveToWaitPick()
}

function stop() {
  stopMove()
}

function l1Change(v) {
  SetBoxL1(v)
  calcSuckerEnable()
  interactionStore.setBoxParamNeedSync(true)
}
function l2Change(v) {
  SetBoxL2(v)
  calcSuckerEnable()
  interactionStore.setBoxParamNeedSync(true)
}
function hChange(v) {
  SetBoxH(v)
  // interactionStore.setBoxParamNeedSync(true)
}
function wChange(v) {
  SetBoxW(v)
}
function dChange(v) {
  SetBoxDirection(v)
  interactionStore.setBoxParamNeedSync(true)
}

// 示教
function openTeach(current) {
  currentTeach.value = current
  dialogVisible.value = true
}

function setTeach(info, mode) {
  if (currentTeach.value === 1) {
    SaveCurrentWaitPick()
  } else {
    SaveCurrentPick()
  }
}

// 取料
function pick() {
  ManualPick()
}

// 释放吸盘
function release() {
  ManualPut()
}

function setPickHeight(val) {
  SetWaitPickHeight(val)
}

function setPickWait(val) {
  SetWaitPickTime(val)
}

function changeSuckerEnabled(index) {
  SetSuckerEnabled(suckerEnabled.value)
}

function updateSuckerEnableInfo() {
  GetSuckerEnabled().then(res => {
    suckerEnabled.value = res.property_out.value.enabled.value
  })
}

// 根据长宽确定启用的分区
function calcSuckerEnable() {
  if(l1.value < 310) {
    suckerEnabled.value = [true, false, false]
    SetSuckerEnabled(suckerEnabled.value)
    return
  }
  if(l1.value >= 310 && l1.value < 460) {
    suckerEnabled.value = [true, true, false]
    SetSuckerEnabled(suckerEnabled.value)
    return
  }
  if(l1.value >= 460) {
    if(l2.value < 290) {
      suckerEnabled.value = [true, true, false]
      SetSuckerEnabled(suckerEnabled.value)
      return
    }
    if(l2.value >= 290) {
      suckerEnabled.value = [true, true, true]
      SetSuckerEnabled(suckerEnabled.value)
      return
    }
  }
}

onMounted(() => {
  updateSuckerEnableInfo()
  // pickHeight.value = state.pickUpHeight 
  // pickDelay.value = state.pickDelayTime
})

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;

  .title {
    flex: 0 0 120px;
    line-height: 45px;
    width: 120px;
    font-size: 15px;
    font-weight: 700;
    text-align: left;
    color: #333333;
  }
  .chart {
    display: flex; 
    font-size: 15px;
    color: #333333;
    padding-top: 20px;
    .left {
      img {
        margin-bottom: 18px;
      }
    }
  }

  .content {
    flex: 1;
    flex-wrap: wrap;
    min-height: 45px;
    line-height: 45px;
    text-align: left;

    .content-item {
      display: flex;
      align-items: center;
      margin-bottom: 5px;
      .partition {
        display: flex;
        align-items: center;
        margin-right: 30px;
        .dm-switch {
          margin-left: 10px;
        }
      }
    }
    .el-select {
      width: 150px;
    }
    .desc {
      display: inline-block;
      font-size: 14px;
      min-width: 156px;
      margin-right: 10px;
    }

    .btn {
      width: 115px;
      height: 40px;
      background: #ffffff;
      color: $text-color;
      border: 1px solid #d3d3d3;
      border-radius: 8px;
      &:active {
        background-color: #00a7ff;
        color: #fff;
      }
    }
  }
}

.divide {
  height: 0;
  border-bottom: 1px solid #e8e9ee;
  margin: 10px;
}
</style>
