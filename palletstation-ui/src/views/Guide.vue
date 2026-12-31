<template>
<div class="app-container">
  <div class="guide">
    <!-- 横向步骤条 -->
    <el-steps align-center style="max-width:">
      <el-step :title="t('instruction.isFormulaRight')" class="step1" status="process"></el-step>
      <el-step :title="t('instruction.confirmSpeedPercent')" status="process"></el-step>
      <el-step :title="t('instruction.bootProcess')" status="process"></el-step>
    </el-steps>

    <!-- 竖向步骤条 -->
    <el-steps direction="vertical" class="vertical-steps">
      <el-step title=""></el-step>
      <el-step :title="t('instruction.isFormulaError')" status="process"></el-step>
      <el-step :title="t('instruction.startSetting')" status="process"></el-step>
      <el-step :title="t('instruction.createFormula')" status="process"></el-step>
      <el-step :title="t('instruction.chooseFormula')" status="process"></el-step>
    </el-steps>
  </div>
  <div class="right">
    <large-button type="primary" @click="$router.back(-1)">{{ $t('action.back') }}</large-button>
  </div>
</div>
</template>
<script lang="ts" setup>
import { i18n } from '@/locales';
const { t } = i18n.global

</script>
<style lang="scss" scoped>
.app-container{
  width: 100%;
  height: 100vh;
  .guide {
    padding: 50px;
    height: 500px;
    :deep(.step1 .el-step__title){
      margin-top: -32px;
      width: 320px;
    }
    :deep(.step1 .el-step__icon){
      display: none;
    }
    .vertical-steps {
      height: 500px;
      position: absolute;
      top: 6%;
      left: 18%;
    }
  }
}
</style>