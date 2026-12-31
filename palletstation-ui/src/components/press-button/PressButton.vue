<template>
  <el-button :circle="isCircle" :icon="iconName" :disabled="isDisabled" :type="type" @click="handleClick"
    @mousedown="handleMousedown" @touchstart="handleTouchstart" @touchend="handleTouchend"
    @touchmove="handleTouchMove">
    <slot></slot>
  </el-button>
</template>
 
<script>
export default {
  components: {},
  name: "PressButton",
  props: {
    iconName: {
      type: String,
      default: ""
    },
    isCircle: {
      type: Boolean,
      default: false
    },
    isDisabled: {
      type: Boolean,
      default: false
    },
    type: {
      type: String,
    }

  },
  data() {
    return {
      isPressed: false,
      startTimeout: 0,
      pressed: false,
      pressTimeout: null
    };
  },
  watch: {
    isDisabled(newVal, oldVal) {
      // if (newVal) {
      //   this.$emit("release");
      //   this.isPressed = false;
      // }
    }
  },
  methods: {
    handleClick(event) {
      this.$emit("click");
      let target = event.target;
      if (target.nodeName === "I" || target.nodeName === "SPAN") {
        target = event.target.parentNode;
      }
      target.blur();
      event.stopPropagation();
    },

    handleMousedown() {
      this.isPressed = true;
      this.pressTimeout = setTimeout(() => {
        if(this.isPressed) {
          this.$emit("press");
        }
      }, 100)
      
      document.addEventListener('mousemove', this.handleMouseleave)
      document.addEventListener('mouseup', this.handleMouseup)
    },
    handleMouseup() {
      this.isPressed = false;
      this.$emit("release");

      document.removeEventListener('mousemove', this.handleMouseleave)
      document.removeEventListener('mouseup', this.handleMouseup)
    },
    handleMouseleave(event) {
      if (this.isPressed) {
        const rect = this.$el.getBoundingClientRect()
        const clientX = event.clientX
        const clientY = event.clientY
        // console.log(rect)
        // console.log(clientX, clientY)

        if (clientX < rect.left - 10 || clientX > rect.right + 10 || clientY < rect.top - 10 || clientY > rect.bottom + 10) {
          this.$emit("release");
          this.isPressed = false;
          event.target.blur();
        }
      }
    },

    handleContextmenu(event) {
      event.preventDefault();
    },

    handleTouchstart(TouchEvent) {
      let rectObj = this.$el.getBoundingClientRect();
      let touchX = TouchEvent.touches[0].clientX;
      let touchY = TouchEvent.touches[0].clientY;
      if (touchX >= rectObj.left && touchX <= rectObj.right && touchY >= rectObj.top && touchY <= rectObj.bottom) {
        this.isPressed = true;
        this.$emit("press");
      }
    },
    handleTouchend(TouchEvent) {

      this.isPressed = false;
      this.$emit("release");
      /* let target = TouchEvent.target;
      if(target.nodeName === "I" || target.nodeName === "SPAN"){
        target = TouchEvent.target.parentNode;
      }
      console.log(target);
      target.blur(); */
      // TouchEvent.target.blur();
    },
    handleTouchMove(TouchEvent) {
      if (this.isPressed) {
        let rectObj = this.$el.getBoundingClientRect();
        let touchX = TouchEvent.touches[0].clientX;
        let touchY = TouchEvent.touches[0].clientY;
        if (touchX < rectObj.left || touchX > rectObj.right || touchY < rectObj.top || touchY > rectObj.bottom) {
          this.$emit("release");
          this.isPressed = false;
        }
      }
    },

  },
  computed: {
  },
  mounted() {
    //禁用长按浏览器默认事件
    this.startTimeout = setTimeout(() => {
      this.$el.addEventListener("contextmenu", this.handleContextmenu, false);
    }, 200);
  },
  unmounted() {
    clearTimeout(this.startTimeout);
    this.$el.removeEventListener("contextmenu", this.handleContextmenu, false);

    document.removeEventListener('mousemove', this.handleMouseleave)
    document.removeEventListener('mouseup', this.handleMouseup)
  }
}
</script>
 
<style lang="scss" scoped>
.el-botton {
  outline: none;
  -webkit-tap-highlight-color: transparent;
  -webkit-appearance: none;
}
</style>