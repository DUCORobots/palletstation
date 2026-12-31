<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-29 15:35:17
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-05 10:40:52
 * @FilePath: /palletstation-ui/src/views/InitConfig/SignalSetting.vue
 * @Description: 真空IO信号设置
-->
<template>
  <div class="wrapper">
    <el-dialog 
      v-model="dialogVisible"
      width="500px"
      :show-close="false"
      :close-on-click-modal="false"
      @open="openSignalDialog"
      >
      <div class="title">{{ $t('station.selectVacuumIO') }}</div>
      <div class="content">
        <el-checkbox-group v-model="checkedOutputList" :min="1" :max="4" 
          @change="outputListChange">
          <el-checkbox v-for="(item, index) in 4" :key="index" 
            :label="index" @change="outputChange">
            {{ $t('station.vacuum') }}{{ index + 1 }}
          </el-checkbox>
        </el-checkbox-group>
        <el-checkbox-group v-model="checkedInputList" :min="1" :max="4" 
          @change="inputListChange">
          <el-checkbox v-for="(item, index) in 4" :key="index" 
            :label="index" @change="inputChange">
            {{ $t('station.feedback') }}{{ index + 1 }}
          </el-checkbox>
        </el-checkbox-group>
      </div>
      <div class="footer">
        <dc-button size="small" @click="cancelParams">{{ $t('action.cancel') }}</dc-button>
        <dc-button size="small" type="primary" @click="confirmParams">{{ $t('action.confirm') }}</dc-button>
      </div>
    </el-dialog>
  </div>
</template>

<script lang='ts' setup>
import { ElMessage } from "element-plus";
import { ref, computed, defineProps, withDefaults, defineEmits, defineExpose } from 'vue'
import { i18n } from '@/locales';

const { t } = i18n.global

interface Prop {
  // 是否显示
  modelValue: boolean;
  //反馈（输入）
  inputSignal: boolean[];
  //真空（输出）
  outputSignal: boolean[];

}
const props = withDefaults(defineProps<Prop>(), {
  modelValue: false,
  inputSignal: () => [true, false, false, false],
  outputSignal: () => [true, false, false, false]

})
const emits = defineEmits(['update:modelValue','confirm'])   

const output = ref<boolean[]>([])
const input = ref<boolean[]>([])

const checkedOutputList = ref<number[]>([])
const checkedInputList = ref<number[]>([])

const isOutputEnabled = ref([])
const isInputEnabled = ref([])

const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

//真空信号 checkbox-group change事件
function outputListChange(value: number[]){
  // if(checkedInputList.value.length > value.length){
  //   checkedInputList.value = checkedInputList.value.slice(0, value.length)
  // }
  
}

//真空信号 checkbox change事件
function outputChange(value: boolean){
  // const outputCount = checkedOutputList.value.length
  // const inputCount = checkedInputList.value.length
  
  
}

//反馈信号 checkbox-group change事件
function inputListChange(value: number[]){
  // if(value.length > checkedOutputList.value.length){
  //   checkedInputList.value = checkedInputList.value.slice(0,checkedOutputList.value.length)
  // }
}

//反馈信号 checkbox change事件
function inputChange(value: boolean){
  //
}

//单击 真空IO选择 对话框 取消按钮
function cancelParams(){
  checkedOutputList.value = [...initCheckedOutputList.value]
  checkedInputList.value = [...initCheckedInputList.value]
  emits('update:modelValue',false)
}

//单击 真空IO选择 对话框 确认按钮
function confirmParams(){
  const outputCount = checkedOutputList.value.length
  const inputCount = checkedInputList.value.length
  if(inputCount > outputCount) {
    ElMessage.warning(t('message.ioSelectHint'))
    return
  }
  
  output.value = [false, false, false, false]
  input.value = [false, false, false, false]
  for(const index in checkedOutputList.value){
    const value = checkedOutputList.value[index]
    output.value[value] = true
  }
  for(const index in checkedInputList.value){
    const value = checkedInputList.value[index]
    input.value[value] = true
  }
  emits('confirm', input.value, output.value)
  emits('update:modelValue',false)
  
}

const initCheckedOutputList = ref<number[]>([])
const initCheckedInputList = ref<number[]>([])
//真空IO信号数设置对话框打开事件
function openSignalDialog(){
  output.value = [...props.outputSignal]
  input.value = [...props.inputSignal]

  for(const index in output.value){
    if(output.value[index] && !checkedOutputList.value.includes(Number(index))) {
      checkedOutputList.value.push(Number(index))
      initCheckedOutputList.value = [...checkedOutputList.value]
    }
  }
  for(const index in input.value){
    if(input.value[index] && !checkedInputList.value.includes(Number(index))) {
      checkedInputList.value.push(Number(index))
      initCheckedInputList.value = [...checkedInputList.value]
    }
  }
}

defineExpose({
  checkedOutputList,
  checkedInputList
})
    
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
      .title {
        height: 25px;
        line-height: 25px;
        font-size: 15px;
        font-weight: 700;
        color: #333;
        text-align: left;
        margin-left: 80px;
        padding-top: 20px;
      }
      .content {
        display: flex;
        margin-top: 10px;
        .el-checkbox-group {
          flex: 1;
          display: flex;
          flex-direction: column;
          align-items: center;
          .el-checkbox {
            margin-right: 0px;
            .el-checkbox__input {
              .el-checkbox__inner {
                width: 20px;
                height: 20px;
                border: 2px solid #333333;
              }
              &.is-checked {
                .el-checkbox__inner {
                  background-color: #00a7ff;
                  border-color: #00a7ff;
                  &::after {
                    position: absolute;
                    width: 16px;
                    height: 16px;
                    line-height: 16px;
                    text-align: center;
                    top: 1px;
                    right: 0;
                    content: url('../../assets/tick.png');
                    transform: rotate(0deg) scaleY(1);
                    border-color: transparent;
                    margin-left: -4px;
                  }
                }
              }
            }
            .el-checkbox__label {
              padding-left: 10px;
              font-size: 14px;
              color: #333333;
            }
            &.is-checked {
              .el-checkbox__label {
                color: #00a7ff;
              }
            }
          }
        }

      }
    }
  }
}
</style>