/*
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-08 17:30:09
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-11-22 14:14:33
 * @FilePath: /palletstation-ui/src/globalCompReg.ts
 * @Description: 自定义基础组件
 */
import SvgIcon from '@/components/svg-icon'
import PressButton from '@/components/press-button/PressButton.vue'
import PressDiv from '@/components/press-div/PressDiv.vue'
import StatusIcon from '@/components/status-icon/index.vue'
import DcButton from '@/components/button'
import LargeButton from '@/components/large-button'
import NumberInput from '@/components/number-input'
import BoardInput from '@/components/board-input'
import DcRadio from '@/components/radio'
import DmIconButton from './components/icon-button'
import DmSwitch from '@/components/DSwitch.vue'

export default function(app) {
  app.component('svg-icon', SvgIcon)
  app.component('press-button', PressButton)
  app.component('press-div', PressDiv)
  app.component('status-icon', StatusIcon)
  app.component('dc-button', DcButton)
  app.component('dc-radio', DcRadio)
  app.component('large-button', LargeButton)
  app.component('number-input', NumberInput)
  app.component('board-input', BoardInput)
  app.component('icon-button', DmIconButton)
  app.component('dm-switch', DmSwitch)
}
