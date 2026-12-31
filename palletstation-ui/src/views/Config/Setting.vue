<template>
  <div class="config-item">
    <div class="title">{{ $t('pallet.stationConfig') }}</div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.currentConfig') }}</div>
        <div>{{ projectName }}</div>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.resetSystemConfig') }}</div>
        <dc-button type="danger" class="btn" @click="reset">{{$t('action.reset')}}</dc-button>
      </div>
      <!-- <div class="content-item">
        <div class="desc">{{ $t('pallet.importConfig') }}</div>
        <dc-button type="primary" class="btn" @click="importFile">{{$t('action.import')}}</dc-button>
      </div>
      <div class="content-item">
        <div class="desc">{{ $t('pallet.exportConfig') }}</div>
        <dc-button type="primary" class="btn" @click="exportFile">{{$t('action.export')}}</dc-button>
      </div> -->
    </div>
  </div>
  <div class="config-item">
    <div class="title">{{ $t('pallet.systemPassword') }}</div>
    <div class="content">
      <div class="content-item">
        <div class="desc">{{ $t('pallet.resetPassword') }}</div>
        <dc-button type="danger" class="btn" @click="resetPass">{{$t('action.reset')}}</dc-button>
      </div>
    </div>
  </div>
  <el-dialog v-model="passDialogVisible" width="416px" 
    :title="$t('password.modifyPassword')"
    :close-on-click-modal="false"
    :destroy-on-close="true">
    <div>
      <el-form ref="pswdFormRef"
        :model="passData"
        :rules="rules"
        label-width="100px"
        label-position="left"
        require-asterisk-position="right">
        <el-form-item :label="$t('password.oldPassword')" prop="password">
          <board-input v-model="passData.password" type="password" :inputHint="$t('password.inputOldPasswordHint')" autocomplete="off"/>
        </el-form-item>
        <el-form-item :label="$t('password.newPassword')" prop="newPassword">
          <board-input v-model="passData.newPassword" type="password" :inputHint="$t('password.inputNewPasswordHint')" autocomplete="off"/>
        </el-form-item>
        <el-form-item :label="$t('password.confirmPassword')" prop="confirmPassword">
          <board-input v-model="passData.confirmPassword" type="password" :inputHint="$t('password.inputConfirmPasswordHint')" autocomplete="off"/>
        </el-form-item>
      </el-form>
      <div class="foot">
        <dc-button @click="cancelPassword(pswdFormRef)">{{$t('action.cancel')}}</dc-button>
        <dc-button type="primary" @click="confirmPassword(pswdFormRef)">{{$t('action.confirm')}}</dc-button>
      </div>
    </div>
  </el-dialog>
</template>

<script lang="ts" setup>
import { ref, computed } from 'vue'
import { ElMessage, ElMessageBox, FormRules, FormInstance } from "element-plus";
import { ExportStationConfig, ImportStationConfig, ResetPassword, ResetSystemConfig } from "@/comm/module/config";
import { DUCOKeyboard } from 'duco-plus'
import { useStatusStore } from "@/store/status";
import { createFileExplorer } from '@/components/file-explorer/createFileExplorer'
import { usePalletStore } from "@/store/palletStore";
import { useStackStore } from "@/store/stackStore";
import { useStationStore } from '@/store/station';
import { PasswordRegexp } from '@/utils/reg'
import { useI18n } from 'vue-i18n'
import { useCommonHook } from '@/hooks/common'
import { isEmptyString } from '@/utils';

const { t } = useI18n()

const palletStore = usePalletStore()
const stackStore = useStackStore()
const statusStore = useStatusStore()
const stationStore = useStationStore()

const { checkPassword } = useCommonHook()

const pswdFormRef = ref()
const passDialogVisible = ref(false)
const passData = ref({
  password: '',
  newPassword: '',
  confirmPassword: ''
})

const projectName = computed(() => isEmptyString(stationStore.project)? t('common.default'): stationStore.project)

// 密码校验
const validatePassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('message.checkNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('message.checkInvalid')))
  }
  callback()
}

// 新密码校验
const validateNewPassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('message.checkNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('message.checkInvalid')))
  }
  callback()
}

// 再次输入新密码校验
const validateConfirmPassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('message.checkNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('message.checkInvalid')))
  }

  if(value !== passData.value.newPassword) {
    return callback(new Error(t('password.passwordNotMatch')))
  }
  callback()
}

const rules: FormRules = {
  password: [{ required: true, validator: validatePassword, trigger: 'change' }],
  newPassword: [{ required: true, validator: validateNewPassword, trigger: 'change' }],
  confirmPassword: [{ required: true, validator: validateConfirmPassword, trigger: 'change' }],
}

const cancelPassword = (form: FormInstance | undefined) => {
  passDialogVisible.value = false
  if(!form) return
  form.resetFields()
}

const confirmPassword = (form: FormInstance | undefined) => {
  if(!form) return
  form.validate((valid) => {
    if(valid) {
      if(checkPassword(passData.value.password)) {
        ResetPassword(passData.value.newPassword).then(() => {
          passDialogVisible.value = false
          ElMessage.success(t('password.modifyPasswordSuccess'))
        }).catch(() => {
          ElMessage.error(t('password.modifyPasswordFailed'))
        })
      } else {
        ElMessage.error(t('password.passwordFailed'))
      }
    }
  })
}

//清空当前配置
function reset(){
  ElMessageBox.confirm(t('message.resetHint'), t('common.warn')).then(() => {
    DUCOKeyboard({
      data: '',
      inputHint: t('password.inputPasswordHint')
    }).then(res => {
      if(checkPassword(res.data)) {
        ResetSystemConfig().then(() => {
          palletStore.reset()
          stackStore.reset()
          ElMessage.success(t('message.resetSuccess'))
        }).catch(() => {
          ElMessage.error(t('message.resetFailed'))
        })
      } else {
        ElMessage.error(t('password.passwordError'))
      }
    })
  })
}

// 重置密码
function resetPass(){
  passDialogVisible.value = true
}

// 导出配置
function exportFile(){
  createFileExplorer({
    root:'',
    mode:1,
    rwMode:'w',
    confirmButtonText: t('action.save'),
    accept:'psproject', //后缀
    useSystem: false,
    useExternal: true
  }).then(res => {
    if(res.fullPath.endsWith('.psproject')) {
      ExportStationConfig(res.fullPath).then(() => {
        ElMessage.success(t('message.exportConfigSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.exportConfigFailed'))
      })
    } else {
      // 若无后缀名，加入后缀名
      ExportStationConfig(res.fullPath+'.psproject').then(() => {
        ElMessage.success(t('message.exportConfigSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.exportConfigFailed'))
      })
    }
  })
}

// 导入配置
function importFile(){
  createFileExplorer({
    root:'',
    mode:1,
    accept:'psproject',
    confirmButtonText: t('action.open'),
    useSystem: false,
    useExternal: true
  }).then(res => {
    ImportStationConfig(res.fullPath).then(() => {
      ElMessage.success(t('message.importConfigSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.importConfigFailed'))
    })
  })
}

</script>

<style scoped lang="scss">
.config-item {
  padding: 0 20px;
  display: flex;

  .title {
    flex: 0 0 140px;
    line-height: 45px;
    width: 150px;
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
      display: flex;
      align-items: center;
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
      // height: 40px;
      // background: #ffffff;
      // color: $text-color;
      // font-weight: 100;
      // border: 1px solid #d3d3d3;
      // border-radius: 8px;
      // &.danger{
      //   border: 1px solid $color-danger;
      //   color: $color-danger;
      // }
      // &.main{
      //   border: 1px solid $main-color;
      //   color: $main-color;
      // }
    }
  }
}
</style>
