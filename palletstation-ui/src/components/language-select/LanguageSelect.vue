<template>
  <el-dropdown trigger="click" @command="handleSetLanguage">
    <div class="language-label">
      <svg-icon name="lang" size="20"/>
      {{ langLabel }}
    </div>
    <template #dropdown>
      <el-dropdown-menu>
        <el-dropdown-item
          v-for="(item, index) in localeList"
          :key="index"
          :command="item.value"
        >{{ item.label }}</el-dropdown-item>
      </el-dropdown-menu>
    </template>
  </el-dropdown>
</template>

<script lang="ts" setup>
import { ref, computed } from 'vue'

import { ElDropdown, ElDropdownMenu, ElDropdownItem, useGlobalConfig } from "element-plus";
import { ChangeLanguage } from '@/comm/module/config'
import { Storage } from '@/utils/storage'
import { LOCALE_KEY } from "@/constants/storage-key";
import { localeList } from '@/locales/config';
import { useAppStore } from '@/store/appStore';
import { localeMap } from '@/plugins/element';

const appStore = useAppStore()

const lang = ref(Storage.get(LOCALE_KEY, 'zh'))

const langLabel = computed(() => {
  const res = localeList.find(x => x.value === lang.value)
  if(res) return res.label
  return '中文'
})

const handleSetLanguage = (command) => {
  lang.value = command
  ChangeLanguage(command).then(res => {
    appStore.setLanguage(command)

    // 动态更改element-ui
    useGlobalConfig().value.locale = localeMap[command]
  })
}

</script>

<style lang="scss" scoped>
.language-label {
  display: flex;
  align-items: center;
  box-sizing: border-box;
  width: 120px;
  height: 34px;
  padding: 0 20px;
  background: rgba($color: #ffffff, $alpha: .4);
  border-radius: 4px;
  backdrop-filter: blur(3px);
  font-size: 14px;
  color: #0c0b22;
  .svg-icon {
    margin-right: 4px;
  }
}
</style>