<template>
<div class="explorer">
  <div class="nav">
    <div class="nav-group" v-if="useSystem">
      <div class="nav-group-tag" :class="{'active': activeDevice.type === 0 }" @click="selectDevice(0)">
        <svg-icon name="system-storage"/>
        {{t('fileExplorer.systemStorage')}}
      </div>
    </div>
    <div class="nav-group" v-if="useExternal">
      <div class="nav-group-tag">
        <svg-icon name="external-storage"/>
        {{t('fileExplorer.externalStorage')}}
      </div>
      <div class="nav-item" v-for="(o, index) in deviceList" 
        :class="{'active': activeDevice.type === 1 && activeDevice.index === index }"
        :key="index" @click="selectDevice(1, index)">
        {{o}}
      </div>
    </div>
  </div>
  <div class="main">
    <div class="main-header">
      <div class="route">
        <div class="item" v-for="(o, index) in pathRouter" :key="index" @click="clickRouter(index)">{{o}} / </div>
      </div>
<!--      <dm-icon-button  name="add" size="20" @click="callAddMenu"/>-->
    </div>
    <div class="content">
      <div class="content-header">
        <div class="name">{{t('fileExplorer.name')}}</div>
        <div class="type">{{t('fileExplorer.type')}}</div>
        <div class="mtime">{{t('fileExplorer.mtime')}}</div>
        <div class="size">{{t('fileExplorer.size')}}</div>
      </div>
      <div class="content-body">
        <scroll>
          <div class="content-item" :class="{'active': activeItem === index }"
               v-for="(o, index) in fileList" :key="index"
               @click="clickFileItem(index)"
               @dblclick="dblclickFileItem(index)"
               @contextmenu="callItemContextMenu($event, index)">

            <div class="name">
              <svg-icon :name="getIconName(o.type, o.name)"/>
              <dm-label :tooltip="o.name">{{o.name}}</dm-label>
            </div>
            <div class="type">{{formatType(o.type, o.name)}}</div>
            <div class="mtime">{{formatDateTime(o.mtime*1000)}}</div>
            <div class="size">{{formatFileSize(o.size)}}</div>
          </div>
        </scroll>

      </div>
    </div>
    <div class="footer">
      <div class="input-wrapper">
        <span class="label" v-if="rwMode==='w'">{{t('fileExplorer.inputName')}}</span>
        <board-input v-if="rwMode==='w'" class="file-input" v-model="inputName" @change="inputNameChanged"/>
        <div class="error" v-show="inputError"> {{ inputErrorMsg }} </div>
      </div>
      <div>
        <dm-button size="small" v-show="enterVisible" @click="enter">{{ t('fileExplorer.enterFolder') }}</dm-button>
        <dm-button size="small" @click="cancel">{{cancelButtonText}}</dm-button>
        <dm-button size="small" type="primary" @click="confirm">{{confirmButtonText}}</dm-button>
      </div>
    </div>
  </div>

  <el-dialog :title="t('fileExplorer.uploadProgressTitle')" width="300px" 
    v-model="uploadProgressVisible" :show-close="false" 
    :close-on-click-modal="false"
    :close-on-press-escape="false">
    <div>
      <el-progress :percentage="uploadProgress"/>
    </div>
  </el-dialog>
</div>
</template>

<script lang="ts" setup>
import { ref, computed, onMounted, defineProps, defineExpose, defineEmits, withDefaults } from 'vue'
import { useContextMenu } from '@/hooks/useContextMenu';
import DmButton from '../button'
import SvgIcon from '../svg-icon';
import DmIconButton from '../icon-button';
import DmLabel from '../text-label';
import BoardInput from '../board-input/BoardInput.vue';
import { FileType } from '@/constants'
import * as FileAPI from '@/comm/module/file'
import { formatFileSize, formatDateTime } from '@/utils/format'
import { getNameByRule, isEmptyString, getFileSuffix } from '@/utils';
import { ElMessage, ElMessageBox, ElInput, ElDialog, ElProgress } from 'element-plus';
import { FileNameRegexp } from '@/utils/reg'
import { i18n } from '@/locales';
import { FileMode } from './type';
import { createFileExplorer } from './createFileExplorer';
import { createDuplicateDialog } from './createDuplicateDialog';
import {DUCOKeyboard} from 'duco-plus'
import Scroll from '@/components/Scroll/Scroll.vue'
const { t } = i18n.global

const [createContextMenu] = useContextMenu();

interface Props {
  // 根目录
  root: string;
  title?: string;
  // 确认按钮文本
  confirmButtonText: string;
  // 取消按钮文本
  cancelButtonText: string;
  // 显示取消按钮
  showCancelButton: boolean;
  // 显示确认按钮
  showConfirmButton: boolean;
  // 过滤显示的后缀
  accept: string | string[];
  dirOnly: boolean; //只选择文件夹
  callback?: any;
  // 外部存储
  useExternal?: boolean;
  // 系统存储
  useSystem?: boolean
  // 读写
  rwMode?: string;
  deep?: number; // 允许进入文件夹深度, 默认0表示无限制 
  inputPattern?: RegExp;  // 输入框的校验表达式
  inputValidator?: any; // 输入框校验函数
  // 后缀
  suffix?: string;
  defaultName?: string; // 输入框默认名称
}

const props = withDefaults(defineProps<Props>(),{
  root: '',
  title: '',
  confirmButtonText: '确认',
  cancelButtonText: '取消',
  showCancelButton: true,
  showConfirmButton: true,
  accept: '',
  dirOnly: false,
  useSystem: true,
  useExternal: true,
  rwMode: 'r',
  deep: -1,
  suffix: '',
  defaultName: ''
})

const emit = defineEmits(['confirm', 'cancel'])

interface File {
  name: string;
  type: number;
  mtime: number;
  size: number;
}
// function focus(e) {
//     DUCOKeyboard({
//       data:e.target.value,
//     }).then((data: { data: never; }) => {
//       e.target.value = data.data
//       e.target.dispatchEvent(new Event('input'))
//     })
// }
const rootPath = ref(props.root)
const fileList = ref<File[]>([])
const deviceList = ref<string[]>([])

const pathRouter = ref([])

const activeItem = ref(-1)
const activeDevice = ref({
  type: 0,
  index: 0
})

const inputName = ref(props.defaultName)

const inputErrorMsg = ref('')
const inputError = ref(false)

const uploadProgressVisible = ref(false)
const uploadProgress = ref(0)

const enterVisible = computed(() => {
  if(activeItem.value < 0) return false
  if(!fileList.value[activeItem.value]) return false
  return fileList.value[activeItem.value].type === FileType.Folder
})

const formatType = (type: number, name: string) => {
  return isFileType(type, name) ? t('common.file') : t('common.folder') 
}

const callAddMenu = (e: MouseEvent) => {
  e.preventDefault();
  createContextMenu({
    event: e,
    styles: {
      width: '150px',
    },
    items: [
      {
        label: t('fileExplorer.createFolder'),
        handler: () => {
          addDirectory()
        }
      },
      {
        label: t('fileExplorer.uploadFromLocal'),
        handler: () => {
          uploadLocalFile()
        }
      },
      {
        label: t('action.import'),
        handler: () => {
          importFile()
        }
      }
    ]
  })
}

const addDirectory = () => {
  const refList = fileList.value.filter(x => x.type === FileType.Folder).map(x => x.name)
  const name = getNameByRule(t('fileExplorer.defaultFolderName'), refList)
  const path = `${getPath()}/${name}`
  FileAPI.createDirectory(path).then(() => {
    fileList.value.push({
      name,
      type: FileType.Folder,
      mtime: 0,
      size: 0
    })
  })
}
// 上传文件
const uploadLocalFile = () => {
  // 示教器环境下不允许调用本地文件浏览器
  if(window.Electron && window.Electron.electronEnv) {
    ElMessageBox.alert(t('message.disableInElectronHint'), t('common.hint'), {
      confirmButtonText: t('action.confirm'),
    })
    return
  }
  //upload
  const input = document.createElement("input")
  input.type = "file"
  input.accept = acceptStr(props.accept)

  input.click()
  input.onchange = () => {
    const file = input.files[0]

    // const suffix = getFileSuffix(file.name)
    // if(!checkSuffix(suffix)) {
    //   ElMessageBox.alert('请选择符合后缀要求的文件')
    //   return
    // }

    let fileName= file.name
    const nameList = fileList.value.map(x => x.name)
    if(nameList.includes(file.name)) {
      createDuplicateDialog({
        name: file.name,
        list: nameList,
        cancel:()=>{
          ElMessage(t('message.importCanceled'))
          return
        },
        rename: (newName) => {
          fileName = newName
          upload(fileName)
        },
        replace: () => {
          upload(fileName)
        }
      }).then(() => {
        //
      })
    } else {
      upload(fileName)
    }

    function upload(fileName) {
      const form = new FormData()
      form.append('file', file)
      form.append('fileName', fileName)
      form.append('target', getPath())

      if(isDmFile(fileName)) {
        form.append('unpack', 'true')
        form.append('compress_type', 'tar.gz')
      } else {
        form.append('unpack', 'false')
        form.append('compress_type', '')
      }
      
      const xhr = new XMLHttpRequest();
      const ip = window.location.hostname
      // const ip = '192.168.12.72'
      xhr.open('POST', `http://${ip}:${7402}/upload`)
      
      xhr.upload.onloadstart = (e) => {
        console.log("upload start")
        uploadProgressVisible.value = true
        uploadProgress.value = 0
      }

      xhr.upload.onprogress = (e) => {
        console.log(`progress: ${e.loaded}/${e.total}`)
        uploadProgress.value = Math.floor(e.loaded/e.total * 100)
      }

      xhr.onload = (e) => {
        console.log("upload done")
        uploadProgressVisible.value = false
        refreshCurrentPath()
      }
      xhr.onerror = () => {
        uploadProgressVisible.value = false
      }

      xhr.send(form)
    }
  }
}

// 下载文件
const downloadFile = (name: string) => {
  // 示教器环境下不允许调用本地文件浏览器
  if(window.Electron && window.Electron.electronEnv) {
    ElMessageBox.alert(t('message.disableInElectronHint'), t('common.hint'), {
      confirmButtonText: t('action.confirm'),
    })
    return
  }
  const path = `${getPath()}/${name}`
  const targetPath = `${(window as any).g.RobotFilePath}/dist/temp/${name}`
  
  // dm类文件先打包，非dm类文件复制
  if(isDmFile(name)) {
    FileAPI.exportDirectory(path, targetPath).then(() => {
      download()
    })
  } else {
    FileAPI.copyFile(path, targetPath).then(() => {
      download()
    })
  }

  function download() {
    const a = document.createElement("a");
    document.body.appendChild(a);
    a.style.display = "none";
    a.download = name;
    a.href = `http://${window.location.host}/temp/${name}`;
    a.click();
    document.body.removeChild(a);
  }
}
// 导入文件
const importFile = () => {
  FileAPI.requestDirectory((window as any).g.FlashMountPath).then(res => {
    const list = res.property_out.value.folder.value
    if(list.legnth === 0) {
      ElMessageBox.alert(t('message.noExternalDevice'))
      return
    }

    createFileExplorer({
      root: '',
      useSystem: false,
      useExternal: true,
      mode: FileMode.FileRead,
      confirmButtonText: t('action.import'),
      rwMode: 'r',
      accept: props.accept
    }).then(res => {
      console.log(res)
      const { name, fullPath } = res

      const nameList = fileList.value.map(x => x.name)
      if(nameList.includes(name)) {
        createDuplicateDialog({
          name,
          list: nameList,
          cancel:()=>{
            ElMessage(t('message.importCanceled'))
            return
          },
          rename: (newName) => {
            console.log('rename, ', newName)
            const target = `${getPath()}/${newName}`
            copy(name, fullPath, target)
          },
          replace: () => {
            const target = `${getPath()}/${name}`
            copy(name, fullPath, target)
          }
        })
      } else {
        const target = `${getPath()}/${name}`
        copy(name, fullPath, target)
      }
      
      function copy(name, fullPath, target) {
        if(isDmFile(name)) {
          FileAPI.importCompressedFile(fullPath, target).then(() => {
            ElMessage(t('message.importSuccess'))
            refreshCurrentPath()
          })
        } else {
          FileAPI.copyFile(fullPath, target).then(() => {
            ElMessage(t('message.importSuccess'))
            refreshCurrentPath()
          })
        }
      }
    })
  })
}

// 导出文件
const exportFile = (name: string) => {
  FileAPI.requestDirectory('/mnt/usb').then(res => {
    const list = res.property_out.value.folder.value
    if(list.legnth === 0) {
      ElMessageBox.alert(t('message.noExternalDevice'))
      return
    }

    const path = `${getPath()}/${name}`

    createFileExplorer({
      root: '',
      useSystem: false,
      useExternal: true,
      mode: FileMode.FileWrite,
      confirmButtonText: t('action.export'),
      rwMode: 'w',
      defaultName: name
    }).then(res => {
      if(isDmFile(name)) {
        FileAPI.exportDirectory(path, res.fullPath).then(() => {
          ElMessage(t('message.exportSuccess'))
        })
      } else {
        FileAPI.copyFile(path, res.fullPath).then(() => {
          ElMessage(t('message.exportSuccess'))
        })
      }
    })
  })
}

// 确认
const confirm = () => {
  if(props.rwMode === 'r') {
    if(activeItem.value === -1) return

    const { name, type } = fileList.value[activeItem.value]
    // 若为文件夹，打开文件夹
    if(!isFileType(type, name)) {
      enterFolder(name)
      return
    }
    if(props.dirOnly && isFileType(type, name)) return
    if(!props.dirOnly && !isFileType(type, name)) return
    // const path = pathRouter.value.length===0? name :`${pathRouter.value.join('/')}/${name}`
    const path = `${pathRouter.value.join('/')}/${name}`
    emit('confirm')
    props.callback('confirm', { name, path, fullPath: `${getPath()}/${name}` })
  } 
  else if(props.rwMode === 'w') {
    if(props.useExternal && !props.useSystem) {
      if(activeDevice.value.type === 0) {
        ElMessage(t('fileExplorer.noUFlashSelectedHint'))
        return
      } 
    }
    if(validate()) {
      const path = `${pathRouter.value.join('/')}/${inputName.value}`
      emit('confirm')
      props.callback('confirm', { name: inputName.value, path, fullPath: `${getPath()}/${inputName.value}` })
    }
  }
}

// 取消
const cancel = () => {
  emit('cancel')
  props.callback('cancel')
}

const enter = () => {
  const { name, type } = fileList.value[activeItem.value]
  if(type === FileType.File) return
  enterFolder(name)
}

// 刷新
const refresh = (path='') => {
  return FileAPI.requestDirectoryDetail(`${rootPath.value}/${path}`).then((res) => {

    const list = res.property_out.value.list.value.map(x => {
      return { 
        name: x.name, 
        type: x.value.type.value, 
        mtime: x.value.mtime.value, 
        size: x.value.size.value 
      } 
    })

    if(props.dirOnly) {
      fileList.value = list.filter(x => !isFileType(x.type, x.name))
    } else {
      
      if(typeof props.accept === 'string') {
        fileList.value = list.filter(x => !isFileType(x.type, x.name) || x.name.endsWith(props.accept))
      }
      else if(typeof props.accept === 'object' && Array.isArray(props.accept)) {
        fileList.value = list.filter(x => {
          if(!isFileType(x.type, x.name)) return true
          for(const o of props.accept) {
            if(x.name.endsWith(o)) return true
          }
          return false        
        })
      }
    }

    fileList.value.sort((a, b) => { return a.type - b.type })
  })
}

// 刷新当前路径
const refreshCurrentPath = () => {
  const path = pathRouter.value.join('/')
  refresh(path)
}

// 选择路径
const clickRouter = (index: number) => {
  const len = pathRouter.value.length
  pathRouter.value.splice(index, len - index)
  const path = pathRouter.value.join('/')
  refresh(path)
}

const clickFileItem = (index: number) => {
  activeItem.value = index
}

const dblclickFileItem = (index: number) => {
  const { name, type } = fileList.value[index]
  if(!isFileType(type, name)) {
    enterFolder(name)
  }
}

// 进入文件夹
const enterFolder = (name: string) => {
  // 文件夹深度
  if(props.deep > -1) {
    if(pathRouter.value.length >= props.deep) return
  }
  const path = `${pathRouter.value.join('/')}/${name}`
  refresh(path).then(() => {
    pathRouter.value.push(name)
  })
}

// 重命名文件夹
const renameFolder = (index: number, name: string) => {
  ElMessageBox.prompt(t('fileExplorer.inputNewNameHint'), t('fileExplorer.newName'), {
    confirmButtonText: t('action.confirm'),
    cancelButtonText: t('action.cancel'),
    inputValidator: (value) => checkName(value, name, FileType.Folder)
  }).then((res) => {
    FileAPI.renameDirectory(`${getPath()}/${name}`, `${getPath()}/${res.value}`).then(() => {
      fileList.value[index].name = res.value
    }).catch(() => {
      ElMessage(t('fileExplorer.modifyNameFailed'))
    })
  })
}

// 重命名文件
const renameFile = (index: number, name: string) => {
  ElMessageBox.prompt(t('fileExplorer.inputNewNameHint'), t('fileExplorer.newName'), {
    confirmButtonText: t('action.confirm'),
    cancelButtonText: t('action.cancel'),
    inputValidator: (value) => checkName(value, name, FileType.File)
  }).then((res) => {
    if(isDmFile(name)) {
      FileAPI.renameDirectory(`${getPath()}/${name}`, `${getPath()}/${res.value}`).then(() => {
        fileList.value[index].name = res.value
      }).catch(() => {
        ElMessage(t('fileExplorer.modifyNameFailed'))
      })
    } else {
      FileAPI.renameFile(`${getPath()}/${name}`, `${getPath()}/${res.value}`).then(() => {
        fileList.value[index].name = res.value
      }).catch(() => {
        ElMessage(t('fileExplorer.modifyNameFailed'))
      })
    }
  })
}

//校验文件名称
const checkName = (value, oldVal, type) => {
  if(isEmptyString(value)) return t('fileExplorer.inputNewNameHint')
  if(value === oldVal) return true
  if(!FileNameRegexp.test(value)) return t('fileExplorer.checkNameInvalid')
  const findResult = fileList.value.find(x => x.type === type && x.name === value)
  if(findResult) return t('fileExplorer.checkNameExisted')
  return true
}

const callItemContextMenu = (e: MouseEvent, index: number) => {
  const { name, type } = fileList.value[index]
  activeItem.value = index

  if(index === activeItem.value) {
    if(isFileType(type, name)) {
      callFileItemContextMenu(e, index)
    } else {
      callFolderItemContextMenu(e, index)
    }
  } else {
    callCommonContextMenu(e, index)
  }  
}

const callFileItemContextMenu = (e: MouseEvent, index: number) => {
  const { name, type } = fileList.value[index]
  const path = `${getPath()}/${name}`
  createContextMenu({
    event: e,
    items: [
      {
        label: t('action.rename'),
        handler: () => {
          renameFile(index, name)
        }
      },
      {
        label: t('action.download'),
        handler: () => {
          downloadFile(name)
        }
      },
      {
        label: t('action.export'),
        handler: () => {
          exportFile(name)
        }
      },
      {
        label: t('action.delete'),
        handler: () => {
          ElMessageBox.confirm(t('fileExplorer.confirmDeleteFileHint'), t('common.hint'), {}).then(() => {
            FileAPI.deleteFile(path).then(() => {
              fileList.value.splice(index, 1)
              ElMessage(t('fileExplorer.deleteSuccess'))
            })
          })
        }
      },
    ]
  })
}

const callFolderItemContextMenu = (e: MouseEvent, index: number) => {
  const { name, type } = fileList.value[index]
  const path = `${getPath()}/${name}`
  createContextMenu({
    event: e,
    items: [
      {
        label: t('action.open'),
        handler: () => {
          enterFolder(name)
        }
      },
      {
        label: t('action.rename'),
        handler: () => {
          renameFolder(index, name)
        }
      },
      {
        label: t('action.delete'),
        handler: () => {
          ElMessageBox.confirm(t('fileExplorer.confirmDeleteFolderHint'), t('common.hint'), {}).then(() => {
            FileAPI.deleteDirectory(path).then(() => {
              fileList.value.splice(index, 1)
              ElMessage(t('fileExplorer.deleteSuccess'))
            })
          })
        }
      }
    ]
  })
}

const callCommonContextMenu = (e: MouseEvent, index: number) => {
//
}

const getIconName = (type: number, name: string) => {
  return isFileType(type, name) ? 'file' : 'folder'
}

const getPath = () => {
  return `${rootPath.value}/${pathRouter.value.join('/')}`
}

// 部分后缀的文件夹按照文件处理
const isDmFile = (name) => {
  const suffix = getFileSuffix(name)
  return ['psproject'].includes(suffix)
}

const isFileType = (type, name) => {
  if(type === FileType.Folder && !isDmFile(name)) return false
  return true
}

const selectDevice = (type, index=0) => {
  activeDevice.value.type = type
  activeDevice.value.index = index

  if(type === 0) {
    rootPath.value = props.root
    refresh()
  } else if(type === 1) {
    rootPath.value = `/mnt/usb/${deviceList.value[index]}`
    refresh()
  }
}

const getDeviceList = () => {
  FileAPI.requestDirectory('/mnt/usb').then(res => {
    deviceList.value = res.property_out.value.folder.value
  })
}

const inputNameChanged = (val: string) => {
  console.log(inputName.value)
  validate()
}

// 校验保存的文件名
const validate = () => {
  if(isEmptyString(inputName.value)) {
    inputError.value = true
    inputErrorMsg.value = t('fileExplorer.inputNameHint')
    return false
  }

  if(props.inputPattern && !props.inputPattern.test(inputName.value)) {
    inputError.value = true
    inputErrorMsg.value = t('fileExplorer.checkNameInvalid')
    return false
  }
  if(props.inputValidator && typeof props.inputValidator === 'function') {
    const result = props.inputValidator(inputName.value)
    if(typeof result === 'string') {
      inputError.value = true
      inputErrorMsg.value = result
      return false
    }
  }

  const fullName = isEmptyString(props.suffix)? inputName.value : `${inputName.value}${props.suffix}`
  console.log(fullName)
 

  const findResult = fileList.value.find(x => x.name === fullName)
  console.log(findResult)
  if(findResult) {
    inputError.value = true
    inputErrorMsg.value = t('fileExplorer.checkNameExisted')
    return false
  }
  
  inputError.value = false
  inputErrorMsg.value = ''

  return true
}

const acceptStr = (accept) => {
  let res = ''
  if(typeof accept === 'string') {
    res = accept
  }
  else if(typeof accept === 'object' && Array.isArray(accept)) {
    res = accept.join(',')
  }
  return res
}

const checkSuffix = (suffix: string) => {
  const accept = props.accept
  const s = suffix.toLowerCase()
  if(typeof accept === 'string') {
    if(accept === '') return true
    if(s === accept.toLowerCase()) return true
  }
  if(typeof accept === 'object' && Array.isArray(accept)) {
    if(accept.find(x => x.toLowerCase() === s)) return true
  }
  return false
}

onMounted(() => {
  if(props.useExternal) getDeviceList()
  if(props.useSystem) refresh()
})

</script>

<style lang="scss" scoped>
.explorer {
  user-select: none;
  display: flex;
  width: 900px;
  height: 540px;
  box-sizing: border-box;
  background: #fff;
  margin: auto;
  .nav {
    width: 180px;
    padding-top: 10px;
    border-right: 1px solid #d8d8d8;
    text-align: left;
    overflow-y: auto;
    .nav-group-tag {
      height: 40px;
      line-height: 40px;
      padding: 0 20px;
      &.active {
        background: #efefef;
      }
    }
    .nav-item {
      height: 40px;
      line-height: 40px;
      padding: 0 40px;
      cursor: pointer;
      &.active {
        background: #d8d8d8;
      }
    }
  }
  .main {
    width: 0;
    flex: 1;
    padding: 0 20px;
  }
  .main-header {
    display: flex;
    align-items: center;
    justify-content: space-between;
    height: 50px;
    border-bottom: 1px solid #d8d8d8;
    .route {
      display: flex;
      .item {
        cursor: pointer;
      }
    }
  }
  .content {
    .content-header {
      display: flex;
      align-items: center;
      height: 20px;
      margin-top: 10px;
      margin-bottom: 10px;
      font-size: 12px;
      color: #999999;
    }
    .content-body {
      height: 380px;
      overflow: auto;
    }
    .content-item {
      display: flex;
      align-items: center;
      color: #999999;
      margin-bottom: 6px;
      padding: 2px 0;
      cursor: pointer;
      &.active {
        background: #efefef;
      }
      .name {
        width: 0;
        flex: 1;
        color: #0c0b22;
        .svg-icon {
          vertical-align: middle;
        }
        .dm-label {
          margin-left: 2px;
          width: calc(100% - 18px);
        }
      }
    }
    .name {
      flex: 1;
      text-align: left;
    }
    .type {
      width: 80px;
      text-align: left;
    }
    .mtime {
      width: 180px;
      text-align: left;
    }
    .size {
      width: 100px;
      text-align: right;
    }
  }
  .footer {
    display: flex;
    justify-content: space-between;
    height: 60px;
    margin-top: 10px;
    .input-wrapper {
      position: relative;
      height: 60px;
      .label {
        display: inline-block;
        transform: translate(0px, 3px);
      }
      .file-input {
        display: inline-block;
        width: 280px;
        height: 38px;
        margin-left: 8px;
        margin-top: 4px;
      }
      .error {
        position: absolute;
        font-size: 12px;
        color: #ff3737;
        left: 70px;
        top: 36px;
      }
    }
  }
}
</style>
