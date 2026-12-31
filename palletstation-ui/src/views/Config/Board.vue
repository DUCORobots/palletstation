<template>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.leftConfig') }}
    </div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.palletEnable') }}</div>
        <dm-switch v-model="leftEnable" @change="leftChange"></dm-switch>
      </div>
    </div>
  </div>
  <div class="config-item">
    <div class="title">
      {{ $t('pallet.rightConfig') }}
    </div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.palletEnable') }}</div>
        <dm-switch v-model="rightEnable" @change="rightChange"></dm-switch>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { computed } from 'vue'
import { useStatusStore } from "@/store/status";
import DmSwitch from '@/components/DSwitch.vue'
import { SetStackEnable } from "@/comm/module/config";

const store = useStatusStore()
const state = store.$state

const leftEnable = computed({
  get() {
    return state.left_enable
  },
  set(val) {
    leftChange(val)
  }
})

const rightEnable = computed({
  get() {
    return state.right_enable
  },
  set(val) {
    rightChange(val)
  }
})

function leftChange(v){
  SetStackEnable(v,1)
}
function rightChange(v) {
  SetStackEnable(v,2)
}

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;

  .title {
    flex: 0 0 120px;
    line-height: 45px;
    width: 120px;
    font-size: 15px;
    font-weight: 700;
    text-align: left;
    color: #333333;
  }

  .content {
    flex: 1;
    flex-wrap: wrap;
    min-height: 45px;
    line-height: 45px;
    text-align: left;

    .content-item {
      margin-bottom: 5px;
    }

    .desc {
      display: inline-block;
      font-size: 14px;
      min-width: 150px;
      margin-right: 10px;
    }

    .btn {
      width: 115px;
      height: 40px;
      background: #ffffff;
      color: $text-color;
      border: 1px solid #d3d3d3;
      border-radius: 8px;
    }
  }
}
</style>
