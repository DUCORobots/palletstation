// 对象扁平化
export function flattenObject(obj, prefix = '', result = {}) {
    for (const key in obj) {
      const fullKey = prefix ? `${prefix}.${key}` : key
      if (typeof obj[key] === 'object' && obj[key] !== null) {
        flattenObject(obj[key], fullKey, result)
      } else {
        result[fullKey] = obj[key]
      }
    }
    return result
  }
  
  // 对象还原
  export function unflattenObject(flatObj) {
    const result = {}
    for (const key in flatObj) {
      const segments = key.split('.')
      let current = result
      segments.forEach((seg, idx) => {
        if (idx === segments.length - 1) {
          current[seg] = flatObj[key]
        } else {
          current[seg] = current[seg] || {}
          current = current[seg]
        }
      })
    }
    return result
  }

  export function setValueByPath(obj, path, value) {
    const keys = path.split('.');
    let current = obj;
    keys.forEach((key, index) => {
      if (index === keys.length - 1) {
        current[key] = value;
      } else {
        if (!current[key]) current[key] = {};
        current = current[key];
      }
    });
  }