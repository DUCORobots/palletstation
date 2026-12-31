<template>
  <!-- 关机 / 状态信息 / 日志 / 操作指导 / 配置模式 -->
  <div class="btn-wrapper left">
      <large-button type="error" @click="poweroff">{{$t('action.poweroff')}}</large-button>
      <large-button type="primary" @click="showStatus">{{$t('pallet.status')}}</large-button>
      <large-button type="primary" @click="$router.push('/log')">{{$t('pallet.log')}}</large-button>
      <large-button type="primary" @click="$router.push('/guide')">{{$t('pallet.operateGuide')}}</large-button>
      <large-button type="primary" v-if="StationStatus.REDY === status" @click="goConfig">{{$t('pallet.configMode')}}</large-button>
  </div>

  <!-- 停止 / 继续 / 忽略并继续 -->
  <div class="btn-wrapper center">
    <large-button type="error" v-if="StationStatus.Runing === status || StationStatus.Pause === status || (StationStatus.ERROR === status && inRunningError)"
      @click="stop">
      {{$t('action.stop')}}
    </large-button>
    <large-button type="success" v-if="StationStatus.Pause === status " @click="continuePallet">{{$t('action.resume')}}</large-button>
    
    <large-button type="error" v-if="StationStatus.ERROR === status" @click="ignore">{{$t('pallet.ignoreResume')}}</large-button>
  </div>

  <!-- 暂停 / 整站复位 / 开始  -->
  <div class="btn-wrapper right">
    <large-button type="success" @click="pause" v-if="StationStatus.Runing===status">{{$t('action.pause')}}</large-button>
    <large-button type="warn" v-if="StationStatus.ERROR === status" @click="restoreStation">{{$t('pallet.stationRestore')}}</large-button>
    <large-button type="success" v-if="StationStatus.REDY===status" @click="start(1)">{{$t('common.start')}}</large-button>
  </div>

</template>

<script setup lang="ts">
import { StationStatus } from "@/constants/state";
import { useStatusStore } from "@/store/status";
import { computed, watch, ref } from 'vue'
import { useRouter } from "vue-router";
import { ElMessageBox, ElMessage } from "element-plus";
import {
  ContinuePallect,
  PausePallect,
  ResetStation,
  Shutdown,
  StartPallectSystem,
  StopPallect,
  SwitchModel
} from "@/comm/module/config";
import { DUCOKeyboard } from "duco-plus";
import { useCommonHook } from '@/hooks/common'
import { i18n } from '@/locales';
import { useStationStore } from "@/store/station";
const { t } = i18n.global

const stationStore = useStationStore()
const statusStore = useStatusStore()
const { checkPassword } = useCommonHook()

const status = computed(() => {
  return statusStore.system_status
})

// 运行过程中发生的故障，根据该状态是否显示停止按钮
const inRunningError = ref(false)

// 不是由初始和待机状态且换到故障状态时
watch(() => status.value, (newVal, oldVal) => {
  if(newVal === StationStatus.ERROR) {
    if(oldVal === StationStatus.REDY || oldVal === StationStatus.INIT) {
      inRunningError.value = false
    } else {
      inRunningError.value = true
    }
  }
})

const router = useRouter()

//关机
function poweroff() {
  ElMessageBox.confirm(t('message.confirmPoweroff'), t('common.hint')).then(() => {
    router.push({ path: '/', query: { origin: 'poweroff' } })
    Shutdown()
  })
}

// 显示状态页面
function showStatus() {
  router.push({ path: '/status' })
}

// 暂停
function pause(){
  PausePallect()
}

//停止
function stop(){
  if(status.value === StationStatus.ERROR) {
    ElMessage.warning(t('message.handleFault'))
  }
  StopPallect()
}

// 继续码垛
function continuePallet(){
  ContinuePallect(1)
}

// 切换到配置模式
function goConfig(){
  DUCOKeyboard({
    inputHint:t('password.inputPasswordHint')
  }).then(data => {
    if(checkPassword(data.data)) {
      SwitchModel(statusStore.password, 1)
      router.push('/project')
    }else {
      ElMessage.error(t('password.passwordError'))
    }
  })
}

// 复位
function restoreStation(){
  ResetStation().then(() => {
    router.push('/restore')
  })
}

// 开始码垛
function start(type){
  //判断运行配置信息提示启用选项
  if(stationStore.stationParams.tips) {
    ElMessageBox.confirm(t('message.confirmProject'), t('common.hint'))
    .then(() => {
      StartPallectSystem(type)
    })
    .catch(() => {
      //
    })
  }
  else {
    StartPallectSystem(type)
  }
}

// 忽略并继续
function ignore(){
  ElMessageBox.confirm(t('message.ignoreErrorResumeHint'),t('common.hint')).then(() => {
    ContinuePallect(2)
  })
}

</script>

<style scoped lang="scss">
.btn-wrapper {
  flex:1;
  &.left{
    display: flex;
  }
  &.center{
    display: flex;
    margin-left: 12px;
  }
  &.right{
    display: flex;
    justify-content: flex-end;
  }
}
</style>
