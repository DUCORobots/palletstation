import OpenAI from 'openai'
import { LANG_MAP } from '../config.js'

const OPENAI_API_KEY = process.env.OPENAI_API_KEY || ''
const OPENAI_BASE_URL = process.env.OPENAI_BASE_URL || undefined

let openaiClient = null
function getOpenAIClient() {
  if (!OPENAI_API_KEY) {
    throw new Error('Missing OPENAI_API_KEY environment variable.')
  }
  if (!openaiClient) {
    openaiClient = new OpenAI({
      apiKey: OPENAI_API_KEY,
      ...(OPENAI_BASE_URL ? { baseURL: OPENAI_BASE_URL } : {})
    })
  }
  return openaiClient
}

export default async function openaiTranslate(text, targetLang, sourceLang = 'zh') {

  if(!text) return ''
  const openai = getOpenAIClient()

  const sourceLable = LANG_MAP[sourceLang] || sourceLang
  const targetLabel = LANG_MAP[targetLang] || targetLang

  const prompt = `我给你一个词组的${sourceLable}，帮我翻译为${targetLabel}，并返回翻译结果。要求只返回翻译结果，不要包含原始词汇，每个词汇不要换行。词如下: ${text}`
  const body = {
    model: 'gpt-4-1106-preview',
    messages: [
      { role: 'system', content: '你是一个熟悉制造业、机器人的工程师' },
      { role: 'user', content: prompt }
    ],
  }

  let failCount = 0
  while (failCount < 10) {
    try {
      const res = await openai.chat.completions.create(body)
      const message = res.choices[0].message.content
      if (message) return message.trim()
    } catch (err) {
      console.error(`OpenAI error: ${err.message}`)
      failCount++
    }
  }

  return text
}