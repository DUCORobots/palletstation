<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-21 08:47:20
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-30 19:02:57
 * @FilePath: /palletstation-ui/src/views/ProjectList.vue
 * @Description: 配置列表
-->
<template>
  <div class="container">
    <!-- 配置管理 -->
    <div class="main" v-if="initDone">
      <ProjectManagement ref="projectRef"/>
    </div>

    <!-- 运行模式 / 打开 -->
    <div class="btn-wrapper">
      <div class="left">
        <large-button type="primary" @click="run">{{ $t('pallet.runMode') }}</large-button>
      </div>
      <div class="center"></div>
      <div class="right">
        <large-button type="primary" @click="open">{{ $t('action.open') }}</large-button>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, computed } from 'vue'
import ProjectManagement from './Config/ProjectManagement.vue'
import { useRouter } from "vue-router";
import { SwitchProject } from '@/comm/module/project';
import { isEmptyString } from '@/utils';
import { GetBoxConfig, GetPalletSize, SwitchModel } from "@/comm/module/config";
import { useStatusStore } from "@/store/status";
import { ElMessageBox } from 'element-plus';
import { useAppStore } from '@/store/appStore';
import { usePalletStore } from "@/store/palletStore";
import { useI18n } from 'vue-i18n'

const statusStore = useStatusStore()
const appSore = useAppStore()
const palletStore = usePalletStore()
const router = useRouter()
const projectRef = ref(null)
const { t } = useI18n()

const initDone = computed(() => {
  return appSore.initDone
})

//切换到运行模式
function run() {
  SwitchModel(statusStore.password,2)
  router.push('/info')
}

//打开当前所选配置
function open() {
  if(projectRef.value) {
    const activeName = projectRef.value.getActiveProject()
    if(!isEmptyString(activeName)) {
      SwitchProject(activeName).then(() => {
        //切换工程时，读取最新的箱体及托盘参数，并写入store
        //读取箱体参数
        GetBoxConfig()
        .then(res => {
          const isSameProduct = res.property_out.value.isSameProduct.value
          const leftBox = res.property_out.value.left.value
          const rightBox = res.property_out.value.right.value

          palletStore.setProductType(isSameProduct)
          palletStore.setParams("left", { 
            l1:  leftBox.l1,
            l2:  leftBox.l2,
            depth:  leftBox.h,
            weight:  leftBox.w,
            direct:  leftBox.dir,
            isTagEnable: leftBox.tag
          })
          palletStore.setParams("right", { 
            l1:  rightBox.l1,
            l2:  rightBox.l2,
            depth:  rightBox.h,
            weight:  rightBox.w,
            direct:  rightBox.dir,
            isTagEnable: rightBox.tag
          })
        })
        //读取托盘尺寸配置信息
        GetPalletSize()
        .then(res => {
          const config = res.property_out.value

          palletStore.setParams("left", { 
            sizeIndex: config.leftIndex.value,
            d1:  config.leftXLen.value,
            d2:  config.leftYLen.value,
          })
          palletStore.setParams("right", { 
            sizeIndex: config.rightIndex.value,
            d1:  config.rightXLen.value,
            d2:  config.rightYLen.value,
          })
        })
        
        setTimeout(() => {
          router.push('/config')
        }, 200)
      })
    } else {
      ElMessageBox.alert(t("message.selectProjectHint"), t("common.hint"))
    }
  }
}
</script>

<style lang="scss" scoped>
.container {
  width: 100%;
  height: 100vh;
  overflow: hidden;
  background: $bg-color;
  .main {
    width: calc(100% - 20px);
    height: calc(100% - 120px);
    margin: 10px;
    padding-top: 10px;
    background-color: #fff;
  }
  .btn-wrapper {
    display: flex;
    justify-content: space-between;
    height: 94px;
    padding: 0 20px;
    background: #fff;
  }
}
</style>