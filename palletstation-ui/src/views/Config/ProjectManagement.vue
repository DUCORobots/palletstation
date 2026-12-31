<template>
  <div class="config-item">
    <div class="header">
      <!-- 当前配置显示 -->
      <div>
        <span>{{ $t('project.currentProject') }}: </span>
        <span class="current">{{ currProjectName }}</span>
      </div>
      <!-- 新建配置 / 导入配置 -->
      <div class="button-wrapper">
        <el-button class="btn" @click="createProject">{{ $t('project.createProject') }}</el-button>
        <el-button class="btn" @click="importProject">{{ $t('project.importProject') }}</el-button>
      </div>
    </div>

    <div class="divider"></div>

    <div class="body">
      <!-- 搜索框 -->
      <div class="search">
        <el-input class="input" :placeholder="$t('project.searchHint')" size="default" v-model="searchText" readonly @focus="inputSearchText"></el-input>
        <div class="icon-wrapper" v-show="btnVisible" @click="cancelSearch">
          <icon-button class="icon" name="cancel-icon"></icon-button>
        </div>
      </div>
      <!-- 配置列表：配置名称 / 描述 / 时间 / 操作图标 -->
      <div class="data">
        <div class="item" :class="{'active': index===activeIndex }" v-for="(o, index) in list" :key="index" @click=selectItem(index)>
          <div class="name" :class="{'current': o.name === currProjectName }">{{ o.name }}</div>
          <div class="description">{{ o.description }}</div>
          <div class="ctime">{{ formatDateTime(o.modify * 1000) }}</div>
          <div class="action">
            <icon-button :name="index===activeIndex? 'more-border-white': 'more-border'" size="24px" @click="callAction($event, index)"></icon-button>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { ref, computed, onMounted, defineExpose, defineProps, defineEmits } from 'vue';
import { useProjectStore } from '@/store/projectStore';
import { useStationStore } from '@/store/station';
import { useContextMenu } from '@/hooks/useContextMenu';
import { ElMessage, ElMessageBox } from "element-plus";
import { DUCOKeyboard } from "duco-plus";
import { createFileExplorer } from '@/components/file-explorer/createFileExplorer'
import { createDuplicateDialog } from '@/components/file-explorer/createDuplicateDialog'
import { i18n } from '@/locales';
import { isEmptyString } from '@/utils';
import { ProjectNameRegexp } from '@/utils/reg'
import { SaveProject, SwitchProject, ImportProject, ExportProject } from '@/comm/module/project';
import { formatDateTime } from '@/utils/format';
import { getNameNoSuffix, getNameByRule } from '@/utils/common'
import { useRouter } from "vue-router";

const { t } = i18n.global

const projectStore = useProjectStore()
const stationStore = useStationStore()
const [createContextMenu] = useContextMenu();
const router = useRouter()

const searchText = ref('')
const searchResList = ref([])
const activeIndex = ref(-1)

const list = computed(() => {
  if(!isEmptyString(searchText.value)) {
    return searchResList.value
  }
  return fullList.value
})

const fullList = computed(() => {
  return projectStore.projects
})

const currProjectName = computed(() => isEmptyString(stationStore.project)? t('common.default'): stationStore.project)
const btnVisible = computed(() => !isEmptyString(searchText.value))

//新建配置
const createProject = () => {
  DUCOKeyboard({
    data: '',
    inputValidator: checkProjectName,
    inputHint: t('project.inputProjectName')
  }).then(res => {
    projectStore.createProject(res.data).then(() => {
      // ElMessage.success(t('message.createSuccess'))
      refreshSearchList()

      SwitchProject(res.data).then(() => {
        setTimeout(() => {
          router.push('/config')
        }, 150)
      }).catch(() => {
        ElMessage.error(t('message.switchFailed'))
      })
      // ElMessageBox.confirm(t('project.createSuccess'), '', {
      //   confirmButtonText: t('project.switchInstant'),
      //   cancelButtonText: t('project.switchLater')
      // }).then(() => {
      //   SaveProject(currProjectName.value).then(() => {
      //     SwitchProject(res.data).then(() => {
      //       ElMessage.success(t('message.switchSuccess'))
      //     }).catch(() => {
      //       ElMessage.error(t('message.switchFailed'))
      //     })
      //   })
      // })
    }).catch(() => {
      ElMessage.error(t('message.createFailed'))
    })
  })
}

//导入配置
const importProject = () => {
  createFileExplorer({
    root:'',
    mode:1,
    accept:'psproject',
    confirmButtonText: t('action.open'),
    useSystem: false,
    useExternal: true
  }).then(res => {
    const name = getNameNoSuffix(res.name)
    const nameList = fullList.value.map(x => x.name)
    if(nameList.includes(name)) {
      createDuplicateDialog({
        name: res.name,
        list: nameList,
        hintStr: t('project.importDuplicateHint'),
        showOverwriteButton: false,
        renameButtonText: t('action.confirm'),
        cancel: () => {
          ElMessage.info(t('message.importCancel'))
        },
        rename: (newName) => {
          ImportProject(res.fullPath, newName).then(() => {
            setTimeout(() => {
              projectStore.updateProject().then(() => {
                refreshSearchList()
              })
            }, 10)

            ElMessage.success(t('message.importConfigSuccess'))
          }).catch(() => {
            ElMessage.error(t('message.importConfigFailed'))
          })
        }
      })
    } else {
      ImportProject(res.fullPath).then(() => {
        setTimeout(() => {
          projectStore.updateProject().then(() => {
            refreshSearchList()
          })
        }, 10)
        ElMessage.success(t('message.importConfigSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.importConfigFailed'))
      })
    }
  })
}

//配置操作选项
const callAction = (e: MouseEvent, index) => {
  e.preventDefault()
  const { name } = list.value[index]
  createContextMenu({
    event: e,
    styles: {
      width: '140px'
    },
    items: [
      // 切换至该配置
      {
        label: t('project.switchProject'),
        divider: true,
        handler: () => {
          switchProject(name)
        }
      },
      // 复制配置
      {
        label: t('project.copyProject'),
        divider: true,
        handler: () => {
          copyProject(name)    
        }
      },
      // 修改描述
      {
        label: t('project.editDescription'),
        divider: true,
        handler: () => {
          editDescription(name)
        }
      },
      // 重命名
      {
        label: t('project.rename'),
        divider: true,
        handler: () => {
          renameProject(name)
        }
      },
      // 导出
      {
        label: t('project.export'),
        divider: true,
        handler: () => {
          exportProject(name)
        }
      },
      // 删除
      {
        label: t('project.delete'),
        handler: () => {
          deleteProject(name)
        }
      }
    ]
  })
}

//切换至该配置
const switchProject = (name: string) => {
  if(name === currProjectName.value) {
    ElMessageBox.alert(t('project.currProjectSwitch'))
    return 
  }
  ElMessageBox.confirm(t('project.switchProjectHint'), t('common.warn')).then(() => {
    SaveProject(currProjectName.value).then(() => {
      SwitchProject(name).then(() => {
        ElMessage.success(t('message.switchSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.switchFailed'))
      })
    })
  }).catch(() => {
// 
  })
}

//复制配置
const copyProject = (name: string) =>{
  const newName = getNameByRule(`${name}_`, fullList.value.map(x => x.name))
  DUCOKeyboard({
    data: newName,
    inputValidator: checkProjectName,
    inputHint: t('project.inputNewProjectName')
  }).then(res => {
    if(name === res.data) return

    // 复制当前工程时，先保存
    if(name === currProjectName.value) {
      SaveProject(currProjectName.value).then(() => {
        projectStore.copyProject(name, res.data).then(() => {
          refreshSearchList()
          ElMessage.success(t('message.copySuccess'))
        }).catch(() => {
          ElMessage.error(t('message.copyFailed'))
        })
      })
    } else {
      projectStore.copyProject(name, res.data).then(() => {
        refreshSearchList()
        ElMessage.success(t('message.copySuccess'))
      }).catch(() => {
        ElMessage.error(t('message.copyFailed'))
      })
    }
  })
}

//重命名配置
const renameProject = (name: string) => {
  if(name === currProjectName.value) {
    ElMessageBox.alert(t('project.currProjectNoAction'))
    return 
  }
  DUCOKeyboard({
    data: name,
    inputValidator: checkProjectName,
    inputHint: t('project.inputProjectName')
  }).then(res => {
    if(name === res.data) return
    projectStore.renameProject(name, res.data).then(() => {
      ElMessage.success(t('message.renameSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.renameFailed'))
    })
  })
}

//修改配置描述
const editDescription = (name: string) => {
  const pro = fullList.value.find(x => x.name === name)
  const desc = pro? pro.description : ''
  DUCOKeyboard({
    data: desc,
    inputHint: t('project.editDescriptionHint')
  }).then(res => {
    projectStore.editDescription(name, res.data).then(() => {
      ElMessage.success(t('message.editSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.editFailed'))
    })
  })
}

//删除配置
const deleteProject = (name: string) => {
  if(name === currProjectName.value) {
    ElMessageBox.alert(t('project.currProjectNoAction'))
    return 
  }
  ElMessageBox.confirm(t('project.deleteProjectHint'), t('common.warn')).then(() => {
    projectStore.deleteProject(name).then(() => {
      refreshSearchList()
      ElMessage.success(t('message.deleteSuccess'))
    }).catch(() => {
      ElMessage.error(t('message.deleteFailed'))
    })
  }).catch(() => {
// 
  })
}

//导出配置
function exportProject(name: string){
  createFileExplorer({
    root:'',
    defaultName: name,
    mode:1,
    rwMode:'w',
    confirmButtonText: t('action.save'),
    accept:'psproject', //后缀
    suffix: '.psproject',
    useSystem: false,
    useExternal: true
  }).then(res => {
    let fullPath = res.fullPath
    if(!res.fullPath.endsWith('.psproject')) {
      fullPath = res.fullPath+'.psproject'
    }

    // 导出当前工程时，先保存
    if(name === currProjectName.value) {
      SaveProject(currProjectName.value).then(() => {
        ExportProject(name, fullPath).then(() => {
          ElMessage.success(t('message.exportConfigSuccess'))
        }).catch(() => {
          ElMessage.error(t('message.exportConfigFailed'))
        })
      })
    } else {
      ExportProject(name, fullPath).then(() => {
        ElMessage.success(t('message.exportConfigSuccess'))
      }).catch(() => {
        ElMessage.error(t('message.exportConfigFailed'))
      })
    }
  })
}

//检查配置名称的合法性
const checkProjectName = (value, oldVal) => {
  if(oldVal && oldVal === value) return true
  if(isEmptyString(value)) {
    return t('project.checkNameNull')
  }
  if(!ProjectNameRegexp.test(value)) {
    return t('project.checkNameInvalid')
  }

  if(fullList.value.find(x => x.name === value)) {
    return t('project.checkNameExisted')
  }

  return true
}

const search = () => {
  refreshSearchList()
}

//输入名称或者关键词进行配置搜索
const inputSearchText = () => {
  DUCOKeyboard({
    data: searchText.value,
    inputHint: t('project.searchHint')
  }).then(res => {
    searchText.value = res.data
    search()
  })
}

//单击X图标，取消搜索
const cancelSearch = () => {
  searchText.value = ''
  refreshSearchList()
}

const refreshSearchList = () => {
  searchResList.value = projectStore.projects.filter(x => x.name.includes(searchText.value) || x.description.includes(searchText.value))
}

const refreshProject = () => {
  projectStore.updateProject()
}

//选中某一配置
const selectItem = (index) => {
  activeIndex.value = index
}

const getActiveProject = () => {
  if(activeIndex.value < 0 || activeIndex.value >= list.value.length) return ''
 
  return list.value[activeIndex.value].name
}

onMounted(() => {
  projectStore.updateProject().then(() => {
    activeIndex.value = list.value.findIndex(x => x.name === currProjectName.value)
  })
})

defineExpose({
  refreshProject,
  getActiveProject
})

</script>

<style scoped lang="scss">
@import '@/scss/mixin.scss';
@include scrollbar;
.config-item {
  padding: 0 20px;
  height: calc(100% - 20px);
}
.header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  font-size: 15px;
  .current {
    font-size: 14px;
    color: #666666;
  }
}
.divider {
  width: 100%;
  height: 1px;
  margin: 15px 0;
  background-color: #e8e9ee;
}
.body {
  height: calc(100% - 70px);
  .search {
    position: relative;
    .input {
      height: 40px;
      :deep(.el-input__wrapper) {
        background-color: #f3f3f4;
      }
    }
    .icon-wrapper {
      position: absolute;
      width: 45px;
      height: 40px;
      right: 0;
      top: 0;
      cursor: pointer;
      &:hover {
        opacity: 0.6;
      }
    }
    .icon {
      position: absolute;
      right: 15px;
      top: 50%;
      margin-top: -12px;
    }
  }
  .data {
    height: calc(100% - 60px);
    margin-top: 20px;
    overflow: auto;
  }
  .item {
    width: 100%;
    display: flex;
    align-items: center;
    box-sizing: border-box;
    // margin-bottom: 10px;
    padding: 5px 5px;
    text-align: left;
    font-size: 14px;
    color: #333333;
    &.active {
      background-color: #00a7ff;
      color: #fff;
      .description {
        color: #fff;
      }
      .ctime {
        color: #fff;
      }
      .dm-icon-button {
        color: #fff;
      }
    }
    .name {
      width: 180px;
      white-space: nowrap;
      -ms-text-overflow: ellipsis;
      text-overflow: ellipsis;
      overflow: hidden;
      &.current {
        font-weight: 600;
      }
    }
    .description {
      flex: 1;
      width: 0;
      color: #999;
      white-space: nowrap;
      -ms-text-overflow: ellipsis;
      text-overflow: ellipsis;
      overflow: hidden;
    }
    .ctime {
      width: max-content;
      padding: 0 10px;
      color: #999;
    }
    .action {
      width: 60px;
      text-align: right;
      padding-right: 10px;
    }
  }
}
.btn {
  width: 115px;
  height: 40px;
  background: #ffffff;
  color: $text-color;
  border: 1px solid #d3d3d3;
  border-radius: 8px;
  &:active {
    background-color: #00a7ff;
    color: #fff;
  }
}
</style>