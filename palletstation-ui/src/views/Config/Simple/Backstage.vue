<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-21 14:12:50
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-30 18:25:19
 * @FilePath: /palletstation-ui/src/views/Config/Simple/Backstage.vue
 * @Description: 后台参数->垛板坐标系偏置、最大真空等待时间、真空释放延时、自动升降高度、左/右取料抬升高度
-->
<template>
  <div class="config-item">
    <!-- 标题：垛板坐标系偏置 -->
    <div class="title">{{ $t('pallet.palletCoordOffset') }}</div>
    <div class="content">
      <!-- 左垛 -->
      <div class="stack-item">
        <div class="group-title">{{ $t('pallet.leftPallet') }}</div>
        <div class="stack-content">
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[index] }}(mm)</div>
              <number-input v-model="leftOffset[index]" :min="-3000" :max="3000"></number-input>
            </div>
          </div>
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[3+index] }}(°)</div>
              <number-input v-model="leftOffset[3+index]" :min="-360" :max="360"></number-input>
            </div>
          </div>
        </div>
        <div class="img">
          <img width="150" src="@/assets/left-coord.jpg"/>
        </div>
      </div>
      <!-- 右垛 -->
      <div class="stack-item">
        <div class="group-title">{{$t('pallet.rightPallet')}}</div>
        <div class="stack-content">
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[index] }}(mm)</div>
              <number-input v-model="rightOffset[index]" :min="-3000" :max="3000"></number-input>
            </div>
          </div>
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[3+index] }}(°)</div>
              <number-input v-model="rightOffset[3+index]" :min="-360" :max="360"></number-input>
            </div>
          </div>
        </div>
        <div class="img">
          <img width="150" src="@/assets/right-coord.jpg"/>
        </div>
      </div>
    </div>
  </div>

  <!-- 分割线 -->
  <div class="border"></div>

  <div class="config-item params">
    <div class="field">
      <!-- 最大真空等待时间 -->
      <div class="content-item">
        <div class="label">{{ $t('pallet.maxWaitingTime') }}(ms)</div>
        <number-input v-model="pickWait" :step="100" :min="0" :max="10000" :input-type="1"></number-input>
      </div>
      <!-- 真空释放延时 -->
      <div class="content-item">
        <div class="label">{{ $t('pallet.releaseDelay') }}(ms)</div>
        <number-input v-model="releaseDelay" :step="10" :min="0" :max="1000" :input-type="1"></number-input>
      </div>
      <!-- 自动升降高度 -->
      <div class="content-item">
        <div class="label">{{ $t('lift.liftAutoHeight') }}(mm)</div>
        <number-input v-model="autoLiftHeight" :min="1" :max="3000"  :input-type="1"></number-input>
      </div>
      <!-- 偏置百分比 -->
      <div class="content-item">
        <div class="label">{{ $t('lift.offsetPercentage') }}(%)</div>
        <number-input v-model="scaleOutRatio" :min="1" :max="100"  :input-type="1"></number-input>
      </div>
    </div>
    <div class="field">
      <!-- 左取料抬升高度 -->
      <div class="content-item">
        <div class="label">{{ !isDoubleLine ? $t('pallet.pickLiftHeight') : $t('pallet.leftPickLiftHeight') }}(mm)</div>
        <number-input v-model="leftPickHeight" :input-type="1"></number-input>
      </div>
      <!-- 右取料抬升高度 -->
      <div class="content-item" v-if="isDoubleLine">
        <div class="label">{{ $t('pallet.rightPickLiftHeight') }}(mm)</div>
        <number-input v-model="rightPickHeight" :input-type="1"></number-input>
      </div>
      <!-- 初始位置 -->
      <div class="content-item">
        <div class="label">{{ $t('pallet.startPoint') }}</div>
        <el-button class="btn" @click="showTeach">{{ $t('action.teach') }}</el-button>
        <press-button class="btn" @press="moveHere" @release="stop">{{ $t('action.moveHere') }}</press-button>
        <status-icon class="icon" :is-able="startPointTeached"></status-icon>
      </div>
    </div>
  </div>

  <!-- 示教点位弹框 -->
  <teach v-model="teachVisible" @confirm="recordStart"></teach>
</template>

<script lang='ts' setup>
import Teach from '@/components/Teach.vue';
import { ref, onMounted, onBeforeUnmount, computed } from 'vue'
import { GetConfig, SetConfig, SetWaitTime, SetPickHeight, SetAutoLiftHeight, MoveToStart, SaveCurrentStart, SetScaleOutRatio } from '@/comm/module/config';
import { stopMove } from '@/comm/module/teach';
import { useStationStore } from '@/store/station';
import { useStatusStore } from "@/store/status";
import { isEmptyPoint } from "@/utils";

const stationStore = useStationStore()
const statusStore = useStatusStore()

const tags = ['X', 'Y', 'Z', 'RX', 'RY', 'RZ']
const leftOffset = ref([0,0,0,0,0,0])   //左垛 垛板坐标系偏置
const rightOffset = ref([0,0,0,0,0,0])  //右垛 

//单双线标识
const isDoubleLine = computed(() => stationStore.stationParams.doubleLine)

//最大真空等待时间
const pickWait = ref(5000)   
//真空释放延时
const releaseDelay = ref(5000)
//自动升降高度
const autoLiftHeight = ref(500)
//左/右取料抬升高度
const leftPickHeight = ref(500)
const rightPickHeight = ref(500)
// 放置偏移比例1--100
const scaleOutRatio = ref(8)

//示教弹框是否显示标志
const teachVisible = ref(false)
const startPointTeached = computed(() => {
  const point = statusStore.start_tcp
  return isEmptyPoint(point)
})

const showTeach = () => {
  teachVisible.value = true
}
//按住 移动到此点
const moveHere = () => {
  MoveToStart()
}
//松开 移动到此点
const stop = () => {
  stopMove()
}
//记录初始位置
const recordStart = () => {
  SaveCurrentStart()
}

//后台参数设置保存
function saveParams() {
  const params = {
    leftOffset: leftOffset.value,
    rightOffset: rightOffset.value
  }
  SetConfig(params)
  SetWaitTime(pickWait.value, releaseDelay.value)
  SetAutoLiftHeight(autoLiftHeight.value)
  SetPickHeight(leftPickHeight.value, rightPickHeight.value)
  SetScaleOutRatio(scaleOutRatio.value)
}

//进入后台参数页面获取参数信息
onMounted(() => {
  GetConfig()
  .then(res => {
    console.log("GetConfig===>",res)
    const info = res.property_out.value.station_info.value
    leftOffset.value = info.lWobjOffset
    rightOffset.value = info.rWobjOffset

    autoLiftHeight.value = info.eaxisHeight
    pickWait.value = info.pickWaitTime
    releaseDelay.value = info.releaseDelayTime

    leftPickHeight.value = info.leftPickUpHeight
    rightPickHeight.value = info.rightPickUpHeight

    scaleOutRatio.value = info.scaleOutRatio

  })
})

//退出后台参数页面时保存参数设置
onBeforeUnmount(() => {
  saveParams()
})
    
</script>

<style lang="scss" scoped>
.config-item {
  padding: 0 20px;
  margin-top: 10px;
  &:first-child {
    margin-top: 0px;
  }
  .title {
    font-size: 15px;
    font-weight: 700;
    margin-bottom: 10px;
    text-align: left;
    color: #333333;
  }
  .content {
    display: flex;
    min-height: 45px;
    line-height: 45px;
    text-align: left;
    .stack-item {
      flex: 1;
      .group-title {
        // width: 100px;
      }
      .stack-content {
        display: flex;
        .line {
          margin-left: 10px;
          &:first-child {
            margin-left: 0;
          }
          .item {
            display: flex;
            align-items: center;
            width: 200px;
            .label {
              width: 60px;
            }
            .el-input-number {
              width: 140px;
            }
          }
        }
      }
      .img {
        display: flex;
        justify-content: center;
      }
    }
  }
  &.params {
    display: flex;
    .field {
      flex: 1;
      .content-item {
        display: flex;
        align-items: center;
        height: 45px;
        .label {
          width: 200px;
          text-align: left;
        }
        .btn {
          height: 40px;
          color: $text-color;
          border: 1px solid #d3d3d3;
          border-radius: 8px;
        }
        .icon {
          margin-left: 10px;
        }
      }
    }
  }
}
.border {
  height: 1px;
  background: #e8e9ee;
  margin: 15px 20px;
}
</style>