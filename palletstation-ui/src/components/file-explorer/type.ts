export interface FileExplorerOptions {
  root?: string;
  title?: string;
  confirmButtonText?: string;
  cancelButtonText?: string;
  showCancelButton?: boolean;
  showConfirmButton?: boolean;
  accept?: string | string[];
  dirOnly?: boolean;
  mode: number;
  useExternal?: boolean;
  useSystem?: boolean;
  rwMode?: string;
  deep?: number;
  suffix?: string;
  defaultName?: string;
}



export const FileMode = {
  General: 0,
  FileRead: 1,
  FileWrite: 2,
  FolderRead: 3,
  FolderWrite: 4
}

export interface DuplicateOptions {
  name?: string;
  list?: string[];
  cancel: ()=>void;
  replace?: ()=>void;
  rename: (name: string)=>void;
  hintStr?: string;
  showOverwriteButton?: boolean;
  showRenameButton?: boolean;
  overwriteButtonText?: string;
  renameButtonText?: string;
  cancelButtonText?: string;
}
