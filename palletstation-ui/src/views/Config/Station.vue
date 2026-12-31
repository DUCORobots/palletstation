<template>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.startPoint') }}
    </div>
    <div class="content content-item">
      <div class="desc">{{ $t('common.config') }}</div>
      <el-button type="primary" class="btn" @click="showTeach">{{ $t('action.teach') }}</el-button>
      <press-button type="primary" class="btn" @press="moveHere" @release="stopMove">{{ $t('action.moveHere') }}</press-button>
      <status-icon style="margin-left: 10px;" :is-able="startPointTeached"></status-icon>
    </div>
  </div>
  <div class="divide"></div>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.stationSpeed') }}
    </div>
    <div class="content">
      <div class="desc">{{ $t('pallet.globalSpeed') }}(%)</div>
      <slider @change="speedChange"  v-model="speed" :min="1" :max="100"></slider>
    </div>
  </div>
  <div class="divide"></div>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.softwareVersion') }}
    </div>
    <div class="content" >
      <div class="desc" style="flex-basis: 100%">PalletStudio {{ $t('common.softVersion') }} <strong>{{ info.pallect_software }}</strong> </div>
      <!--<div class="desc" style="flex-basis: 100%">DUCO Core {{ $t('common.softVersion') }} <strong>{{info.duco_core_software}}</strong></div>-->
    </div>

  </div>
  <teach v-model="dialogVisible" :mode="1" @confirm="record"></teach>

</template>

<script lang="ts" setup>
import {useStatusStore} from "@/store/status";
import slider from '@/components/slider/index.vue'
import {ref,computed} from "vue";
import teach from '@/components/Teach.vue'
import {MoveToStart, SaveCurrentStart, SetStationSpeed} from "@/comm/module/config";
import * as TeachApi from '@/comm/module/teach'
import {isEmptyPoint} from "@/utils";
const statusStore = useStatusStore()
const info = statusStore.$state
const speed = ref(info.robot_speed)
const dialogVisible = ref(false)

const startPointTeached = computed(() => {
  const point = statusStore.start_tcp
  return isEmptyPoint(point)
})
function speedChange(v){
  SetStationSpeed(v)
}
function showTeach(){
  dialogVisible.value = true
}
function moveHere(){
  MoveToStart()
}
function stopMove(){
  TeachApi.stopMove()
}
function record(){
  //TODO
  SaveCurrentStart()
}

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;
  .title{
    flex: 0 0 140px;
    line-height: 45px;
    width: 140px;
    font-size: 15px;
    font-weight: 700;
    text-align: left;
    color: #333333;
  }
  .content-item {
    display: flex;
    align-items: center;
  }
  .content{
    flex: 1;
    display: flex;
    flex-wrap: wrap;
    min-height: 45px;
    line-height: 45px;
    text-align: left;
    .desc{
      display: inline-block;
      font-size: 14px;
      min-width: 83px;
      margin-right: 10px;
    }
    .btn{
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
.divide{
  height: 0;
  border-bottom: 1px solid #e8e9ee;
  margin: 20px;
}
</style>
