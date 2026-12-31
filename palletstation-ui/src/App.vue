<template>
  <div id="app-base">
    <router-view></router-view>
  </div>
</template>

<script lang="ts" setup>
import { onMounted, watch } from 'vue'
import { infoSocketConnect, taskSocketConnect } from "@/comm/websocket";
import { ElMessage } from "element-plus";
import { v4 } from "uuid";
import { wrapperHandshakePacket } from "@/comm/handshake";
import { usePalletStore } from "@/store/palletStore";
import { useStatusStore } from "@/store/status";
import { useAppStore } from '@/store/appStore'
import { TeachEnable } from "@/comm/module/teach";
import { StationStatus } from './constants/state';
import { useRouter } from "vue-router";
import { GetLiftingConfig } from './comm/module/config';
import { parseLogLine } from './utils/pasrseData';
import ErrorDialog from '@/components/error-dialog/index'
import { getRootPath } from './comm/module/file';
import { useStationStore } from './store/station';
import { isEmptyString } from './utils';
import { Storage } from '@/utils/storage'
import { LOCALE_KEY } from "@/constants/storage-key";

const router = useRouter()
const palletStore = usePalletStore()
const statusStore = useStatusStore()
const stationStore = useStationStore()
const appSore = useAppStore()

let connLostMsgHandle
let timeout

const handleHandshakePacket = () => {
  let id = v4()

  return wrapperHandshakePacket(id)
}

const handshakePacket = handleHandshakePacket()

const ip = window.location.hostname
// const ip = "192.168.120.109"
// const ip = "192.168.218.241"

// 根据系统状态切换页面
watch(() => statusStore.system_status, (newVal) => {
  // console.log(statusStore.system_status)
  if (newVal == StationStatus.Reset) {
    router.push('/restore')
  }
  if(newVal == StationStatus.INIT) {
    router.push('/')
  }
  if(newVal == StationStatus.Runing) {
    router.push('/info')
  }
})

onMounted(() => {
  const taskSocket = taskSocketConnect(ip);
  taskSocket.on('close', (code, reason) => {
    console.log(code, reason);
    if (!connLostMsgHandle) {
      timeout = setTimeout(() => {
        connLostMsgHandle = ElMessage({
          message: '与控制器连接断开',
          type: 'error',
          center: true,
          duration: 0,
          offset: 50,
        })
      }, 1000)
    }
  })
  taskSocket.on('open', () => {
    if (timeout) {
      clearTimeout(timeout)
      timeout = null
    }
    if (connLostMsgHandle) {
      connLostMsgHandle.close();
      connLostMsgHandle = null
    }
    // commConnected.value = true
    taskSocket.send(handshakePacket)
    initAppData()
  })

  const infoSocket = infoSocketConnect(ip);
  infoSocket.on('open', (event: any) => {
    infoSocket.send("handshake")
    infoSocket.send(handshakePacket)
  })
  infoSocket.on('message', (event: any) => {
      const obj = JSON.parse(event.data);
      // console.log(obj);

      if (obj.name === 'system') {
        stationStore.setConfig({ project: obj.value.project.value })
        stationStore.setLiftConfig({ connectStatus: obj.value.lifting_status.value })

        const {
          robot_joints,
          robot_tcp,
          system_status,
          system_model,
          sucker_status,
          sucker_enable,
          start_tcp,
          speed_pallect,
          speed_box,
          root_path,
          robot_teachSpeed,
          robot_status,
          robot_speed,
          robot_mode,
          right_status, right_layerSum, right_enable, rightPallect_sum, rightFull_status, rightCur_layer,
          rightCur_count, rightClear_status, rightBox_sum, rightBoard_status, rightAvg_time, rightAvg_beat,
          eStop_status,
          pick_tcp,
          pick_status,
          right_pick_status,
          pickWait_tcp,
          pickUpHeight, pickDelayTime, password,
          // left_overPoint_tcp,
          // right_overPoint_tcp,
          lifting_isLinkage, lifting_height,
          left_status, left_layerSum, left_enable, leftPallect_sum, leftFull_status, leftCur_layer,
          leftCur_count, leftClear_status, leftBox_sum, leftBoard_status, leftAvg_time, leftAvg_beat,
          history_pallect, history_box, duco_core_software, pallect_software,
          left_Boxcount,
          right_Boxcount,
          currentLayer_box_l, currentLayer_box_r,
          sort_box_uuid_a_l, sort_box_uuid_a_r, sort_box_uuid_b_l, sort_box_uuid_b_r,
          io_inSuckerCheck,
        } = obj.value

        statusStore.setStatus({
          pallect_software: pallect_software?.value,
          duco_core_software: duco_core_software?.value,
          history_box: history_box?.value,
          history_pallect: history_pallect?.value,
          leftAvg_beat: leftAvg_beat?.value,
          leftAvg_time: leftAvg_time?.value,
          leftBoard_status: leftBoard_status?.value,
          leftClear_status: leftClear_status?.value,
          leftBox_sum: leftBox_sum?.value,
          leftCur_count: leftCur_count?.value,
          leftCur_layer: leftCur_layer?.value,
          leftFull_status: leftFull_status?.value,
          leftPallect_sum: leftPallect_sum?.value,
          robot_joints: robot_joints?.value,
          robot_tcp: robot_tcp?.value,
          system_status: system_status?.value,
          system_model: system_model?.value,
          sucker_status: sucker_status?.value,
          sucker_enable: sucker_enable?.value,
          start_tcp: start_tcp?.value,
          speed_pallect: speed_pallect?.value,
          speed_box: speed_box?.value,
          root_path: root_path?.value,
          // robot_type:robot_type.value
          robot_teachSpeed: robot_teachSpeed?.value,
          robot_status: robot_status?.value,
          robot_speed: robot_speed?.value,
          robot_mode: robot_mode?.value,
          right_status: right_status?.value,
          right_layerSum: right_layerSum?.value,
          right_enable: right_enable?.value,
          right_Boxcount: right_Boxcount?.value,
          left_Boxcount: left_Boxcount?.value,
          rightPallect_sum: rightPallect_sum?.value,
          rightFull_status: rightFull_status?.value,
          rightCur_layer: rightCur_layer?.value,
          rightCur_count: rightCur_count?.value,
          rightClear_status: rightClear_status?.value,
          rightBox_sum: rightBox_sum?.value,
          rightBoard_status: rightBoard_status?.value,
          rightAvg_time: rightAvg_time?.value,
          rightAvg_beat: rightAvg_beat?.value,
          eStop_status: eStop_status?.value,
          pick_tcp: pick_tcp?.value,
          pick_status: pick_status?.value,
          right_pick_status: right_pick_status?.value,
          pickWait_tcp: pickWait_tcp?.value,
          pickUpHeight: pickUpHeight?.value,
          pickDelayTime: pickDelayTime?.value,
          password: password?.value,
          // left_overPoint_tcp: left_overPoint_tcp.value,
          // right_overPoint_tcp: right_overPoint_tcp.value,
          lifting_isLinkage: lifting_isLinkage?.value,
          lifting_height: lifting_height?.value,
          left_status: left_status?.value,
          left_layerSum: left_layerSum?.value,
          left_enable: left_enable?.value,
          currentLayer_box_l: currentLayer_box_l?.value,
          currentLayer_box_r: currentLayer_box_r?.value,
          sort_box_uuid_a_l: sort_box_uuid_a_l?.value,
          sort_box_uuid_a_r: sort_box_uuid_a_r?.value,
          sort_box_uuid_b_l: sort_box_uuid_b_l?.value,
          sort_box_uuid_b_r: sort_box_uuid_b_r?.value,
          io_inSuckerCheck: io_inSuckerCheck?.value,
        })
      }

      // 日志
      if(obj.name === 'log') {
        obj.value.forEach(line => {
          const log = parseLogLine(line)
          ErrorDialog.error(log)
        })
      }
  });

  function initAppData() {
    getRootPath().then(res => {
      appSore.setRootPath(res.property_out.value.path.value)
      // 获取工站配置
      stationStore.updateStationConfig()
      .then(() => {
        // 获取使用语言
        const language = stationStore.stationParams.language
        const lang = isEmptyString(language) ? 'zh' : language

        // 若与cookie记录的不一致，重载页面
        if(lang !== Storage.get(LOCALE_KEY)) {
          Storage.set(LOCALE_KEY, lang)
          location.reload()
        } 
        else {
          appSore.setLanguage(lang)
        }

        //立柱型号
        const liftingColumn = stationStore.stationParams.liftingColumn
        // 判断是否使用了升降柱(0,1固定柱)
        if(liftingColumn <= 1) {   //固定柱
          stationStore.useLift(false)
        } 
        else {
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
        appSore.setInitState(true)
      })
    })
  }

  setTimeout(() => {
    TeachEnable(true)
  }, 1000)
})
</script>

<style>
html,
body,
div,
h3,
h5 {
  margin: 0;
}

#app {
  font-family: 'PingFang SC', "Source Han Sans CN", 'Helvetica Neue', Helvetica, "Roboto", 'Microsoft YaHei', 
'Hiragino Sans GB', Arial, sans-serif;
  -webkit-font-smoothing: antialiased;
  -moz-osx-font-smoothing: grayscale;
  text-align: center;
  color: #2c3e50;
  user-select: none;
  background: #fff;
}
</style>
