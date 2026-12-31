<template>
  <div class="app-container">
    <div class="main-info">
      <div class="main-content">
        <div style="height:calc(100% - 24px)">
          <scroll>
            <div class="log-content">
              <div class="log" v-for="(item,idx) in logList" :key="idx">
                <div class="time">{{item.time}}</div>
                <div class="type" :class="item.level">{{item.level}}</div>
                <div class="infos">{{item.info}}</div>
              </div>
            </div>
          </scroll>
        </div>
        <div class="page">
          {{ page+1 }}/{{ pageNum }}
        </div>
      </div>
    </div>

    <div class="btn-wrapper">
      <div class="left">
        <large-button type="primary" @click="prev">{{ $t('action.prevPage') }}</large-button>
        <large-button type="primary" @click="next">{{ $t('action.nextPage') }}</large-button>
      </div>
      <div class="center">
        <el-date-picker v-model="name"
                        value-format="YYYY-MM-DD"
                        @change="getLog"
                        type="date"
                        placeholder="time"></el-date-picker>
      </div>
      <div class="right">
        <large-button type="primary" @click="exportLog">{{ $t('action.export') }}</large-button>
        <large-button type="primary" @click="$router.back(-1)">{{ $t('action.back') }}</large-button>
      </div>
    </div>

  </div>
</template>

<script lang="ts" setup>
import { parseLogLine } from "@/utils/pasrseData";
import { ViewLogData, ExportLogs, GetLogSize } from "@/comm/module/log";
import { ref, onMounted } from 'vue'
import Scroll from '@/components/Scroll/Scroll.vue'
import moment from "moment";
import { createFileExplorer } from "@/components/file-explorer/createFileExplorer";
import { ElMessage } from "element-plus";
import { useStatusStore } from "@/store/status";
import { i18n } from '@/locales';
const { t } = i18n.global

const name = ref(moment().format('yyyy-MM-DD'))
const logList = ref<{time:string;type:string;info:string}[]>([])
const pageNum = ref(0)
const page = ref(0)
// 每页显示行数
const pageSize = 100
// const pageSize = ref(100)

function getLog(){
  return ViewLogData('user_'+name.value, page.value*pageSize, pageSize).then(res => {
    const rawList = res.property_out.value.data.value
    const list = []
    rawList.forEach(item => {
      list.push(parseLogLine(item))
    })
    logList.value = list
  }).catch(() => {
    logList.value = []
    ElMessage.info(t('message.noLogContent'))
  })
}
const statusStore = useStatusStore()

// 导出日志
function exportLog(){
  createFileExplorer({
    root:statusStore.root_path,
    defaultName: 'log_pallet',
    mode:1,
    rwMode:'w',
    confirmButtonText:t('action.save'),
    useExternal: true,
    useSystem: false,
    accept:'tar',
    suffix: '.log.tar',
  }).then(res => {
    if(res.fullPath.endsWith('.log')) {
      ExportLogs(res.fullPath.trim()).then(() => {
        ElMessage.success(t('message.exportSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.exportFailed'))
      })
    } else {
      ExportLogs(res.fullPath.trim()+'.log').then(() => {
        ElMessage.success(t('message.exportSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.exportFailed'))
      })
    }
  })
}

function prev(){
  if(page.value > 0) {
    page.value = page.value - 1
    getLog()
  }
}
function next(){
  if(page.value+1 < pageNum.value) {
    page.value = page.value+1
    getLog()
  }
}

// 获取日志大小和日志内容
onMounted(() => {
  const logName = 'user_' + name.value
  GetLogSize(logName).then((res) => {
    const lines = res.property_out.value.lines.value
    pageNum.value = Math.ceil( lines / pageSize)
  })
  getLog()
})
</script>

<style scoped lang="scss">
@import '@/scss/mixin.scss';
@include scrollbar;
.app-container {
  width: 100%;
  height: 100vh;
  .main-info {
    height: calc(100% - 94px);
    padding: 10px;
    box-sizing: border-box;
    background: $bg-color;
    text-align: left;
    user-select: none;
    .main-content {
      width: 100%;
      height: 100%;
      background: #fff;
      box-sizing: border-box;
      .page {
        width: 100%;
        height: 24px;
        text-align: center;
      }
    }
    .log-content {
      width: 100%;
      height: 100%;
      box-sizing: border-box;
      background: white;
      padding: 10px 0;
      .log {
        display: flex;
        align-items: center;
        background: #fff;
        padding: 5px 10px;
        .time {
          width: 160px;
        }
        .type {
          flex: 0 0 70px;
          &.debug {
            color:#858490
          }
          &.info {
            color:#31DD57
          }
          &.warning {
            color:#ff8000
          }
          &.error{
            color:#FF1C42
          }
        }
        .infos{
          flex:5;
          overflow: hidden;
          text-overflow: ellipsis;
          white-space: nowrap;
        }
      }
    }
  }
  .btn-wrapper{
    height: 94px;
    display: flex;
    padding: 0 20px;
    .left {
      text-align: left;
      flex:1;
    }
    .center {
      flex:1;
      text-align: center;
      line-height: 94px;
    }
    .right {
      flex:1;
      text-align: right;
    }
  }
}
</style>
