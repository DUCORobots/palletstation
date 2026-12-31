import { SOURCE_LANG, TARGET_LANGS } from './config.js'
import { loadLangFile, saveLangFile } from './utils/file.js'
import { flattenObject, unflattenObject } from './utils/flat.js'
import deeplTranslate from './translators/deepl.js'
import openaiTranslate from './translators/openai.js'
import { smartSleep } from './utils/sleep.js'

// 翻译服务映射：OpenAI 泰语和繁体中文，其余默认 DeepL
const TRANSLATOR_MAP = {
  th: openaiTranslate,
  zh_TW: openaiTranslate,
  default: deeplTranslate
}

async function main() {
  const sourceData = await loadLangFile(SOURCE_LANG)
  const flatSource = flattenObject(sourceData)

  for (const lang of TARGET_LANGS) {
    if (lang === SOURCE_LANG) continue

    const targetData = await loadLangFile(lang)
    const flatTarget = flattenObject(targetData)

    const translator = TRANSLATOR_MAP[lang] || TRANSLATOR_MAP.default
    const translated = {}

    for (const key in flatSource) {
      // 若已有翻译，直接用原文
      if (flatTarget[key]) {
        translated[key] = flatTarget[key]
        continue
      }

      const sourceText = flatSource[key]

      // 针对 zh_TW 使用 zh 优先
      const baseText = (lang === 'zh_TW') 
        ? flatTarget[key] || flatSource['zh'] || sourceText
        : sourceText

      const translatedText = await translator(baseText, lang, SOURCE_LANG)
      translated[key] = translatedText
      await smartSleep(100) // 控制请求频率
    }
    
    const merged = unflattenObject(translated)
    saveLangFile(lang, merged)
    console.log(`✅ ${lang} 翻译完成`)
  }
}

main().catch(err => {
  console.error('❌ 执行出错：', err)
})