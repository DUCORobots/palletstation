<template>
  <div :disabled="disabled" @click="handleClick" @mousedown="handleMousedown" @mouseup="handleMouseup"
    @mouseleave="handleMouseleave" @touchstart="handleTouchstart" @touchend="handleTouchend" @touchmove="handleTouchMove">
    <slot></slot>
  </div>
</template>
 
<script>
export default {
  components: {},
  name: "PressDiv",
  props: {
    disabled: {
      type: Boolean,
      default: false
    },
  },
  data() {
    return {
      isPressed: false,
      startTimeout: 0
    };
  },
  watch: {
    disabled(newVal, oldVal) {
      // if (newVal) {
      //   this.$emit("release");
      //   this.isPressed = false;
      // }
    }
  },
  methods: {
    handleClick(event) {
      if(this.disabled) return
      this.$emit("click");
      let target = event.target;
      target.blur();
      // event.stopPropagation();
    },

    handleMousedown(event) {
      if(this.disabled) return
      this.isPressed = true;
      this.$emit("press");
    },
    handleMouseup() {
      if(this.disabled) return
      this.isPressed = false;
      this.$emit("release");
    },
    handleMouseleave(event) {
      if (this.isPressed) {
        this.$emit("release");
        this.isPressed = false;
        event.target.blur();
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
  }
}
</script>
 
<style lang="scss" scoped></style>