// scripts/trans/import-csv.js

import fs from 'fs'
import path from 'path'
import { parse } from 'csv-parse/sync'
import { fileURLToPath } from 'url'
import { loadLangFile, saveLangFile } from './utils/file.js'
import { setValueByPath } from './utils/flat.js'
import { SOURCE_LANG, TARGET_LANGS, OTHER_LANG, I18N_DIR } from './config.js'

async function importCSV() {
  const langs = [SOURCE_LANG, ...OTHER_LANG, ...TARGET_LANGS]
  const filePath = path.resolve(I18N_DIR, '../lang.csv')
  if (!fs.existsSync(filePath)) {
    console.error(`❌ 找不到 CSV 文件: ${filePath}`)
    process.exit(1)
  }

  const csvContent = fs.readFileSync(filePath, 'utf-8')
  const records = parse(csvContent, {
    columns: true,
    skip_empty_lines: true
  })

  // 为每种语言准备一个扁平对象
  const langMap = {}
  langs.forEach(lang => {
    langMap[lang] = {}
  })

  for (const row of records) {
    const key = row.key
    if (!key) continue
    for (const lang of langs) {
      if (row[lang]) {
        langMap[lang][key] = row[lang]
          .replace(/\\"/g, '"')       // 还原双引号
          .replace(/\\n/g, '\n')       // 还原换行
      }
    }
  }

  // 把每种语言扁平对象 -> 嵌套对象
  for (const lang of langs) {
    const flatObj = langMap[lang]
    const nestedObj = {}

    for (const key in flatObj) {
      setValueByPath(nestedObj, key, flatObj[key])
    }

    // 读取已有内容，做递归合并
    const langFilePath = path.resolve(I18N_DIR, `${lang}.js`)
    let existing = {}
    if (fs.existsSync(langFilePath)) {
      existing = (await loadLangFile(lang)) || {}
    }

    const merged = deepMerge(existing, nestedObj)

    // 写回文件
    saveLangFile(lang, merged)
    console.log(`✅ 导入成功: ${langFilePath}`)
  }
}

// 工具函数
function deepMerge(target, source) {
  for (const key in source) {
    if (
      typeof source[key] === 'object' &&
      source[key] !== null &&
      !Array.isArray(source[key])
    ) {
      if (!target[key]) target[key] = {}
      deepMerge(target[key], source[key])
    } else {
      target[key] = source[key]
    }
  }
  return target
}

importCSV().catch(err => {
  console.error('❌ 导入 CSV 出错: ', err)
  process.exit(1)
})