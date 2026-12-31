import { ADMIN_PASS } from "@/constants";
import { useStatusStore } from "@/store/status";
import { useInteractionStore } from '@/store/interactionStore'

export function useCommonHook() {
  const statusStore = useStatusStore()
  const interactionStore = useInteractionStore()

  // 校验密码
  const checkPassword = (pass) => {
    const password = statusStore.$state.password

    return pass === password || pass === ADMIN_PASS
  }

  // 校验超管密码
  const checkAdminPassword = (pass) => {
    return pass === ADMIN_PASS
  }

  // 检测到箱子发生变化
  const checkBoxChanged = () => {
    return interactionStore.boxParamNeedSync
  }

  const checkProjectChanged = () => {
    return interactionStore.paramsChanged
  }

  return {
    checkPassword,
    checkAdminPassword,
    checkBoxChanged,
    checkProjectChanged
  }
}