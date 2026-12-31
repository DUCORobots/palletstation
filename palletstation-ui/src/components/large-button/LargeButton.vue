<template>
  <el-button class="large-button" :class="[typeClass]" v-bind="$attrs">
    <slot></slot>
  </el-button>
</template>

<script lang="ts" setup>
import { computed, withDefaults, defineProps } from 'vue';
interface Props {
  type: 'primary' | 'warn' | 'error' | 'success'
}

const props = withDefaults(defineProps<Props>(), {
  type: 'primary'
})

const typeClass = computed(() => {
  if(props.type === 'primary') return 'large-button--primary'
  if(props.type === 'error') return 'large-button--error'
  if(props.type === 'warn') return 'large-button--warn'
  if(props.type === 'success') return 'large-button--success'
  return 'large-button--primary'
})

</script>

<style lang="scss">
.large-button {
  width: 120px;
  height: 94px;
  border:none;
  border-radius: 4px;
  color: #fff;
  font-size: 20px;
  &:hover {
    color: #fff;
  }
  &:focus {
    color: #fff;
  }
  &:active {
    opacity: 0.62;
  }
  &.large-button--primary {
    background: url("../../assets/btn-bg1.png");
  }
  &.large-button--success {
    background:  url("../../assets/btn-bg2.png")
  }
  &.large-button--error {
    background:  url("../../assets/btn-bg3.png");
  }
  &.large-button--warn {
    background:  url("../../assets/btn-bg4.png");
  }
}
</style>