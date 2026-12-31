<template>
  <el-dialog
      top="100px"
      :title="$t('teach.robotJog')"
      v-model="dialogVisible"
      width="800px"
      @open="open"
      >
    <div class="teach" style="display: flex;justify-content: center">
      <div class="text" style="flex:0 0 120px;line-height: 40px">{{ $t('teach.jogSpeed') }}(%)</div>
      <slider v-model="speed" @change="speedChange" :min="1" :max="100" style="flex:0 0 430px" ></slider>
    </div>
    <div class="content">
      <div class="left">
        <div class="title">
          <!-- 关节 -->
          <el-radio size="large" v-model="m" :label="1">{{ $t('teach.joint') }}</el-radio>
        </div>
        <div class="item" v-for="(item,idx) in info.joint" :key="idx">
          <span class="text">{{ $t('teach.joint') }}{{idx+1}}</span>
          <press-div class="cbtn" @press="moveJoint(2,idx+1)" @release="stop">-</press-div>
          <span class="value">{{formatFloat(item)}}°</span>
          <press-div class="cbtn" @press="moveJoint(1,idx+1)" @release="stop">+</press-div>
        </div>
      </div>
      <div class="right">
        <div class="title"> 
          <!-- <div>末端</div> -->
          <el-radio size="large" v-model="m" :label="2">{{ $t('teach.cartesian') }}</el-radio>
          <press-button class="btn" @press="level" @release="stop">{{ $t('action.leveling') }}</press-button>
        </div>
        <div class="item" v-for="(item,idx) in info.tcp" :key="idx">
          <span class="text">{{['X',"Y","Z","RX","RY","RZ"][idx]}}</span>
          <press-div class="cbtn" @press="moveTcp(2,idx+1)" @release="stop">-</press-div>
          <span class="value">{{formatFloat(item)}} mm<span v-if="idx>2">°</span> </span>
          <press-div class="cbtn" @press="moveTcp(1,idx+1)" @release="stop">+</press-div>
        </div>
      </div>
      <div class="lift" v-show="useEaxis">
        <div class="title">
          {{ $t('lift.lift') }}
          <press-button class="btn" @press="moveLiftStart" @release="stop">{{ $t('lift.press2home') }}</press-button>
        </div>
        <div class="item">
          <press-div class="cbtn" @press="moveLiftDown" @release="stop">-</press-div>
          <span class="value">{{formatFloat(store.lifting_height, 1)}} <span>mm</span> </span>
          <press-div class="cbtn" @press="moveLiftUp" @release="stop">+</press-div>
        </div>
      </div>
    </div>
    <div class="footer">
      <dc-button size="small" v-show="props.type === 'record'" @click="dialogVisible = false">{{ $t('action.cancel') }}</dc-button>
      <dc-button size="small" v-show="props.type === 'record'" type="primary" @click="confirmPose">{{ $t('teach.record') }}</dc-button>
      <dc-button size="small" v-show="props.type === 'jog'" type="primary" @click="close">{{ $t('action.close') }}</dc-button>
    </div>
  </el-dialog>
</template>

<script lang="ts" setup>
import { defineProps, computed, defineEmits, withDefaults, ref, watch } from 'vue'
import slider from '@/components/slider/index.vue'
import { useStatusStore } from "../store/status";
import { MoveEaxisToPose, ManualMoveLifting } from '@/comm/module/config'
import { moveLevel, SetTeachSpeed, setTeachType, stopMove, TeachEnable, teachJoint, teachTcp } from "@/comm/module/teach";
import { formatFloat } from '@/utils/format';
import { useStationStore } from '@/store/station'

interface Prop {
  // 是否显示
  modelValue: boolean
  // 末端/笛卡尔
  mode?: number
  // 记录点位模式 / jog模式
  type?: 'record' | 'jog'
}

const props = withDefaults(defineProps<Prop>(), {
  type: 'record',
  mode: 1
})

const emits = defineEmits(['update:modelValue','confirm'])

const statusStore = useStatusStore()
const stationStore = useStationStore()
const store = statusStore.$state
const speed = ref(store.robot_teachSpeed)
const m = ref(props.mode)

const useEaxis = computed(() => stationStore.isUsedEaxis)
const info = computed(() => ({
    tcp: statusStore.$state.robot_tcp,
    joint: statusStore.$state.robot_joints,
    speed: statusStore.$state.robot_teachSpeed
  }
))

watch(() => m.value,v => {
  setTeachType(v)
})

// 根据是否显示对话框启用示教器点动按钮
watch(() => props.modelValue,(v) => {
  TeachEnable(v)
})

function moveJoint(dir,idx) {
  teachJoint(dir,idx)
}
function moveTcp(dir,idx) {
  teachTcp(dir,idx)
}

const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

function speedChange(v) {
  SetTeachSpeed(v)
}

function confirmPose(){
  emits('update:modelValue',false)
  emits('confirm',info.value,m.value)
}

// 末端调平
function level(){
  moveLevel()
}

// 升降柱回原点
function moveLiftStart() {
  MoveEaxisToPose(stationStore.lift.minHeight)
}

// 升降柱向下点动
function moveLiftDown() {
  ManualMoveLifting(5,2)
}

// 升降柱向上点动
function moveLiftUp() {
  ManualMoveLifting(5,1)
}

function stop(){
  stopMove()
}

// 对话框打开事件
function open() {
  setTeachType(m.value)
}

// 对话框关闭事件
function close() {
  emits('update:modelValue',false)
}

</script>

<style scoped lang="scss">
.content {
  margin-top: 10px;
  display: flex;
  .title{
    display: flex;
    align-items: center;
    justify-content: center;
    height: 40px;
    margin: 15px 0;
    .btn {
      margin-left: 20px;
    }
  }
  .left,.right{
    flex: 1;
  }
  .lift {
    width: 200px;
    // .btn {
    //   margin-left: 5px;
    // }
    .item {
      margin-top: 20px;
    }
  }
  .btn{
    // width: 87px;
    height: 36px;
    border: 1px solid #00a7ff;
    border-radius: 4px;
    color: $main-color;
    &:active {
      background: #00a7ff;
      color: #fff;
    }
  }
  .item {
    display: flex;
    justify-content: center;
    align-items: center;
    line-height: 30px;
    margin-bottom: 10px;
    .text{
      flex: 0 0 50px;
    }
    .value{
      flex: 0 0 100px;
    }
    .cbtn {
      display: flex;
      align-items: center;
      justify-content: center;
      color:$main-color;
      flex: 0 0 36px;
      height: 36px;
      border-radius: 50%;
      border:2px solid $main-color;
      font-size: 30px;
      font-weight: 700;
      // margin: 0 20px;
      cursor: pointer;
      &:active {
        background-color: $main-color;
        color: #fff;
      }
      &.disabled {
        cursor: not-allowed;
        &:active {
          background-color: #fff;
          color: $main-color;
        }
      }
    }
  }
  .right {
    margin-left: 20px;
    .item {
      .text {
        flex: 0 0 30px;
      }
    }
  }
}
.footer {
  margin-top: 20px;
}
</style>
