<template>
  <div class="config-item">
    <div class="title">{{ $t('pallet.waypointWorkstation') }}</div>
    <div class="waypoint-option-title">
      <div class="option">{{ $t('pallet.enable') }}</div>
      <div class="option">{{ $t('pallet.liftLinkage') }}</div>
      <div class="option">{{ $t('pallet.attitudeLinkage') }}</div>
    </div>
    <div class="group">
      <div class="group-title">{{ $t('pallet.leftPallet') }}</div>
      <div class="content" v-show="show">
        <div class="content-item" v-for="(o, index) in leftWaypointList" :key="index">
          <div class="label">{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
          <el-button type="primary" class="btn" @click="openTeach(1, index+1)">{{ $t('action.teach') }}</el-button>
          <press-button type="primary" class="btn" @press="moveHere(1, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
          <status-icon style="margin-left: 6px;" :is-able="isValid(1, index+1)"></status-icon>
          <dm-switch v-model="o.enable" @change="changeWaypointOption(1, index+1)"></dm-switch>
          <dm-switch v-model="o.followLift" @change="changeWaypointOption(1, index+1)"></dm-switch>
          <dm-switch v-model="o.followRPY" @change="changeWaypointOption(1, index+1)"></dm-switch>
        </div>
      </div>
    </div>

    <div class="group">
      <div class="group-title">{{ $t('pallet.rightPallet') }}</div>
      <div class="content" v-show="show">
        <div class="content-item" v-for="(o, index) in rightWaypointList" :key="index">
          <div class="label">{{ $t('pallet.waypoint') }}{{ index+1 }}</div>
          <el-button type="primary" class="btn" @click="openTeach(2, index+1)">{{ $t('action.teach') }}</el-button>
          <press-button type="primary" class="btn" @press="moveHere(2, index+1)" @release="stop">{{ $t('action.moveHere') }}</press-button>
          <status-icon style="margin-left: 6px;" :is-able="isValid(2, index+1)"></status-icon>
          <dm-switch v-model="o.enable" @change="changeWaypointOption(2, index+1)"></dm-switch>
          <dm-switch v-model="o.followLift" @change="changeWaypointOption(2, index+1)"></dm-switch>
          <dm-switch v-model="o.followRPY" @change="changeWaypointOption(2, index+1)"></dm-switch>
        </div>
      </div>
    </div>
  </div>

  <div class="content-desc">

    <div class="desc">
      {{ $t('common.attention') }}:
      <br>
      <span style="color: #FF3737;">1. {{ $t('pallet.wpHint1') }}</span>
      <br>
      2. {{ $t('pallet.wpHint2') }}
      <br>
      3. {{ $t('pallet.wpHint3') }}
    </div>
  </div>
  <div class="border"></div>
  <div class="config-item" v-show="useEaxis">
    <div class="title">{{ $t('lift.liftConfig') }}</div>
    <div class="content lift">
      <div style="width: 350px;">
        <div class="content-item">
          <div class="label">{{ $t('action.enable') }}</div>
          <dm-switch v-model="lift.enable" @change="liftEnableChange"></dm-switch>
        </div>

        <div class="content-item">
          <div class="label">{{ $t('lift.connectStatus') }}</div>
          <status-icon :isAble="lift.connectStatus"></status-icon>
        </div>

        <div class="content-item">
          <div class="label">{{ $t('lift.minHeight') }}</div>
          <span>{{lift.minHeight}}mm</span>
        </div>
        <div class="content-item">
          <div class="label">{{ $t('lift.maxHeight') }}</div>
          <span>{{lift.maxHeight}}mm</span>
        </div>
      </div>

      <div class="content-group">
        <div class="content-item">
          <div class="label">{{ $t('lift.height') }}</div>
          <span>{{formatFloat(state.lifting_height)}}mm</span>
        </div>
        <div class="content-item">
          <div class="label">{{ $t('lift.jog') }}</div>
          <press-div class="minus-btn" @press="down" @release="stop"></press-div>
          <press-div class="add-btn" @press="up" @release="stop"></press-div>
          <press-button type="primary" class="btn move-start" @press="moveEaxisStartPoint" @release="stop">{{ $t('lift.press2home') }}</press-button>
        </div>
      </div>
    </div>
  </div>
  <teach v-model="visible" @confirm="confirm"></teach>
</template>

<script lang="ts" setup>
import Teach from '@/components/Teach.vue'
import { ref, onMounted, reactive, computed } from 'vue'
import { GetLiftingConfig, MoveToOverPoint, SaveCurrentOverPoint, ManualMoveLifting, GetWayPoint, SetWayPoint, MoveEaxisToPose, UseLiftingColumn } from "@/comm/module/config";
import { stopMove } from "@/comm/module/teach";
import { useStatusStore } from "@/store/status";
import { isEmptyPoint } from "@/utils";
import { formatFloat } from '@/utils/format';
import DmSwitch from '@/components/DSwitch.vue'
import { useStationStore } from '@/store/station';

const store = useStatusStore()
const stationStore = useStationStore()
const state = store.$state
const visible = ref(false)

const useEaxis = computed(() => stationStore.isUsedEaxis)
const teachType = ref(1)
const teachIndex = ref(1)
const show = ref(false)

// 左垛过渡点位
const leftWaypointList = ref([
  {
    type: 1,
    index: 1,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  },
  {
    type: 1,
    index: 2,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  },
  {
    type: 1,
    index: 3,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  },
])
// 右垛过渡点位
const rightWaypointList = ref([
  {
    type: 2,
    index: 1,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  },
  {
    type: 2,
    index: 2,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  },
  {
    type: 2,
    index: 3,
    pose: [],
    enable: true,
    followLift: true,
    followRPY: true
  }
])

// 升降柱状态
const lift = reactive({
  enable: true,
  connectStatus:false,
  minHeight:0,
  maxHeight:0,
  currentHeight:0
})

// 检查点位是否已设置
function isValid(type, index) {
  if(type === 1) return isEmptyPoint(leftWaypointList.value[index-1].pose)
  if(type === 2) return isEmptyPoint(rightWaypointList.value[index-1].pose)
  return false
}

// 升降柱点动向上
function up(){
  ManualMoveLifting(5,1)
}

// 升降柱点动向下
function down(){
  ManualMoveLifting(5,2)
}

// 获取升降柱信息
function getLiftConfig(){
  GetLiftingConfig().then(res => {
    lift.enable = res.property_out.value.use.value
    lift.connectStatus = res.property_out.value.connectStatus.value
  })
}

// 示教
function openTeach(type: number, index: number){
  teachType.value = type
  visible.value = true
  teachIndex.value = index
}

// 确认点位
function confirm(){
  SaveCurrentOverPoint(teachType.value, teachIndex.value).then(res => {
    console.log("SaveCurrentOverPoint===========================",res)
    const pose = res.property_out.value.tcpPose.value
    if(teachType.value === 1) {
      leftWaypointList.value[teachIndex.value - 1].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
    }
    else if(teachType.value === 2) {
      rightWaypointList.value[teachIndex.value - 1].pose = [pose.x, pose.y, pose.z, pose.rx, pose.ry, pose.rz]
    }
  })
}

// 启用/禁用升降柱
function liftEnableChange(val) {
  UseLiftingColumn(val)
}

// 移动到
function moveHere(type: number, index: number){
  MoveToOverPoint(type, index)
}
// 停止移动
function stop(){
  stopMove()
}

// 配置过渡点位选项
function changeWaypointOption(type, index) {
  let params = type === 1? leftWaypointList.value[index-1] : rightWaypointList.value[index-1]

  SetWayPoint(type, index, {
    enable: params.enable,
    followLift: params.followLift,
    followRPY: params.followRPY
  })
}

// 升降柱回原位
function moveEaxisStartPoint() {
  MoveEaxisToPose(lift.minHeight)
}

// 获取过渡点位信息
function refreshWaypoint() {
  GetWayPoint().then(res => {
    show.value = true
    // console.log(res)
    const result = res.property_out.value.wayPointConfig.value

    leftWaypointList.value[0].pose = result.leftWayPoint.value.wayPoint_tcp1_base
    leftWaypointList.value[0].enable = result.leftWayPoint.value.wayPoint_tcp1_enable
    leftWaypointList.value[0].followLift = result.leftWayPoint.value.wayPoint_tcp1_lift
    leftWaypointList.value[0].followRPY = result.leftWayPoint.value.wayPoint_tcp1_rpy

    leftWaypointList.value[1].pose = result.leftWayPoint.value.wayPoint_tcp2_base
    leftWaypointList.value[1].enable = result.leftWayPoint.value.wayPoint_tcp2_enable
    leftWaypointList.value[1].followLift = result.leftWayPoint.value.wayPoint_tcp2_lift
    leftWaypointList.value[1].followRPY = result.leftWayPoint.value.wayPoint_tcp2_rpy

    leftWaypointList.value[2].pose = result.leftWayPoint.value.wayPoint_tcp3_base
    leftWaypointList.value[2].enable = result.leftWayPoint.value.wayPoint_tcp3_enable
    leftWaypointList.value[2].followLift = result.leftWayPoint.value.wayPoint_tcp3_lift
    leftWaypointList.value[2].followRPY = result.leftWayPoint.value.wayPoint_tcp3_rpy

    rightWaypointList.value[0].pose = result.rightWayPoint.value.wayPoint_tcp1_base
    rightWaypointList.value[0].enable = result.rightWayPoint.value.wayPoint_tcp1_enable
    rightWaypointList.value[0].followLift = result.rightWayPoint.value.wayPoint_tcp1_lift
    rightWaypointList.value[0].followRPY = result.rightWayPoint.value.wayPoint_tcp1_rpy

    rightWaypointList.value[1].pose = result.rightWayPoint.value.wayPoint_tcp2_base
    rightWaypointList.value[1].enable = result.rightWayPoint.value.wayPoint_tcp2_enable
    rightWaypointList.value[1].followLift = result.rightWayPoint.value.wayPoint_tcp2_lift
    rightWaypointList.value[1].followRPY = result.rightWayPoint.value.wayPoint_tcp2_rpy

    rightWaypointList.value[2].pose = result.rightWayPoint.value.wayPoint_tcp3_base
    rightWaypointList.value[2].enable = result.rightWayPoint.value.wayPoint_tcp3_enable
    rightWaypointList.value[2].followLift = result.rightWayPoint.value.wayPoint_tcp3_lift
    rightWaypointList.value[2].followRPY = result.rightWayPoint.value.wayPoint_tcp3_rpy
  })
}

onMounted(() => {
  getLiftConfig()
  refreshWaypoint()

  lift.minHeight = stationStore.lift.minHeight
  lift.maxHeight = stationStore.lift.maxHeight
})

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 15px;
  .title {
    width: 180px;
    margin-bottom: 10px;
    font-size: 15px;
    font-weight: 700;
    text-align: left;
    color: #333333;
  }
  .waypoint-option-title {
    position: absolute;
    display: flex;
    left: 700px;
    top: 30px;
    .option {
      width: 95px;
      font-size: 14px;
    }
  }
  .group {
    display: flex;
    .group-title {
      width: 90px;
      text-align: right;
      font-size: 14px;
      margin-top: 10px;
    }
  }

  .content {
    display: flex;
    flex: 1;
    flex-wrap: wrap;
    text-align: left;
    margin-left: 40px;
    .content-item {
      margin-bottom: 5px;
      .dm-switch {
        margin-left: 30px;
      }
    }
    &.lift {
      .content-item {
        margin-bottom: 10px;
        &:last-child {
          margin-bottom: 0;
        }
        .move-start {
          margin-top: 25px;
          margin-left: 20px;
        }
        .dm-switch {
          margin-left: 0;
        }
      }
    }
    .label {
      display: inline-block;
      font-size: 14px;
      min-width: 150px;
      margin-right: 10px;
    }
    .add-btn{
      display: inline-block;
      vertical-align: top;
      width: 90px;
      height: 90px;
      background-image: url("../../assets/add.png");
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
      width: 90px;
      height: 90px;
      margin-left: -18px;
      background-image: url("../../assets/minus.png");
      background-repeat: no-repeat;
      background-size: 100% 100%;
      cursor: pointer;
      &:active {
        opacity: 0.62;
      }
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
.border {
  // width: 100%;
  height: 1px;
  background: #e8e9ee;
  margin: 10px 20px;
}
.content-desc {
  display: flex;
  margin-top: 10px;
  .chart {
    width: 400px;
  }
  .desc {
    text-align: left;
    width: 100%;
    margin-left: 20px;
    font-size: 14px;
    font-weight: 400;
    text-align: left;
    color: #0c0b22;
    line-height: 1.5;
  }
}
</style>
