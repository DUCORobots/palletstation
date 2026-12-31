declare interface Options {
    xc: number // mm
    yc: number // mm
    boundingBox?: number[] // xmin,ymin,xmax,ymax
    width: number
    height: number
    depth?:number
    deg: number // deg
    out?: boolean
    cover?: boolean
    color?: string
    isShadow?: boolean
    direct?: number
}

import {v4} from 'uuid'

export class Box {
    uuid: string
    option: Options
    selected: boolean
    multiSelected: boolean

    constructor(opt: Options) {
        this.uuid = v4()
        this.option = opt
        this.selected = false
        this.multiSelected = false
    }

    get width() {
        return this.option.width
    }

    get height() {
        return this.option.height
    }

    get deg() {
        return this.option.deg
    }

    computeBoundingBox = () => {
        const {xc, yc, deg} = this.option
        let {width, height, direct} = this.option

        if(!direct || direct === 1 || direct === 2) {
            if (deg === 90 || deg === 270) {
                [width, height] = [height, width]
            }
        } 
        else if(direct === 3 || direct === 4) {
            if (deg === 0 || deg === 180) {
                [width, height] = [height, width]
            }
        }

        this.option.boundingBox = [xc - width / 2, yc - height / 2, xc + width / 2, yc + height / 2]
    }

    copy = () => {
        const box = new Box({
            ...this.option
        })
        box.selected = this.selected
        box.uuid = this.uuid
        return box
    }

    rotate = () => {
        this.option.deg = this.option.deg + 90
        if (this.option.deg === 360) {
            this.option.deg = 0
        }
    }

    move = (pose: { x: number, y: number }) => {
        this.option.xc = pose.x
        this.option.yc = pose.y
    }


}
