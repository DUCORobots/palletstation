<template>
  <div
    class="dm-menu-item"
    :class="{
      disabled: disabled,
    }"
    @click="handleClick"
  >
    <div class="label">{{ name }}</div>
    <slot />
  </div>
</template>

<script lang="ts" setup>
import {defineProps,defineEmits} from 'vue'
interface Props {
  name: string;
  disabled?: boolean;
}
const props = defineProps<Props>();
const emit = defineEmits(['click']);

const handleClick = (e: Event) => {
  if (props.disabled) return;
  emit('click');
};
</script>

<style lang="scss" scoped>
.dm-menu-item {
  display: flex;
  align-items: center;
  font-size: 14px;
  color: #0c0b22;
  .label {
    margin-right: 8px;
  }
  &.active {
  }
  &.disabled {
    color: #bababa;
  }
}
</style>
