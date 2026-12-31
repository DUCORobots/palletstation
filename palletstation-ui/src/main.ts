/*
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-11-20 09:21:06
 * @FilePath: /palletstation-ui/src/main.ts
 * @Description: main.ts入口文件
 */
import { createApp } from 'vue'
import App from './App.vue'
import router from './router'
import { createPinia } from "pinia";
import installElementPlus from './plugins/element'
import 'duco-plus/lib/duco-plus.css'
import './scss/element.override.scss';
import globalComp from './globalCompReg'
import '@/scss/overide.scss'
import { setupI18n } from './locales';

const importAll = (requireContext: __WebpackModuleApi.RequireContext) => {
    requireContext.keys().forEach(requireContext);
};
try {
    importAll(require.context('@/assets/icons', true, /\.svg$/));
} catch (error) {
    console.log(error);
}

const pinia = createPinia()
const app = createApp(App)

setupI18n(app)

app.use(globalComp)

installElementPlus(app)

app.use(router).use(pinia).mount('#app')
