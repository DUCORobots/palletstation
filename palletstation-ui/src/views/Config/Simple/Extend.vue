<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-21 14:11:49
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-17 18:12:47
 * @FilePath: /palletstation-ui/src/views/Config/Simple/Extend.vue
 * @Description: 扩展配置
-->
<template>
  <!-- 输送线点位 -->
  <div class="config-item">
    <div class="pick-point">
      <!-- 左输送线点位 -->
      <div class="group">
        <div class="title">
          <div class="group-title">{{ !isDoubleLine ? $t('pallet.linePoint') : $t('pallet.leftLinePoint') }}</div>
          <div class="option-title">{{ $t('pallet.enable') }}</div>
        </div>
        <div class="content">
          <!-- 左输送线 取料过渡点1/2 -->
          <div class="content-item" v-for="(o, index) in leftPickWaypointList" :key="index">
            <div class="label">{{ $t('pallet.pick') }}{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
            <el-button class="btn" @click="openTeach(2, 3, index)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveHere(3, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="isValid(3, index)"></status-icon>
            <dm-switch v-model="o.enable" :disabled="!isValid(3, index)" @change="changeWaypointOption(3, index)"></dm-switch>
          </div>
          <!-- 左输送线 取料等待点 -->
          <div class="content-item">
            <div class="label">{{ $t('pallet.pickWaitPoint') }}</div>
            <el-button class="btn"  @click="openTeach(1, 1)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveWait(1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="leftPickWaitTeach"></status-icon>
          </div>
        </div>
      </div>

      <!-- 右输送线点位 -->
      <div class="group" v-if="isDoubleLine">
        <div class="title">
          <div class="group-title">{{ $t('pallet.rightLinePoint') }}</div>
          <div class="option-title">{{ $t('pallet.enable') }}</div>
        </div>
        <div class="content">
          <!-- 右输送线 取料过渡点1/2 -->
          <div class="content-item" v-for="(o, index) in rightPickWaypointList" :key="index">
            <div class="label">{{ $t('pallet.pick') }}{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
            <el-button class="btn" @click="openTeach(2, 4, index)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveHere(4, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="isValid(4, index)"></status-icon>
            <dm-switch v-model="o.enable" :disabled="!isValid(4, index)" @change="changeWaypointOption(4, index)"></dm-switch>
          </div>
          <!-- 右输送线 取料等待点 -->
          <div class="content-item">
            <div class="label">{{ $t('pallet.pickWaitPoint') }}</div>
            <el-button class="btn"  @click="openTeach(1, 2)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveWait(2)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="rightPickWaitTeach"></status-icon>
          </div>
        </div>
      </div>
    </div>
    <!-- 吸盘分区使能 -->
    <div class="field-enable">
      <div class="desc">{{ $t('pallet.suckerPartition') }}</div>
      <span class="partition" v-for="(o, index) in suckerEnabled" :key="index">
        <span class="label">{{ `${$t('pallet.partition')}${index+1}` }}</span>
        <dm-switch class="dm-switch"  v-model="suckerEnabled[index]" :disabled="autoCalGripperPart || !isCheckedOutSignal[index]" @change="changeSuckerEnabled(index)"></dm-switch>
      </span>
      <el-button class="btn" @click="suckerOpen">{{ $t('action.open') }}</el-button>
      <el-button class="btn" @click="suckerClose">{{ $t('action.close') }}</el-button>
    </div>
  </div>

  <div class="border"></div>

  <!-- 左/右垛过渡点  升降柱配置 -->
  <div class="config-item bottom">
    <div class="waypoint">
      <!-- 左垛 过渡点 -->
      <div class="group">
        <div class="title">
          <div class="group-title">{{ $t('pallet.leftPallet') }}</div>
          <div class="option-title bottom">
            <div class="option">{{ $t('pallet.enable') }}</div>
            <div class="option">{{ $t('pallet.liftLinkage') }}</div>
          </div>
        </div>
        <div class="content">
          <div class="content-item" v-for="(o, index) in leftWaypointList" :key="index">
            <div class="label">{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
            <el-button class="btn" @click="openTeach(2, 1, index)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveHere(1, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="isValid(1, index)"></status-icon>
            <dm-switch v-if="index > 0" v-model="o.enable" :disabled="!isValid(1, index)" @change="changeWaypointOption(1, index)"></dm-switch>
            <span v-else></span>
            <dm-switch v-model="o.followLift" :disabled="!lift.enable || !isValid(1, index)" @change="changeWaypointOption(1, index)"></dm-switch>
          </div>
        </div>
      </div>
      <!-- 右垛 过渡点 -->
      <div class="group">
        <div class="title">
          <div class="group-title">{{ $t('pallet.rightPallet') }}</div>
          <div class="option-title bottom">
            <div class="option">{{ $t('pallet.enable') }}</div>
            <div class="option">{{ $t('pallet.liftLinkage') }}</div>
          </div>
        </div>
        <div class="content">
          <div class="content-item" v-for="(o, index) in rightWaypointList" :key="index">
            <div class="label">{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
            <el-button class="btn" @click="openTeach(2, 2, index)">{{ $t('action.teach') }}</el-button>
            <press-button class="btn" @press="moveHere(2, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
            <status-icon class="icon" :is-able="isValid(2, index)"></status-icon>
            <dm-switch v-if="index > 0" v-model="o.enable" :disabled="!isValid(2, index)" @change="changeWaypointOption(2, index)"></dm-switch>
            <span v-else></span>
            <dm-switch v-model="o.followLift" :disabled="!lift.enable || !isValid(2, index)" @change="changeWaypointOption(2, index)"></dm-switch>
          </div>
        </div>
      </div>
    </div>
    <div class="border"></div>
    <!-- 升降柱配置 -->
    <div class="lift" v-show="useEaxis">
      <div class="title">{{ $t('lift.liftConfig') }}</div>
      <div class="content">
        <!-- 启用 -->
        <div class="content-item enable">
          <div class="label">{{ $t('action.enable') }}</div>
          <dm-switch v-model="lift.enable" @change="liftEnableChange"></dm-switch>
        </div>
        <!-- 连接状态 -->
        <div class="content-item">
          <div class="label">{{ $t('lift.connectStatus') }}</div>
          <status-icon :isAble="liftConnectStatus"></status-icon>
        </div>
        <!-- 手动操作 -->
        <div class="content-item">
          <press-div class="add-btn" @press="up" @release="stop"></press-div>
          <press-div class="minus-btn" @press="down" @release="stop"></press-div>
          <press-button class="btn move-start" @press="moveEaxisStartPoint" @release="stop">{{ $t('lift.press2home') }}</press-button>
        </div>
        <!-- 当前高度 -->
        <div class="content-item">
          <div class="label">{{ $t('lift.height') }}</div>
          <span>{{ formatFloat(status.lifting_height) }}mm</span>
        </div>
        <!-- 行程范围 -->
        <div class="content-item">
          <div class="label">{{ $t('lift.heightRange') }}</div>
          <span>{{ lift.minHeight }}-{{ lift.maxHeight }}mm</span>
        </div>
      </div>
      <div class="content-desc">
        <div class="desc">
          <span style="color: #FF3737;">1. {{ $t('pallet.wpHint1') }}</span>
          <br>
          2. {{ $t('pallet.wpHint2') }}
          <br>
          3. {{ $t('pallet.wpHint3') }}
        </div>
      </div>
    </div>
  </div>

  <!-- 示教点位弹框 -->
  <teach v-model="teachVisible" @confirm="confirmTeach"></teach>
</template>

<script lang='ts' setup>
import Teach from '@/components/Teach.vue'
import { ref, computed, reactive, onMounted } from 'vue'
import { useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { 
  GetWayPoint, SetWayPoint, GetPickWaitPoints,
  SaveCurrentWaitPick, MoveToWaitPick, 
  SaveCurrentOverPoint, MoveToOverPoint,
  GetSuckerEnabled, SetSuckerEnabled, 
  ManualPick, ManualPut,
  GetLiftingConfig, ManualMoveLifting, 
  MoveEaxisToPose, UseLiftingColumn,
} from "@/comm/module/config";
import { stopMove } from '@/comm/module/teach';
import { formatFloat } from '@/utils/format';
import { isEmptyPoint } from "@/utils";

const statusStore = useStatusStore()
const stationStore = useStationStore()
const status = statusStore.$state
 
//单双线标识
const isDoubleLine = computed(() => stationStore.stationParams.doubleLine)
const autoCalGripperPart = computed(() => stationStore.stationParams.autoCalGripperPart)
//吸盘 输出信号
const isCheckedOutSignal = computed(() => stationStore.stationParams.outputSignal)

const teachVisible = ref(false)   //示教弹框是否显示标志
const teachMode = ref(1)          //1：取料等待点  / 2：取料过渡点/码垛过渡点  
const teachType = ref(1)          //1：左  2：右  / 1 左垛   2 右垛  3 左取料  4 右取料
const teachIndex = ref(1)         //过渡点索引

const leftPickWaitTeach = ref(false)
const rightPickWaitTeach = ref(false)

//type： 1:左码，2：右码，3:左取，4:右取
// 左输送线 取料过渡点
const leftPickWaypointList = ref([
  {
    type: 3,
    index: 1,
    pose: [],
    enable: true,
  },
  {
    type: 3,
    index: 2,
    pose: [],
    enable: true,
  }
])
// 右输送线 取料过渡点
const rightPickWaypointList = ref([
{
    type: 4,
    index: 1,
    pose: [],
    enable: true,
  },
  {
    type: 4,
    index: 2,
    pose: [],
    enable: true,
  }
])

//吸盘分区使能
const suckerEnabled = computed(() => status.sucker_enable)

//左垛 过渡点
const leftWaypointList = ref([
  {
    type: 1,
    index: 1,
    pose: [],
    enable: true,
    followLift: true,
  },
  {
    type: 1,
    index: 2,
    pose: [],
    enable: true,
    followLift: true,
  },
  {
    type: 1,
    index: 3,
    pose: [],
    enable: true,
    followLift: true,
  },
])
//右垛 过渡点
const rightWaypointList = ref([
  {
    type: 2,
    index: 1,
    pose: [],
    enable: true,
    followLift: true,
  },
  {
    type: 2,
    index: 2,
    pose: [],
    enable: true,
    followLift: true,
  },
  {
    type: 2,
    index: 3,
    pose: [],
    enable: true,
    followLift: true,
  },
])
// 升降柱配置参数
const lift = reactive({
  enable: true,
  // connectStatus:false,
  minHeight:0,
  maxHeight:0,
  currentHeight:0
})

//是否使用升降柱
const useEaxis = computed(() => stationStore.$state.isUsedEaxis)
//升降柱连接状态
const liftConnectStatus = computed(() => stationStore.$state.lift.connectStatus)

// 示教  mode:  1取料等待点 / 2取料/码垛过渡点
//      type:  1左   2右  / 1 左垛   2 右垛  3 左取料  4 右取料
//      index: 过渡点索引，取料等待点无该参数
function openTeach(mode: number, type: number, index?: number) {
  teachMode.value = mode
  teachType.value = type
  teachVisible.value = true
  if(index != undefined) {
    teachIndex.value = index
  }

}

//按住 移动到此点（取料等待点）
function moveWait(type: number) {
  MoveToWaitPick(type)
}

//松开 移动到此点，停止移动
function stop() {
  stopMove()
}

// 移动到此点（取料/码垛过渡点） 
// type:  1 左垛   2 右垛  3 左取料  4 右取料
function moveHere(type: number, index: number){
  MoveToOverPoint(type, index)
}

// 检查取料/码垛过渡点位是否已设置
//type:  1 左垛   2 右垛  3 左取料  4 右取料
function isValid(type, index) {
  if(type === 1) return isEmptyPoint(leftWaypointList.value[index].pose)
  if(type === 2) return isEmptyPoint(rightWaypointList.value[index].pose)
  if(type === 3) return isEmptyPoint(leftPickWaypointList.value[index].pose)
  if(type === 4) return isEmptyPoint(rightPickWaypointList.value[index].pose)
  return true
}

// 改变吸盘分区使能
function changeSuckerEnabled(index) {
  SetSuckerEnabled(suckerEnabled.value)
}

//吸盘打开(吸气)
function suckerOpen(){
  ManualPick()
}

//吸盘关闭(释放)
function suckerClose(){
  ManualPut()
}

// 配置取料/码垛过渡点位选项（使能 / 升降联动）
//type:  1 左垛   2 右垛  3 左取料  4 右取料
function changeWaypointOption(type: number, index: number) {
  let params 
  if(type === 1) {
    params = leftWaypointList.value[index]
  }
  else if(type === 2) {
    params = rightWaypointList.value[index]
  }
  else if(type === 3){
    params = leftPickWaypointList.value[index]
  }
  else if(type === 4){
    params = rightPickWaypointList.value[index]
  }

  SetWayPoint(type, index, {
    enable: params.enable,
    followLift: params.followLift || false
  })
}

// 升降柱点动 +
function up(){
  ManualMoveLifting(5,1)
}

// 升降柱点动 -
function down(){
  ManualMoveLifting(5,2)
}

// 升降柱按住回零
function moveEaxisStartPoint() {
  MoveEaxisToPose(lift.minHeight)
}

// 启用/禁用升降柱
function liftEnableChange(val) {
  UseLiftingColumn(val)
  stationStore.setLiftConfig( { enable: val })
}

//示教弹框，确认示教点位
function confirmTeach(){
  //取料等待点
  if(teachMode.value === 1){  
    SaveCurrentWaitPick(teachType.value).then(res => {
      const pose = res.property_out.value.tcpPose.value
      const poseArray = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
      if(teachType.value === 1){
        leftPickWaitTeach.value = isEmptyPoint(poseArray)
      } else if(teachType.value === 2){
        rightPickWaitTeach.value = isEmptyPoint(poseArray)
      }
    })
  }
  //取料/码垛过渡点
  else if(teachMode.value === 2){
    SaveCurrentOverPoint(teachType.value, teachIndex.value).then(res => {
      const pose = res.property_out.value.tcpPose.value
      //左垛
      if(teachType.value === 1) {
        leftWaypointList.value[teachIndex.value].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
      }
      //右垛
      else if(teachType.value === 2) {
        rightWaypointList.value[teachIndex.value].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
      }
      //左取料
      else if(teachType.value === 3){
        leftPickWaypointList.value[teachIndex.value].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
      }
      //右取料
      else if(teachType.value === 4){
        rightPickWaypointList.value[teachIndex.value].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
      }
    })
  }
}

//获取吸盘分区使能信号
// function initSuckerEnableInfo() {
//   GetSuckerEnabled()
//   .then(res => {
//     suckerEnabled.value = res.property_out.value.enabled.value
//   })
// }

//获取取料等待点位姿信息
function initPickWait(){
  GetPickWaitPoints()
  .then(res => {
    console.log("initPickWait===========================1111",res)
    const leftPickWait = res.property_out.value.leftTCP.value
    const rightPickWait = res.property_out.value.rightTCP.value
    leftPickWaitTeach.value = isEmptyPoint(leftPickWait)
    rightPickWaitTeach.value = isEmptyPoint(rightPickWait)
  })
}

//获取过渡点位姿信息
function initWaypoint(){
  GetWayPoint()
  .then(res => {
    console.log("GetWayPoint===========================2222",res)
    const pickWayPoints = res.property_out.value.pickWayPointConfig.value
    const wayPoints = res.property_out.value.wayPointConfig.value

    //左取过渡点1
    leftPickWaypointList.value[0].pose = pickWayPoints.leftWayPoint.value.wayPoint_tcp1_base
    leftPickWaypointList.value[0].enable = pickWayPoints.leftWayPoint.value.wayPoint_tcp1_enable
    //左取过渡点2
    leftPickWaypointList.value[1].pose = pickWayPoints.leftWayPoint.value.wayPoint_tcp2_base
    leftPickWaypointList.value[1].enable = pickWayPoints.leftWayPoint.value.wayPoint_tcp2_enable
    //右取过渡点1
    rightPickWaypointList.value[0].pose = pickWayPoints.leftWayPoint.value.wayPoint_tcp1_base
    rightPickWaypointList.value[0].enable = pickWayPoints.leftWayPoint.value.wayPoint_tcp1_enable
    //右取过渡点2
    rightPickWaypointList.value[1].pose = pickWayPoints.leftWayPoint.value.wayPoint_tcp2_base
    rightPickWaypointList.value[1].enable = pickWayPoints.leftWayPoint.value.wayPoint_tcp2_enable


    //左码垛 过渡点1
    leftWaypointList.value[0].pose = wayPoints.leftWayPoint.value.wayPoint_tcp1_base
    leftWaypointList.value[0].enable = wayPoints.leftWayPoint.value.wayPoint_tcp1_enable
    leftWaypointList.value[0].followLift = wayPoints.leftWayPoint.value.wayPoint_tcp1_lift
    //左码垛 过渡点2
    leftWaypointList.value[1].pose = wayPoints.leftWayPoint.value.wayPoint_tcp2_base
    leftWaypointList.value[1].enable = wayPoints.leftWayPoint.value.wayPoint_tcp2_enable
    leftWaypointList.value[1].followLift = wayPoints.leftWayPoint.value.wayPoint_tcp2_lift
    //左码垛 过渡点3
    leftWaypointList.value[2].pose = wayPoints.leftWayPoint.value.wayPoint_tcp3_base
    leftWaypointList.value[2].enable = wayPoints.leftWayPoint.value.wayPoint_tcp3_enable
    leftWaypointList.value[2].followLift = wayPoints.leftWayPoint.value.wayPoint_tcp3_lift
    //右码垛 过渡点1
    rightWaypointList.value[0].pose = wayPoints.rightWayPoint.value.wayPoint_tcp1_base
    rightWaypointList.value[0].enable = wayPoints.rightWayPoint.value.wayPoint_tcp1_enable
    rightWaypointList.value[0].followLift = wayPoints.rightWayPoint.value.wayPoint_tcp1_lift
    //右码垛 过渡点2
    rightWaypointList.value[1].pose = wayPoints.rightWayPoint.value.wayPoint_tcp2_base
    rightWaypointList.value[1].enable = wayPoints.rightWayPoint.value.wayPoint_tcp2_enable
    rightWaypointList.value[1].followLift = wayPoints.rightWayPoint.value.wayPoint_tcp2_lift
    //右码垛 过渡点3
    rightWaypointList.value[2].pose = wayPoints.rightWayPoint.value.wayPoint_tcp3_base
    rightWaypointList.value[2].enable = wayPoints.rightWayPoint.value.wayPoint_tcp3_enable
    rightWaypointList.value[2].followLift = wayPoints.rightWayPoint.value.wayPoint_tcp3_lift

  })
}

// 初始化升降柱信息
function initLiftConfig(){
  // lift.connectStatus = stationStore.lift.connectStatus
  lift.enable = stationStore.lift.enable
  lift.minHeight = stationStore.lift.minHeight
  lift.maxHeight = stationStore.lift.maxHeight
}

onMounted(() => {
  // initSuckerEnableInfo()
  initPickWait()
  initWaypoint()
  initLiftConfig()
})
    
</script>

<style lang="scss" scoped>
.border {
  height: 1px;
  background: #e8e9ee;
  margin: 10px 20px;
}
.config-item {
  width: 100%;
  box-sizing: border-box;
  padding: 0 15px;
  &.bottom {
    display: flex;
    height: 360px;
  }
  .pick-point {
    display: flex;
    .group {
      // flex: 1;
      width: 50%;
    }
  }
  .waypoint {
    // flex: 1.5;
    margin-right: 20px;
  }
  .border {
    width: 1px;
    height: 100%;
    margin: 0;
  }
  
  .title {
    display: flex;
    justify-content: space-between;
    margin-bottom: 10px;
    .group-title {
      width: 200px;
      font-size: 15px;
      font-weight: 700;
      text-align: left;
      color: #333333;
      // margin-right: 140px;
    }
    .option-title{
      width: 125px;
      font-size: 14px;
      &.bottom {
        display: flex;
        width: 180px;
        .option {
          flex: 1;
          text-align: right;
          // &:last-child {
          //   text-align: left;
          // }
        }
      }
    }
  }
  .content {
    display: flex;
    flex: 1;
    flex-direction: column;
    text-align: left;
    .content-item {
      margin-bottom: 5px;
      &.enable {
        margin-bottom: 10px;
      }
      .label {
        display: inline-block;
        font-size: 14px;
        min-width: 100px;
        margin-right: 10px;
      }
      .icon {
        margin-left: 10px;
      }
      .dm-switch {
        margin-left: 20px;
      }
      span {
        display: inline-block;
        width: 80px;
      }
    }
  }
  .btn {
    height: 40px;
    color: $text-color;
    border: 1px solid #d3d3d3;
    border-radius: 8px;
    &:active {
      background-color: #00a7ff;
      color: #fff;
    }
  }
  .field-enable {
    display: flex;
    align-items: center;
    line-height: 24px;
    margin-top: 10px;
    .desc {
      text-align: left;
      font-size: 14px;
      min-width: 100px;
      margin-right: 10px;
    }
    .partition {
      display: flex;
      align-items: center;
      margin-right: 15px;
      .dm-switch {
        margin-left: 10px;
      }
    }
    .el-button {
      width: 100px;
    }
  }
  .lift {
    flex: 1;
    margin-left: 20px;
    .title {
      font-size: 15px;
      font-weight: 700;
      text-align: left;
      color: #333333;
    }
    .move-start {
      margin-top: 26px;
      margin-left: 20px;
    }
    .content .content-item .dm-switch {
      margin-left: 0;
    }
  }
  .add-btn{
    display: inline-block;
    vertical-align: top;
    width: 80px;
    height: 80px;
    background-image: url("../../../assets/add.png");
    background-repeat: no-repeat;
    background-size: 100% 100%;
    cursor: pointer;
    &:active {
      opacity: 0.62;
    }
  }
  .minus-btn{
    display: inline-block;
    vertical-align: top;
    width: 80px;
    height: 80px;
    background-image: url("../../../assets/minus.png");
    background-repeat: no-repeat;
    background-size: 100% 100%;
    cursor: pointer;
    &:active {
      opacity: 0.62;
    }
  }
}
.content-desc {
  // margin-top: 10px;
  .desc {
    width: 100%;
    font-size: 14px;
    text-align: left;
    color: #0c0b22;
  }
}
</style>