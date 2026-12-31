<template>
  <div class="app-container">
    <div class="main-info">
      <!-- 左侧 导航栏 -->
      <side-menu v-model:current="current"></side-menu>
      <!-- 右侧 对应内容 -->
      <div class="config-content">
        <instruction v-if="current===1"></instruction>
        <basic v-if="current===2"></basic>
        <stack-config ref="shapeRef" v-if="current===3"></stack-config>
        <extend v-if="current===4"></extend>
        <backstage v-if="current===5"></backstage>
        <check v-if="current===6"></check>


        <!-- <station v-if="current===1"></station> -->
        <!-- <pick v-if="current===2"></pick> -->
        <!-- <shape ref="shapeRef" v-show="current===3"></shape> -->
        <!-- <board v-if="current===4"></board> -->
        <!-- <pallet v-if="current===5"></pallet> -->
        <!-- <safe v-if="current===6"></safe> -->
        <!-- <advance-setting v-if="current===9"></advance-setting> -->
        <!-- <check v-if="current===7"></check> -->
        <!-- <setting v-if="current===8"></setting> -->
        <!-- <project-management ref="projectRef" v-show="current===10"></project-management> -->
      </div>
    </div>
    <!-- 运行模式 / 状态信息 / 日志 / 保存-->
    <div class="btn-wrapper">
      <div class="left">
        <large-button type="primary" @click="run">{{ $t('pallet.runMode') }}</large-button>
        <large-button type="primary" @click="showStatus">{{$t('pallet.status')}}</large-button>
        <!-- <large-button type="primary" @click="back">{{ $t('action.back') }}</large-button> -->
        <large-button type="primary" @click="$router.push('/log')">{{ $t('pallet.log') }}</large-button>
        <large-button type="primary" @click="$router.push('/project')">{{ $t('action.back') }}</large-button>
      </div>
      <div class="center"></div>

      <!-- 当前配置显示 -->
      <div class="right">
        <!-- <large-button v-show="saveBtnVisible" type="primary" @click="save">{{ $t('action.save') }}</large-button> -->
        <span>{{ $t('project.currentProject') }}: </span>
        <span class="current">{{ currProjectName }}</span>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import instruction from "./Simple/Instruction.vue"
import basic from "./Simple/Basic.vue"
import StackConfig from "./Simple/StackConfig.vue"
import extend from "./Simple/Extend.vue"
import backstage from "./Simple/Backstage.vue"
import check from './Check.vue'


import sideMenu from './SideMenu.vue'
// import station from './Station.vue'
// import pick from './Pick.vue'
// import shape from './Shape.vue'
// import board from './Board.vue'
// import pallet from './Pallet.vue'
// import safe from './Safe.vue'
// import setting from './Setting.vue'
// import AdvanceSetting from './AdvanceSetting.vue'
// import ProjectManagement from './ProjectManagement.vue'
import { DUCOKeyboard } from 'duco-plus'
import { ref, watch, computed, onMounted } from 'vue'
import { ElMessage, ElMessageBox } from "element-plus";
import { useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { useInteractionStore } from '@/store/interactionStore'
import { useRouter } from "vue-router";
import { SwitchModel } from "@/comm/module/config";
import { useCommonHook } from '@/hooks/common'
import { SaveProject } from '@/comm/module/project'
import { i18n } from '@/locales';
import { isEmptyString } from '@/utils';
import { useCheckStore } from '@/store/checkStore';

const { t } = i18n.global

const router = useRouter()
const statusStore = useStatusStore()
const stationStore = useStationStore()
const { checkPassword, checkBoxChanged, checkProjectChanged } = useCommonHook()
const interactionStore = useInteractionStore()
const checkStore = useCheckStore()

const current = ref(1)
const projectRef = ref()
const shapeRef = ref()
const saveBtnVisible = ref(false)
const currProjectName = computed(() => isEmptyString(stationStore.project)? t('common.default'): stationStore.project)

watch(() => current.value, () => {
  if(current.value === 10) {
    projectRef.value.refreshProject()
  }
  if(current.value === 3) {
    if(shapeRef.value) shapeRef.value.open()
  }
})

function back() {
  if(checkProjectChanged()) {
    ElMessageBox.confirm(t('message.comfirmDiscardChanges')).then(() => {
      router.push('/project')
      interactionStore.setShapeInit(false)
      checkStore.clearDetectReachInfo()
    })
  } else {
    router.push('/project')
    interactionStore.setShapeInit(false)
    checkStore.clearDetectReachInfo()
  }
}

// 切换到运行模式
function run(){
  // 检测箱子参数是否发生变化，若变化，提示用户重新设置垛型
  if(checkBoxChanged()) {
    ElMessageBox.alert(t('pallet.boxParamsChangedHint'))
    return
  }
  // DUCOKeyboard({
  //   data:'',
  //   inputHint: t('password.inputPasswordHint')
  // }).then(data => {
  //   if(checkPassword(data.data)) {
      SwitchModel(statusStore.password,2)
      router.push('/info')
  //   } else {
  //     ElMessage.error(t('password.passwordError'))
  //   }
  // })
}

// 显示状态信息页面
function showStatus() {
  router.push({ path: '/status' })
}

//保存配置
// function save() {
//   if(isEmptyString(currProjectName.value)) return

//   if(shapeRef.value) {
//     shapeRef.value.saveStack().then(() => {
//       SaveProject(currProjectName.value).then(() => {
//         ElMessage.success(t('message.saveSuccess'))
//       }).catch(() => {
//         ElMessage.error(t('message.saveFailed'))
//       })
//     })
//   } else {
//     SaveProject(currProjectName.value).then(() => {
//       ElMessage.success(t('message.saveSuccess'))
//     }).catch(() => {
//       ElMessage.error(t('message.saveFailed'))
//     })
//   }
// }

onMounted(() => {
  console.log("config mounted")
  setTimeout(() => {
    saveBtnVisible.value = true
  }, 500)
})

</script>

<style scoped lang="scss">
.app-container {
  width: 100%;
  height: 100vh;
  overflow: hidden;
  .main-info {
    height: calc(100% - 94px);
    padding: 10px;
    display: flex;
    justify-content: space-between;
    background: $bg-color;
    box-sizing: border-box;
    .config-content {
      padding-top: 20px;
      background: white;
      // height: 604px;
      flex: 1;
    }
  }
  .btn-wrapper {
    display: flex;
    justify-content: space-between;
    height: 94px;
    padding: 0 20px;
    background: #fff;
    .left{
      text-align: left;
      // flex:1;
    }
    .center{
      flex:1;
      text-align: center;
    }
    .right{
      flex:1.5;
      text-align: left;
      display: flex;
      align-items: center;
      .current {
        margin-left: 10px;
      }
    }
  }
}
</style>
