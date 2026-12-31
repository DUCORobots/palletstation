<template>
  <div class="outer" :class="isAble?'enable':'disable'">
    <div class="inner"></div>
  </div>
</template>

<script setup lang="ts">
import {defineProps} from 'vue'

const props = defineProps<{isAble:boolean|number}>()
</script>

<style scoped lang="scss">
.outer{
  width: 20px;
  display: inline-block;
  line-height: 38px;
  vertical-align: middle;
  margin-bottom: 4px;
  height: 20px;
  border-radius: 50%;
  text-align: center;
}
.enable{
  background: rgba(0, 199, 0, 0.2);
  .inner{
    margin: 6px auto;
    opacity: 1;
    width: 8px;
    height: 8px;
    line-height: 20px;
    background: #00c700;
    border-radius: 50%;
  }
}
.disable{
  background: rgba(255, 28, 62, 0.2);
  .inner{
    opacity: 1;
    margin: 6px auto;
    line-height: 20px;
    width: 8px;
    height: 8px;
    background: #ff1c42;
    border-radius: 50%;
  }
}
</style>
