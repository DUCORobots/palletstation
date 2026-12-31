<template>
  <el-input-number class="dm-input-number"
                   :max="max"
                   :min="min"
                   v-model="value"
                   @focus="focus"
                   v-bind="$attrs"
                   >
  </el-input-number>
</template>

<script lang="ts" setup>
import {computed,withDefaults,defineEmits,defineProps} from 'vue'
import {DUCONumberKeyboard} from 'duco-plus'

interface Props {
  modelValue: number,
  max?: number,
  min?: number,
  inputType?: 0 | 1
}

const props = withDefaults(defineProps<Props>(), {
  modelValue: 0,
  max: Number.MAX_SAFE_INTEGER,
  min: Number.MIN_SAFE_INTEGER,
  inputType: 0
})

const emits = defineEmits(['update:modelValue', 'change'])

const value = computed({
  get() {
    return props.modelValue
  },
  set(val) {
    emits('update:modelValue', val)
    emits('change', val)
  }
})

function focus(e) {
  DUCONumberKeyboard({
    data:props.modelValue+'',
    source:e.target,
    max:props.max,
    min:props.min,
    inputType:props.inputType
  }).then(data => {
    emits('update:modelValue', data.data)
    emits('change', data.data)
  })
}
</script>

<style lang="scss">
.dm-input-number {
  ::v-deep .el-input__inner {
    margin-top: 1px;
    height: 24px;
    line-height: 24px;
  }

  ::v-deep .el-input-number__increase {
    border: none;
    height: 13px;
    margin-top: 5px;
    background: #efefef;
  }

  ::v-deep .el-input-number__decrease {
    border: none;
    height: 13px;
    background: #efefef;
  }
}
</style>
