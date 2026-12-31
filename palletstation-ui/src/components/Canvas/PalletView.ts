import {Box} from "@/components/Canvas/Box";

enum Color {
    BOX = '#F0C17C',
    BORDER = '#020b2c',
    DANGER = '#c60023',
    SELECTED = 'rgba(194,169,133,1)',
    MULTI_SELECTED = 'yellowgreen'
}

declare interface View {
    d1: number
    d2: number
}

declare interface Stack {
    list: Box[]
    isBorder: boolean
    border: number[]
}

export class PalletView {
    view: View
    canvas: HTMLCanvasElement
    stackA: Stack
    stackB: Stack
    x: number
    y: number
    scale: number
    current: string
    cWidth: number
    cHeight: number
    shadowBox?: Box
    isShadowOverLapping?: boolean
    // 正面朝向
    direct?: number

    constructor(view: View, canvas: HTMLCanvasElement) {
        this.view = view
        this.canvas = canvas
        this.cWidth = canvas.width
        this.cHeight = canvas.height
        this.scale = 1
        this.x = 0
        this.y = 0
        this.stackA = {list: [], isBorder: true, border: [0, 0, 0, 0]}
        this.stackB = {list: [], isBorder: true, border: [0, 0, 0, 0]}
        this.current = 'a'
        this.init()
    }

    init = () => {
        const s1 = this.view.d1 / this.cWidth
        const s2 = this.view.d2 / this.cHeight
        this.scale = Math.max(s1, s2)
    }
    setShadowBox = (box: Box, isShadowOverLapping: boolean) => {
        this.shadowBox = box
        this.isShadowOverLapping = isShadowOverLapping
    }
    setStackBorder = (borderA:number[],borderB:number[]) => {
        this.stackA.border = borderA
        this.stackB.border = borderB
    }
    setStack = (a: Stack, b: Stack, current = 'a') => {
        this.current = current
        this.stackA = a
        this.stackB = b
        this.render()
    }
    push = (current: string, box: Box) => {
        if (current === 'a') {
            this.stackA.list.push(box)
        } else {
            this.stackB.list.push(box)
        }
    }
    splice = (current: string, idx: number, box: Box) => {
        const stack = current === 'a' ? this.stackA : this.stackB
        stack.list.splice(idx, 1, box)
    }
    deleteBox = (current: string, box: Box) => {
        const stack = current === 'a' ? this.stackA : this.stackB
        const index = stack.list.findIndex(item => item.uuid === box.uuid)
        stack.list.splice(index, 1)

    }
    // 清空栈板
    clearBoard = (current: string) => {
        const stack = current === 'a' ? this.stackA : this.stackB
        stack.list.splice(0, stack.list.length)
    }
    clear = () => {
        const ctx = this.canvas.getContext('2d') as CanvasRenderingContext2D
        ctx.clearRect(0, 0, this.canvas.width, this.canvas.height)
    }
    setCurrent = (current: string) => {
        this.current = current
        // this.render()
    }

    // 渲染栈板箱子显示
    render = (current='a') => {
        this.setCurrent(current)
        const ctx = this.canvas.getContext('2d') as CanvasRenderingContext2D
        ctx.clearRect(0, 0, this.canvas.width, this.canvas.height)
        let top:Stack, bottom : Stack
        if (current === 'a') {
            top = this.stackA
            bottom = this.stackB

        } else {
            top = this.stackB
            bottom = this.stackA
        }
        const [t, l, b, r] = top.border  // top , left , bottom, right border reference
        
        // 有效区域 width，height
        let width = this.view.d2
        let height = this.view.d1
        height = height - t
        height = height - b
        width = width - r
        width = width - l

        // canvas 对应的width，height
        let cWidth  = this.view.d2
        let cHeight = this.view.d1
        if(l < 0) cWidth = cWidth -l
        if(r < 0) cWidth = cWidth - r
        if(t < 0) cHeight = cHeight - t
        if(b < 0) cHeight = cHeight - b

        this.scale = Math.max(cWidth / this.canvas.width, cHeight / this.canvas.height)

        // 画栈板边缘
        if (top.isBorder) {

            ctx.save()
            ctx.strokeStyle = Color.BORDER
            ctx.strokeRect(l < 0 ? -l / this.scale : 0,
                t < 0 ? -t / this.scale : 0,
                (this.view.d2) / this.scale,
                this.view.d1 / this.scale
            )
            ctx.setLineDash([10])
            ctx.strokeRect(l < 0 ? 0 : l / this.scale,
                t < 0 ? 0 : t / this.scale,
                (width - 1) / this.scale, height / this.scale
            )
            ctx.restore()
        } else {
            ctx.save()
            ctx.strokeStyle = Color.BORDER
            
            ctx.strokeRect(l < 0 ? -l / this.scale : 0,
                t < 0 ? -t / this.scale : 0,
                (this.view.d2) / this.scale,
                this.view.d1 / this.scale
            )
            ctx.restore()
        }

        bottom.list?.forEach(box => {
            // 虚化显示箱子
            ctx.save()
            ctx.beginPath()
            ctx.fillStyle = Color.BOX
            ctx.strokeStyle = Color.BORDER
            ctx.globalAlpha = 0.5
            let {width: boxWidth, height: boxHeight, xc, yc, deg} = box.option
            if (this.isTransformWH(deg)) {
                [boxWidth, boxHeight] = [boxHeight, boxWidth]
            }
            let x1 = xc - boxWidth / 2
            let y1 = yc - boxHeight / 2
            if (l < 0) {
                x1 = x1 - l
            }
            if (t < 0) {
                y1 = y1 - t
            }
            x1 = x1 / this.scale
            y1 = y1 / this.scale
            ctx.fillRect(x1, y1, boxWidth / this.scale, boxHeight / this.scale)
            ctx.strokeRect(x1, y1, boxWidth / this.scale, boxHeight / this.scale)
            ctx.closePath()
            this.drawDirect(box,bottom.border)
            ctx.restore()
        })

        ctx.globalAlpha = 1
        top.list?.forEach(box => {
            ctx.save()
            ctx.beginPath()
            let {width: boxWidth, height: boxHeight, xc, yc, deg, out, cover,} = box.option
            if (this.isTransformWH(deg)) {
                [boxWidth, boxHeight] = [boxHeight, boxWidth]
            }
            ctx.fillStyle = Color.BOX
            
            if (box.selected) { // 选择
                ctx.fillStyle = Color.SELECTED
            }
            if (box.multiSelected) { // 多选
                ctx.fillStyle = Color.MULTI_SELECTED
                // ctx.strokeStyle = Color.MULTI_SELECTED
            }
            if (cover) { // 覆盖
                ctx.fillStyle = Color.DANGER
            }
            if (out) { // 超出区域
                ctx.fillStyle = Color.DANGER
            }

            let x1 = xc - boxWidth / 2
            let y1 = yc - boxHeight / 2
            if (l < 0) {
                x1 = x1 - l
            }
            if (t < 0) {
                y1 = y1 - t
            }
            x1 = x1 / this.scale
            y1 = y1 / this.scale
            ctx.rect(x1, y1, boxWidth / this.scale, boxHeight / this.scale)
            
            ctx.fill()
            ctx.stroke()

            this.drawDirect(box,top.border)
            ctx.restore()
        })
        if (this.shadowBox) {
            ctx.save()
            ctx.beginPath()
            let {width: boxWidth, height: boxHeight, xc, yc, deg, out, cover,} = this.shadowBox.option
            if (this.isTransformWH(deg)) {
                [boxWidth, boxHeight] = [boxHeight, boxWidth]
            }
            if (this.isShadowOverLapping) {
                ctx.fillStyle = 'rgba(255,0,0,.5)'
            } else {
                ctx.fillStyle = 'rgba(0,0,0,.5)'
            }
            let x1 = xc - boxWidth / 2
            let y1 = yc - boxHeight / 2
            if (l < 0) {
                x1 = x1 - l
            }
            if (t < 0) {
                y1 = y1 - t
            }
            x1 = x1 / this.scale
            y1 = y1 / this.scale
            ctx.rect(x1, y1, boxWidth / this.scale, boxHeight / this.scale)
            ctx.fill()
            ctx.stroke()
            ctx.restore()
        }

    }

    // 画箱子正向
    drawDirect = (rect: Box,border:number[], color = 'rgba(0,0,0,0.9)') => {
        const ctx = this.canvas.getContext('2d') as CanvasRenderingContext2D
        const deg = rect.option.deg
        const [t,l,b,r] = border
        ctx.save()
        ctx.beginPath()
        let width = rect.option.width / this.scale
        let height = rect.option.height / this.scale
        const min = Math.min(width, height)
        const offsetH = min / 4
        if (this.isTransformWH(deg)) {
            [width, height] = [height, width]
        }
        let x = rect.option.xc / this.scale - width / 2
        let y = rect.option.yc / this.scale - height / 2
        if(l<0) {
            x = x-l/this.scale
        }
        if(t<0) {
            y = y-t/this.scale
        }
        // const offsetW = width / 3
        if (deg === 0) {
            ctx.moveTo(x + width / 2, y + 3)
            ctx.arcTo(x + width / 2 - 1, y + 3 + 1, x + width / 2 - 5, y + 3 + 2, 0.3)
            ctx.moveTo(x + width / 2, y + 3)
            ctx.arcTo(x + width / 2 + 1, y + 3 + 1, x + width / 2 + 5, y + 3 + 2, 0.3)
            ctx.lineTo(x + width / 2 + offsetH, y + offsetH)
            ctx.lineTo(x + width / 2 - offsetH, y + offsetH)
        }
        if (deg === 180) {
            ctx.moveTo(x + width / 2, y + height - 3)
            ctx.lineTo(x + width / 2 - offsetH, y + height - offsetH)
            ctx.lineTo(x + width / 2 + offsetH, y + height - offsetH)
        }
        if (deg === 270) {
            ctx.moveTo(x + 3, y + height / 2)
            ctx.lineTo(x + offsetH, y + height / 2 + offsetH)
            ctx.lineTo(x + offsetH, y + height / 2 - offsetH)
        }
        if (deg === 90) {
            ctx.moveTo(x + width -3, y + height / 2)
            ctx.lineTo(x + width - offsetH, y + height/ 2 + offsetH)
            ctx.lineTo(x + width - offsetH, y + height / 2 - offsetH)
        }
        ctx.fillStyle = color || '#020b2c'
        ctx.closePath()
        ctx.fill()
        ctx.stroke()
        ctx.restore()

    }

    // 是否需要长、宽对调
    isTransformWH(deg) {
        if (this.direct === 1 || this.direct === 2) {
            return deg === 90 || deg === 270
        }
        else if (this.direct === 3 || this.direct === 4) {
            return deg === 0 || deg === 180
        }
        return deg === 90 || deg === 270
    }
}
