<template>
  <div class="config-item">
    <div class="title">{{$t('pallet.palletCoordOffset')}}</div>
    <div class="content">
      <div class="stack-item">
        <div class="group-title">{{$t('pallet.leftPallet')}}</div>
        <div class="stack-content">
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[index] }}(mm)</div>
              <number-input v-model="leftOffset[index]" :min="-3000" :max="3000"></number-input>
            </div>
          </div>
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[3+index] }}(°)</div>
              <number-input v-model="leftOffset[3+index]" :min="-360" :max="360"></number-input>
            </div>
          </div>
          <img width="120" src="../../assets/left-coord.jpg"/>
        </div>
      </div>
      <div class="stack-item">
        <div class="group-title">{{$t('pallet.rightPallet')}}</div>
        <div class="stack-content">
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[index] }}(mm)</div>
              <number-input v-model="rightOffset[index]" :min="-3000" :max="3000"></number-input>
            </div>
          </div>
          <div class="line">
            <div class="item" v-for="(tag ,index) in 3" :key="index">
              <div class="label">{{ tags[3+index] }}(°)</div>
              <number-input v-model="rightOffset[3+index]" :min="-360" :max="360"></number-input>
            </div>
          </div>
          <img width="120" src="../../assets/right-coord.jpg"/>
        </div>
      </div>
    </div>
  </div>

  <div class="border"></div>
  <div class="config-item">
    <div class="title">{{$t('lift.liftConfig')}}</div>
    <div class="content">
      <div class="content-item">
        <div class="label">{{$t('lift.liftAutoHeight')}}(mm)</div>
        <number-input class="input" v-model="autoLiftHeight" :min="1" :max="3000"></number-input>
        <div class="desc">{{$t('lift.liftAutoHeightHint')}}</div>
      </div>
    </div>
  </div>
</template>

<script lang="ts" setup>
import { GetConfig, SetConfig } from '@/comm/module/config';
import { ref, onMounted, onBeforeUnmount } from 'vue';

const tags = ['X', 'Y', 'Z', 'RX', 'RY', 'RZ']
const leftOffset = ref([0,0,0,0,0,0])
const rightOffset = ref([0,0,0,0,0,0])
const autoLiftHeight = ref(500)

function confirm() {
  const params = {
    leftOffset: leftOffset.value,
    rightOffset: rightOffset.value,
    autoLiftHeight: autoLiftHeight.value
  }
  SetConfig(params).then(() => {
    //
  })
}

// 进入该页面获取设置信息
onMounted(() => {
  GetConfig().then(res => {
    console.log(res)
    const  info = res.property_out.value.station_info.value.config.value
    leftOffset.value = info.lWobjOffset
    rightOffset.value = info.rWobjOffset
    autoLiftHeight.value = info.eaxisHeight
  })
})

// 退出该页面时保存设置
onBeforeUnmount(() => {
  confirm()
})

</script>

<style lang="scss" scoped>
.config-item {
  padding: 0 20px;
  margin-top: 10px;
  &:first-child {
    margin-top: 0px;
  }
  .title {
    font-size: 15px;
    font-weight: 700;
    margin-bottom: 10px;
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
      .label {
        font-size: 14px;
      }
      .input {
        margin-left: 30px;
      }
      .desc {
        margin-left: 60px;
        font-size: 12px;
      }
    }
  }
  .stack-item {
    display: flex;
    margin-bottom: 10px;
    img {
      margin-left: 20px;
    }
    .stack-content {
      display: flex;
    }
    &:last-child {
      margin-bottom: 0;
    }
    .group-title {
      width: 100px;
    }
    .line {
      margin-left: 10px;
      &:first-child {
        margin-left: 0;
      }
      // display: flex;
      // align-items: center;
    }
    .item {
      display: flex;
      align-items: center;
      width: 200px;
      margin-left: 20px;
      .label {
        width: 60px;
      }
    }
  }
}
.stack-imgs {
  display: flex;
  justify-content: center;
  margin-top: 10px;
  .img {
    margin-left: 40px;
  }
}
.border {
  height: 1px;
  background: #e8e9ee;
  margin: 15px 20px;
}
</style>