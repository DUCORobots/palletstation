<template>
  <div class="app-container">
    <div class="main-info">
      <div class="main-content">
        <!-- 吸盘吸到料信号 / 取料信号(左取料信号) / 右取料信号  -->
        <div class="panel">
          <div class="status-info">
            <div class="label">{{ $t('status.suckerSignal') }}</div>
            <status-icon v-for="(o, index) in state.io_inSuckerCheck" :key="index" :is-able="o"></status-icon>
          </div>
          <div class="stack pick">
            <div class="status-info">
              <div class="label">{{ !isDoubleLine ? $t('status.pickSignal') : $t('status.leftPickSignal') }}</div>
              <status-icon :is-able="state.pick_status"></status-icon>
            </div>
            <div class="status-info" v-if="isDoubleLine">
              <div class="label">{{ $t('status.rightPickSignal') }}</div>
              <status-icon :is-able="state.right_pick_status"></status-icon>
            </div>
          </div>
          <!-- <div class="status-info">
            <div class="label">急停信号</div>
            <status-icon :is-able="state.eStop_status"></status-icon>
          </div> -->
        </div>
        
        <div class="stack">
          <!-- 左垛板到位信号 / 左满垛信号 / 左清垛信号 -->
          <div class="left panel">
            <div class="status-info">
              <div class="label">{{ $t('status.leftStackReady') }}</div>
              <status-icon :is-able="state.leftBoard_status"></status-icon>
            </div>
            <div class="status-info">
              <div class="label">{{ $t('status.leftStackFull') }}</div>
              <status-icon :is-able="state.leftFull_status"></status-icon>
            </div>
            <div class="status-info">
              <div class="label">{{ $t('status.leftStackClear') }}</div>
              <status-icon :is-able="state.leftClear_status"></status-icon>
            </div>
          </div>
          <!-- 右垛板到位信号 / 右满垛信号 / 右清垛信号 -->
          <div class="right panel">
            <div class="status-info">
              <div class="label">{{ $t('status.rightStackReady') }}</div>
              <status-icon :is-able="state.rightBoard_status"></status-icon>
            </div>
            <div class="status-info">
              <div class="label">{{ $t('status.rightStackFull') }}</div>
              <status-icon :is-able="state.rightFull_status"></status-icon>
            </div>
            <div class="status-info">
              <div class="label">{{ $t('status.rightStackClear') }}</div>
              <status-icon :is-able="state.rightClear_status"></status-icon>
            </div>
          </div>
        </div>

        <!-- 工站版本信息 -->
        <div class="version">
          <div class="title">{{ $t('pallet.softwareVersion') }}</div>
          <div class="desc">PalletStudio {{ $t('common.softVersion') }} <strong>{{ state.pallect_software }}</strong> </div>
        </div>
      </div>
    </div>

    <!-- 返回 按钮 -->
    <div class="btn-wrapper">
      <div></div>
      <large-button type="primary" @click="$router.back(-1)">{{ $t('action.back') }}</large-button>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { computed } from "vue";
const store = useStatusStore()
const stationStore = useStationStore()
const state = store.$state

//单双线标识
const isDoubleLine = computed(() => stationStore.stationParams.doubleLine)

</script>

<style lang="scss" scoped>
.app-container {
  width: 100%;
  height: 100vh;
  .main-info {
    display: flex;
    justify-content: space-between;
    height: calc(100% - 94px);
    box-sizing: border-box;
    padding: 10px;
    background: $bg-color;
    user-select: none;
    text-align: left;
    .main-content {
      width: 100%;
      box-sizing: border-box;
      padding: 20px;
      background: #fff;
      .panel {
        width: 50%;
      }
      .stack {
        display: flex;
        margin-top: 40px;
        .panel {
          flex: 1;
        }
        &.pick {
          width: 200%;
          margin-top: 0px;
          .status-info {
            width: 50%;
            margin-bottom: 0px;
            box-sizing: border-box;
          }
        }
      }
      .version {
        display: flex;
        justify-content: space-between;
        box-sizing: border-box;
        width: 50%;
        margin-top: 40px;
        padding: 0 30px;
        .title {
          width: 160px;
        }
      }
    }

    .status-info {
      display: flex;
      justify-content: space-between;
      line-height: 45px;
      padding: 0 30px;
      margin-bottom: 20px;

      .label {
        flex: 0 0 160px;
        height: 20px;
        line-height: 20px;
        margin-right: 20px;
        font-size: 14px;
        font-weight: 400;
        text-align: left;
        color: #0c0b22;
      }
    }
  }

  .btn-wrapper {
    display: flex;
    align-items: center;
    justify-content: space-between;
    height: 94px;
    padding: 0 20px;
  }
}
</style>