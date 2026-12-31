import { PoseXyzVariance, PoseRpyVariance } from "@/constants";
import { Matrix4, Quaternion } from 'three'
/*
 * 检查是否为空字符串
 * @param {String} str
 */
export function isEmptyString(str: string) {
  if (str === undefined) return true;
  if (str === null) return true;
  if (str === '') return true;
  return false;
}

/**
 * 检查是否为空点位
 * @param point 点位
 * @returns 
 */
export function isEmptyPoint(point:number[]) {
  if(!point) return false
  if(point.length === 6) {
    return !point.every(item => item===0)
  } else {
    return false
  }
}

/**
 * 检查是否为空数组
 * @param arr 数组
 * @returns 
 */
export function isEmptyArray(arr: []) {
  if (!arr) return true;
  if (Array.isArray(arr) && arr.length === 0) return true;
  return false;
}

/**
 * 检查两个number类型的数组的值是否相等
 * @param arr1 数组1
 * @param arr2 数组2
 * @param ep 检查number相等的阈值
 * @returns 是否相等
 */
export function isNumArrayEqual(arr1: number[], arr2: number[], ep = 1e-8) {
  if (!Array.isArray(arr1)) return false;
  if (!Array.isArray(arr2)) return false;
  const len1 = arr1.length;
  const len2 = arr2.length;
  if (len1 !== len2) return false;

  for (let i = 0; i < len1; i++) {
    if (Math.abs(arr1[i] - arr2[i]) > ep) return false;
  }
  return true;
}

/**
 * 检查两个number是否相等
 * @param num1 数1
 * @param num2 数2
 * @param ep 检查number相等的阈值
 * @returns 是否相等
 */
export function isNumEqual(num1: number, num2: number, ep = 1e-8) {
  if (typeof num1 !== 'number') return false;
  if (typeof num2 !== 'number') return false;

  if (Math.abs(num1 - num2) < ep) return true;
  return false;
}

/**
 * 根据前缀及当前已存在名称的列表，生成一个新的名称，新的名称为prefix+maxIndex
 * @param prefix 前缀
 * @param list 列表
 * @returns String 名称
 */
export function getNameByRule(prefix: string, list: string[]) {
  if (list.length === 0) return `${prefix}1`;

  const regStr = `^${prefix}(\\d+)$`;
  const reg = new RegExp(regStr);

  let maxIndex = 0;
  for (const name of list) {
    const res = name.match(reg);
    if (res) {
      const index = Number(res[1]);
      if (maxIndex < index) maxIndex = index;
    }
  }

  return `${prefix}${maxIndex + 1}`;
}

/**
 * 根据文件名获取其后缀名
 * @param name 文件名
 * @returns 后缀名
 */
export function getFileSuffix(name: string) {
  const reg = /.+\.(.+)/
  const match = name.match(reg)
  if(match) {
    return `.${match[1]}`
  }
  return ''
}

/**
 * 获取名称，去除后缀
 * @param name 
 * @returns 
 */
export function getNameNoSuffix(name: string) {
  const reg = /(.+)\.(.+)/
  const match = name.match(reg)
  if(match) {
    return `${match[1]}`
  }
  return name
}

/**
 * sleep
 * @param ms  
 */
export function sleep(ms: number ) {
  return new Promise(resolve => setTimeout(resolve, ms))
}

/**
 * 角度转弧度
 * @param num 角度值
 * @param d 保留小数位
 * @returns 
 */
export function deg2rad(num, d=6) {
  const res = num * Math.PI / 180;
  return Math.round(res * Math.pow(10, d)) / Math.pow(10, d)
}

/**
 * 弧度转角度
 * @param num 弧度值
 * @param d 保留小数位
 * @returns 
 */
export function rad2deg(num, d=6) {
  const res = num * 180 / Math.PI;
  return Math.round(res * Math.pow(10, d)) / Math.pow(10, d)
}

/**
 * pose类型由mm/度转为 m/弧度
 * @param num 弧度值
 * @param d 保留小数位
 * @returns 
 */
export function pose2si(pose, d=6) {
  return pose.map((x, index) => {
    if (index < 3) {
        return Math.round(x * Math.pow(10, d)) / (1e3 * Math.pow(10, d))
    } else {
        return deg2rad(x, d)
    }
  })
}

/**
 * 检查两个pose点位是否接近
 * @param p1 
 * @param p2 
 * @returns 
 */
export function isPoseNear(p1, p2) {
  if(!p1 || !p2) return false
  if(p1.length < 6 || p2.length < 6) return false
  // console.log(p1, p2)
  const mat1 = pose2Mat(pose2si(p1, 9))
  const mat2 = pose2Mat(pose2si(p2, 9))

  // console.log(mat1.toArray())
  // console.log(mat2.toArray())

  const target = mat2.multiply(mat1.invert())
  const p = mat2pose(target)

  let isNear = true
  for(let i=0; i<6; i++) {
      if(i<3 && Math.abs(p[i])>PoseXyzVariance/1000) {
          isNear = false
          break
      }
      if(i>=3 && Math.abs(p[i])>deg2rad(PoseRpyVariance)) {
          isNear = false
          break
      }
  }
  // console.log(p)
  return isNear
}

/**
 * pose转换为矩阵
 * @param p 
 * @returns 
 */
export function pose2Mat(p) {
  const tran = new Matrix4().makeTranslation(p[0], p[1], p[2])
  const rotX = new Matrix4().makeRotationX(p[3]);
  const rotY = new Matrix4().makeRotationY(p[4]);
  const rotZ = new Matrix4().makeRotationZ(p[5]);

  return tran.multiply(rotZ).multiply(rotY).multiply(rotX);
}

/**
 * 由矩阵转换为pose
 * @param mat 
 * @returns 
 */
export function mat2pose(mat) {
  const p = [0,0,0,0,0,0]
  p[0] = mat.elements[12]
  p[1] = mat.elements[13]
  p[2] = mat.elements[14]

  const quat = new Quaternion().setFromRotationMatrix(mat)

  p[3] = quat.x
  p[4] = quat.y
  p[5] = quat.z

  return p
}