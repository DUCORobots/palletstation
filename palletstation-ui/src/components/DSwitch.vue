<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-05 18:52:31
 * @FilePath: /palletstation-ui/src/components/DSwitch.vue
 * @Description: ON/OFF状态切换
-->
<template>
  <div class="dm-switch" :class="[{ 'inactive': !modelValue }, { 'disabled': disabled }]"  @click="switchCase">
    <span class="text front" v-if="modelValue">ON</span>
    <div class="slider" ref="slider"></div>
    <span class="text end" style="margin-left: 30px;" v-if="!modelValue">OFF</span>
  </div>
</template>

<script>
export default {
  name: "DCSwitch",
  props: {
    modelValue: {
      type: Boolean,
      default: false
    },
    disabled: {
      type: Boolean,
      default: false
    }
  },
  mounted() {
    if(this.modelValue) {
      this.$refs.slider.style.right = 2 + 'px'
    } else {
      this.$refs.slider.style.right = 32 + 'px'
    }
  },
  methods:{
    switchCase(){
      if(this.disabled) return
      this.$emit('update:modelValue',!this.modelValue)
      this.$emit('change',!this.modelValue)
    }
  },
  watch:{
    modelValue(){
      if(this.modelValue) {
        this.$refs.slider.style.right = 2 + 'px'
      } else {
        this.$refs.slider.style.right = 32 + 'px'
      }
    }
  }
}
</script>

<style scoped lang="scss">
  .dm-switch{
    display: inline-block;
    vertical-align: middle;
    width: 60px;
    height: 30px;
    color: white;
    line-height: 30px;
    background-color: #00a7ff;
    border-radius: 2px;
    position: relative;
    font-size: 14px;
    &.inactive{
      background-color: #999999;
    }
    &.disabled {
      opacity: 0.3;
      cursor: not-allowed;
    }
    .text {
      width: 26px;
      position: absolute;
      text-align: center;
      color: white;
      top: 2px;
      &.front {
        left: 2px;
      }
      &.end {
        right: 4px;
      }
    }
    .slider {
      transition: right ease 0.5s;
      width: 26px;
      height: 26px;
      position: absolute;
      top: 2px;
      right: 2px;
      background-color: white;
      border-radius: 2px;
    }
  }
</style>
