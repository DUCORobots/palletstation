<template>
  <div class="board-input">
    <el-input v-bind="$attrs" :type="type" v-model="value" readonly @focus="focusInput">
    </el-input>
  </div>
</template>

<script lang="ts" setup>
import { computed, withDefaults, defineProps, defineEmits } from 'vue';
import { DUCOKeyboard } from 'duco-plus'
import { ElInput } from 'element-plus';

interface Props {
  modelValue: string;
  inputPattern?: RegExp;
  inputValidator?: any;
  inputHint?: string;
  patternHint?: string;
  data?: string;
  type?: string
}

const props = withDefaults(defineProps<Props>(), {
  type: 'text' 
})
const emit = defineEmits(['update:modelValue', 'change'])

const value = computed({
  get() {
    return props.modelValue
  },
  set(val: string) {
    emit('update:modelValue', val)
    emit('change', val)
  }
})

const focusInput = () => {
  const params = {...props}
  params.inputType = props.type
  params.data = props.modelValue
  DUCOKeyboard(params).then(res => {
    emit('update:modelValue', res.data)
    emit('change', res.data)
  }).catch(()=>{
    //
  })
}
</script>

<style lang="scss" scoped>

</style>