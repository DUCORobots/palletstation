<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-11-21 14:23:02
 * @FilePath: /palletstation-ui/src/views/Config/SideMenu.vue
 * @Description: 侧边菜单栏
-->
<template>
  <div class="menu-list">
    <div class="menu-item" v-for="item in menuList"
        :class="{active:props.current === item.v}"
         @click="handleClick(item.v)"
        :key="item.l">
      {{item.l}}
    </div>
    
    <div class="bottom-list">
      <!-- <div class="menu-item bottom" @click="handleClick(9)" :class="{active:props.current === 9}">{{ $t('menu.advanceSetting') }}</div> -->
      <!-- <div class="menu-item bottom" @click="handleClick(7)" :class="{active:props.current === 7}">{{ $t('menu.selfTesting') }}</div> -->
      <!-- <div class="menu-item bottom" @click="handleClick(10)" :class="{active:props.current === 10}">{{ $t('menu.projectManagement') }}</div> -->
      <!-- <div class="menu-item bottom" @click="handleClick(8)" :class="{active:props.current === 8}">{{ $t('menu.systemSetting') }}</div> -->
    </div>
  </div>
</template>

<script lang="ts" setup>
import { defineProps, defineEmits } from 'vue'
import { i18n } from '@/locales';
const { t } = i18n.global

const props = defineProps<{current:number}>()
const emits = defineEmits(['update:current'])

//菜单列表选项
const menuList = [
  //操作说明
  {
    l: t('menu.instruction'),
    v:1
  },
  //基本配置
  {
    l:t('menu.configBasic'),
    v:2
  },
  //垛型配置
  {
    l:t('menu.stackConfig'),
    v:3
  },
  //扩展配置
  {
    l:t('menu.extendConfig'),
    v:4
  },
  //后台参数
  {
    l:t('menu.backstageParam'),
    v:5
  },
  //自检测试
  {
    l:t('menu.selfTesting'),
    v:6
  }
]

//切换菜单标签
function handleClick(v){
  emits("update:current",v)
}

</script>

<style scoped lang="scss">
.menu-list {
  padding-top: 70px;
  background: white;
  width: 120px;
  list-style-type:none;
  flex:0 0 120px;
  border-right: 1px solid #e8e9ee;
  position: relative;
  .bottom-list {
    position: absolute;
    bottom: 0;
    width: 100%;
  }
  .menu-item{
    display: flex;
    align-items: center;
    justify-content: center;
    padding: 0;
    height: 45px;
    color: $text-color;
    cursor: pointer;
    margin-bottom: 45px;
    &.active{
      background: $main-color;
      color: white;
      border-radius: 6px;
    }
  }
}
</style>
