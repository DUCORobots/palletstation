import { createI18n, I18nOptions } from 'vue-i18n'
import zh from './lang/zh'
import en from './lang/en'
import ko from './lang/ko'
import ja from './lang/ja'
import {App} from 'vue'
import { localeMap } from './config'
import { LOCALE_KEY } from '@/constants/storage-key'
import { Storage } from '@/utils/storage'

const options: I18nOptions = {
  legacy: false,
  globalInjection: true,
  fallbackLocale: localeMap.en,
  locale: Storage.get(LOCALE_KEY, 'en'),
  messages: { zh, en, ko, ja }
}

export const i18n = createI18n(options)

export function setupI18n(app:App) {
  app.use(i18n)
}

export function changeLocale(lang: string) {
  if(i18n.mode === 'legacy') {
    i18n.global.locale = lang
  } else {
    (i18n.global.locale as any).value = lang
  }
}
