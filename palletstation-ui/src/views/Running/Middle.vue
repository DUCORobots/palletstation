 <template>
  <div class="info">
    <!-- 标题：整站概览 -->
    <div class="title">{{ $t('run.stationDashboard') }}</div>

    <div class="info-container">
      <!-- 当前配置 -->
      <div class="line">
        <div class="project">
          {{ $t('run.currentSettings') }}：
          <div class="name">{{ projectName }}</div>
          <!-- 选择配置 -->
          <dc-button type="primary" size="small" @click="selectProject" :disabled="info.system_status !== StationStatus.REDY">{{ $t('project.selectProject') }}</dc-button>
        </div>
      </div>
      <!-- 机器人模式：手动 / 自动 -->
      <div class="line">
        <div class="robot-mode">
          {{ $t('run.robotMode') }}：
          <div>{{ robotModeText }}</div>
        </div>
      </div>
      <!-- 全局速度 -->
      <div class="line">
        {{ $t('pallet.globalSpeed') }}(%):
        <number-input v-model="speed" :min="0" :max="100" :input-type="1"
          @change="speedChange"></number-input>
      </div>
      <!-- 整站状态：待机 / 故障 / 暂停 / 运行中  -->
      <img width="80" height="80" :src="imageSrc"  alt="">
      <div class="text" :class="iconName">{{ statusText }}</div>
      <div class="error-desc" v-if="info.system_status === StationStatus.ERROR">
        {{logList[0] ? logList[0]:''}}
      </div>
      <dc-button size="small" type="danger" v-if="info.system_status === StationStatus.ERROR" @click="viewError">{{ $t('action.view') }}</dc-button>

      <el-dialog
        :title="$t('run.errorLog')"
        v-model="dialogVisible"
        >
        <div style="margin-bottom: 10px;" v-for="(item,idx) in logList" :key="idx">{{idx+1}} {{item}}</div>
        <template #footer >
          <dc-button size="small" @click="dialogVisible = false">{{ $t('action.confirm') }}</dc-button>
        </template>
      </el-dialog>
      
    </div>

    <div class="sat-container">
      <!-- 累计箱数 -->
      <div class="info-item">
        <div class="left">{{$t('run.totalBox')}}</div>
        <div class="right">{{info.history_box}}</div>
      </div>
      <!-- 累计垛数 -->
      <div class="info-item">
        <div class="left">{{ $t('run.totalPallet') }}</div>
        <div class="right">{{info.history_pallect}}</div>
      </div>
      <!-- 平均速度-箱 -->
      <div class="info-item">
        <div class="left">{{ $t('run.averageBox') }}</div>
        <div class="right">{{info.speed_box}} {{ $t('run.boxHourUnit') }}</div>
      </div>
      <!-- 平均速度-垛 -->
      <div class="info-item">
        <div class="left">{{ $t('run.averagePallet') }}</div>
        <div class="right">{{info.speed_pallect}} {{ $t('run.palletHourUnit') }}</div>
      </div>
      <!-- 重置计数 -->
      <div class="info-item">
        <div class="left">{{ $t('run.resetCount') }}</div>
        <div class="right">
          <dc-button type="primary" size="small" @click="reset">{{ $t('action.reset') }}</dc-button>
        </div>
      </div>
    </div>

    <!-- 选择配置弹框 -->
    <el-dialog 
      :title="$t('project.selectProject')" 
      v-model="projectDialogVisible"
      :close-on-click-modal="false"
      :close-on-press-escape="false"
      @open="openProjectListDialog"
      >
      <div class="list">
        <div class="pro-item" v-for="(item, index) in projectList" :key="index">
          <dc-radio :label="item.name" v-model="project">{{ item.name }}</dc-radio>
        </div>
      </div>
      <template #footer >
        <dc-button size="small" @click="projectDialogVisible = false">{{ $t('action.cancel') }}</dc-button>
        <dc-button size="small" type="primary" @click="confirmCurProject">{{ $t('action.confirm') }}</dc-button>
      </template>
    </el-dialog>

  </div>
</template>

<script lang="ts" setup>
import { computed, ref, watch } from 'vue'
import { useStatusStore } from "@/store/status";
import { useStationStore } from '@/store/station';
import { useProjectStore } from '@/store/projectStore';
import { StationStatus, RobotMode } from "@/constants/state";
import error from '@/assets/error.png'
import ready from '@/assets/ready.png'
import run from '@/assets/stop.png'
import { getErrorList } from "@/comm/module/log";
import { ElMessage, ElMessageBox } from "element-plus";
import { ResetPallectCount, SetStationSpeed } from "@/comm/module/config";
import { SwitchProject } from '@/comm/module/project';
import { isEmptyString } from '@/utils';
import { i18n } from '@/locales';
const { t } = i18n.global

const statusStore = useStatusStore()
const stationStore = useStationStore()
const projectStore = useProjectStore()
const info = statusStore.$state

const project = ref("")
const projectDialogVisible = ref(false)
const speed = ref(info.robot_speed)
const logList = ref<string[]>([])
const dialogVisible = ref(false)

const projectList = computed(() => {
  return projectStore.projects
})

// 查看故障报错信息
function viewError(){
  dialogVisible.value = true
  getErrorList().then(res => {
    logList.value = res.property_out.value.errorInfos.value
  })
}

watch(() => info.system_status,(v) => {
    if(v === StationStatus.ERROR) {
      getErrorList().then(res => {
      logList.value = res.property_out.value.errorInfos.value
    })
  }
})

//选择配置
function selectProject(){
  projectStore.updateProject()
  projectDialogVisible.value = true
}

//打开选择配置对话框
function openProjectListDialog(){
  project.value = stationStore.project
}

//确认配置选择
function confirmCurProject(){
  SwitchProject(project.value)
  .then(() => {
    stationStore.setConfig({ project: project.value })
    projectDialogVisible.value = false
    ElMessage.success(t('message.switchSuccess'))
  })
  .catch(() => {
    ElMessage.error(t('message.switchFailed'))
  })
}

//设置工站全局速度
function speedChange(v){
  SetStationSpeed(v)
}

// 重置计数
function reset(){
  ElMessageBox.confirm(t('message.confirmResetCountHint'), t('common.hint')).then(() => {
    ResetPallectCount(3).then(() => {
      ElMessage.success(t('message.resetSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.resetFailed'))
    })
  })
}

// 当前使用的配置名称
const projectName = computed(() => isEmptyString(stationStore.project)? t('common.default'): stationStore.project)

const imageSrc = computed(() => {
  const status = info.system_status
  switch (status){
    case StationStatus.REDY:
      return ready
    case StationStatus.ERROR:
      return error
    case StationStatus.Pause:
      return ready
    case StationStatus.Runing:
      return run
    default:
      return ready
  }
})

const statusText = computed(() => {
  const status = info.system_status
  switch (status){
    case StationStatus.REDY:
      return t('common.standby')   //待机
    case StationStatus.ERROR:
      return t('common.error')     //故障
    case StationStatus.Pause:
      return t('common.paused')    //暂停
    case StationStatus.Runing:
      return t('common.running')   //运行中
    default:
      return t('common.standby')   //待机
  }
})

const iconName = computed(() => {
  const status = info.system_status
  switch (status){
    case StationStatus.REDY:
      return 'ready'
    case StationStatus.ERROR:
      return 'error'
    case StationStatus.Pause:
      return 'ready'
    case StationStatus.Runing:
      return 'run'
    default:
      return 'ready'
  }
})

const robotModeText = computed(() => {
  const mode = info.robot_mode
  if(mode === RobotMode.Manual) {
    return t('common.manual')
  } 
  else if(mode === RobotMode.Auto) {
    return t('common.auto')
  }
  return ''
})

</script>

<style scoped lang="scss">
@import '@/scss/mixin.scss';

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
  .info-container{
    height: 256px;
    margin: 20px;
    border-bottom: 1px solid #e8e9ee;
    .line {
      line-height: 38px;
      height: 38px;
      display: flex;
      align-items: center;
      justify-content: space-between;
    }
    .project {
      flex: 1;
      display: flex;
      align-items: center;
      justify-content: space-between;
      .name {
        width: 110px;
        overflow: hidden;
        white-space: nowrap;
        text-overflow: ellipsis;
      }
    }
    .robot-mode {
      display: flex;
      justify-content: center;
    }
    .text{
      font-size: 35px;
      margin-top: -25px;
      &.ready{
        color: $normal-color;
      }
      &.error{
        color: $color-danger;
      }
      &.run{
        color: #2bb575;
      }
    }
    .error-desc{
      height: 20px;
      line-height: 20px;
      overflow: hidden;
      margin-bottom: 10px;
      // width: 280px;
    }
  }
  .sat-container{
    margin:20px 20px 0 20px;
    padding-bottom: 15px;
    .info-item{
      line-height: 20px;
      height:38px;
      margin-bottom: 10px;
      font-size: $font-size-normal;
      color: #999;
      display: flex;
      justify-content: space-between;
      align-items: center;
      .left{
        flex:1;
        text-align: left;
      }
      .right{
        flex:1;
        text-align: right;
      }

    }
  }
  @include scrollbar;
  .list{
    max-height: 260px;
    overflow: auto;
    .pro-item {
      display: flex;
      flex-direction: column;
      align-items: flex-start;
      margin-left: 40%;
    }
  }
}
</style>
