<template>
<span class="dm-label">
  <div class="dm-label__content" ref="textRef" v-if="!textOverflow">
    <slot></slot>
  </div>
  <el-tooltip v-if="textOverflow" placement="top" effect="light" 
    :show-arrow="false" :content="tooltip" :show-after="500">
    <div class="dm-label__content" ref="textRef">
      <slot></slot>
    </div>
  </el-tooltip>
</span>
</template>

<script lang="ts" setup>
import { ElTooltip,defineProps } from 'element-plus';
import { ref, onMounted } from 'vue';
interface Props {
  tooltip: string;
}
const props = defineProps<Props>()

const textRef = ref<HTMLElement>()

const textOverflow = ref(false)

const checkOverflow = () => {
  const node = textRef.value
  const clientWidth = node.clientWidth
  const scrollWidth = node.scrollWidth
  if(clientWidth < scrollWidth) return true
  return false
}

onMounted(() => {
  textOverflow.value = checkOverflow()
})

</script>

<style lang="scss">
.dm-label {
  display: inline-block;
  // text-align: left;
  .dm-label__content {
    display: inline-block;
    vertical-align: middle;
    width: 100%;
    white-space: nowrap;
    -ms-text-overflow: ellipsis;
    text-overflow: ellipsis;
    overflow: hidden;
  }
}
</style>
