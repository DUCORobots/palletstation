<template>
<span class="dm-icon-button" :class="{'disabled': disabled }">
  <svg-icon :name="props.name" :size="props.size" @click="click"/>
</span>
</template>

<script lang="ts" setup>
import SvgIcon from '@/components/svg-icon'
import {withDefaults,defineProps,defineEmits} from 'vue'
interface Props {
  name: string;
  size?: string | number;
  disabled?: boolean;
}

const props = withDefaults(defineProps<Props>(), {
  disabled: false,
  size: 16
})

const emit = defineEmits(['click'])

const click = (e: MouseEvent) => {
  if(props.disabled) {
    e.stopPropagation()
    return
  }
  
  emit('click', e)
}

</script>

<style lang="scss">
.dm-icon-button {
  &:hover {
    cursor: pointer;
    opacity: 0.62;
  }
  &.disabled {
    cursor: not-allowed;
  }
}
</style>
