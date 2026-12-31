<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-11-26 15:00:35
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-18 10:08:11
 * @FilePath: /palletstation-ui/src/views/Config/Simple/Instruction.vue
 * @Description: 操作说明
-->
<template>
  <div class="instruction">
    <p>{{ t('instruction.instructionTitle') }}</p>
    <div class="step">
      <el-steps direction="vertical">
        <el-step :title="t('instruction.stepTitle1')" :description="t('instruction.stepDetail1')" status="process"/>
        <el-step :title="t('instruction.stepTitle2')" :description="t('instruction.stepDetail2')" status="process" />
        <el-step :title="t('instruction.stepTitle3')" :description="t('instruction.stepDetail3')" status="process"/>
        <el-step :title="t('instruction.stepTitle4')" :description="t('instruction.stepDetail4')" status="process"/>
      </el-steps>
    </div>
    <div class="scan">
      <div> {{ t('instruction.scanTitle') }}</div>
      <canvas ref="canvasRef"></canvas>
    </div>
  </div>
</template>

<script lang='ts' setup>
import { i18n } from '@/locales';
import { ref, computed, onMounted } from 'vue'
import QRCode from 'qrcode';
const { t } = i18n.global

const canvasRef = ref(null);

onMounted(() => {
  // 说明书
  setTimeout(() => {
    QRCode.toCanvas(canvasRef.value, 'http://docs.ducorobots.cn/zh/application/palletstation/latest/index.html', {
      height: 110,
      width: 110
    }, function (error) {
      if (error) console.error(error);
    });
  })
});

</script>

<style lang="scss" scoped>
.instruction{
  p {
    margin-top: 0;
  }
  .step{
    height: 420px;
    padding-left: 20px;
    :deep(.el-step:last-of-type .el-step__main){
      padding-right: 10%
    }
  }
  .scan{
    display: flex;
    flex-direction: column;
    align-items: flex-end;
    padding: 15px 40px 0px 40px;
    font-size: 12px;
  }
}
</style>