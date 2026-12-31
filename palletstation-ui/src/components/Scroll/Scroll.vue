<template>
  <div class="scroll" ref="scroll"
       v-bind="$attrs"
       :style="scrollStyle">
    <slot></slot>
  </div>
</template>

<script lang="ts" setup>
import {onMounted,ref,computed,defineProps} from 'vue'
interface Props {
  width?: number
  height?: number
  disableX?: boolean
}

const scroll = ref<HTMLElement>()

const prop = defineProps<Props>()
const scrollStyle = computed(() => {
  return {
    width: prop.width ? prop.width+'px': '100%',
    height: prop.height ? prop.height+'px': '100%',
  }
})
const y = ref(0)
const x = ref(0)

function mousedown(e:MouseEvent){
  if(!window.disableScroll) {
    y.value = e.clientY
    x.value = e.clientX
    scroll.value.addEventListener('mousemove',mousemove)
    scroll.value.addEventListener('mouseup',mouseup)
  }


}
let timeout

function mousemove(e:MouseEvent){
  if(!window.disableScroll) {
    const offset = e.clientY - y.value
    const offsetX = e.clientX - x.value
    x.value = e.clientX
    y.value = e.clientY
    scroll.value.scrollTop = scroll.value.scrollTop - offset
    if(!prop.disableX) {
      scroll.value.scrollLeft = scroll.value.scrollLeft - offsetX
    }
  } else {
    scroll.value.removeEventListener('mousemove',mousemove)
    scroll.value.removeEventListener('mouseup',mouseup)
  }
}

function mouseup(){
  scroll.value.removeEventListener('mousemove',mousemove)
  scroll.value.removeEventListener('mouseup',mouseup)
}
function mouseleave(){
  scroll.value.removeEventListener('mousemove',mousemove)
  scroll.value.removeEventListener('mouseup',mouseup)
}
onMounted(() => {
  scroll.value.addEventListener('mousedown',mousedown)
  scroll.value.addEventListener('mouseleave',mouseleave)
})
</script>

<style scoped lang="scss">
.scroll{
  overflow-y: auto;
  overflow-x: auto;
  
}
</style>
