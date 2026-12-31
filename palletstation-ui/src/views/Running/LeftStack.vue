<template>
  <div class="info">
    <!-- 标题：左垛 / 右垛 -->
    <div class="title">{{ props.side === 'left' ? $t('pallet.leftPallet') : $t('pallet.rightPallet') }}</div>

    <div class="info-container">
      <!-- 启用状态 -->
      <div class="info-item">
        <div class="left">{{ $t('run.enabledState') }}</div>
        <div class="right">
          <status-icon :is-able="!!statusInfo.start"></status-icon>
        </div>
      </div>
      <!-- 运行状态 -->
      <div class="info-item">
        <div class="left">{{ $t('run.runningState') }}</div>
        <div class="right">
          <span>{{ runningStatusDesc }}</span>
        </div>
      </div>
      <!-- 当前层 -->
      <div class="info-item">
        <div class="left">{{ $t('restore.curentLayer') }}</div>
        <div class="right">{{statusInfo.layerCur}}/{{statusInfo.layerSum}}</div>
      </div>
      <!-- 当前箱 -->
      <div class="info-item">
        <div class="left">{{ $t('restore.currentBox') }}</div>
        <div class="right">{{statusInfo.boxCur}}/{{ statusInfo.totalCount }}</div>
      </div>
      <!-- 手动清垛 -->
      <div class="info-item">
        <div class="left" :class="{'disabled': disableClear}">{{ $t('restore.manualClear') }}</div>
        <div class="right">
          <dc-button size="small" type="danger" :disabled="disableClear" @click="clearStack">{{ $t('action.clearStack') }}</dc-button>
        </div>
      </div>
    </div>

    <div class="sat-container">
      <!-- 累计箱数 -->
      <div class="info-item">
        <div class="left">{{ $t('run.totalBox') }}</div>
        <div class="right">{{statusInfo.boxSum}}</div>
      </div>
      <!-- 累计垛数 -->
      <div class="info-item">
        <div class="left">{{ $t('run.totalPallet') }}</div>
        <div class="right">{{statusInfo.palletSum}}</div>
      </div>
      <!-- 平均节拍 -->
      <div class="info-item">
        <div class="left">{{ $t('run.averageBeat') }}</div>
        <div class="right">{{statusInfo.beat}} {{ $t('run.beatUnit') }}</div>
      </div>
      <!-- 平均耗时 -->
      <div class="info-item">
        <div class="left">{{ $t('run.averageTime') }}</div>
        <div class="right">{{statusInfo.time}} {{ $t('run.timeUnit') }}</div>
      </div>
      <!-- 重置计数 -->
      <div class="info-item">
        <div class="left">{{ $t('run.resetCount') }}</div>
        <div class="right">
          <dc-button size="small" type="primary" @click="resetNum">{{$t('action.reset')}}</dc-button>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import { computed, defineProps, ref } from 'vue'
import { ElMessage, ElMessageBox } from "element-plus";
import { Status, useStatusStore } from "@/store/status";
import { ManualClearPallect, ResetPallectCount } from "@/comm/module/config";
import { StackState } from '@/constants/state'
import { i18n } from '@/locales';
const { t } = i18n.global

const statusStore = useStatusStore()
const props = defineProps<{ side: string }>()

// 清垛
function clearStack() {
  const boardStatus = props.side === 'left'? statusStore.leftBoard_status : statusStore.rightBoard_status
  
  if(boardStatus) { // 垛板到位
    ElMessageBox.confirm(t('restore.confirmStackIsEmpty'), t('restore.manualClear')).then(() => {
      ManualClearPallect(props.side === 'left' ? 1 : 2).then(() => {
        ElMessage.success(t('restore.clearStackSuccess'))
      }).catch(() => {
        ElMessageBox.alert(t('restore.clearStackFailed'))
      })
    })
  } else {
    ElMessageBox.alert(t('restore.stackNotInPosition'), t('restore.manualClear'))
  }
}

// 重置计数
function resetNum(){
  ElMessageBox.confirm(t('run.confirmResetCount'), t('common.hint')).then(() => {
    ResetPallectCount(props.side === 'left' ? 1 : 2).then(() => {
      ElMessage.success(t('message.resetSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.resetFailed'))
    })
  })
}

const statusInfo = computed(() => {
  if (props.side === 'right') {
    return {
      start: statusStore.right_enable,            //启用状态（右垛）
      runningStatus: statusStore.right_status,    //运行状态
      layerSum:statusStore.right_layerSum,        //当前层总数
      layerCur:statusStore.rightCur_layer,        //当前层
      boxCur:statusStore.rightCur_count,          //当前箱
      boxSum: statusStore.rightBox_sum,           //累计箱数 : Int
      palletSum: statusStore.rightPallect_sum,    //累计垛数 : Int
      beat: statusStore.rightAvg_beat,            //平均节拍 : Int
      time: statusStore.rightAvg_time,            //平均耗时 : Int
      totalCount: statusStore.right_Boxcount      //当前箱总数
    }
  } else {
    return {
      start: statusStore.left_enable,             //启用状态（左垛）
      runningStatus: statusStore.left_status,     //运行状态
      layerSum:statusStore.left_layerSum,         //当前层总数
      layerCur:statusStore.leftCur_layer,         //当前层
      boxCur:statusStore.leftCur_count,           //当前箱
      boxSum: statusStore.leftBox_sum,            //累计箱数 : Int
      palletSum: statusStore.leftPallect_sum,     //累计垛数 : Int
      beat: statusStore.leftAvg_beat,             //左垛平均节拍 : Int
      time: statusStore.leftAvg_time,             //左垛平均耗时 : Int
      totalCount: statusStore.left_Boxcount       //当前箱总数
    }
  }
})

// 垛的运行状态
const runningStatusDesc = computed(() => {
  switch (statusInfo.value.runningStatus) {
    case 0:
      return t('run.fullStack')    //0：等待清垛
    case 1:
      return t('run.ready')        //1：等待开始
    case 2:
      return t('run.palletizing')  //2：码垛中
    default:
      return t('run.standby')      //待机
  }
})

// 码垛过程中不允许清垛
const disableClear = computed(() => {
  return statusInfo.value.runningStatus === StackState.Running
})

</script>

<style scoped lang="scss">
.info {
  flex: 0 0 325px;
  height: 620px;
  background: white;

  .title {
    height: 67px;
    line-height: 67px;
    font-size: $font-size-large;
    border-bottom: 1px solid #e8e9ee;
  }

  .info-container {
    margin: 20px 20px 0 20px;
    padding-bottom: 15px;
    border-bottom: 1px solid #e8e9ee;

    .info-item {
      line-height: 20px;
      height: 38px;
      margin-bottom: 10px;
      font-size: $font-size-normal;
      color: $text-color;
      display: flex;
      justify-content: space-between;
      align-items: center;

      .left {
        flex: 1;
        text-align: left;
        &.disabled {
          opacity: 0.3;
        }
      }

      .right {
        flex: 1;
        text-align: right;
      }
    }
  }

  .sat-container {
    margin: 20px 20px 0 20px;
    padding-bottom: 15px;

    .info-item {
      line-height: 20px;
      height: 38px;
      margin-bottom: 10px;
      font-size: $font-size-normal;
      color: #999;
      display: flex;
      justify-content: space-between;
      align-items: center;

      .left {
        flex: 1;
        text-align: left;
      }

      .right {
        flex: 1;
        text-align: right;
      }
    }
  }
}
</style>
