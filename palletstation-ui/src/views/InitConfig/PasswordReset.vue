<!--
 * @Author: zhangying zhangying2.in@siasun.com
 * @Date: 2024-12-05 14:05:29
 * @LastEditors: zhangying zhangying2.in@siasun.com
 * @LastEditTime: 2024-12-27 09:37:59
 * @FilePath: /palletstation-ui/src/views/InitConfig/PasswordReset.vue
 * @Description: 密码重置
-->
<template>
  <div class="wrapper">
    <el-dialog 
      v-model="dialogVisible" 
      width="416px" 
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
  </div>
</template>

<script lang='ts' setup>
import { ElMessage, FormRules, FormInstance  } from "element-plus";
import { ref, computed, onMounted, defineProps, withDefaults, defineEmits, } from 'vue'
import { ResetPassword } from "@/comm/module/config";
import { useCommonHook } from '@/hooks/common'
import { PasswordRegexp } from '@/utils/reg'
import { i18n } from '@/locales';

const { t } = i18n.global

interface Prop {
  // 是否显示
  modelValue: boolean;

}
const props = withDefaults(defineProps<Prop>(), {
  modelValue: false

})
const emits = defineEmits(['update:modelValue','confirm'])

const { checkPassword } = useCommonHook()
const pswdFormRef = ref()
const passData = ref({
  password: '',
  newPassword: '',
  confirmPassword: ''
})

const dialogVisible = computed({
  get(){
    return props.modelValue
  },
  set(v) {
    emits('update:modelValue',v)
  }
})

// 密码校验
const validatePassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('password.checkPasswordNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('password.checkPasswordInvalid')))
  }
  callback()
}

// 新密码校验
const validateNewPassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('password.checkPasswordNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('password.checkPasswordInvalid')))
  }
  callback()
}

// 再次输入新密码校验
const validateConfirmPassword = (rule, value, callback) =>{
  if(value === '') {
    return callback(new Error(t('password.checkPasswordNull')))
  }
  
  if(!PasswordRegexp.test(value)) {
    return callback(new Error(t('password.checkPasswordInvalid')))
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

//取消密码重置
const cancelPassword = (form: FormInstance | undefined) => {
  emits('update:modelValue',false)
  if(!form) return
  form.resetFields()
}

//确认密码重置
const confirmPassword = (form: FormInstance | undefined) => {
  if(!form) return
  form.validate((valid) => {
    if(valid) {
      if(checkPassword(passData.value.password)) {
        ResetPassword(passData.value.newPassword).then(() => {
          emits('update:modelValue',false)
          ElMessage.success(t('password.modifyPasswordSuccess'))
        }).catch(() => {
          ElMessage.error(t('password.modifyPasswordFailed'))
        })
      } else {
        ElMessage.error(t('password.passwordFailed'))
      }
      form.resetFields()
    }
  })
}

    
</script>

<style lang="scss" scoped>
.wrapper {
  :deep(.el-dialog) {
    .el-dialog__header {
      padding: 20px 20px 10px !important;
      button {
        margin-right: 0px !important;
      }
    }
    .el-dialog__body {
      padding: 30px 20px !important;
    }
  }
}
</style>