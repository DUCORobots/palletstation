<template>
  <!-- 可达性检测 -->
  <div>
    <div class="config-item">
      <div class="title">{{$t('status.reachabilityCheck')}}</div>
      <div class="content">
        <div class="content-item">
          <dc-button type="primary" class="btn" @click="check" >{{$t('action.check')}}</dc-button>
          <status-icon v-show="checkFinish" :isAble="checkResult"></status-icon>
        </div>
      </div>
    </div>
    <div>
      <div class="config-item">
        <div class="title">{{$t('status.abnormalResults')}}</div>
        <el-select v-model="pallet" :placeholder="$t('status.abnormalPallet')" @change="getLayerList" style="width:130px;margin-right:20px">
          <el-option
              v-for="item in palletList"
              :key="item"
              :label="handleLable(item, 'pallet')"
              :value="item">
          </el-option>
        </el-select>
        <el-select v-model="layer" :placeholder="$t('status.abnormalLayer')" @change="getViewData" style="width:170px;">
          <el-option
              v-for="item in layerList"
              :key="item"
              :label="handleLable(item, 'layer')"
              :value="item">
          </el-option>
        </el-select>
      </div>
      <div class="config-item canvas">
        <view-canvas 
          :width="320"
          :height="320"
          :box="boxList"
          :current="current"
          :activePallet="pallet"
        ></view-canvas>
      </div>
    </div>
  </div>

</template>

<script lang="ts" setup>
import { ref, onMounted } from 'vue'
import { ReachabilityDetect, ReachabilityViewData } from "@/comm/module/config";
import { Box } from "@/components/Canvas/Box";
import ViewCanvas from '@/components/Canvas/View.vue'
import { useStatusStore } from "@/store/status";
import { usePalletStore } from '@/store/palletStore';
import { useCheckStore } from '@/store/checkStore';
import { i18n } from '@/locales'
const { t } = i18n.global

const store = useStatusStore()
const state = store.$state
const palletStore = usePalletStore()
const palletState = palletStore.left

const checkStore = useCheckStore()

const error = ref<string>()
const pallet = ref(null)
const palletList = ref([])
const layer = ref(null)
const layerList = ref<number[]>([])
// const errorList = ref<string[]>([])
const checkResult = ref(false)
const boxList = ref<Box[]>([])
const current = ref('a')

const getLayerList = () => {
  layer.value = null
  boxList.value = null
  if(pallet.value === 'left'){
    layerList.value = checkStore.leftErrorList
  } else if(pallet.value === 'right'){
    layerList.value = checkStore.rightErrorList
  } else {
    layerList.value = []
  }
}

const handleLable = (item, key) => {
  switch(key){
    case 'pallet':
      if(item === 'left'){
        return t('pallet.leftPallet')
      } else if(item === 'right'){
        return t('pallet.rightPallet')
      } else {
        return ''
      }
    case 'layer':
      return item + ' ' + t('pallet.layer')
    default:
      return ''
  }
}

// 检查完毕
const checkFinish = ref(false)

setTimeout(() => {
  boxList.value.forEach(item => item.rotate())
}, 1000)

function check() {
  checkStore.detectReachability().then(() => {
    checkFinish.value = true
    checkResult.value = checkStore.checkResult
    pallet.value = null
    layer.value = null
    palletList.value = []
    if(checkStore.leftErrorList.length > 0){
      palletList.value.push('left')
    }
    if(checkStore.rightErrorList.length > 0){
      palletList.value.push('right')
    }
  })
  // ReachabilityDetect().then(res => {
  //   checkFinish.value = true
  //   checkResult.value = res.property_out.value.result.value
  //   errorList.value = res.property_out.value.errorList.value
  // })
}

function getViewData(v: string) {
  ReachabilityViewData(pallet.value, layer.value).then(res => {
    // boxList
    const list = res?.property_out?.value?.boxList?.value || []
    console.log(res?.property_out?.value)
    boxList.value = []
    list?.forEach(item => {
      const box = new Box({ xc: item.yc, yc: item.xc, deg: item.deg, width: item.width, height: item.height, direct: palletState.direct })
      box.uuid = item.uuid
      box.computeBoundingBox()
      if (!item.checkSuccess) {
        box.option.cover = true
      }
      boxList.value.push(box)
    })
  })
}

onMounted(() => {
  checkFinish.value = checkStore.checkFinish
  checkResult.value = checkStore.checkResult

  palletList.value = []
  if(checkStore.leftErrorList.length > 0){
    palletList.value.push('left')
  } else{
    layerList.value = []
  }
  if(checkStore.rightErrorList.length > 0){
    palletList.value.push('right')
  } else {
    layerList.value = []
  }
})
</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;
  margin-bottom: 10px;
  .title {
    flex: 0 0 140px;
    width: 140px;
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
    .bottom-line {
      display: flex;
    }
    .panel {
      flex: 1;
      width: 240px;
      text-align: left;
      &:last-child {
        margin-left: 100px;
      }
    }
    .content-item {
      margin-bottom: 5px;
      display: flex;
      align-items: center;
      flex-basis: 100%;

    }

    .desc {
      display: inline-block;
      font-size: 14px;
      min-width: 150px;
      margin-right: 10px;
    }

    .btn {
      width: 115px;
      margin-right: 20px;
    }
  }
}
.canvas{
  margin-left: 140px;
  margin-top: 20px;
}
.border {
  height: 1px;
  background: #e8e9ee;
  margin: 15px 20px;
}
</style>
