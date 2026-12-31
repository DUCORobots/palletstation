import { defineStore } from "pinia";
import * as ProjectAPI from '@/comm/module/project'

interface Project {
  name: string;
  description: string;
  created: number;
}

interface ProjectConfig {
  projects: Project[];
}

export const useProjectStore = defineStore('project', {
  state: () => ({
    projects: []
  }),
  actions: {
    updateProject() {
      return ProjectAPI.GetProjectList().then(res => {
        // console.log(res)
        const list = res.property_out.value.list.value.projectList
        const l = list.sort((a,b) => {
          if(a.name < b.name) return -1;
          if(a.name > b.name) return 1;
          return 0
        })
        
        this.projects = l
      })
    },
    createProject(name: string) {
      return ProjectAPI.CreateProject(name).then(() => {
        this.updateProject()
      })
    },
    deleteProject(name: string) {
      const index = this.projects.findIndex(x => x.name === name)
      return ProjectAPI.DeleteProject(name).then(() => {
        this.projects.splice(index, 1)
      })
    },
    renameProject(name: string, newName: string) {
      const index = this.projects.findIndex(x => x.name === name)
      return ProjectAPI.RenameProject(name, newName).then(() => {
        this.projects[index].name = newName
      })
    },
    editDescription(name: string, description: string) {
      const index = this.projects.findIndex(x => x.name === name)
      return ProjectAPI.EditProjectInfo(name, description).then(() => {
        this.projects[index].description = description
      })
    },
    copyProject(name: string, target: string) {
      return ProjectAPI.CopyProject(name, target).then(() => {
        this.updateProject()
      })
    }
  }
})