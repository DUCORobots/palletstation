<template>
  <div class="slider-content">
    <!-- <div class="value">{{value}}%</div> -->
    <number-input v-model="value" style="width: 130px;"></number-input>
    <div class="content">
      <el-slider v-model="value" v-bind="$attrs"></el-slider>
    </div>
  </div>
</template>

<script setup>
import {defineProps,defineEmits,computed} from 'vue'
import NumberInput from '@/components/number-input'

const props = defineProps(['modelValue'])
const emits = defineEmits(['update:modelValue'])

const value = computed({
  get(){
    return props.modelValue
  },
  set(v){
    emits('update:modelValue',v)
  }
})
</script>

<style scoped lang="scss">
.slider-content{
  width: 430px;
  height: 40px;
  line-height: 40px;
  display: flex;
  flex: 0 0 450px;
  border-radius:8px;
  border: 1px solid #e8e9ee;
  .value{
    flex: 0 0 95px;
    border-right: 1px solid #e8e9ee;
    text-align: center;
  }
  .content{
    flex:1;
    padding: 0 10px;
    height: 40px;
    line-height: 40px;
    margin-left: 10px;
    ::v-deep .el-slider{
      height: 40px;
    }
    ::v-deep .el-slider__button{
      width: 26px;
      height: 26px;
      background: #00a7ff;
      border-radius: 50%;
      box-shadow: 0px 3px 6px 0px rgba(0,167,255,0.20);
      position: relative;
      &::after{
        content:'';
        position: absolute;
        width: 8px;
        height: 8px;
        background: #2e8cbe;
        border-radius: 50%;
        top: 7px;
        right: 7px;
      }
    }
  }
}
</style>
