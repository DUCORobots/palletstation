<template>
  <el-dialog
    v-model="visible"
    width="500px"
    center
    :destroy-on-close="true"
    :title="t('common.errorTitle')"
    @close="close"
  >
    <div class="body">
      <div class="msg">
        <!-- <div class="summary">
          <svg-icon class="icon" name="warning"/>
          <span>{{info.summary}}{{`(${info.module})`}}</span>
        </div> -->
        <div class="text">
          <div class="definite">{{info.detail}}</div>
          <div class="time">
            {{ info.time }}
          </div>
        </div>
      </div>
      <div class="detail" v-if="detail">
        <div class="item" v-for="(o, index) in msgList" :key="index">
          <div class="time">{{ logTimeShow(o.time) }}</div>
          <div class="type">{{ o.module }}</div>
          <div class="info">{{ o.info }}</div>
        </div>
      </div>
    </div>
    <template #footer>
      <dm-button size="small" @click="more">{{moreBtnText}}</dm-button>
      <dm-button size="small" type="primary" @click="close">{{t('action.confirm')}}</dm-button>
    </template>
  </el-dialog>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onMounted, onBeforeMount } from "vue";
import DmButton from "@/components/button";
// import SvgIcon from "@/components/svg-icon/SvgIcon.vue";
import { ElDialog } from "element-plus";
import { i18n } from "@/locales";

export default defineComponent({
  props: {
    callback: {
      type: Function,
      required: true,
    },
  },
  name: 'ErrorDialog',
  components: {
    DmButton,
    ElDialog,
    // SvgIcon
  },
  setup(props) {
    const { t } = i18n.global
    
    const visible = ref(false);
    const message = ref("");
    const msgList = ref<any[]>([]);

    const detail = ref(false)
    
    const info = computed(() => {
      const res: any = {}
      res.module = msgList.value[0].module
      res.time = msgList.value[0].time
      const info = msgList.value[0].info
      const index = info.indexOf(':')
      res.summary = info.substring(0, index)
      res.detail = info.substring(index+1, info.length)
      return res
    })

    const moreBtnText = computed(() => detail.value? t('common.brief') : t('common.more'))
    
    const more = () => {
      detail.value = !detail.value
    }

    const close = () => {
      visible.value = false;
      props.callback && (props as any).callback("close");
    }

    //日志时间显示
    const logTimeShow = (time) => {
      return time.substring(9)
    }

    onBeforeMount(() => {
      console.log("before mount")
    })

    onMounted(() => {
      console.log("mount error dialog")
    })

    return {
      t,
      visible,
      info,
      msgList,
      detail,
      moreBtnText,
      close,
      more,
      logTimeShow
    };
  },
});
</script>

<style lang="scss" scoped>
@import '@/scss/mixin.scss';
  .title {
    height: 60px;
    line-height: 60px;
    font-size: 1.1rem;
    text-align: center;
  }
  @include scrollbar;
  .detail {
    height: 200px;
    border: 1px solid #e5e7ec;
    overflow-y: auto;
    background-color: #e5e7ec;
    border-radius: 8px;
    .item {
      display: flex;
      justify-content: space-around;
      font-size: 14px;
      color: #606266;
      padding: 3px 2px;
      .time {
        min-width: 70px;
      }
      .type {
        min-width: 100px;
      }
      .info {
        width: 60%;
      } 
    }
  }
  .msg {
    text-align: center;
    padding: 8px;
    .summary{
      font-size: 16px;
      color: #ff8000;
      .icon {
        margin-right: 5px;
      }
    }
    .text {
      margin-left: 8px;
      .definite{
        font-size: 16px;
        margin: 6px 0px;
      }
      .time {
        color: #606266;
        font-size: 0.85rem;
        .help {
          color: #4490e7;
          margin-left:5px;
        }
      }
    }
  }
  .footer {
    text-align: center;
    margin-top: 20px;
  }
</style>
