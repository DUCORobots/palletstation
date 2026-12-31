/**
 * 处理收到的日志信息
 * @param {String} data
 * [14:08:57][error][0x00000021]Open file failed
 */
export function parseLogLine(data: string) {
  if (typeof (data) !== 'string') return

  const STATE = {
    INIT: 0,
    // [
    START: 1,
    // ]
    FIN: 2,
    MSG: 3
  };
  Object.freeze(STATE)
  let state = STATE.INIT

  const tags = []
  let tag = ''
  let info = ''

  for (let i = 0; i < data.length; i++) {
    const char = data.charAt(i)
    switch (state) {
      case STATE.INIT:
        if (char === '[') {
          state = STATE.START
        }
        break;
      case STATE.START:
        if (char === ']') {
          state = STATE.FIN
          tags.push(tag)
          tag = ''
        } else {
          tag += char
        }
        break;
      case STATE.FIN:
        if (char === '[') {
          state = STATE.START
        } else {
          state = STATE.MSG
          info += char
        }
        break;
      case STATE.MSG:
        info += char
        break;
      default:
        break;
    }
  }
  // console.log(tags);
  const o = {
    time: tags[0],
    level: tags[1],
    project: tags[2],
    module: tags[3],
    errorCode: tags[4],
    info: info
  }

  return o
}
