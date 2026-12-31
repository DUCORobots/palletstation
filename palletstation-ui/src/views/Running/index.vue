<template>
  <div class="app-container">
    <!-- 左垛 / 整站概览 / 右垛 -->
    <div class="main-info">
      <stack side="left"></stack>
      <middle></middle>
      <stack side="right"></stack>
    </div>
    <!-- 底部操作按钮 -->
    <div class="button-wrapper">
      <button-group></button-group>
    </div>
  </div>
</template>

<script lang="ts" setup>
import stack from './LeftStack.vue'
import middle from './Middle.vue'
import ButtonGroup from './ButtonGroup.vue'
</script>

<style scoped lang="scss">
.app-container {
  width: 100%;
  height: 100vh;
  .main-info {
    display: flex;
    justify-content: space-between;
    height: calc(100% - 94px);
    box-sizing: border-box;
    padding: 10px;
    background: $bg-color;
  }
  .button-wrapper {
    display: flex;
    justify-content: space-between;
    padding: 0 20px;
    height: 94px;
    line-height: 94px;
  }
}
</style>
