<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-29 15:36:24
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-05 13:40:30
 * @FilePath: /palletstation-ui/src/views/InitConfig/AreaSetting.vue
 * @Description: 吸盘自动分区面积设定
-->
<template>
  <div class="wrapper">
    <el-dialog 
      v-model="dialogVisible"
      width="600px"
      :show-close="false"
      :close-on-click-modal="false"
      @open="openDialog"
      >
      <div class="content">
        <div class="content-title">{{ $t('station.areaSetting') }}</div>
        <!-- 分区1/2/3/4 -->
        <div class="line" v-for="(item, index) in 4" :key="index">
          <div class="title">{{ $t('pallet.partition') }}{{ item }}</div>
          <div class="item">
            <div class="label">{{ $t('station.xRange') }}</div>
            <number-input v-model="xRangeTemp[index]" :min="1" :max="5000" :input-type="1"></number-input>
          </div>
          <div class="item">
            <div class="label">{{ $t('station.yRange') }}</div>
            <number-input v-model="yRangeTemp[index]" :min="1" :max="5000" :input-type="1"></number-input>
          </div>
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
import { ref, computed, onMounted, defineProps, withDefaults, defineEmits, } from 'vue'

interface Prop {
  // 是否显示
  modelValue: boolean;
  //TCP轴X范围
  xRange: number[];
  //TCP轴Y范围
  yRange: number[];
}
const props = withDefaults(defineProps<Prop>(), {
  modelValue: false

})
const emits = defineEmits(['update:modelValue','confirm'])   

const xRangeTemp = ref([0,0,0,0])
const yRangeTemp = ref([0,0,0,0])


const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

//分区面积设置确认
function confirmParams(){
  emits('update:modelValue',false)
  emits('confirm', xRangeTemp.value, yRangeTemp.value)
}

//分区面积设置对话框打开事件
function openDialog(){
  xRangeTemp.value = [...props.xRange]
  yRangeTemp.value = [...props.yRange]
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
        padding-top: 20px;
        .content-title {
          height: 25px;
          line-height: 25px;
          font-size: 15px;
          font-weight: 700;
          color: #333;
          text-align: left;
          margin-left: 80px;
        }
        .line {
          display: flex;
          align-items: center;
          justify-content: center;
          height: 50px;
          .title {
            width: 60px;
            text-align: left;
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
              width: 120px;
            }
          }
        }
      }
    }
  }
}
</style>