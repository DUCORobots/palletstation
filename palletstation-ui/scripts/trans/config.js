import path from 'path'
import { fileURLToPath } from 'url'

const __filename = fileURLToPath(import.meta.url)
const __dirname = path.dirname(__filename)
const ROOT_DIR = path.resolve(__dirname, '../../')
// i18n文件路径
export const I18N_DIR = path.join(ROOT_DIR, 'src/locales/lang')

// 源语言
// export const SOURCE_LANG = 'en'
// 目标语言
// export const TARGET_LANGS = [
//   'cs', 'da', 'de', 'es', 'fr', 'hu', 'it', 'ja', 'ko',
//   'nl', 'nb', 'pl', 'pt', 'ro', 'ru', 'sk', 'sl', 'sv',
//   'th', 'tr'
// ]
export const SOURCE_LANG = 'en'
export const TARGET_LANGS = ['zh']

// 其他 - csv需要集成的其他语言
export const OTHER_LANG = ['ja']

export const LANG_MAP = {
  cs: '捷克语',
  da: '丹麦语',
  de: '德国',
  en: '英文',
  es: '西班牙',
  fr: '法语',
  hu: '匈牙利语',
  it: '意大利语',
  ja: '日文',
  ko: '韩文',
  nl: '荷兰语',
  nb: '挪威语',
  pl: '波兰语',
  pt: '葡萄牙语',
  ro: '罗马尼亚语',
  ru: '俄语',
  sk: '斯洛伐克语',
  sl: '斯洛文尼亚语',
  sv: '瑞典语',
  th: '泰语',
  tr: '土耳其语',
  // vi: '越南语',
  zh_TW: '繁体中文',
  zh: '简体中文',
}
