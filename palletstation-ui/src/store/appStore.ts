import { defineStore } from "pinia";
import { changeLocale } from "@/locales";
import { Storage } from '@/utils/storage'
import { LOCALE_KEY } from "@/constants/storage-key";

interface AppConfig {
  // 根目录
  rootPath: string;
  // 是否初始化完成
  initDone: boolean;
  // 使用语言
  locale: string;
}

export const useAppStore = defineStore('app', {
  state: (): AppConfig => ({
    rootPath: '/home/ducocobot/DucoProduct/PalletStation/',
    initDone: false,
    locale: 'zh'
  }),
  actions: {
    setRootPath(path: string) {
      this.rootPath = path
    },
    setInitState(done: boolean) {
      this.initDone = done
    },
    setLanguage(lang: string) {
      this.locale = lang
      changeLocale(lang)
      Storage.set(LOCALE_KEY, lang);
    }
  }
})