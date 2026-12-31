<template>
  <div class="dialog-wrapper">
    <el-dialog 
      v-model="dialogVisible" 
      top="60px"
      :fullscreen="dialogVisible"
      @open="open"
      >
      <!-- 工站配置 选项框、新增、重命名、删除、导入、导出 -->
      <div class="head">
        <div class="title">{{ $t('station.stationConfig') }}</div>
        <el-select v-model="currentStation" @change="stationChange">
          <el-option v-for="(name, index) in stationList"
            :key="index" :value="name" :label="name">
          </el-option>
        </el-select>
        <el-button class="btn" @click="addConfig">{{ $t('action.add') }}</el-button>
        <el-button class="btn" :disabled="!isCustomStation[activeIndex]" @click="renameConfig(currentStation)">{{ $t('action.rename') }}</el-button>
        <el-button class="btn" :disabled="!isCustomStation[activeIndex]" @click="deleteConfig(currentStation)">{{ $t('action.delete') }}</el-button>
        <el-button class="btn" @click="importConfig">{{ $t('action.import') }}</el-button>
        <el-button class="btn" @click="exportConfig(currentStation)">{{ $t('action.export') }}</el-button>
      </div>
  
      <div class="divide"></div>
  
      <div class="content">
        <div class="group">
          <!-- 立柱型号 / 清垛检测 / 安全激光 / 末端RZ修正 -->
          <div class="field">
            <div class="content-item">
              <div class="label">{{ $t('station.liftType') }}</div>
              <el-select v-model="liftType" :disabled="!isCustomStation[activeIndex]" @change="liftTypeChange">
                <el-option v-for="(item, index) in liftTypes"
                  :key="index" :value="item.value" :label="item.label">
                </el-option>
              </el-select>
            </div>
            <div class="content-item">
              <div class="label">{{ $t('station.palletCheck') }}</div>
              <el-select v-model="palletCheck" @change="palletCheckChange">
                <el-option v-for="(item, index) in palletCheckOptions"
                  :key="index" :value="item.value" :label="item.label">
                </el-option>
              </el-select>
            </div>
            <div class="content-item">
              <div class="label">{{ $t('station.safetyLaser') }}</div>
              <el-select v-model="safetyType" @change="safetyTypeChange">
                <el-option v-for="(item, index) in safetyOptions"
                  :key="index" :value="item.value" :label="item.label">
                </el-option>
              </el-select>
            </div>
            <div class="content-item"> 
              <div class="label">{{ $t('station.rzOffset') }}(°)</div>
              <number-input class="input" v-model="rzOffset" @change="rzOffsetChange" 
                :min="-90" :max="90"></number-input>
            </div>
          </div>
  
          <!-- 速度优化 / 双线码垛 / 层间垛型交替 /  运行配置确认提示 -->
          <div class="field">
            <div class="content-item">
              <div class="label">{{ $t('station.speedOpt') }}</div>
              <dm-switch v-model="speedOpt" @change="speedOptChange"></dm-switch>
            </div>
            <div class="content-item">
              <div class="label">{{ $t('station.doubleLinePallet') }}</div>
              <dm-switch v-model="lineType" @change="lineTypeChange"></dm-switch>
            </div>
            <div class="content-item">
              <div class="label">{{ $t('station.stackAlternate') }}</div>
              <dm-switch v-model="stackAlternate" @change="alternateChange"></dm-switch>
            </div>
            <div class="content-item">
              <div class="label">{{ $t('station.configPrompt') }}</div>
              <dm-switch v-model="promptEnable" @change="promptEnableChange"></dm-switch>
            </div>
          </div>
        </div>
        <!-- 手抓型号/ 吸盘自动分区计算 / 信号数量设置  -->
        <div class="group gripper">
          <div class="content-item">
            <div class="label">{{ $t('station.gripperType') }}</div>
            <el-select v-model="gripperType" @change="gripperTypeChange">
              <el-option v-for="(item, index) in gripperTypes"
                :key="index" :value="item.value" :label="item.label"
                :disabled="!isCustomStation[activeIndex] && index > 4">
              </el-option>
            </el-select>
            <el-button class="btn" v-if="gripperType > 4" @click="setTcp">{{ $t('action.tcpSetting') }}</el-button>
          </div>
          <div class="content-item">
            <div class="label">{{ $t('station.autoPartition') }}</div>
            <dm-switch class="dm-switch" v-model="autoPartitionEnable" 
              :disabled="!isCustomStation[activeIndex] || gripperType <= 4" @change="partitionEnableChange"></dm-switch>
            <el-button class="btn" v-if="autoPartitionEnable" @click="setPartitionArea">{{ $t('action.partitionAreaSetting') }}</el-button>
          </div>
          <div class="content-item">
            <div class="label" v-if="!autoPartitionEnable">{{ $t('station.signalNum') }}</div>
            <el-button class="btn signal" v-if="!autoPartitionEnable" 
              :disabled="!isCustomStation[activeIndex] || gripperType <= 4" @click="setSignalNum">{{ $t('action.setting') }}</el-button>
          </div>
        </div>
        <!-- 恢复默认设置 / 密码重置 -->
        <div class="group btns">
          <dc-button type="danger" @click="resetDefault">{{ $t('action.resetDefault') }}</dc-button>
          <dc-button type="danger" @click="resetPassword">{{ $t('action.resetPassword') }}</dc-button>
        </div>
      </div>
  
      <!-- 保存配置  按钮 -->
      <div class="footer">
        <large-button type="primary" @click="saveConfig">{{ $t('action.saveConfig') }}</large-button>
      </div>
    </el-dialog>

    <tcp-setting v-model="tcpSettingVisible" 
      :tcpOffset="tcpOffset" :payLoad="payLoad" @confirm="confirmTcpParams"></tcp-setting>
    <signal-setting v-model="signalSettingVisible" ref="signalSettingRef"
      :inputSignal="inputSignal" :outputSignal="outputSignal" @confirm="confirmSignals"></signal-setting>
    <area-setting v-model="areaSettingVisible" 
      :x-range="xRange" :y-range="yRange" @confirm="confirmAreasRange"></area-setting>

    <password-reset v-model="passDialogVisible"></password-reset>

  </div>
</template>

<script lang='ts' setup>
import TcpSetting from '@/views/InitConfig/TcpSetting.vue';
import SignalSetting from '@/views/InitConfig/SignalSetting.vue';
import AreaSetting from '@/views/InitConfig/AreaSetting.vue';
import PasswordReset from '@/views/InitConfig/PasswordReset.vue';
import { 
  ref, computed, watch, onMounted,
  defineProps, withDefaults, defineEmits, 
} from 'vue'
import { useStationStore } from '@/store/station';
import { ElMessage, ElMessageBox, FormRules, FormInstance  } from "element-plus";
import { DUCOKeyboard } from "duco-plus";
import { createFileExplorer } from '@/components/file-explorer/createFileExplorer'
import { createDuplicateDialog } from '@/components/file-explorer/createDuplicateDialog'
import { i18n } from '@/locales';
import { isEmptyString } from '@/utils';
import { StationNameRegexp, PasswordRegexp } from '@/utils/reg'
import { getNameNoSuffix } from '@/utils/common'
import { 
  SwitchStationConfig, ImportStationConfig, ExportStationConfig,
  SetStationConfig, GetGripperConfig,
} from "@/comm/module/station";
import { useCommonHook } from '@/hooks/common'
import { GetLiftingConfig } from '@/comm/module/config';
import { usePalletStore } from '@/store/palletStore';

const palletStore = usePalletStore()

const { t } = i18n.global

const stationStore = useStationStore()

interface Prop {
  // 是否显示
  modelValue: boolean

}
const props = withDefaults(defineProps<Prop>(), {
  modelValue: false

})
const emits = defineEmits(['update:modelValue','confirm'])

const activeIndex = ref(-1)

const liftType = ref(0)       // 立柱型号索引,默认 固定柱-930
const palletCheck = ref(0)   // 清垛检测索引
const safetyType = ref(1)        // 安全传感器索引
const rzOffset = ref(0)            // RZ方向修正值

const speedOpt = ref(false)      // 速度优化
const lineType = ref(false)    // 双线码垛
const stackAlternate = ref(true) // 垛型交替
const promptEnable = ref(false)          // 运行配置信息提示

const gripperType = ref(0)                // 当前吸盘/手爪索引
const tcpOffset = ref<number[]>([])   // tcp偏移
const payLoad = ref<number[]>([])     // 负载和质心

const inputSignal = ref<boolean[]>([])        // 吸盘、夹爪输入信号
const outputSignal = ref<boolean[]>([])       // 吸盘、夹爪输出信号

const autoPartitionEnable = ref(false) // 自动计算吸盘分区
const xRange = ref<number[]>([])             // 分区面积TCP的X范围
const yRange = ref<number[]>([])             // 分区面积TCP的Y范围
    
//立柱型号列表
const liftTypes = ref([
  { label: `${t('station.fixedColumn')}-930`, value: 0 },
  { label: `${t('station.fixedColumn')}-1050`, value: 1 },
  { label: `${t('station.liftingColumn')}S800-1K`, value: 2 },
  { label: `${t('station.liftingColumn')}S600-1K`, value: 3 },
])
//清垛检测列表
const palletCheckOptions = ref([
  { label: t('common.null'), value: 0 },
  { label: t('common.have'), value: 1 }
])
//安全激光选择列表
const safetyOptions = ref([
  { label: t('common.null'), value: 0 },
  { label: t('common.one'), value: 1 },
  { label: t('common.three'), value: 2 }
])
//手抓型号列表
const gripperTypes = ref([
  { label: "ETV13-300-1", value: 0 },
  { label: "ETV13-300-2", value: 1 },
  { label: "KVG390x190V-S40-NA2", value: 2 },
  { label: "KVG390x190V-Multi-District", value: 3 },
  { label: "DKB240017", value: 4 },
  { label: `${t('common.custom')}1`, value: 5 },
  { label: `${t('common.custom')}2`, value: 6 },
  { label: `${t('common.custom')}3`, value: 7 }
])

const { checkPassword } = useCommonHook()

const tcpSettingVisible = ref(false)
const signalSettingVisible = ref(false)
const areaSettingVisible = ref(false)
const passDialogVisible = ref(false)

const signalSettingRef = ref(null)
const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

watch(() => dialogVisible.value, () => {
  signalSettingRef.value.checkedOutputList = []
  signalSettingRef.value.checkedInputList = []
})


//当前工站配置名称
const currentStation = computed(() => stationStore.stationParams.currentStation)
//工站配置名称列表
const stationList = computed(() => stationStore.stationList)
//是否是用户自定义工站配置
const isCustomStation = computed(() => stationStore.isCustomStation)

//检查配置名称的合法性
const checkStationName = (value, oldVal) => {
  if(oldVal && oldVal === value) return true
  if(isEmptyString(value)) {
    return t('station.checkNameNull')
  }
  if(!StationNameRegexp.test(value)) {
    return t('station.checkNameInvalid')
  }

  if(stationList.value.find(name => name === value)) {
    return t('station.checkNameExisted')
  }

  return true
}

//切换工站配置
function stationChange(name: string){
  const index = stationList.value.findIndex(item => item === name)
  if(index > -1) activeIndex.value = index
  ElMessageBox.confirm(t('station.switchStationHint'), t('common.warn'))
  .then(() => {
    SwitchStationConfig(name)
    .then(() => {
      updateStationParams()
      ElMessage.success(t('message.switchSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.switchFailed'))
    })
  })
  .catch(() => {
    //
  })
}

//添加工站配置
function addConfig(){
  DUCOKeyboard({
    data: '',
    inputValidator: checkStationName,
    inputHint: t('station.inputStationName')
  }).then(res => {
    stationStore.addStationConfig(res.data)
    .then(() => {
      ElMessage.success(t('message.createSuccess'))
    })
    .catch(() => {
      ElMessage.error(t('message.createFailed'))
    })
  })

}

//重命名工站配置
function renameConfig(name :string){
  DUCOKeyboard({
    data: name,
    inputValidator: checkStationName,
    inputHint: t('station.inputNewStationName')
  }).then(res => {
    if(name === res.data) return
    stationStore.renameStationConfig(name, res.data)
    .then(() => {
      ElMessage.success(t('message.renameSuccess'))
    })
    .catch(() => {
      ElMessage.error(t('message.renameFailed'))
    })
  })
}

//删除工站配置
function deleteConfig(name: string){
  ElMessageBox.confirm(t('station.deleteStationHint'), t('common.warn'))
  .then(() => {
    //先切换到当前工站的上一个工站配置
    const indexCur = stationList.value.findIndex(x => x === currentStation.value)
    const lastName = stationList.value[indexCur-1]
    
    SwitchStationConfig(lastName)
    .then(() => {
      updateStationParams()
      //切换成功后，再删除
      stationStore.deleteStationConfig(name)
      .then(() => {
        ElMessage.success(t('message.deleteSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.deleteFailed'))
      })
    })
  }).catch(() => {
    //
  })
}

//导入工站配置
function importConfig(){
  createFileExplorer({
    root:'',
    mode:1,
    accept:'psconfig',
    confirmButtonText: t('action.open'),
    useSystem: false,
    useExternal: true
  }).then(res => {
    const name = getNameNoSuffix(res.name)
    const nameList = stationList.value.map(name => name)
    //重名判断
    if(nameList.includes(name)) {
      createDuplicateDialog({
        name,
        list: nameList,
        hintStr: t('project.importDuplicateHint'),
        showOverwriteButton: false,
        renameButtonText: t('action.confirm'),
        cancel: () => {
          ElMessage.info(t('message.importCancel'))
        },
        rename: (newName) => {
          ImportStationConfig(newName, res.fullPath)
          .then(() => {
            setTimeout(() => {
              refreshStationList()
            }, 10)
            ElMessage.success(t('message.importConfigSuccess'))
          })
          .catch(() => {
            ElMessage.error(t('message.importConfigFailed'))
          })
        }
      })
    } 
    else {
      ImportStationConfig(name, res.fullPath).then(() => {
        setTimeout(() => {
          refreshStationList()
        }, 10)
        ElMessage.success(t('message.importConfigSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.importConfigFailed'))
      })
    }
  })
}

//导出工站配置
function exportConfig(name: string){
  createFileExplorer({
    root:'',
    defaultName: name,
    mode:1,
    rwMode:'w',
    confirmButtonText: t('action.save'),
    accept:'psconfig', //后缀
    suffix: '.psconfig',
    useSystem: false,
    useExternal: true
  }).then(res => {
    let fullPath = res.fullPath
    if(!res.fullPath.endsWith('.psconfig')) {
      fullPath = res.fullPath +'.psconfig'
    }

    ExportStationConfig(name, fullPath)
    .then(() => {
      ElMessage.success(t('message.exportConfigSuccess'))
    })
    .catch(() => {
      ElMessage.error(t('message.exportConfigFailed'))
    })
  })
}

//立柱型号change事件
function liftTypeChange(){
  //
}
//清垛检测change事件
function palletCheckChange(){
  //
}
//安全激光change事件
function safetyTypeChange(){
  //
}
//末端RZ修正change事件
function rzOffsetChange(){
  //
}

//速度优化change事件
function speedOptChange(){
  //
}
//双线码垛change事件
function lineTypeChange(){
  // 如果双线码垛为false，产品规格值为相同
  if(!lineType.value){
    palletStore.setProductType(true)
  }
}
//层间垛型交替change事件
function alternateChange(){
  //
}
//运行配置确认提示change事件
function promptEnableChange(){
  //
}

//手抓型号change事件
function gripperTypeChange(type: number){
  GetGripperConfig(type)
  .then(res => {
    const gripperConfig = res.property_out.value
    tcpOffset.value = gripperConfig.tcpOffset.value
    payLoad.value = gripperConfig.payLoad.value

    inputSignal.value = gripperConfig.inputSignal.value
    outputSignal.value = gripperConfig.outputSignal.value

    autoPartitionEnable.value = gripperConfig.autoCalGripperPart.value
    xRange.value = gripperConfig.xRange.value
    yRange.value = gripperConfig.yRange.value

  })
}


//TCP参数设置 
function setTcp(){
  tcpSettingVisible.value = true
}

//信号数设置 
function setSignalNum(){
  signalSettingVisible.value = true
}

//吸盘分区自动计算change事件
function partitionEnableChange(){
  //
}

//吸盘自动分区面积设定 
function setPartitionArea(){
  areaSettingVisible.value = true
}

//恢复默认设置
function resetDefault(){
  ElMessageBox.confirm(t('message.resetDefaultHint'), t('common.warn'))
  .then(() => {
    DUCOKeyboard({
      data: '',
      inputHint: t('password.inputPasswordHint')
    })
    .then(res => {
      if(checkPassword(res.data)) {
        liftType.value = 0
        palletCheck.value = 0
        safetyType.value = 1
        rzOffset.value = 0

        speedOpt.value = false
        lineType.value = false
        stackAlternate.value = true
        promptEnable.value = false

        gripperType.value = 0
        tcpOffset.value = [0, 0, 175]
        payLoad.value = [4, 0, 0, 160]

        inputSignal.value = [true, false, false, false]
        outputSignal.value = [true, false, false, false]

        autoPartitionEnable.value = false
        xRange.value = [50, 100, 200, 300]
        yRange.value = [50, 100, 200, 300]
      } 
      else {
        ElMessage.error(t('password.passwordError'))
      }
    })
  })
}

//密码重置
function resetPassword(){
  passDialogVisible.value = true

}

//保存配置
function saveConfig(){
  const params = {
    liftingColumn: liftType.value,
    clearPalletSignal: palletCheck.value,
    safetySensor: safetyType.value,
    rzOffset: rzOffset.value,
    speedOpt: speedOpt.value,
    doubleLine: lineType.value,
    stackAlternate: stackAlternate.value,
    tips: promptEnable.value,
    gripper: gripperType.value,
    tcpOffset: tcpOffset.value,
    payLoad: payLoad.value,
    inputSignal: inputSignal.value,
    outputSignal: outputSignal.value,
    autoCalGripperPart: autoPartitionEnable.value,
    xRange: xRange.value,
    yRange: yRange.value,
  }
  console.log("saveConfig==================================",params)
  SetStationConfig(params)
  .then(() => {
    ElMessage.success(t('message.saveSuccess'))
    emits('update:modelValue',false)
    stationStore.updateStationConfig()
    // 判断是否使用了升降柱
    const isLiftingColumn = liftTypes.value.some(item => 
      item.value === liftType.value && 
      item.label.includes(t('station.liftingColumn'))
    );
    if(!isLiftingColumn) {   //固定柱
      stationStore.useLift(false)
    } 
    else { //升降柱
      stationStore.useLift(true)
      //获取升降柱配置信息
      GetLiftingConfig()
      .then(res => {
        const liftConfig = res.property_out.value
        const data = {
          connectStatus: liftConfig.connectStatus.value,
          enable: liftConfig.enable.value,
          minHeight: liftConfig.minHeight.value,
          maxHeight: liftConfig.maxHeight.value,
        }
        stationStore.setLiftConfig(data)
      })
    }
  })
  .catch(() => {
    ElMessage.error(t('message.saveFailed'))
  })

}

//TCP参数设置确认
function confirmTcpParams(tcp: number[], payload: number[]){
  tcpOffset.value = tcp
  payLoad.value = payload 
}
//信号数确认
function confirmSignals(input: boolean[], output: boolean[]){
  inputSignal.value = input
  outputSignal.value = output 
}
//分区面积设定确认
function confirmAreasRange(x: number[], y: number[]){
  xRange.value = x
  yRange.value = y 
}

//刷新工站配置列表
function refreshStationList(){
  stationStore.updateStationList()
  .then(() => {
    const index = stationList.value.findIndex(item => item === currentStation.value)
    if(index > -1) activeIndex.value = index
    
  })
}

//更新工站配置信息
function updateStationParams(){
  stationStore.updateStationConfig()
  .then(() => {
    const params = stationStore.stationParams

    liftType.value = params.liftingColumn
    palletCheck.value = params.clearPalletSignal
    safetyType.value = params.safetySensor
    rzOffset.value = params.rzOffset

    speedOpt.value = params.speedOpt
    lineType.value = params.doubleLine
    stackAlternate.value = params.stackAlternate
    promptEnable.value = params.tips

    gripperType.value = params.gripper
    tcpOffset.value = params.tcpOffset
    payLoad.value = params.payLoad

    inputSignal.value = params.inputSignal
    outputSignal.value = params.outputSignal

    autoPartitionEnable.value = params.autoCalGripperPart
    xRange.value = params.xRange
    yRange.value = params.yRange

  })
}

// 工站配置对话框 open事件
function open() {
  updateStationParams()
  refreshStationList()

}

onMounted(() => {
  // refreshStationList()
})
    
</script>

<style lang="scss" scoped>
.dialog-wrapper {
  :deep(.el-dialog) {
    .el-dialog__header {
      padding: 0;
      button {
        z-index: 999;
        margin-right: 20px;
      }
    }
    .el-dialog__body {
      padding: 0;
      .head {
        display: flex;
        align-items: center;
        height: 80px;
        padding: 0 30px;
        .title {
          width: 150px;
          font-size: 15px;
          font-weight: 700;
          color: #333;
          text-align: right;
          margin-right: 20px;
        }
        // .el-select {
        //   width: 160px;
        //   margin-right: 20px;
        // }
      }
      .btn {
        // color: $text-color;
        // border: 1px solid #d3d3d3;
        border-radius: 8px;
        height: 36px;
        &.signal {
          width: 100px;
        }
      }
      .divide {
        height: 0;
        border-bottom: 1px solid #e8e9ee;
        margin-bottom: 20px;
      }
      .content {
        margin-bottom: 25px;
        .group {
          display: flex;
          padding: 0 30px;
          .field {
            flex: 1;
          }
          &.gripper {
            flex-direction: column;
            margin-top: 30px;
            margin-bottom: 35px;
          }
          &.btns {
            padding: 0 60px;
            .dc-button {
              &:last-child {
                margin-left: 100px;
              }
            }
          }
        }
      }

      .el-select {
        width: 180px;
        margin-right: 20px;
      }
      .input {
        width: 180px;
      }
      
      .content-item {
        display: flex;
        align-items: center;
        height: 45px;
        margin-bottom: 5px;
        .label {
          display: inline-block;
          font-size: 15px;
          text-align: right;
          width: 150px;
          margin-right: 20px;
        }
        .dm-switch {
          margin-right: 45px;
        }
      }
      .footer {
        padding: 0 50px;
        text-align: center;
        // height: 45px;
        // line-height: 45px;
      }
    }
  }
}
</style>