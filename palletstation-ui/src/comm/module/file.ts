import { BoolType, StringListType, StringType } from '../property';
import { callTask } from './task';

interface RootRes {
  path: StringType;
}

/**
 * 获取文件夹下所有文件（不递归）
 * @param path 文件夹路径
 * @returns 
 */
export function requestDirectory(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask<{folder: StringListType, file: StringListType}>('RequestDirectory', params);
}

export function requestDirectoryDetail(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask('RequestDirectoryDetail', params);
}

/**
 * 获创建文件夹
 * @param path 文件夹路径
 */
export function createDirectory(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask('CreateDirectory', params);
}

/**
 * 删除文件夹
 * @param path 文件夹路径
 */
export function deleteDirectory(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask('DeleteDirectory', params);
}

/**
 * 重命名文件夹
 * @param path 文件夹路径
 * @param target 新的路径
 */
export function renameDirectory(path: string, target: string) {
  const params = {
    path: new StringType(path),
    target: new StringType(target),
  };

  return callTask('RenameDirectory', params);
}

/**
 * 复制文件夹
 * @param path 文件路径
 * @param target 目标路径
 */
export function copyFile(path: string, target: string) {
  const params = {
    path: new StringType(path),
    target: new StringType(target),
  };

  return callTask('CopyFile', params);
}

/**
 * 删除文件
 * @param path 文件路径
 */
export function deleteFile(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask('DeleteFile', params);
}

/**
 * 写文件
 * @param path 文件路径
 * @param data 文件内容
 */
export function writeFile(path: string, data: string) {
  const params = {
    path: new StringType(path),
    data: new StringType(data),
  };

  return callTask('WriteFile', params);
}

/**
 * append方式写文件
 * @param path 文件路径
 * @param data 文件内容
 */
export function appendFile(path: string, data: string) {
  const params = {
    path: new StringType(path),
    data: new StringType(data),
  };

  return callTask('AppendFile', params);
}

/**
 * 重命名文件
 * @param path 文件路径
 * @param target 目标文件路径
 */
export function renameFile(path: string, target: string) {
  const params = {
    path: new StringType(path),
    target: new StringType(target),
  };

  return callTask('RenameFile', params);
}

/**
 * 读取文件内容
 * @param path 文件路径
 */
export function readFile(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask<{ data: StringType }>('ReadFile', params);
}

/**
 * 文件是否存在
 * @param path 文件路径
 */
export function fileIsExist(path: string) {
  const params = {
    path: new StringType(path),
  };

  return callTask<{ exist: BoolType }>('FileIsExist', params);
}

/**
 * 导出文件夹
 * @param path 文件夹路径
 * @param target 目标位置
 */
export function exportDirectory(path: string, target: string) {
  const params = {
    path: new StringType(path),
    target: new StringType(target),
  };

  return callTask('ExportDirectory', params);
}

/**
 * 导入压缩文件，解压到目标位置
 * @param path 文件路径
 * @param target 目标位置
 */
export function importCompressedFile(path: string, target: string) {
  const params = {
    path: new StringType(path),
    target: new StringType(target),
  };

  return callTask('ImportCompressedFile', params);
}

/**
 * 获取根路径
 */
export function getRootPath() {
  return callTask<RootRes>('GetRootPath')
}