import axios from 'axios'

const DEEPL_API_URL = process.env.DEEPL_API_URL || 'https://api-free.deepl.com/v2/translate'
const DEEPL_API_KEY = process.env.DEEPL_API_KEY || ''

let trans_count = 0

async function deeplTranslate(text, targetLang, sourceLang = 'en') {
  if (!DEEPL_API_KEY) {
    throw new Error('Missing DEEPL_API_KEY environment variable.')
  }
  trans_count += 1

  const headers = {
    'Authorization': `DeepL-Auth-Key ${DEEPL_API_KEY}`,
  }

  const data = new URLSearchParams({
    text,
    source_lang: sourceLang.toUpperCase(),
    target_lang: targetLang.toUpperCase(),
  })

  let fail_count = 0;

  while (fail_count < 10) {
    try {
      const response = await axios.post(DEEPL_API_URL, data, { headers });

      if (response.status === 200) {
        return response.data.translations[0].text;
      } else {
        console.error('Error occurred:', response.status, response.data);
        fail_count += 1;
      }
    } catch (error) {
      console.error('Error occurred:', error.response ? error.response.status : error.message);
      fail_count += 1;
    }
  }

  return text // fallback
}

export default deeplTranslate