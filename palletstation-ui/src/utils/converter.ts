/**
 * 角度转弧度
 * @param num 角度值
 * @param d 保留小数位
 * @returns 
 */
export function deg2rad(num: number, digits = 3) {
  const res = num * Math.PI / 180;
  return Math.round(res * Math.pow(10, digits)) / Math.pow(10, digits)
}

/**
 * 弧度转角度
 * @param num 弧度值
 * @param d 保留小数位
 * @returns 
 */
export function rad2deg(num: number, digits = 3) {
  const res = num * 180 / Math.PI;
  return Math.round(res * Math.pow(10, digits)) / Math.pow(10, digits)
}

/**
 * pose类型由 m/弧度转为 mm/度
 * @param pose pose
 * @param d 保留小数位
 * @returns 
 */
export function siPose2ui(pose: number[], digits = 6) {
  return pose.map((x, index) => {
    if (index < 3) {
      return Math.round(x * 1e3 * Math.pow(10, digits)) / Math.pow(10, digits)
    } else {
      return rad2deg(x, digits)
    }
  })
}

/**
 * joint类型由 弧度转为 度
 * @param pose joint
 * @param d 保留小数位
 * @returns 
 */
export function siJoint2ui(joint: number[], digits = 6) {
  return joint.map(x => rad2deg(x, digits))
}

/**
 * pose类型由mm/度转为 m/弧度
 * @param num 弧度值
 * @param d 保留小数位
 * @returns 
 */
export function uiPose2SI(pose: number[], digits = 6) {
  return pose.map((x, index) => {
    if (index < 3) {
      return Math.round(x * Math.pow(10, digits)) / (1e3 * Math.pow(10, digits))
    } else {
      return deg2rad(x, digits)
    }
  })
}

/**
 * joint类型由 度转为 弧度
 * @param pose joint
 * @param d 保留小数位
 * @returns 
 */
export function uiJoint2SI(joint: number[], digits = 6) {
  return joint.map(x => deg2rad(x, digits))
}
