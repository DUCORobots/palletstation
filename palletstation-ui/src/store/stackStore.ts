import {defineStore} from "pinia";
import {Box} from "@/components/Canvas/Box";

interface Stack {
    // 垛型A
    stackA: {
        list: Box[],
        // 是否有边距
        isBorder: boolean
        border: number[]
    },
    // 垛型B
    stackB: {
        list: Box[],
        // 是否有边距
        isBorder: boolean
        border: number[]
    }
}

export const useStackStore = defineStore("stack", {
    state: (): Stack => ({
        stackA: {
            list: [],
            isBorder: true,
            border: [0, 0, 0, 0] // 上左下右
        },
        stackB: {
            list: [],
            isBorder: true,
            border: [0, 0, 0, 0]
        }
    }),
    getters: {
        border: (state) => {
            return (current: string) => {
                if (current === 'b') {
                    return state.stackB.border
                } else {
                    return state.stackA.border
                }
            }
        },
        list: (state) => {
            return (current: string) => {
                if (current === 'b') {
                    return state.stackB.list
                } else {
                    return state.stackA.list
                }
            }
        },
        isBorder: (state) => {
            return (current: string) => {
                if (current === 'b') {
                    return state.stackB.isBorder
                } else {
                    return state.stackA.isBorder
                }
            }
        }
    },
    actions: {
        reset(){
            this.$state = {
                stackA: {
                    list: [],
                    isBorder: true,
                    border: [0, 0, 0, 0] // 上左下右
                },
                stackB: {
                    list: [],
                    isBorder: true,
                    border: [0, 0, 0, 0]
                }
            }
        },
        setStack(stackA: { list: Box[]; isBorder: boolean; border: number[]; },
                 stackB: { list: Box[]; isBorder: boolean; border: number[]; }) {
            this.$state.stackA = stackA
            this.$state.stackB = stackB
        },
        borderChange(current: string, border: number[]) {
            if (current === 'b') {
                this.stackB.border = border
            } else {
                this.stackA.border = border
            }
        },
        setBorder(borderA:number[],borderB:number[]){
            this.stackA.border = borderA
            this.stackB.border = borderB
        },
        setList(listA:Box[],listB:Box[]){
          this.stackA.list = listA
          this.stackB.list = listB
        },
        push(current: string, box: Box) {
            if (current === 'b') {
                this.stackB.list.push(box)
            } else {
                this.stackA.list.push(box)
            }
        },
        deleteBox(current: string, box: Box) {
            if (current === 'b') {
                const idx = this.stackB.list.findIndex(item => {
                    return item.uuid === box.uuid
                })
                this.stackB.list.splice(idx, 1)
            } else {
                const idx = this.stackA.list.findIndex(item => {
                    return item.uuid === box.uuid
                })
                this.stackA.list.splice(idx, 1)
            }
        },
        clearBox(current: string) {
            if (current === 'b') {
                this.stackB.list = []
            } else {
                this.stackA.list = []
            }
        }
    }
})
