export interface PointCloud {
  value: number[];
}

export interface ImageValue {
  value: string;
}
export interface Box{
  uuid:string // 箱子id 唯一
  xc:number // 中心的x mm
  yc:number // 中心的y mm
  width:number // 长 mm
  height:number // 宽 mm
  depth:number // 高 mm
  deg:number // 旋转角度上deg
  boundingBox?:number[] // 包围盒 [ xmin,ymin,xmax,ymax]
  xp:string[]  // x+方向的相邻箱子
  xn:string[] // x-方向的相邻箱子
  yp:string[] // y+方向的箱子
  yn:string[] // y-方向的箱子
  checkSuccess:boolean // 可达性检测是否成功,未可达性检测时可忽略
}
export interface Pose3D {
  x: number;
  y: number;
  z: number;
  rx: number;
  ry: number;
  rz: number;
}

export interface Vector3D {
  x: number;
  y: number;
  z: number;
}

export interface Pose2D {
  x: number;
  y: number;
  theta: number;
}

export interface PDouble {
  value: number;
  min: number;
  max: number;
  step: number;
  sig: number;  // 精度
}

export interface PInt {
  value: number;
  min: number;
  max: number;
  step: number;
}

export interface PPoint2d {
  x: number;
  y: number;
}

export interface PPose2d {
  x: number;
  y: number;
  theta: number;
}

export interface PPoint3d {
  x: number;
  y: number;
  z: number;
}

export interface PPose3d {
  x: number;
  y: number;
  z: number;
  rx: number;
  ry: number;
  rz: number;
}

export interface PRpy {
  rx: number;
  ry: number;
  rz: number;
  type: number;
}

export interface PColor {
  mode: number;
  c1: number;
  c2: number;
  c3: number;
  modes: number[];
}

export interface PButtonColorRange {
  hmin: number;
  hmax: number;
  smin: number;
  smax: number;
  vmin: number;
  vmax: number;
  reverse: boolean;
}

export class Property<T=any> {
  uuid?: string;
  name: string;
  type: string;
  value: T;
  description: string;
  constructor(type: string, value: any, description?: string, name?: string) {
    this.type = type;
    this.value = value;
    this.description = description || '';
    this.name = name || ''
  }
}

export class PropertyMap<T> extends Property<T> {
  constructor(value: T, description?: string,name ?: string) {
    super('PropertyMap', value, description,name);
  }
}

export class PropertyList<T> extends Property<T[]> {
  constructor(value: T[], description?: string) {
    super('PropertyList', value, description);
  }
}

export class StringType extends Property<string> {
  constructor(value: string, description?: string) {
    super('String', value, description);
  }
}

export class StringListType extends Property<string[]> {
  constructor(value: string[], description?: string) {
    super('StringList', value, description);
  }
}



export class DoubleType extends Property<number> {
  constructor(value: number, description?: string) {
    super('Double', value, description);
  }
}

export class DoubleListType extends Property<number[]> {
  constructor(value: number[], description?: string) {
    super('DoubleList', value, description);
  }
}

export class IntType extends Property<number> {
  constructor(value: number, description?: string) {
    super('Int', value, description);
  }
}

export class IntListType extends Property<number[]> {
  constructor(value: number[], description?: string) {
    super('IntList', value, description);
  }
}

export class BoolType extends Property<boolean> {
  constructor(value: boolean, description?: string) {
    super('Bool', value, description);
  }
}

export class BoolListType extends Property<boolean[]> {
  constructor(value: boolean[], description?: string) {
    super('BoolList', value, description);
  }
}

export class PointCloudType extends Property<PointCloud> {
  constructor(value: number[], description?: string) {
    const v = { value }
    super('PointCloud', v, description);
  }
}

export class PointCloudNormal extends Property<PointCloud> {
  constructor(value: number[], description?: string) {
    const v = { value }
    super('PointCloudNormal', v, description);
  }
}

export class ImageGrayType extends Property<ImageValue> {
  constructor(value: string, description?: string) {
    const v = { value }
    super('ImageGray', v, description);
  }
}

export class ImageColorType extends Property<ImageValue> {
  constructor(value: string, description?: string) {
    const v = { value }
    super('ImageColor', v, description);
  }
}

export class Pose3DType extends Property<Pose3D> {
  constructor(value: number[], description?: string) {
    const v = {
      x: value[0],
      y: value[1],
      z: value[2],
      rx: value[3],
      ry: value[4],
      rz: value[5]
    }
    super('Pose3D', v, description);
  }

  toArray() {
    return [this.value.x, this.value.y, this.value.z, this.value.rx, this.value.ry, this.value.rz]
  }
}

export class Pose3DListType extends Property<Pose3D[]> {
  constructor(value: number[][], description?: string) {
    super('Pose3DList', value, description);
  }
}

export class BoxInfoType extends Property<Box> {
  constructor(value:Box,description?: string) {
    super('BoxInfo', value,description);
  }
}
export class BoxInfoListType extends Property<Box[]> {
  constructor(value:Box[],description?:string) {
    super("BoxInfoList",value,description,'params');
  }
}

export class Vector3DType extends Property<Vector3D> {
  constructor(value: number[], description?: string) {
    const v= {
      x: value[0],
      y: value[1],
      z: value[2]
    }
    super('Vector3D', v, description);
  }
}

export class Vector3DListType extends Property<Vector3D[]> {
  constructor(value: number[][], description?: string) {
    super('Vector3DList', value, description);
  }
}

export class PDoubleType extends Property<PDouble> {
  constructor(value: PDouble, description?: string) {
    super('PDouble', value, description);
  }
}

export class PIntType extends Property<PInt> {
  constructor(value: PInt, description?: string) {
    super('PInt', value, description);
  }
}

export class Point2dType extends Property<{x: number, y: number}> {
  constructor(value: {x: number, y: number}, description?: string) {
    super('Point2d', value, description);
  }
}

export class Pose2dType extends Property<Pose2D> {
  constructor(value: Pose2D, description?: string) {
    super('Point2D', value, description);
  }
}

export interface ROI2DRect {
  center: { x: number; y: number }
  height: number;
  width: number;
}

export class ROI2DRectType extends Property<ROI2DRect> {
  constructor(value: ROI2DRect, description?: string) {
    super('ROI2DRect', value, description);
  }
}

export interface ROI2DRotatedRect {
  pose: { x: number; y: number; theta: number; }
  height: number;
  width: number;
}

export class ROI2DRotatedRectType extends Property<ROI2DRotatedRect> {
  constructor(value: ROI2DRotatedRect, description?: string) {
    super('ROI2DRotatedRect', value, description);
  }
}

export class PButtonColorRangeType extends Property<PButtonColorRange> {
  constructor(value: PButtonColorRange, description?: string) {
    super('PButtonColorRange', value, description)
  }
}
