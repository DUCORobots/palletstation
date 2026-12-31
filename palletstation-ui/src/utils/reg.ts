/**
 * 使用的正则
 */

export const NumberRegexp = /^[-+]?(\d+\.?\d*|\.\d+)([eE][-+]?[\d]+)?$/

export const IntegerRegexp = /^[-+]?(\d+)([eE][-+]?[\d]+)?$/

export const ArrayRegexp = /^\{\s*([+-]?(\d+\.?\d*|\.\d+)([eE][-+]?[\d]+)?\s*(,\s*[+-]?(\d+\.?\d*|\.\d+)([eE][-+]?[\d]+)?\s*)*)?\s*\}$/

export const IPRegexp = /^((25[0-5]|2[0-4][0-9]|[0-1]{1}[0-9]{2}|[1-9]{1}[0-9]{1}|[1-9])\.(25[0-5]|2[0-4][0-9]|[0-1]{1}[0-9]{2}|[1-9]{1}[0-9]{1}|[1-9]|0)\.(25[0-5]|2[0-4][0-9]|[0-1]{1}[0-9]{2}|[1-9]{1}[0-9]{1}|[1-9]|0)\.(25[0-5]|2[0-4][0-9]|[0-1]{1}[0-9]{2}|[1-9]{1}[0-9]{1}|[0-9]))$/

export const PasswordRegexp = /^.{1,16}$/

export const ResourceNameRegexp = /^[a-zA-Z\u4e00-\u9fa5][a-zA-Z0-9\-_\u4e00-\u9fa5]{0,31}$/

export const FileNameRegexp = /^((?!\/).)*$/

export const PortRegexp = /^([0-9]|[1-9]\d{1,3}|[1-5]\d{4}|6[0-4]\d{3}|65[0-4]\d{2}|655[0-2]\d|6553[0-5])$/

export const NameRegexp = /^[\u4e00-\u9fa5_a-zA-Z0-9]{1,32}$/

export const ResultFileNameRegexp = /^[\w]{1,32}$/

// export const ProjectNameRegexp = /^[a-zA-Z0-9_]{1,32}$/
export const ProjectNameRegexp = /^((?!\/).)*$/

export const StationNameRegexp = /^[a-zA-Z0-9_]{1,32}$/