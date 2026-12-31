<template>
  <div class="app-container">
    <div class="main-info"  v-show="step === 1">
      <div class="title">{{title}}</div>
      <div class="info-content">
        <!-- 机器人状态 -->
        <div class="info-item">
          <div class="desc">{{ $t('restore.robotState') }}</div>
          <div class="image">
            <img :src="robotStateImg" alt="">
          </div>
          <div class="status" :class="{'error': !robotStateOk}">{{robotState}}</div>
          <div class="info">{{ $t('restore.confirmRobotState') }}</div>
          <el-button type="danger" class="btn error-btn" @click="restartRobot">{{ restarting? $t('restore.robotPoweron') : $t('restore.robotRestart')}}</el-button>
        </div>
        <!-- 吸盘状态 -->
        <div class="info-item">
          <div class="desc">{{ $t('restore.suckerState') }}</div>
          <div class="image">
            <img :src="statusStore.sucker_status ? error : ready" alt="">
          </div>
          <div class="status" :class="{error:statusStore.sucker_status}">
            {{!statusStore.sucker_status ? $t('restore.close') : $t('restore.open')}}
          </div>
          <div class="info" v-show="statusStore.sucker_status === 0">{{ $t('restore.confirmSucker') }}</div>
          <el-button type="primary"  class="btn error-btn" @click="release">{{ $t('restore.release') }}</el-button>
        </div>
        <!-- 机器人姿态 -->
        <div class="info-item">
          <div class="desc">{{ $t('restore.robotPose') }}</div>
          <div class="image">
            <img :src="onPose ? ready:error" alt="">
          </div>
          <div class="status">
            {{onPose ? $t('restore.inPosition') : $t('restore.notInPosition')}}
          </div>
          <div class="info" style="text-align: left">
            {{ $t('restore.moveRobotTo') }}<span style="color: #00a7ff;">{{ $t('restore.homePosition') }}</span>{{ $t('restore.nearby') }}，<span style="color: #FF3737;">{{$t('restore.attentionAvoidObstacles')}}</span>，{{ $t('restore.pressHomeButton') }}，<span style="color: #FF3737;">{{$t('restore.hitEmStop')}}</span>
          </div>
          <div class="button-group">
            <el-button class="btn2" @click="moveRobot">{{ $t('action.teach') }}</el-button>
            <press-button class="btn2" @press="moveToStartPoint" @release="stopRobot">{{$t('restore.home')}}</press-button>
          </div>
        </div>
        <!-- 升降柱位置 -->
        <div class="info-item" v-show="useEaxis">
          <div class="desc">{{ $t('restore.liftState') }}</div>
          <div class="image">
            <img :src="liftOnPos ? ready:error" alt="">
          </div>
          <div class="status">
            {{liftOnPos ? $t('restore.inPosition'): $t('restore.notInPosition')}}
          </div>
          <div class="info">{{ $t('restore.liftHint') }}</div>
          <div class="info" style="margin-top: 20px;">{{ $t('restore.currentHeight') }}{{formatFloat(statusStore.lifting_height) }}</div>
          <press-button type="primary" class="math-btn minus" @press="down" @release="stopRobot"></press-button>
          <press-button type="primary" class="math-btn add" @press="up" @release="stopRobot"></press-button>
          <div>
            <press-button type="primary" class="btn" @press="moveEaxisStartPoint" @release="stopRobot">{{$t('restore.home')}}</press-button>
          </div>
        </div>
      </div>
    </div>
    <div class="main-info" v-show="steps[step-1] === 'left'">
      <div class="title">2/{{ totalSteps }} {{ $t('restore.checkLeftPallet') }}</div>
      <div class="layer">
        <div class="layer-item">
          <div class="label">{{ $t('restore.curentLayer') }}</div>
          <div class="value">{{statusStore.leftCur_layer}}/{{statusStore.left_layerSum}}</div>
        </div>
        <div class="layer-item">
          <div class="label">{{ $t('restore.currentBox') }}</div>
          <div class="value">{{statusStore.leftCur_count}}/{{statusStore.left_Boxcount || 0}}</div>
        </div>
      </div>
      <div class="stack">
        <div class="left">
          <view-canvas :width="450" :height="450" :box="leftBox" ref="leftCanvas" :activePallet="'left'"></view-canvas>
        </div>
        <div class="right">
          <div class="text">{{ $t('restore.checkPalletState') }} </div>
          <div class="text">{{ $t('restore.ifMatch') }} <span style="color: #31DD57">{{ $t('action.next') }}</span></div>
          <div class="text">{{ $t('restore.ifNotMatch') }}</div>
          <div class="sub-text">{{ $t('restore.restoreMethod1') }}<span style="color: #31DD57">{{ $t('action.next') }}</span></div>
          <div class="sub-text">{{ $t('restore.restoreMethod2') }}<span style="color: #FF1C42">{{ $t('restore.manualClear') }}</span>，{{ $t('restore.andClick') }} <span style="color: #31DD57">{{ $t('action.next') }}</span></div>
        </div>
      </div>
    </div>
    <div class="main-info" v-show="steps[step-1] === 'right'">
      <div class="title">{{ rightStep }}/{{ totalSteps }} {{ $t('restore.checkRightPallet') }}</div>
      <div class="layer">
        <div class="layer-item">
          <div class="label">{{ $t('restore.curentLayer') }}</div>
          <div class="value">{{statusStore.rightCur_layer}}/{{statusStore.right_layerSum}}</div>
        </div>
        <div class="layer-item">
          <div class="label">{{ $t('restore.currentBox') }}</div>
          <div class="value">{{statusStore.rightCur_count}}/{{statusStore.right_Boxcount || 0}}</div>
        </div>
      </div>
      <div class="stack">
        <div class="left">
          <view-canvas :width="450" :height="450" :box="rightBox" ref="leftCanvas" :activePallet="'right'"></view-canvas>
        </div>
        <div class="right">
          <div class="text">{{ $t('restore.checkPalletState') }} </div>
          <div class="text">{{ $t('restore.ifMatch') }} <span style="color: #31DD57" v-text="step < steps.length? $t('action.next'): $t('restore.continueRun')"></span></div>
          <div class="text">{{ $t('restore.ifNotMatch') }}</div>
          <div class="sub-text">{{ $t('restore.restoreMethod1') }}<span style="color: #31DD57" v-text="step < steps.length? $t('action.next'): $t('restore.continueRun')"></span></div>
          <div class="sub-text">{{ $t('restore.restoreMethod2') }}<span style="color: #FF1C42">{{ $t('restore.manualClear') }}</span>，{{ $t('restore.andClick') }} <span style="color: #31DD57" v-text="step < steps.length? $t('action.next'): $t('restore.continueRun')"></span></div>
        </div>
      </div>
    </div>
    <div class="btn-wrapper">
      <div class="left">
        <large-button type="primary" @click="exitRestore">{{ $t('action.back') }}</large-button>
        <large-button type="primary" v-show="step > 1" @click="step = step-1">{{ $t('action.prev') }}</large-button>
      </div>
      <div class="center">
        <large-button type="error" v-show="step > 1" @click="clearStack">{{ $t('restore.manualClear') }}</large-button>
      </div>
      <div class="right">
        <large-button type="success" v-show="step < steps.length" @click="nextStep">{{ $t('action.next') }}</large-button>
        <large-button type="success" v-show="steps.length === step" @click="finishRestore">{{ $t('restore.continueRun') }}</large-button>
      </div>
    </div>

    <teach type="jog" v-model="teachVisible"></teach>
  </div>
</template>

<script lang="ts" setup>
import { ref, computed, onMounted } from 'vue'
import error from '@/assets/error.png'
import ready from '@/assets/stop.png'
import { IOStatus, useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { usePalletStore } from '@/store/palletStore';
import { RobotState } from "@/constants/state";
import ViewCanvas from '@/components/Canvas/View.vue'
import { Box } from "@/components/Canvas/Box";
import Teach from '@/components/Teach.vue';
import {
  FinishReset,
  GetPallectConfig,
  ManualClearPallect,
  MoveEaxisToPose,
  ManualMoveLifting,
  ManualPut,
  MoveToStart,
  RestRobot,
  ExitRestore,
  GetConfig,
} from "@/comm/module/config";
import router from "@/router";
import { ElMessage, ElMessageBox } from "element-plus";
import { stopMove } from '@/comm/module/teach';
import { isPoseNear, isNumArrayEqual } from '@/utils';
import { formatFloat } from '@/utils/format'
import { i18n } from '@/locales';
const { t } = i18n.global

type StepType = 'init' | 'left' | 'right'

const statusStore = useStatusStore()
const stationStore = useStationStore()
const palletStore = usePalletStore()
const leftState = palletStore.left
const rightState = palletStore.right
const step = ref(1)
const steps = ref<StepType[]>(['init']) // 步骤

const status = computed(() => statusStore.system_status)

const leftBox = ref([])
const rightBox = ref([])

const restarting = ref(false)

const teachVisible = ref(false)
const startJoint = ref([])
const useEaxis = computed(() =>  stationStore.isUsedEaxis)

const robotStateImg = computed(() => {
  if(statusStore.robot_status === RobotState.Enable) return ready
  return error
})

const robotStateOk = computed(() => {
  if(statusStore.robot_status === RobotState.Enable) return true
  return false
})

const robotState = computed(() => {
  if(statusStore.eStop_status) return t('restore.eStopPressed')
  if(statusStore.robot_status === RobotState.Enable) return t('restore.robotEnabled')
  if(statusStore.robot_status === RobotState.Disable) return t('restore.robotNotEnabled')
  if(statusStore.robot_status === RobotState.PowerOff) return t('restore.robotNotPower')
  return ''
})

const leftEnable = computed(() => statusStore.left_enable)
const rightEnable = computed(() => statusStore.right_enable)

if(leftEnable.value) {
  steps.value.push('left')
}
if(rightEnable.value) {
  steps.value.push('right')
}

//右垛所示步骤号
const rightStep = computed(() => {
  if(!leftEnable.value && rightEnable.value) return 2
  return 3
})
// 总步骤数
const totalSteps = computed(() => {
  if(leftEnable.value && rightEnable.value) return 3
  if(!leftEnable.value && !rightEnable.value) return 1
  return 2
})

// 升降柱是否到位
const liftOnPos = computed(() => {
  return Math.abs(statusStore.lifting_height -stationStore.lift.minHeight) < 2 
})

// 机器人是否到位
const onPose = computed(() => {
  return isNumArrayEqual(statusStore.robot_joints, startJoint.value, 0.1)
})

// 步骤描述
const stepDesc = {
  'init': t('restore.restoreStationState'),
  'left': t('restore.leftPalletState'),
  'right': t('restore.rightPalletState')
}

// 步骤标题
const title = computed(() => {
  const stepType = steps.value[step.value-1]

  if(i18n.global.locale === 'zh') {
    return `第${step.value}/${totalSteps.value}步 ${stepDesc[stepType]}`
  } else {
    return `${step.value}/${totalSteps.value} ${stepDesc[stepType]}`
  }
})

// const stationStatus = computed(() => {
//   return ["初始化","待机","故障","复位","运行中","暂停"][status.value]
// })

// 是否初始化完成
const isRobotInited = computed(() => {
  if(useEaxis.value){
    return (
      statusStore.robot_status === RobotState.Enable
      &&
      onPose.value
      && 
      statusStore.sucker_status === 0
      &&
      liftOnPos.value
    )
  }
  return (
    statusStore.robot_status === RobotState.Enable
    &&
    onPose.value
    && 
    statusStore.sucker_status === 0
    )
})

// 释放吸盘
function release(){
  ManualPut()
}

// 机器人重上电
function restartRobot() {
  if(restarting.value) return
  restarting.value = true
  RestRobot().then(res => {
    restarting.value = false
  }).catch(() => {
    restarting.value = false
    ElMessage.error(t('restore.robotRestartFailed'))
  })
}

// 示教机器人
function moveRobot() {
  teachVisible.value = true
}

// 机器人移动到Home点
function moveToStartPoint(){
  MoveToStart()
}

// 停止移动机器人
function stopRobot() {
  stopMove()
}

// 升降柱向下
function down(){
  ManualMoveLifting(50,2)
}

// 升降柱向上
function up(){
  ManualMoveLifting(50,1)
}

// 移动外部轴回原位
function moveEaxisStartPoint() {
  MoveEaxisToPose(stationStore.lift.minHeight)
}

// 清垛
function clearStack(){
  const stepType = steps.value[step.value-1]
  let type = 3
  let boardStatus: IOStatus = IOStatus.Disable
  if(stepType === 'left') {
    type = 1
    boardStatus = statusStore.leftBoard_status
  }
  if(stepType === 'right') {
    type = 2
    boardStatus = statusStore.rightBoard_status
  }

  // 检查垛板是否到位
  if(boardStatus) {
    ElMessageBox.confirm(t('restore.confirmStackIsEmpty'), t('restore.manualClear')).then(() => {
      ManualClearPallect(type).then(() => {
        // dialogVisible.value = false
        if(type === 1) {
          leftBox.value = []
        } else if(type === 2) {
          rightBox.value = []
        }
        ElMessage.success(t('restore.clearStackSuccess'))
      }).catch(() => {
        ElMessageBox.alert(t('restore.clearStackFailed'))
      })
    })
  } else {
    ElMessageBox.alert(t('restore.stackNotInPosition'), t('restore.manualClear'))
  }
}

// 完成复位
function finishRestore(){
  FinishReset().then(() => {
    router.push("/info")
  }).catch(() => {
    ElMessage.error(t('restore.restoreFailed'))
  })
}

function nextStep() {
  if(step.value === 1) {
    if(!isRobotInited.value) {
      ElMessageBox.alert(t('restore.completeInitSteps'))
      return
    }
  }
  step.value = step.value + 1
}

// 退出复位
function exitRestore() {
  ExitRestore().then(() => {
    router.push("/info")
  })
}

onMounted(() => {
  restarting.value = false
  // 获取垛型配置信息
  GetPallectConfig('left').then(res => {
    // console.log(res)
    const params = res.property_out.value.params.value
    const layerTypes = params.layerTypes.value
    const direct = leftState.direct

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

    // 左垛是否启用
    if(leftEnable.value) {
      // 是否满垛，满垛显示A/B垛型
      if(statusStore.leftFull_status) {
        const leftLayer = statusStore.leftCur_layer
        if(layerTypes[leftLayer-1] === 1) {
          leftBox.value = a
        } else if(layerTypes[leftLayer-1] === 2) {
          leftBox.value = b
        }
      } else {
        // 左垛已码层及当前层已码箱数
        const leftLayer = statusStore.leftCur_layer
        const leftIndex = statusStore.currentLayer_box_l
        leftBox.value = []

        let sortList = []
        let currBoxList = []
        
        if(layerTypes[leftLayer-1] === 1) {
          sortList = statusStore.sort_box_uuid_a_l
          currBoxList = a
        } else if(layerTypes[leftLayer-1] === 2) {
          sortList = statusStore.sort_box_uuid_b_l
          currBoxList = b
        }

        // 根据排序id列表查找箱子
        for(let i = 0; i < leftIndex; i++) {
          const id = sortList[i]
          const box = currBoxList.find(item => item.uuid === id)
          if(box){
            leftBox.value.push(box)
          }
        }
      }
    }
  })
  GetPallectConfig('right').then(res => {
    // console.log(res)
    const params = res.property_out.value.params.value
    const layerTypes = params.layerTypes.value
    const direct = rightState.direct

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
    // 同样方式处理右垛
    if(rightEnable.value) {
      if(statusStore.rightFull_status) {
        // 满垛
        const rightLayer = statusStore.rightCur_layer
        if(layerTypes[rightLayer-1] === 1) {
          rightBox.value = a
        } else if(layerTypes[rightLayer-1] === 2) {
          rightBox.value = b
        }
      } else {
        const rightLayer = statusStore.rightCur_layer
        const rightIndex = statusStore.currentLayer_box_r
        rightBox.value = []

        let sortList = []
        let currBoxList = []

        if(layerTypes[rightLayer-1] === 1) {
          sortList = statusStore.sort_box_uuid_a_r
          currBoxList = a
        } else if(layerTypes[rightLayer-1] === 2) {
          sortList = statusStore.sort_box_uuid_b_r
          currBoxList = b
        }

        for(let i = 0; i < rightIndex; i++) {
          const id = sortList[i]
          const box = currBoxList.find(item => item.uuid === id)
          if(box){
            rightBox.value.push(box)
          }
        }
      }
    }
  })
  //获取机器人起点关节位置
  GetConfig()
  .then(res => {
    console.log("GetConfig===>",res)
    startJoint.value = res.property_out.value.station_info.value.startJoint
  })
})
</script>

<style scoped lang="scss">
.app-container {
  width: 100%;
  height: 100vh;
  overflow: hidden;
  .main-info {
    width: 100%;
    height: calc(100% - 87px);
    box-sizing: border-box;
    padding: 10px;
    background: $bg-color;
    .title {
      height: 80px;
      line-height: 80px;
      border-bottom: 1px solid #e8e9ee;
      background: white;
      font-size: 20px;
    }
    .layer {
      display: flex;
      height: 60px;
      line-height: 60px;
      padding: 0 20px;
      background: white;
      .layer-item {
        display: flex;
        flex: 0 0 200px;
        font-size: 18px;
        .label {
          color: #999;
          margin-right: 20px;
        }
        .value {
          font-weight: 700;
        }
      }
    }
    .stack{
      background: white;
      display: flex;
      height:calc(100% - 148px);
      .left{
        flex: 1;
      }
      .right{
        text-align: left;
        flex: 1;
        font-size: 18px;
        .text{
          font-weight: 700;
          margin-top: 50px;
        }
        .sub-text{

        }
      }
    }
    .info-content {
      display: flex;
      justify-content: space-between;
      height: calc(100% - 83px);
      box-sizing: border-box;
      padding: 15px;
      background: white;
      .info-item {
        position: relative;
        flex: 0 0 221px;
        border: 1px solid #e8e9ee;
        .desc{
          font-size: 18px;
          line-height: 40px;
        }
        .status{
          font-size: 40px;
          color:#2BB575;
          &.error{
            color: $color-danger;
          }
          &.normal{
            color:#2BB575
          }
        }
        .info{
          color: #999;
          font-size: 18px;
          padding: 0 20px;
          margin-top: 10px;
        }
        .math-btn{
          position: absolute;
          bottom: 70px;
          width: 90px;
          border:none;
          height: 90px;
          background: url("../assets/minus.png");
          &:active {
            opacity: 0.6;
          }
          &.minus{
            left: 20px;
          }
          &.add{
            right: 20px;
            background: url("../assets/add.png");
          }
        }
        .button-group { 
          position: absolute;
          bottom: 0;
          left: 0;
          right: 0;
          .btn2 {
            width: 90px;
            height: 94px;
            line-height: 94px;
            outline:none;
            border:none;
            background: url("../assets/btn-bg4.png") no-repeat;
            background-size: 90px 92px;
            color: #fff;
            font-size: 16px;
            &:active {
              opacity: 0.6;
            }
          }
        }
        .btn{
          position: absolute;
          bottom: 0;
          overflow: hidden;
          left: 50%;
          transform: translateX(-50%);
          outline:none;
          border:none;
          width: 142px;
          height: 94px;
          line-height: 94px;
          background: url("../assets/btn-bg4.png") no-repeat;
          background-size: 142px 92px;
          color: #fff;
          font-size: 16px;
          &:active {
            opacity: 0.6;
          }
          &.error-btn{
            width: 142px;
            height: 94px;
            line-height: 94px;
            background: url("../assets/btn-bg3.png") no-repeat;
            background-size: 142px 92px;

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
}
</style>