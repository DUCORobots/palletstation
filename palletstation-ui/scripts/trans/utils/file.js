import fs from 'fs'
import path from 'path'
import { pathToFileURL } from 'url'
import { I18N_DIR } from '../config.js'

/**
 * 将对象转换为 JS 字符串（去掉 key 的引号）
 */
export function objectToJS(obj, indent = 0) {
  const pad = '  '.repeat(indent)
  const padNext = '  '.repeat(indent + 1)
  const lines = ['{']

  for (const [key, value] of Object.entries(obj)) {
    const formattedKey = /^[a-zA-Z_$][a-zA-Z0-9_$]*$/.test(key)
      ? key
      : `'${key.replace(/'/g, "\\'")}'`

    if (typeof value === 'object' && value !== null) {
      lines.push(`${padNext}${formattedKey}: ${objectToJS(value, indent + 1)},`)
    } else if (typeof value === 'string') {
      const formattedValue = `'${value
        .replace(/\\/g, '\\\\')    // 先处理已有的 \
        .replace(/'/g, "\\'")       // 再处理单引号
        .replace(/\n/g, '\\n')      // 最后处理 \n
      }'`
      lines.push(`${padNext}${formattedKey}: ${formattedValue},`)
    } else {
      lines.push(`${padNext}${formattedKey}: ${value},`)
    }
  }

  lines.push(`${pad}}`)
  return lines.join('\n')
}
/**
 * 加载 JS 语言文件（支持 export default 格式）
 * @param {string} lang - 语言码
 * @returns {Promise<Object>}
 */
export async function loadLangFile(lang) {
  const fullPath = path.resolve(I18N_DIR, `${lang}.js`)
  console.log(`[debug] 正在加载语言文件: ${fullPath}`);

  if (!fs.existsSync(fullPath)) {
    console.warn(`[warn] 语言文件不存在，使用空对象: ${lang}`);
    return {}
  }

  const fileUrl = pathToFileURL(fullPath).href
  const module = await import(`${fileUrl}?update=${Date.now()}`)

  if (module.default) {
    console.log(`[debug] 加载成功，语言内容：${JSON.stringify(module.default, null, 2)}`);
  } else {
    console.warn(`[warn] 语言文件没有默认导出: ${lang}`);
  }

  return module.default || {}
}

/**
 * 写入 JS 语言文件（以 export default 格式保存）
 * @param {string} lang - 语言码
 * @param {Object} obj - 要保存的语言对象
 */
export function saveLangFile(lang, obj) {
  const fullPath = path.resolve(I18N_DIR, `${lang}.js`)
  const dir = path.dirname(fullPath)

  if (!fs.existsSync(dir)) {
    fs.mkdirSync(dir, { recursive: true })
  }

  const content = `export default ${objectToJS(obj)}\n`

  try {
    fs.writeFileSync(fullPath, content, 'utf-8')
  } catch (err) {
    console.error(`[error] 写入文件失败: ${fullPath}`, err);
  }
}