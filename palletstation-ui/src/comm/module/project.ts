import { BoolType, StringListType, StringType, IntType, PropertyList, Property } from '../property';
import { callTask } from './task';

interface Project {
  name: string;
  modify: number;
  created: number;
  description: string;
}

interface ProjectListRes {
  list: Property<{
    projectList: Project[]
  }>
}

export function GetProjectList() {
  return callTask<ProjectListRes>('GetProjectList')
}

export function CreateProject(name: string, description='') {
  const o = {
    name: new StringType(name),
    description: new StringType(description)
  }
  return callTask('AddProject', o)
}

export function RenameProject(name: string, newName: string) {
  const o = {
    name: new StringType(name),
    newName: new StringType(newName)
  }
  return callTask('RenameProject', o)
}

export function EditProjectInfo(name: string, description: string) {
  const o = {
    name: new StringType(name),
    description: new StringType(description)
  }
  return callTask('EditProjectInfo', o)
}

export function DeleteProject(name: string) {
  const o = {
    name: new StringType(name),
  }
  return callTask('DeleteProject', o)
}

export function SwitchProject(name: string) {
  const o = {
    name: new StringType(name),
  }
  return callTask('SwitchProject', o)
}

export function SaveProject(name: string) {
  const o = {
    name: new StringType(name),
  }
  return callTask('SaveProject', o)
}

export function ExportProject(name: string, path: string) {
  const o = {
    name: new StringType(name),
    path: new StringType(path)
  }
  return callTask('ExportProject', o)
}

export function ImportProject(path: string, name='') {
  const o = {
    path: new StringType(path),
    name: new StringType(name)
  }
  return callTask('ImportProject', o)
}

export function CopyProject(name: string, target: string) {
  const o = {
    name: new StringType(name),
    target: new StringType(target)
  }
  return callTask('CopyProject', o)
}