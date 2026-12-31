/**
 * 格式化显示文件大小
 * @param size 大小，单位 byte
 * @returns 
 */
export const formatFileSize = (size: number) => {
  const res = Math.round(size / 1024)
  return `${res} KB`
}

/**
 * 格式化显示时间
 * @param msec ms
 * @returns 
 */
export const formatDateTime = (msec: number) => {
  const date = new Date()
  date.setTime(msec)
  return `${date.getFullYear()}-${num2StrPad(date.getMonth()+1)}-${num2StrPad(date.getDate())} ${num2StrPad(date.getHours())}:${num2StrPad(date.getMinutes())}:${num2StrPad(date.getSeconds())}`
}

export const num2StrPad = (num: number, length=2) => {
  return `${num}`.padStart(length, '0')
}

/**
 * 格式化显示float类型的数
 * @param data 数
 * @param d 保留小数位
 * @returns 
 */
export const formatFloat = (data: number, d=3) => {
  return Math.round(data * Math.pow(10, d)) / Math.pow(10, d)
}