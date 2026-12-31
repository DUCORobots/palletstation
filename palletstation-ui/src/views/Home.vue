<template>
  <div class="app-container" ref="container">
    <div class="language">
      <language-select/>
    </div>
    <div class="icon" @click="showSetting">
      <svg-icon size="30" name="settings">
      </svg-icon>
    </div>

    <div class="panel">
      <!-- <div class="title">DUCO 多可</div> -->
      <div class="sub-title">PalletStudio</div>
      <div class="sub-title">{{$t('palletStation')}}</div>
      <div class="start-button"  @click="start" ref="startBtn">
        <div class="shadow"></div>
        {{startBtnText}}
      </div>
    </div>

    <init-station v-model="initVisible"></init-station>

  </div>
</template>

<script lang="ts" setup>
import InitStation from './InitStation.vue';
import { onMounted, ref, computed } from 'vue'
import { DUCOKeyboard } from "duco-plus";
import { useAppStore } from '@/store/appStore';
import { InitPallectSystem } from "@/comm/module/config";
import { ElMessage } from "element-plus";
import { useRouter } from "vue-router";
import svgIcon from '@/components/svg-icon'
import LanguageSelect from '@/components/language-select/LanguageSelect.vue'
import { useCommonHook } from '@/hooks/common'
import { requestDirectory } from '@/comm/module/file';
import { i18n } from '@/locales';

const { t } = i18n.global

enum START_STATE {
  start = 0,
  starting = 1,
  poweroff = 2
}

const appSore = useAppStore()
const router = useRouter()

const startBtn = ref<HTMLElement>()
const disabled = ref(false)
const initVisible = ref(false)

const startState = ref(START_STATE.start)
const settingDisabled = ref(false)

const DefaultTypes = [{ label: t('common.null'), value: '' }]

// 工站型号列表
const StationTypes = ref([])
// 吸盘型号列表
const SuckerTypes = ref([])
// 机器人型号列表
const RobotTypes = ref([])
// 升降柱型号列表
const LiftTypes = ref([])
// 安全传感器配置
const SafetyTypes = ref([
  { label: t('common.null'), value: '' },
  { label: t('pallet.safetyOne'), value: 'singleSensor.json' },
  { label: t('pallet.safetyTwo'), value: 'dualSensors.json' }
])

// 开始按钮显示文字
const startBtnText = computed(() => {
  if(startState.value === START_STATE.start) return t('action.start')
  if(startState.value === START_STATE.poweroff) return t('action.poweroffing')
  if(startState.value === START_STATE.starting) return t('action.starting')
  return t('action.start')
})

const { checkAdminPassword } = useCommonHook()

const origin = router.currentRoute.value.query['origin']
// 关机
if(origin === 'poweroff') {
  disabled.value = true
  settingDisabled.value = true
  startState.value = START_STATE.poweroff
}

function showSetting() {
  if(settingDisabled.value) return

  DUCOKeyboard({
    data: '',
    inputType: 'password',
    inputHint: t('password.inputPasswordHint')
  }).then(data => {
    if (checkAdminPassword(data.data)) {
      initVisible.value = true
    } else {
      ElMessage.error(t('password.passwordError'))
    }
  })
}

// 开始
function start() {
  if (disabled.value) return
  disabled.value = true
  startState.value = START_STATE.starting
  InitPallectSystem().then(res => {
    if (res.property_out.value.result.value) {
      disabled.value = false
      startState.value = START_STATE.start
      router.push('/info')
    }
  }).catch(() => {
    disabled.value = false
    startState.value = START_STATE.start
  })
}

// 初始化配置信息
function initTypes() {
  const stationPath = `${appSore.rootPath}/config/station/`
  const suckerPath = `${appSore.rootPath}/config/gripper/`
  const robotPath = `${appSore.rootPath}/config/robot/`
  const liftPath = `${appSore.rootPath}/config/liftingColumn/`
  const safetyPath = `${appSore.rootPath}/config/safetySensor/`

  requestDirectory(stationPath).then(res => {
    const list = res.property_out.value.file.value
    StationTypes.value = list.filter(x => x.endsWith('.json')).map(x => { return { label: x.substring(0, x.length - 5), value: x } })
  })

  requestDirectory(suckerPath).then(res => {
    const list = res.property_out.value.file.value
    SuckerTypes.value = list.filter(x => x.endsWith('.json')).map(x => { return { label: x.substring(0, x.length - 5), value: x } })
  })

  requestDirectory(robotPath).then(res => {
    const list = res.property_out.value.file.value
    RobotTypes.value = list.filter(x => x.endsWith('.json')).map(x => { return { label: x.substring(0, x.length - 5), value: x } })
  })

  requestDirectory(liftPath).then(res => {
    const list = res.property_out.value.file.value
    const types = list.filter(x => x.endsWith('.json')).map(x => { return { label: x.substring(0, x.length - 5), value: x } })
    LiftTypes.value = [...DefaultTypes, ...types]
  })
}

// 等待初始化完成
function waitLoadDone() {
  if(appSore.initDone) {
    initTypes()
  } else {
    setTimeout(() => {
      waitLoadDone()
    }, 500)
  }
}

onMounted(() => {
  waitLoadDone()
})

</script>

<style lang="scss" scoped>
@media (min-aspect-ratio: 16/12 ) {
  .app-container {
    background-size: 100% auto;
  }
}
@media (max-aspect-ratio: 16/12 ) {
  .app-container {
    background-size: auto 100%;
  }
}
.app-container {
  width: 100%;
  height: 100vh;
  overflow: hidden;
  position: relative;
  background: url('../assets/start-bg.jpg');
  background-position: center;
  background-size: 100% auto;
  .panel {
    position: relative;
    width: 418px;
    height: 418px;
    box-sizing: border-box;
    margin: 0 auto;
    top: 50%;
    transform: translateY(-50%);
    background: rgba($color: #ffffff, $alpha: .4);
    border-radius: 16px;
    backdrop-filter: blur(5px) brightness(1.1);
    text-align: center;
    padding-top: 40px;
  }
  .start-button {
    display: flex;
    align-items: center;
    justify-content: center;
    position: relative;
    width: 180px;
    height: 180px;
    margin: 0 auto;
    margin-top: 40px;
    // line-height: 180px;
    background: linear-gradient(180deg,#4ec2ff, #00a7ff 60%);
    border-radius: 90px;
    color: #ffffff;
    font-size: 36px;
    font-weight: 500;
    cursor: pointer;
    &:active {
      opacity: 0.62;
    }
    .shadow {
      position: absolute;
      top: 130px;
      left: 23px;
      width: 134px;
      height: 73px;
      background: #00a7ff;
      filter: blur(23px);
    }
  }
  .icon {
    position: fixed;
    top: 22px;
    right: 20px;
    cursor: pointer;
  }
  .language {
    position: fixed;
    top: 20px;
    right: 65px;
    cursor: pointer;
  }

  .title {
    margin-top: 50px;
    font-size: 30px;
    margin-bottom: 20px;
  }

  .sub-title {
    height: 52px;
    font-size: 34px;
    font-weight: 500;
    color: #0c0b22;
  }
}
</style>
