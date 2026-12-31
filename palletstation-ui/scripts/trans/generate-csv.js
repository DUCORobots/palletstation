// scripts/trans/generate-csv.js
import fs from 'fs'
import path from 'path'
import { loadLangFile } from './utils/file.js'
import { flattenObject } from './utils/flat.js'
import { SOURCE_LANG, TARGET_LANGS, OTHER_LANG, I18N_DIR } from './config.js'

async function generateCSV() {
  const langs = [SOURCE_LANG, ...OTHER_LANG , ...TARGET_LANGS]
  const langMap = {}

  // 加载并扁平化所有语言文件
  for (const lang of langs) {
    const obj = await loadLangFile(lang)
    langMap[lang] = flattenObject(obj)
  }

  // 所有 key 集合（合并所有语言的 key）
  const allKeys = new Set()
  langs.forEach(lang => {
    Object.keys(langMap[lang]).forEach(k => allKeys.add(k))
  })

  const header = ['key', ...langs]
  const rows = [header]

  for (const key of allKeys) {
    const row = [key]
    for (const lang of langs) {
      const text = langMap[lang][key] || ''
      row.push(text.replace(/\n/g, '\\n').replace(/"/g, '""')) // Excel 兼容
    }
    rows.push(row)
  }

  // CSV 格式拼接
  const csv = rows.map(row =>{
    const uniqueRow = [...new Set(row)];
    const csvLine = uniqueRow.map(cell => `"${cell}"`).join(',');
    return csvLine
  }
  ).join('\n')

  const filePath = path.resolve(I18N_DIR, '../lang.csv')
  fs.writeFileSync(filePath, csv, 'utf-8')

  console.log(`✅ CSV 文件已生成: ${filePath}`)
}

generateCSV().catch(err => {
  console.error('❌ 生成 CSV 出错: ', err)
  process.exit(1)
})