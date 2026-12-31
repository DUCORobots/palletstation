<template>
  <div class="duplicate-dialog">
    <div class="dialog-title">
      {{t('common.hint')}}
    </div>
    <div class="dialog-body">
      <div class="hint">{{ hintStr }}</div>
      <div class="item">
        <div>{{ t('fileExplorer.newName') }}</div>
        <el-input v-model="newName" @focus="focus" @change="nameChanged">
          <template #append v-if="!isEmptyString(suffix)">{{ suffix }}</template>
        </el-input>
      </div>
      <div class="error">
        {{hint}}
      </div>
    </div>
    <div class="dialog-foot">
      <dm-button size="small" @click="cancel">{{t('action.cancel')}}</dm-button>
      <dm-button size="small" v-show="props.showOverwriteButton" @click="overwrite">{{t('action.overwrite')}}</dm-button>
      <dm-button size="small" type="primary" @click="rename">{{ renameText }}</dm-button>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { ref,computed, withDefaults,defineProps } from 'vue';
import { ElInput } from 'element-plus';
import DmButton from '../button';
import { i18n } from '@/locales';
import { isEmptyString, getFileSuffix } from '@/utils';
import { FileNameRegexp, ResourceNameRegexp } from '@/utils/reg';
import {DUCOKeyboard} from 'duco-plus'
const { t } = i18n.global

interface Props {
  name: string;
  list?: string[];
  cancel: ()=>void;
  replace?: ()=>void;
  rename: (name: string)=>void;
  callback: any;
  hintStr?: string;
  showOverwriteButton?: boolean;
  showRenameButton?: boolean;
  overwriteButtonText?: string;
  renameButtonText?: string;
  cancelButtonText?: string;
}

const props = withDefaults(defineProps<Props>(), {
  showOverwriteButton: true
})

const newName = ref('')
const hint = ref('')
const suffix = ref('')

const hintStr = computed(() => isEmptyString(props.hintStr)? '存在同名文件，请选择处理方式' : props.hintStr)
const renameText = computed(() => isEmptyString(props.renameButtonText)? t('action.rename') : props.renameButtonText)

suffix.value = getFileSuffix(props.name)

function focus(e) {
  DUCOKeyboard({
    data:e.target.value,
    inputValidator: checkName,
    inputHint: t('project.inputNewProjectName')
  }).then(data => {
    e.target.value = data.data
    e.target.dispatchEvent(new Event('input'))
  })
}
const cancel = () => {
  props.callback('cancel')
}
const overwrite = () => {
  props.replace()
  props.callback('confirm')
}
const rename = () => {
  const res = checkName(newName.value)
  if(typeof res === 'string') {
    hint.value = res
  }
  else if(typeof res === 'boolean' && res) {
    props.rename(`${newName.value}`)
    props.callback('confirm')
    hint.value = ''
  }
}

const nameChanged = () => {
  const res = checkName(newName.value)
  if(typeof res === 'string') {
    hint.value = res
  } else {
    hint.value = ''
  }
}

const checkName = (value: string) => {
  if(isEmptyString(value)) return t('fileExplorer.inputNewNameHint')
  if(!FileNameRegexp.test(value)) return t('fileExplorer.checkNameInvalid')
  if(props.list && props.list.includes(`${value}`)) return t('fileExplorer.checkNameExisted')
  return true
}
</script>

<style lang="scss" scoped>
.duplicate-dialog {
  width: 400px;
  height: 220px;
  box-sizing: border-box;
  background: #fff;
  margin: auto;
  padding: 20px;
  color: #0c0b22;
  text-align: center;
  .dialog-title {
    height: 40px;
    font-size: 18px;
  }
  .dialog-body {
    font-size: 14px;
    height: 90px;
    padding: 10px 40px;
    .item {
      display: flex;
      align-items: center;
      justify-content: space-between;
      margin-top: 10px;
      .el-input {
        width: 200px;
      }
    }
    .hint {
      text-align: left;
    }
    .error {
      margin-top: 5px;
      text-align: right;
      font-size: 12px;
      color: red;
    }
  }
  .dialog-foot {
    display: flex;
    justify-content: center;
  }
}
</style>
