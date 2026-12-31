<script lang="tsx">
import {
  defineComponent,
  nextTick,
  onMounted,
  computed,
  ref,
  unref,
  onUnmounted,
  PropType,
  FunctionalComponent,
  CSSProperties,
} from 'vue';
import type { ContextMenuItem, ItemContentProps, Axis } from './typing';
import MenuItem from './MenuItem.vue';
import DmSwitch from '@/components/switch';

const prefixCls = 'dm-context-menu';

const props = {
  width: { type: Number, default: 100 },
  customEvent: { type: Object as PropType<Event>, default: null },
  styles: { type: Object as PropType<CSSProperties> },
  showIcon: { type: Boolean, default: true },
  axis: {
    // The position of the right mouse button click
    type: Object as PropType<Axis>,
    default() {
      return { x: 0, y: 0 };
    },
  },
  items: {
    // The most important list, if not, will not be displayed
    type: Array as PropType<ContextMenuItem[]>,
    default() {
      return [];
    },
  },
};

const ItemContent: FunctionalComponent<ItemContentProps> = (props) => {
  const { item } = props;
  return (
    <span
      style="display: inline-block; width: 100%; "
      onClick={props.handler.bind(null, item)}
    >
      {props.showIcon && item.icon && <svg-icon type={item.icon} />}
      <span>{item.label}</span>
    </span>
  );
};

export default defineComponent({
  name: 'ContextMenu',
  props,
  components: {
    MenuItem,
    DmSwitch,
  },
  setup(props) {
    const wrapRef = ref(null);
    const showRef = ref(false);
    const getStyle = computed((): CSSProperties => {
      const { axis, items, styles, width } = props;
      // eslint-disable-next-line @typescript-eslint/ban-ts-comment
      // @ts-ignore
      const { x, y } = axis || { x: 0, y: 0 };
      // eslint-disable-next-line @typescript-eslint/ban-ts-comment
      // @ts-ignore
      const menuHeight = (items || []).length * (20 + 20);
      const menuWidth = 140;
      const body = document.body;
      // eslint-disable-next-line @typescript-eslint/ban-ts-comment
      // @ts-ignore
      const left = body.clientWidth < x + menuWidth ? x - menuWidth : x;
      const top = body.clientHeight < y + menuHeight ? y - menuHeight : y;
      return {
        // eslint-disable-next-line @typescript-eslint/ban-ts-comment
        // @ts-ignore
        ...styles,
        position: 'absolute',
        width: styles && styles['width'] || `${width}px`,
        left: `${left + 1}px`,
        top: `${top + 1}px`
      };
    });

    onMounted(() => {
      nextTick(() => (showRef.value = true));
    });

    onUnmounted(() => {
      const el = unref(wrapRef);
      el && document.body.removeChild(el);
    });

    function handleAction(item: ContextMenuItem, e: MouseEvent) {
      const { handler, disabled } = item;
      if (disabled) {
        return;
      }
      showRef.value = false;
      e?.stopPropagation();
      e?.preventDefault();
      handler?.();
    }

    function renderMenuItem(items: ContextMenuItem[]) {
      return items.map((item) => {
        const {
          disabled,
          label,
          children,
          type,
          handler,
          divider = false,
        } = item;
        const contentProps = {
          item,
          handler: handleAction,
          showIcon: props.showIcon,
        };

        if (!children || children.length === 0) {
          if (type === 'switch') {
            return (
              <>
                <menu-item
                  class={`${prefixCls}__item`}
                  key={label}
                  name={item.label}
                  disabled={disabled}
                >
                  <div>
                    <dm-switch
                      size="small"
                      disabled={disabled}
                      onChange={(v) => {
                        handler(v)
                        showRef.value = false;
                      }}
                      v-model={item.value}
                    />
                  </div>
                </menu-item>
                {divider ? <div class={`${prefixCls}__border`} key={`d-${label}`} /> : null}
              </>
            );
          } else {
            return (
              <>
                <menu-item
                  class={`${prefixCls}__item`}
                  key={label}
                  name={item.label}
                  disabled={disabled}
                  onClick={(e: MouseEvent)=>handleAction(item, e)}
                ></menu-item>
                {divider ? <div class={`${prefixCls}__border`} key={`d-${label}`} /> : null}
              </>
            );
          }
        }
        if (!unref(showRef)) return null;

        return (
          <div key={label} class={`${prefixCls}__popup`}>
            {{
              title: () => <ItemContent {...contentProps} />,
              default: () => renderMenuItem(children),
            }}
          </div>
        );
      });
    }
    return () => {
      if (!unref(showRef)) {
        return null;
      }
      const { items } = props;
      return (
        <div class={prefixCls} style={unref(getStyle)}>
          <div ref={wrapRef}>{renderMenuItem(items as ContextMenuItem[])}</div>
        </div>
      );
    };
  },
});
</script>
<style lang="scss">
.dm-context-menu {
  position: fixed;
  top: 0;
  left: 0;
  display: block;
  width: 103px;
  margin: 0;
  padding: 10px 15px;
  box-sizing: border-box;
  list-style: none;
  background-color: #fff;
  border: 1px solid #e8e9ec;
  border-radius: 2px;
  user-select: none;
  &__item {
    display: inline-flex;
    align-items: center;
    width: 100%;
    height: 20px;
    margin: 0;
    line-height: 20px;
    margin-bottom: 10px;
    &:last-child {
      margin-bottom: 0;
    }
    &:hover {
      background-color: #f5f5f5;
    }
  }
  &__border {
    height: 1px;
    width: 100%;
    margin: 10px 0;
    background-color: #e8e9ec;
  }
}
</style>
