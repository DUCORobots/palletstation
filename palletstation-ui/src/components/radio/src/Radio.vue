<template>
<div class="dm-radio" :class="[isChecked? 'is-checked' : '']" @click="handleClick">
  <span class="dm-radio__input" :class="[isChecked? 'is-checked' : '']">
    <input 
      ref="radioRef"
      class="dm-radio__original"
      v-model="value" 
      :value="label"
      type="radio"
      :disabled="disabled"
      @change="handleChange">
    <span class="dm-radio__inner"></span>
  </span>
  <span class="dm-radio__label">
    <slot></slot>
  </span>
</div>
</template>

<script lang="ts" setup>
import { ref, computed, nextTick, defineProps, defineEmits } from 'vue'

interface Props {
  modelValue: string | number | undefined;
  label: string | number;
  disabled?: boolean;
}

const props = defineProps<Props>()
const emit = defineEmits(['change', 'update:modelValue'])

const radioRef = ref<HTMLInputElement>()
const value = computed({
  get() {
    return props.modelValue
  },
  set(val) {
    emit('update:modelValue', val)
    radioRef.value.checked = props.modelValue===props.label
    emit('change', val)
  }
})

const isChecked = computed(() => value.value === props.label)

const handleClick = () => {
  if(isChecked.value) {
    // value.value = ''
  }else{
    value.value = props.label
  }
}


const handleChange = () => {  
  nextTick(() => emit('change', value.value))
}
</script>

<style lang="scss">
.dm-radio {
  display: inline-flex;
  align-items: center;
  height: 32px;
  font-size: 14px;
  color: #0c0b22;
  white-space: nowrap;
  outline: none;
  user-select: none;
  cursor: pointer;
  .dm-radio__input {
    display: inline-flex;
    position: relative;
    vertical-align: middle;
    white-space: nowrap;
    cursor: pointer;
    outline: none;
    .dm-radio__original {
      position: absolute;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      margin: 0;
      opacity: 0;
      z-index: -1;
      outline: none;
    }
    .dm-radio__inner {
      display: inline-block;
      position: relative;
      width: 20px;
      height: 20px;
      box-sizing: border-box;
      border-radius: 50%;
      border: 2px solid #333333;
      background-color: #fff;
      cursor: pointer;
    }
    &.is-checked {
      .dm-radio__inner {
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
          content: url('../../../assets/tick.png');
        }
      }
    }
  }
  .dm-radio__label {
    padding-left: 10px;
    font-size: 14px;
    color: #333333;
  }
  &.is-checked {
    .dm-radio__label {
      color: #00a7ff;
    }
  }
}

</style>
