<template>
  <div class="config-item">
    <div class="title">{{ $t('pallet.safetySensor') }}</div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.sensorType') }}</div>
        <span>{{ $t('pallet.sensorLidar') }}</span>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { ref, onMounted } from 'vue'
import { GetSafeConfig } from "@/comm/module/config";

const safe = ref('1.0.0')

const types = [
  { label: '不使用', value: '' },
  { label: '激光雷达', value: 'Siasun_Safe' }
]

onMounted(() => {
  GetSafeConfig().then(res => {
    safe.value = res.property_out.value.safeType.value
  })
})

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;

  .title {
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
