<template>
  <button class="dc-button" 
    :class="[
      typeClass, 
      size==='small'? 'dc-button--small' : '',
      props.disabled? 'is-disabled': '' 
    ]"
    @click="handleClick">
    <slot />
  </button>
</template>

<script lang="ts" setup>
import { computed,withDefaults,defineProps,defineEmits } from 'vue';
import { buttonEmits } from './button';

interface Props {
  size?: 'medium' | 'small';
  type?: 'primary' | 'default' | 'danger' | 'success';
  disabled?: boolean;
}

const props = withDefaults(defineProps<Props>(), {
  size: 'medium',
  type: 'default',
  disabled: false
})

const typeClass = computed(() => {
  if(props.type === 'primary') return 'dc-button--primary'
  if(props.type === 'danger') return 'dc-button--danger'
  if(props.type === 'success') return 'dc-button--success'
  return 'dc-button--default'
})

const emit = defineEmits(buttonEmits);
const handleClick = (evt: MouseEvent) => {
  if(!props.disabled) emit('click', evt);
};
</script>

<style lang="scss">
$button-primary-color: #00a7ff;
$button-default-color: #999;
$button-success-color: #00c700;
$button-danger-color: #ff1c42;
.dc-button {
  display: inline-flex;
  justify-content: center;
  align-items: center;
  height: 40px;
  border: 1px;
  border-radius: 8px;
  border-style: solid;
  background: #fff;
  box-sizing: border-box;
  font-weight: normal;
  font-size: 14px;
  user-select: none;
  padding: 0 15px;
  min-width: 80px;
  cursor: pointer;

  &.dc-button--primary {
    border-color: $button-primary-color;
    color: $button-primary-color;
    &:active {                                                   
      background: $button-primary-color;
      color: #fff;
      cursor: pointer;
    }
  }

  &.dc-button--default {
    border-color: $button-default-color;
    color: $button-default-color;
    &:active {
      background: $button-default-color;
      color: #fff;
      cursor: pointer;
    }
  }
  &.dc-button--danger {
    border-color: $button-danger-color;
    color: $button-danger-color;
    &:active {
      background: $button-danger-color;
      color: #fff;
      cursor: pointer;
    }
  }
  &.dc-button--success {
    border-color: $button-success-color;
    color: $button-success-color;
    &:active {
      background: $button-success-color;
      color: #fff;
      cursor: pointer;
    }
  }
  &.dc-button--small {
    height: 36px;
    border-radius: 4px;
    border-width: 1px;
    font-size: 14px;
  }

  &.is-disabled {
    &,
    &:hover {
      // background: #fff;
      // border-color: #cfcfcf;
      // color: #cfcfcf;
      opacity: 0.3;
      cursor: not-allowed;
    }
  }

  & + & {
    margin-left: 12px;
  }
}
</style>
