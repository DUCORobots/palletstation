/*
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-11-20 14:04:04
 * @FilePath: /palletstation-ui/src/router/index.ts
 * @Description: 路由管理
 */
import { createRouter, createWebHashHistory, RouteRecordRaw } from 'vue-router'
import Home from '../views/Home.vue'

const routes: Array<RouteRecordRaw> = [
  //启动页面
  {
    path: '/',
    name: 'Home',
    component: Home
  },
  //运行模式监控页面
  {
    path: '/info',
    name: 'info',
    component: () => import( '../views/Running/index.vue')
  },
  //配置列表页面
  {
    path: '/project',
    name: 'project',
    component: () => import('../views/ProjectList.vue')
  },
  //配置模式页面
  {
    path: '/config',
    name: 'config',
    component: () => import('../views/Config/index.vue')
  },
  //日志
  {
    path: '/log',
    name: 'log',
    component: () => import('../views/Log.vue')
  },
  //码垛开始前状态检查页面
  {
    path: '/restore',
    name: 'restore',
    component: () => import('../views/Restore.vue')
  },
  //状态信息
  {
    path: '/status',
    name: 'status',
    component: () => import('../views/Status.vue')
  },
  //操作指导
  {
    path: '/guide',
    name: 'guide',
    component: () => import('../views/Guide.vue')
  },
]

const router = createRouter({
  history: createWebHashHistory(),
  routes
})

export default router
