import ElementPlus from 'element-plus'
import 'element-plus/theme-chalk/index.css'
import { zhCn, en, ko, ja } from 'element-plus/es/locale'
import { LOCALE_KEY } from '@/constants/storage-key'
import { Storage } from '@/utils/storage'
import { App } from 'vue'

const locale = Storage.get(LOCALE_KEY, 'en')
export const localeMap = {
  'en': en,
  'zh': zhCn,
  'ko': ko,
  'ja': ja
}

export default (app:App) => {
  app.use(ElementPlus, { locale: localeMap[locale] })
}
