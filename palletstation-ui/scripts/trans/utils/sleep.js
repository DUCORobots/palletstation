/**
 * 异步延迟函数
 * @param {number} ms - 毫秒
 * @returns {Promise<void>}
 */
export function sleep(ms) {
    return new Promise(resolve => setTimeout(resolve, ms))
}

/**
 * 根据翻译服务自动选择 sleep 时间
 * @param {string} type - 服务类型（deepl 或 openai）
 * @returns {Promise<void>}
 */
export async function smartSleep(type = 'default') {
    const map = {
        openai: 500,  // OpenAI 建议稍慢，防止触发速率限制
        deepl: 100,   // DeepL 相对宽松
        default: 200
    }

    const delay = map[type] || map.default
    await sleep(delay)
}