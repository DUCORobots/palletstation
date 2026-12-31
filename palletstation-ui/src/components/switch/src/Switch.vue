<template>
  <el-switch v-bind="$attrs"
             :inactive-color="inactiveColor"
             :active-color="activeColor">
  </el-switch>
</template>

<script lang="ts" setup>
import { computed,defineProps,withDefaults } from 'vue'
import { ElSwitch } from 'element-plus'
interface Props {
  mode?: string; //
}
const props = withDefaults(defineProps<Props>(), {
  mode: 'switch'
})

const inactiveColor = computed(() => {
  if(props.mode === 'switch') return '#dddddd'
  return '#0c0b22'
})
const activeColor = computed(() => {
  if(props.mode === 'switch') return '#41ca86'
  return '#0c0b22'
})


// const emit = defineEmits(['change']);

// const handleChange = () => {
//   emit('change');
// };
</script>

<style lang="scss">
.el-switch {
  .el-switch__core {
    width: 43px !important;
    height: 22px;
    border-radius: 11px;
    background: $main-color;
    .el-switch__action {
      top: -1px;
      left: -1px;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: #fff;
      filter: drop-shadow(0px 2px 4px rgba(0,0,0,0.2));
    }
  }
  &.is-checked {
    .el-switch__core {
      border-color: $main-color;
      background-color: $main-color;
      .el-switch__action {
        left: 100%;
        margin-left: -21px;
      }
    }
  }
  .el-switch__label {
    display: inline-flex;
    align-items: center;
    color: #d7d7d7;
    &.is-active {
      color: $main-color;
    }
  }
  &.el-switch--small {
    .el-switch__core {
      width: 30px !important;
      height: 15px;
      border-radius: 7.5px;
      background: $main-color;
      .el-switch__action {
        top: -1px;
        left: -1px;
        width: 15px;
        height: 15px;
        border-radius: 50%;
        background: #fff;
        filter: drop-shadow(0px 2px 4px rgba(0,0,0,0.2));
      }
    }
    .el-switch__label--left {
      margin-right: 7px;
    }
    .el-switch__label--right {
      margin-left: 7px;
    }
    &.is-checked {
      .el-switch__core {
        .el-switch__action {
          left: 100%;
          margin-left: -14px;
        }
      }
    }
  }
}
// @import '@/styles/index.scss';

// .dm-switch {
//   display: inline-flex;
//   align-items: center;
//   position: relative;
//   font-size: 14px;
//   line-height: 22px;
//   height: 22px;
//   vertical-align: middle;
//   .dm-switch__core {
//     width: 43px;
//     height: 22px;
//     border-radius: 11px;
//     background: $dm--color-active;
//     .dm-switch__action {
//       width: 22px;
//       height: 22px;
//       border-radius: 50%;
//       background: #fff;
//       filter: drop-shadow(0px 2px 4px rgba(0, 0, 0, 0.2));
//     }
//   }
// }
</style>
