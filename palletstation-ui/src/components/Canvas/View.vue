<template>
  <canvas :id="id" ref="canvasEle"></canvas>
</template>

<script lang="ts" setup>
import {defineProps,onMounted,ref,watch} from 'vue'
import {Box} from "./Box";
import {v4} from "uuid";
import {PalletView} from "@/components/Canvas/PalletView";
import {usePalletStore} from "@/store/palletStore";
import {useStackStore} from "@/store/stackStore";

interface Props {
  width: number
  height: number
  current?:string
  box:Box[]
  d1?: number;
  d2?: number;
  activePallet?: string;
}
const id = ref(v4())
let instance: PalletView
const props = defineProps<Props>()
const canvasEle = ref<HTMLCanvasElement>()
const palletStore = usePalletStore()
const palletState = props.activePallet === 'right' ? palletStore.right : palletStore.left
const stackStore = useStackStore()

onMounted(() => {
  const canvas = canvasEle.value as HTMLCanvasElement
  canvas.style.width = props.width + 'px'
  canvas.style.height = props.height + 'px'
  canvas.width = props.width
  canvas.height = props.height
  const tempd1 = props.d1? props.d1 : palletState.d1
  const tempd2 = props.d2? props.d2 : palletState.d2
  instance = new PalletView({d1: tempd1, d2: tempd2}, canvas)
  instance.direct = palletState.direct
  instance.setStack(
    {
      list: props.box,
      border: stackStore.border(props.current),
      isBorder:true
    },
    {
      list: props.box,
      border: stackStore.border('b'),
      isBorder:true

  })
})

watch(() => props.box,(b) => {
  instance.setStack(
      {
        list: b,
        border: [0,0,0,0,0,0],
        isBorder:true
      },
      {
        list: props.box,
        border: stackStore.border('b'),
        isBorder:true

      })
},{deep:true})
</script>

<style scoped>

</style>
