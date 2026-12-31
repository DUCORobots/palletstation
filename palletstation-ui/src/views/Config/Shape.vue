<template>
  <!-- <div class="config-item">
    <div class="title">{{ $t('pallet.palletTypeTool') }}</div>
    <div class="content">
      <div class="desc">{{ $t('pallet.palletTypeTool') }}</div>
      <el-button class="btn" @click="open">{{ $t('action.open') }}</el-button>
    </div>
  </div> -->
  <div style="height: 100%;">
    <stack-tool ref="stackToolRef" v-model="visible" @confirm="confirmStack"></stack-tool>
  </div>
</template>
 
<script lang="ts" setup>
import { ref, defineExpose, onMounted } from 'vue'
import StackTool from './StackTool.vue'
import { useCheckStore } from '@/store/checkStore';
import { ElMessageBox } from 'element-plus';
import { useI18n } from 'vue-i18n'
import { useInteractionStore } from '@/store/interactionStore';

const visible = ref(true)
const checkStore = useCheckStore()
const interactionStore = useInteractionStore()
const { t } = useI18n()

const stackToolRef = ref()

function open(){
  visible.value = true
  // 检测第一次打开时获取垛型初始化
  if(!interactionStore.shapeInited) {
    stackToolRef.value.init()
    interactionStore.setShapeInit(true)
  }
  else if(interactionStore.boxParamNeedSync) {
    stackToolRef.value.init()
    interactionStore.setBoxParamNeedSync(false)
  }
  console.log("open")
}

function confirmStack(){
  checkStore.detectReachability().then(res => {
    if(!checkStore.checkResult) {
      ElMessageBox.alert(t('message.detectPalletFailed'))
    }
  })
}

// 保存垛型配置信息
function saveStack() {
  return new Promise((resolve, reject) => {
    // 有打开过垛型页面触发保存
    if(stackToolRef.value && interactionStore.shapeInited) {
      check()
      stackToolRef.value.save().then(() => {
        resolve({})
      }).catch(() => {
        reject()
      })
    } else {
      resolve({})
    }
  })
}

function check() {
  if(stackToolRef.value) {
    stackToolRef.value.checkPallet()

    const res = stackToolRef.value.checkPalletBox()
    if(!res) {
      ElMessageBox.alert(t('message.checkBoxParamsFailed'))
    }
  }
}

defineExpose({
  open,
  saveStack,
  check
})

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;

  .title {
    flex: 0 0 120px;
    line-height: 45px;
    width: 120px;
    font-size: 15px;
    font-weight: 700;
    text-align: left;
    color: #333333;
  }

  .content {
    flex: 1;
    flex-wrap: wrap;
    min-height: 45px;
    line-height: 45px;
    text-align: left;
    .content-item{
      margin-bottom: 5px;
    }
    .desc {
      display: inline-block;
      font-size: 14px;
      min-width: 150px;
      margin-right: 10px;
    }

    .btn {
      width: 115px;
      height: 40px;
      background: #ffffff;
      color: $text-color;
      border: 1px solid #d3d3d3;
      border-radius: 8px;
      &:active {
        background-color: #00a7ff;
        color: #fff;
      }
    }
  }
}

.divide {
  height: 0;
  border-bottom: 1px solid #e8e9ee;
  margin: 20px;
}
</style>
