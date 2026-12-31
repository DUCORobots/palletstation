<template>
  <div class="input-container">
    <el-input size="small"
              class="input"
              @change="change"
              v-model="values"
              v-bind="$attrs"></el-input>
    <div class="icon-container">
      <svg-icon name="cancel" class="icon" @click.prevent.stop="cancel"></svg-icon>
      <svg-icon name="confirm" class="icon" @click.prevent.stop="confirm"></svg-icon>
    </div>
  </div>
</template>

<script lang="ts" setup>
import {ref,watch} from 'vue'
interface Props {
  modelValue: string;
}
const props = defineProps<Props>()
const emits = defineEmits(["update:modelValue","confirm","cancel","change"])
const values = ref(props.modelValue)
function confirm() {
  emits("confirm")
}
function cancel(){
  emits("cancel")
}
function change(val) {
  emits("update:modelValue", val)
  emits("change", val)
}
watch(() => props.modelValue,(v) => {
  values.value = v
})


</script>

<style scoped lang="scss">
  .input-container {
    width: 100%;
    height: 27px;
    position: relative;
    ::v-deep{
      .el-input__wrapper{
        background: #0c0b22;
        color: white;
        padding-right: 50px;
      }
      .el-input__inner{
        color: white;
      }
    }
  }
  .input{
    position: absolute;
    width: 100%;
    height: 27px;
    top: 0;
    left: 0;
  }
  .icon-container {
    position: absolute;
    line-height: 27px;
    right: 0;
    top: 0;
    .icon{
      cursor: pointer;
      margin-right: 5px;
    }
  }

</style>
