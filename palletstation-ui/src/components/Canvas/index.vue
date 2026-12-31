<template>
  <div class="container">
    <canvas :id="id" ref="canvasEle"></canvas>

    <div class="config-wrapper">
      <!-- 放置操作 -->
      <div class="list" style="width: 380px;" v-show="!selectedRect && !isMulti">
        <el-switch v-model="setMode"
          style="margin-right: 10px;"
          :inactive-text="t('common.single')"
          :active-text="t('common.continuous')"
          active-color="#409eff"
          inactive-color="#409eff">
        </el-switch>
        <div class="list-item" @click="changeDeg(0)">
          <svg-icon size="40" :name="deg === 0 ? 'up1':'up'"></svg-icon>
        </div>
        <div class="list-item" @click="changeDeg(90)">
          <svg-icon size="40" :name="deg === 90 ? 'right1':'right'"></svg-icon>
        </div>
        <div class="list-item" @click="changeDeg(180)">
          <svg-icon size="40" :name="deg === 180 ? 'down1':'down'"></svg-icon>
        </div>
        <div class="list-item" @click="changeDeg(270)">
          <svg-icon size="40" :name="deg === 270 ? 'left1':'left'"></svg-icon>
        </div>
      </div>
      <!-- 单选操作 -->
      <div class="list" style="width: 380px;" v-show="selectedRect && !isMulti">
        <div class="list-btn">
          <svg-icon name="rotate" size="36" @click="rotateCur"></svg-icon>
        </div>
        <div class="list-btn">
          <svg-icon name="delete" size="36" @click="deleteCur"></svg-icon>
        </div>
        <div class="list-btn">
          <svg-icon name="confirm" size="36" @click="confirmCur"></svg-icon>
        </div>
      </div>
      <!-- 多选操作 -->
      <div class="list" style="width: 380px;" v-show="isMulti">
        <div class="list-btn">
          <svg-icon name="confirm" size="36" @click="confirmCur"></svg-icon>
        </div>
      </div>
      <!-- 清除画布 -->
      <div class="list" style="flex:0 0 60px;margin-left: 10px; text-align:left">
        <dc-button size="small" type="danger" @click="clearBoard" >{{ $t('action.clearBoard') }}</dc-button>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import {ref, defineProps, withDefaults,computed, onMounted,watch, defineEmits, defineExpose} from 'vue'
import {v4} from 'uuid'
import {PalletView} from "./PalletView";
import {Box} from "@/components/Canvas/Box";
import math from '../../utils/math'
import {usePalletStore} from "@/store/palletStore";
import {useStackStore} from "@/store/stackStore";
import {LIMIT_DIS} from "@/components/Canvas/constants";
import { ElMessage } from 'element-plus';
import svgIcon from '@/components/svg-icon'
import { i18n } from '@/locales';
const { t } = i18n.global

interface Props {
  width: number
  height: number
  current:string
  activePallet: string
  viewOnly?: boolean
}

const props = withDefaults(defineProps<Props>(), {
  width: 500,
  height: 500,
  current:'a',
  viewOnly: false,
  activePallet: 'left'
})

const palletStore = usePalletStore()
const stackStore = useStackStore()

let palletState = palletStore.left
const palletD1 = ref(palletState.d1)
const palletD2 = ref(palletState.d2)

watch(() => props.activePallet, () => {
  palletState = props.activePallet === 'right' ? palletStore.right : palletStore.left
  instance.clear()
  updateBoard(palletState.d1, palletState.d2)
  setStack()
  render()
})


const id = ref(v4())
const canvasEle = ref<HTMLCanvasElement>()

let instance: PalletView

onMounted(() => {
  palletD1.value = palletState.d1
  palletD2.value = palletState.d2

  const canvas = canvasEle.value as HTMLCanvasElement
  canvas.style.width = props.width + 'px'
  canvas.style.height = props.height + 'px'
  canvas.width = props.width
  canvas.height = props.height
  instance = new PalletView({d1: palletD1.value, d2: palletD2.value}, canvas)
  instance.direct = palletState.direct
  // const box = new Box({xc: 100, yc: 100, width: 200, height: 200, deg: 0, direct: palletState.direct })
  // const box1 = new Box({xc: 300, yc: 300, width: 200, height: 200, deg: 90, direct: palletState.direct })
  // box.computeBoundingBox()
  // box1.computeBoundingBox()
  instance.setStack({
        list: stackStore.list('a'),
        border: stackStore.border('a'),
        isBorder: stackStore.isBorder('a'),
      },
      {
        list: stackStore.list('b'),
        border: stackStore.border('b'),
        isBorder: stackStore.isBorder('b'),
      })
  initEvent()
})

const deg = ref(0) // 当前激活的角度
const selectedRect = ref<Box>()

const offsetPos = {
  x: 0,
  y: 0
}

const x = ref<number>(0)
const y = ref(0)
const stackA = ref<Box[]>([])
const stackB = ref<Box[]>([])
const current = computed(() => props.current)
watch(() => current.value, () => {
  render()
})
/*
  初始化canvas事件
 */
function initEvent() {
  const canvas = canvasEle.value as HTMLCanvasElement
  canvas.addEventListener("pointermove", pointerMove) // 鼠标移动
  canvas.addEventListener("pointerleave", pointerLeave)
  canvas.addEventListener('click', handleClick) // 点击绘制
  canvas.addEventListener('pointerdown', pointerDown)
}

const shouldTriggerClick = ref(true)
const setMode = ref(true)

// 开启步进调整模式
const isMulti = ref(false)
function cancelChecked(isChecked) {
  isMulti.value = isChecked
  // 取消放置
  changeDeg(-1)
  // 取消单选
  if(selectedRect.value) {
    selectedRect.value.selected = false
    selectedRect.value = undefined
  }
}

// 选中
function pointerDown(e: MouseEvent) {
  const canvas = canvasEle.value as HTMLCanvasElement
  if (selectedRect.value) {
    shouldTriggerClick.value = false
    instance.setShadowBox(new Box({xc:0,yc:0,deg:0,width:0,height:0}),false)
    canvas.addEventListener('pointermove', boxmove)
    canvas.addEventListener('pointerup', pointerup)
    
    const stack = stackStore.list(current.value)
    let tar = stack.find(item => item.uuid === selectedRect.value.uuid) as Box
    offsetPos.x = e.offsetX * instance.scale - tar.option.xc 
    offsetPos.y = e.offsetY * instance.scale - tar.option.yc 
  }
}

// 取消选中
function pointerup() {
  const canvas = canvasEle.value as HTMLCanvasElement
  canvas.removeEventListener('pointermove', boxmove)
  canvas.removeEventListener('pointerup', pointerup)
  shouldTriggerClick.value = true
}

// 箱体移动
function boxmove(e) {
  const stack = stackStore.list(current.value)
  let tar = stack.find(item => item.uuid === selectedRect.value.uuid) as Box

  const rx = e.offsetX * instance.scale - offsetPos.x
  const ry = e.offsetY * instance.scale - offsetPos.y

  let width = tar.option.width
  let height = tar.option.height
  if (isTransformWH(tar.option.deg)) {
    [width, height] = [height, width]
  }

  const result = updateBoxPos(rx, ry, width, height, [tar.uuid])
  
  let target = tar.copy()
  target.computeBoundingBox()
  target.move({ x: result.x + width/2, y: result.y + height/2 })

  // temp.computeBoundingBox()
  // if(isInsideBoundary(temp)) {
  //   temp.move({ x: result.x + width/2, y: result.y + height/2 })
  //   temp.option.out = false
  // } else {
  //   temp.option.out = true
  // }

  if (!isOverlapping(target)) {
    tar.option.cover = false
    tar.option.out = false
    tar.move({ x: result.x + width/2, y: result.y + height/2 })
  } else {
    tar.option.cover = true
    // tar.option.out = false
    tar.move({ x: result.x + width/2, y: result.y + height/2 })
  }
  render()
}

// 获取栈板外边框, [top, left, bottom, right]
function getStackBBox(type) {
  const stack = stackStore.list(type)
  if(stack?.length === 0) return [0, 0, 0, 0]

  let top = 9999
  let left = 99999
  let bottom = 0
  let right = 0

  for (let i = stack?.length - 1; i > -1; i--) {
    const rect = stack[i] as Box

    let rectW = rect.option.width
    let rectH = rect.option.height
    if (isTransformWH(rect.option.deg)) {
      [rectW, rectH] = [rectH, rectW]
    }
    rect.computeBoundingBox()
    const minRectX = rect.option!.boundingBox[0]
    const maxRectX = rect.option!.boundingBox[2]
    const minRectY = rect.option!.boundingBox[1]
    const maxRectY = rect.option!.boundingBox[3]

    if(minRectX < left) left = minRectX
    if(minRectY < top) top = minRectY
    if(maxRectX > right) right = maxRectX
    if(maxRectY > bottom) bottom = maxRectY
  }

  return [top, left, bottom, right]
}

/**
 * 根据吸附, 更新箱子位置
 * @param rx 箱子中心点x
 * @param ry 箱子中心点y
 * @param width 箱子width
 * @param height 箱子height
 * @param idList 不吸附的箱子id列表
 */
function updateBoxPos(rx, ry, width, height, idList?) {
  let x, y
  // const rx = e.offsetX * instance.scale
  // const ry = e.offsetY * instance.scale

  // 鼠标中心矩形的角点
  const leftRectX = math.add(rx, -width / 2)
  const rightRectX = math.add(rx, width / 2)
  const topRectY = math.add(ry, -height / 2)
  const bottomRectY = math.add(ry, height / 2)
  // 先考虑是否靠近边界

  const stackW = palletD2.value
  const stackH = palletD1.value
  x = leftRectX
  y = topRectY

  // x
  let [top, left, bottom, right] = stackStore.border(current.value)
  if (!stackStore.isBorder(current.value)) {
    top = left = bottom = right = 0
  }

  let stacks
  stacks = stackStore.list(current.value)

  const lDelta = leftRectX - left
  const rDelta = stackW - right - (rightRectX)

  const tDelta = topRectY - top
  const bDelta = stackH - bottom - bottomRectY
  // console.log("1...",tDelta, bDelta, lDelta, rDelta)

  let leftDis = 9999
  let rightDis = 9999
  let topDis = 9999
  let bottomDis = 9999

  let lRefX = 0
  let rRefX = 0
  let tRefY = 0
  let bRefY = 0

  let another
  if(current.value === 'a') another = 'b'
  if(current.value === 'b') another = 'a'
  
  const [stackTop2, stackLeft2, stackBottom2, stackRight2] = getStackBBox(another)

  const stackLDelta = Math.abs(leftRectX - stackLeft2)
  const stackRDelta = Math.abs(rightRectX - stackRight2)
  const stackTDelta = Math.abs(topRectY - stackTop2)
  const stackBDelta = Math.abs(bottomRectY - stackBottom2)
  // console.log("2...",stackTDelta, stackBDelta, stackLDelta, stackRDelta)


  for (let i = stacks?.length - 1; i > -1; i--) {
    const rect = stacks[i] as Box

    if(idList && idList.length > 0) {
      if(idList.includes(rect.uuid)) continue  
    }

    let rectW = rect.option.width
    let rectH = rect.option.height
    if (isTransformWH(rect.option.deg)) {
      [rectW, rectH] = [rectH, rectW]
    }
    rect.computeBoundingBox()
    const minRectX = rect.option!.boundingBox[0]
    const maxRectX = rect.option!.boundingBox[2]
    const minRectY = rect.option!.boundingBox[1]
    const maxRectY = rect.option!.boundingBox[3]

    // console.log(minRectX, maxRectX, minRectY, maxRectY)

    // 若箱子重叠，不参与比较
    if(minRectX < leftRectX && maxRectX > leftRectX && minRectY < topRectY && maxRectY > topRectY) {
      continue
    }

    // 与每个箱子的右边比较
    if(Math.abs(leftRectX - minRectX) < leftDis) {
      lRefX = minRectX
      
      leftDis = Math.abs(leftRectX - minRectX)
    }
    // 与每个箱子的左边比较
    if(Math.abs(leftRectX - maxRectX) < leftDis) {
      lRefX = maxRectX
      
      leftDis = Math.abs(leftRectX - maxRectX)
    }

    if(Math.abs(maxRectX - rightRectX) < rightDis) {
      rRefX = maxRectX - width

      rightDis = Math.abs(maxRectX - rightRectX)
    }

    if(Math.abs(minRectX - rightRectX) < rightDis) {
      rRefX = minRectX - width

      rightDis = Math.abs(minRectX - rightRectX)
    }

    if(Math.abs(topRectY - minRectY) < topDis) {
      tRefY = minRectY

      topDis = Math.abs(topRectY - minRectY)
    }

    if(Math.abs(topRectY - maxRectY) < topDis) {
      tRefY = maxRectY

      topDis = Math.abs(topRectY - maxRectY)
    }

    if(Math.abs(maxRectY - bottomRectY) < bottomDis) {
      bRefY = maxRectY - height

      bottomDis = Math.abs(maxRectY - bottomRectY)
    }

    if(Math.abs(minRectY - bottomRectY) < bottomDis) {
      bRefY = minRectY - height

      bottomDis = Math.abs(minRectY - bottomRectY)
    }
  }

  if(leftDis < LIMIT_DIS && leftDis <= rightDis) {
    x = lRefX
  }
  if(rightDis < LIMIT_DIS && rightDis < leftDis) {
    x = rRefX
  }
  if(topDis < LIMIT_DIS && topDis <= bottomDis) {
    y = tRefY
  }
  if(bottomDis < LIMIT_DIS && bottomDis < topDis) {
    y = bRefY
  }

  // 检查是否与另一个垛型的外边缘对齐
  if(stackLDelta < LIMIT_DIS && stackLDelta <= stackRDelta) {
    x = stackLeft2
  }
  if(stackRDelta < LIMIT_DIS && stackRDelta < stackLDelta) {
    x = stackRight2 - width
  }
  if(stackTDelta < LIMIT_DIS && stackTDelta <= stackBDelta) {
    y = stackTop2
  }
  if(stackBDelta < LIMIT_DIS && stackBDelta < stackTDelta) {
    y = stackBottom2 - height
  }

  // 检查是否与垛板边缘对齐
  if(lDelta < LIMIT_DIS && lDelta <= leftDis && lDelta <= rightDis) {
    x = left
  }
  if(rDelta < LIMIT_DIS && rDelta <= leftDis && rDelta <= rightDis) {
    x = stackW - right - width
  }
  if(tDelta < LIMIT_DIS && tDelta <= topDis && tDelta <= bottomDis) {
    y = top
  }
  if(bDelta < LIMIT_DIS && bDelta <= topDis && bDelta <= bottomDis) {
    y = stackH - bottom - height
  }

  return { x, y }
}

function handleClick(event: MouseEvent) {
  if (!shouldTriggerClick.value) {
    shouldTriggerClick.value = true
    return
  }
  if (deg.value < 0) {
    const box = isInRect(event.offsetX * instance.scale, event.offsetY * instance.scale)
    if (box) {
      // 单选模式
      if(!isMulti.value){
        box.selected = true
        selectedRect.value = box
      } else{
        // 多选模式
        box.multiSelected = !box.multiSelected
      }
      render()
    }
    return
  }

  pointerMove(event)

  const stackW = palletD2.value
  const stackH = palletD1.value
  let width = palletState.l2
  let height = palletState.l1

  // 长宽为0时不能绘制
  if(width === 0 || height === 0){
    return
  }

  let [top, left, bottom, right] = stackStore.border(current.value)

  if (isTransformWH(deg.value)) {
    [width, height] = [height, width]
  }
  if (x.value >= left && x.value+width <= stackW-right &&
      y.value >= top && y.value+height <= stackH-bottom) {

    const box = new Box({
      xc: x.value + width / 2,
      yc: y.value + height / 2,
      depth:palletState.depth,
      width: palletState.l2,
      height: palletState.l1,
      deg: deg.value,
      direct: palletState.direct
    })

    box.computeBoundingBox()

    // console.log(box)

    // console.log("inside ", isInsideBoundary(box))
    // console.log("isOverlapping", isOverlapping(box))

    if (isInsideBoundary(box) && !isOverlapping(box)) {
      instance.push(current.value, box)
    }
    if (!setMode.value) {
      deg.value = -1
    }
    instance.setShadowBox(new Box({xc:0,yc:0,width:0,height:0}))
    render()
    //findNearBox()
    //sort()

  }
}

function isInRect(mx: number, my: number): any {

  const stack = stackStore.list(current.value)
  let rect: any = undefined
  selectedRect.value = undefined
  stack.forEach((box: Box) => {
    // let [width, height] = [box.option.width, box.option.height]
    // if (box.option.deg === 90 || box.option.deg === 270) {
    //   [width, height] = [height, width]
    // }
    box.computeBoundingBox()
    const boundingBox = box.option.boundingBox as number[]
    const minx = boundingBox[0]
    const miny = boundingBox[1]
    const maxx = boundingBox[2]
    const maxy = boundingBox[3]
    box.selected = false

    if ((mx > minx && mx < maxx) && (my > miny && my < maxy)) {
      rect = box
    }
    if (my === miny || my === maxy) {
      if (mx > minx && mx < maxx) {
        rect = box
      }
    }
    if (mx === minx || mx === maxx) {
      if (my > miny && my < maxy) {
        rect = box
      }
    }

    if ((my === miny || my === maxy) || (mx === minx || mx === maxx)) {
      rect = null
    }

  })
  return rect
}

function pointerLeave() {
  instance.setShadowBox(null, false)
  render()
}

function pointerMove(event: MouseEvent) {
  if (selectedRect.value) return;
  if (deg.value < 0) {
    render()
    return
  }
  const rx = math.multiply(event.offsetX, instance.scale) as number
  const ry = math.multiply(event.offsetY, instance.scale) as number
  let rWidth = palletState.l2
  let rHeight = palletState.l1
  if (isTransformWH(deg.value)) {
    [rWidth, rHeight] = [rHeight, rWidth]
  }

  const result = updateBoxPos(rx, ry, rWidth, rHeight)
  x.value = result.x
  y.value = result.y

  const box = new Box({
    xc: x.value + rWidth / 2,
    yc: y.value + rHeight / 2,
    width: palletState.l2,
    height: palletState.l1,
    deg: deg.value,
    direct: palletState.direct
  })

  const flag = isOverlapping(box)
  const flag1 = isInsideBoundary(box)
  // console.log("overlapping", flag);
  // console.log("inside", flag1);
  instance.setShadowBox(box, flag || !flag1)
  render()
}

// 检查该箱子是否和其他箱子重叠
function isOverlapping(rect: Box, selectRectList: Box[]=[]) {
  const stacks = stackStore.list(current.value)
  const { xc, yc, deg  } = rect.option
  let { width, height } = rect.option
  if (isTransformWH(deg)) {
    [width, height] = [height, width]
  }
  const exceptStacks = stacks?.filter(m => !selectRectList.find((n => n.uuid === m.uuid))) || []
  for (const existingRect of exceptStacks) {
    const { deg: eDeg, xc: exc, yc: eyc  } = existingRect.option
    let { width: eWidth, height: eHeight } = existingRect.option

    if (isTransformWH(eDeg)) {
      [eWidth, eHeight] = [eHeight, eWidth]
    }
    if (rect.uuid === existingRect.uuid) continue
    if (math.subtract(xc, width / 2) +1 < (math.add(exc, eWidth / 2)) &&
        math.add(xc, width / 2) > math.subtract(exc, eWidth / 2) +1 &&
        math.subtract(yc, height / 2) +1 < math.add(eyc, eHeight / 2) &&
        math.add(yc, height / 2) > math.subtract(eyc, eHeight / 2) +1) {
          // console.log((xc - width / 2), math.add(exc, eWidth / 2))
          // console.log(math.add(xc, width / 2), exc - eWidth / 2)
          // console.log((yc - height / 2), math.add(eyc, eHeight / 2))
          // console.log(math.add(yc, height / 2), eyc - eHeight / 2)
          // console.log(rect, existingRect)
      return true;
    }
  }
  return false;
}
//检查箱子是否在栈板范围内
function isInsideBoundary(rect: Box) {
  const deg = rect.option.deg
  let width = rect.option.width
  let height = rect.option.height

  let [top, left, bottom, right] = getEffectiveRect()

  if (isTransformWH(deg)) {
    [width, height] = [height, width]
  }
  const x = rect.option.xc - width / 2
  const y = rect.option.yc - height / 2
  
  return x >= left
      &&
      math.add(x, width) <= right
      &&
      y >= top && math.add(y, height) <= bottom
}

// 获取有效区域（边距）
function getEffectiveRect() {
  let [top, left, bottom, right] = stackStore.border(current.value)

  if (!stackStore.isBorder(current.value)) {
    top = left = bottom = right = 0
  }
  const d2 = palletD2.value
  const d1 = palletD1.value

  return [top, left, d1-bottom, d2-right]
}

const handleReset = (isChecked) => {
  const list = stackStore.list(current.value)
  if(selectedRect.value) {
    selectedRect.value.selected = false
    selectedRect.value = undefined
  }
  if(isMulti.value){
    list.forEach(item => {
      if(item.multiSelected){
        item.multiSelected = false
      }
    })
  }
  isMulti.value = isChecked
  // 取消放置
  changeDeg(-1)
}

const emits = defineEmits(['eventHandler'])
// 确认，退出编辑模式
function confirmCur() {
  const list = stackStore.list(current.value)
  for(let i=0; i<list.length; i++) {
    const box = list[i]
    if(box.option.cover) {
      ElMessage.error(t('message.overlapAttention'))
      return
    }
    if(box.option.out) {
      ElMessage.error(t('message.withoutAttention'))
      return
    }
  }
  if(selectedRect.value) {
    selectedRect.value.selected = false
    selectedRect.value = undefined
  }

  if(isMulti.value){
    list.forEach(item => {
      if(item.multiSelected){
        item.multiSelected = false
      }
    })
    // isMulti.value = false
    // 取消 步进调整间隙选中
    // emits('eventHandler', false)
  }
  render()

  // if (selectedRect.value) {
  //   if (isOverlapping(selectedRect.value)) {
  //     ElMessage.error("当前箱体位置发生重叠,请删除或调整到正确的位置")
  //     return
  //   } 
  //   if (!isInsideBoundary(selectedRect.value)) {
  //     ElMessage.error("当前箱体不在栈板有效区域内,请删除或调整到正确的位置")
  //     return
  //   }
    
  //   selectedRect.value.selected = false
  //   selectedRect.value = undefined
  //   render()
  // }
}

// 删除选中的箱子
function deleteCur() {
  instance.deleteBox(current.value,selectedRect.value)
  selectedRect.value = undefined
  render()
}

function filter(){
  instance.stackA.list = instance.stackA?.list.filter(item => isInsideBoundary(item))
  instance.stackB.list = instance.stackB?.list.filter(item => isInsideBoundary(item))
  render()
}

// 旋转选中的箱子
function rotateCur() {
  if(selectedRect.value) {
    let d = selectedRect.value.deg
    d = d + 90
    if (d === 360) d = 0
    selectedRect.value.option.deg = d

    const isOut = !isInsideBoundary(selectedRect.value)
    selectedRect.value.option.out  = isOut
    const isOver = isOverlapping(selectedRect.value)
    selectedRect.value.option.cover = isOver

    render()
  }
}

function clearBoard() {
  instance.clearBoard(current.value)
  selectedRect.value = undefined
  render()

}
function render(){
  instance.render(current.value)
}

function changeDeg(d) {
  if(deg.value === d){
    deg.value = -1    // 未选中
  } else {
    deg.value = d
  }
}

function updateBoard(d1,d2){
  instance.view.d1 = d1
  instance.view.d2 = d2

  palletD1.value = d1
  palletD2.value = d2
}

/**
 * 是否需要更换宽、高
 */
function isTransformWH(deg) {
  const direct = palletState.direct
  if(direct === 1 || direct === 2) {
    return deg === 90 || deg === 270
  }
  else if(direct === 3 || direct === 4) {
    return deg === 0 || deg === 180
  }
  return deg === 90 || deg === 270
}

function setStack(){
  instance.setStack({
        list: stackStore.list('a'),
        border: stackStore.border('a'),
        isBorder: stackStore.isBorder('a'),
      },
      {
        list: stackStore.list('b'),
        border: stackStore.border('b'),
        isBorder: stackStore.isBorder('b'),
      })
}

function init() {
  instance.direct = palletState.direct
}

defineExpose({
  render:render,
  clearBoard:clearBoard,
  updateBoard:updateBoard,
  filter:filter,
  setStack:setStack,
  init: init,
  cancelChecked,
  isOverlapping,
  isInsideBoundary,
  confirmCur,
  handleReset
})
</script>

<style scoped lang="scss">
.config-wrapper {
  height: 35px;
  line-height: 35px;
  width: 464px;
  display: flex;
  // justify-content: space-around;
  .list {
    padding-top: 10px;
    // flex:1;
    display: inline-block;
    text-align: left;
    line-height: 40px;
    // margin: 0 10px;

    .list-item {
      vertical-align: top;
      display: inline-block;
      width: 40px;
      height: 40px;
      margin-right: 10px;
      cursor: pointer;
      &:last-child {
        margin-right: 0;
      }
    }
    .dc-button {
      padding: 0 5px;
      & + & {
        margin-left: 5px;
      }
    }
    .list-btn {
      width: 60px;
      display: inline-flex;
      // vertical-align: text-bottom;
      margin-right: 10px;
      cursor: pointer;
      &:active {
        opacity: 0.6;
      }
      &:last-child {
        margin-right: 0;
      }
    }

    .active {
      border: 1px solid #c60023;
      border-radius: 5px;
      color: #67c23a;

      &::before {
        position: absolute;
        top: 0;
        bottom: 0;
        left: 0;
        right: 0;
        background-color: rgba(255, 0, 0, 0.1);
      }
    }
  }

  .button-wrapper {
    height: 30px;
    margin: 10px;
    display: inline-block;
    border-right: 1px dashed #999999;

    &:last-child {
      border-right: none;
    }
  }
}
</style>
