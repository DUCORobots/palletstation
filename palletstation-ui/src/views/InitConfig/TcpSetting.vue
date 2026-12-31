<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-29 15:34:04
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-04 20:31:54
 * @FilePath: /palletstation-ui/src/views/InitConfig/TcpSetting.vue
 * @Description: TCP参数设置
-->
<template>
  <div class="wrapper">
    <el-dialog 
      v-model="dialogVisible"
      width="500px"
      :show-close="false"
      :close-on-click-modal="false"
      @open="openDialog"
      >
      <div class="content">
        <div class="title">{{ $t('station.tcpSetting') }}</div>
        <div class="item" v-for="(tag ,index) in 3" :key="index">
          <div class="label">{{ tags[index] }}(mm)</div>
          <number-input v-model="tcpOffsetTemp[index]" :min="-3000" :max="3000"></number-input>
        </div>
      </div>
      <div class="content">
        <div class="title">{{ $t('station.gravityOffset') }}</div>
        <div class="item">
          <div class="label">{{ $t('station.gripperWeight') }}(kg)</div>
          <number-input v-model="payLoadTemp[0]" :min="-3000" :max="3000"></number-input>
        </div>
        <div class="item" v-for="(tag ,index) in 3" :key="index">
          <div class="label">{{ $t('station.centroid') }}{{ tags[index] }}(mm)</div>
          <number-input v-model="payLoadTemp[index+1]" :min="-3000" :max="3000"></number-input>
        </div>
      </div>
      <div class="footer">
        <dc-button size="small" @click="dialogVisible = false">{{ $t('action.cancel') }}</dc-button>
        <dc-button size="small" type="primary" @click="confirmParams">{{ $t('action.confirm') }}</dc-button>
      </div>
    </el-dialog>
  </div>
</template>

<script lang='ts' setup>
import { ref, computed, defineProps, withDefaults, defineEmits } from 'vue'

interface Prop {
  // 是否显示
  modelValue: boolean;
  //tcp偏移
  tcpOffset: number[];
  //负载和质心
  payLoad: number[];

}
const props = withDefaults(defineProps<Prop>(), {
  modelValue: false,
  tcpOffset: () => [0,0,0],
  payLoad: () => [0,0,0,0]

})
const emits = defineEmits(['update:modelValue','confirm'])

const tags = ['X', 'Y', 'Z']
const tcpOffsetTemp = ref([0,0,0])
const payLoadTemp = ref([0,0,0,0])

const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

//TCP参数设置确认
function confirmParams(){
  emits('update:modelValue',false)
  emits('confirm', tcpOffsetTemp.value, payLoadTemp.value)
}

//TCP参数设置对话框打开事件
function openDialog(){
  tcpOffsetTemp.value = [...props.tcpOffset]
  payLoadTemp.value = [...props.payLoad]
}

    
</script>

<style lang="scss" scoped>
.wrapper {
  :deep(.el-dialog) {
    .el-dialog__header {
      padding: 0;
      button {
        z-index: 999;
        margin-right: 20px;
      }
    }
    .el-dialog__body {
      padding: 0 0 20px 0 !important;
      .content {
        &:first-child{
          padding-top: 20px;
        }
        .title {
          height: 25px;
          line-height: 25px;
          font-size: 15px;
          font-weight: 700;
          color: #333;
          text-align: left;
          margin-left: 80px
        }
        .item {
          display: flex;
          align-items: center;
          justify-content: center;
          height: 45px;
          .label {
            width: 120px;
          }
          .el-input-number {
            width: 140px;
          }
        }
      }
      // .footer {
      //   text-align: center;
      //   padding: 0 20px 20px 20px !important;
      // }
    }
  }
}
</style>