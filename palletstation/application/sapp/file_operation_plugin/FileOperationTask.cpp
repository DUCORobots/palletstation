#include "FileOperationTask.h"
#include "FileOperationPlugin.h"
#include <iostream>
#include "s/common/Core/PropertyList.h"
using namespace s::common;
namespace  sapp{

void RequestDirectory::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->requestDirectory(_path,_folder,_file))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int RequestDirectory::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;

}

int RequestDirectory::handleOutput()
{
    std::shared_ptr<Property<std::vector<std::string>> >folder_p=std::make_shared<Property<std::vector<std::string>>>("folder","",_folder);
    std::shared_ptr<Property<std::vector<std::string>> >file_p=std::make_shared<Property<std::vector<std::string>>>("file","",_file);
    this->getOutputList()->add(folder_p);
    this->getOutputList()->add(file_p);
    return 0;

}

void CreateDirectory::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->createDirectory(_path))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);

}

int CreateDirectory::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;


}



void DeleteDirectory::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->deleteDirectory(_path))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int DeleteDirectory::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;


}

void RenameDirectory::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->renameDirectory(_path,_target))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int RenameDirectory::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _target=this->getInputList()->get<std::string>("target");
    return 0;

}

void CopyFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->copyFile(_path,_target))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int CopyFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _target=this->getInputList()->get<std::string>("target");
    return 0;

}

void DeleteFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->deleteFile(_path))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int DeleteFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;


}

void WriteFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->writeFile(_path,_data))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int WriteFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _data=this->getInputList()->get<std::string>("data");
    return 0;

}

void AppendFile::run(void *arg)
{
    //std::cout<<"no"<<std::endl;

    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
    {
        //std::cout<<"no"<<std::endl;
        return;
    }
    if(0==plug->appendFile(_path,_data))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int AppendFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _data=this->getInputList()->get<std::string>("data");
    return 0;

}

void RenameFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->renameFile(_path,_target))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int RenameFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _target=this->getInputList()->get<std::string>("target");
    return 0;

}

void ReadFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->readFile(_path,_data))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int ReadFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;


}

int ReadFile::handleOutput()
{
    std::shared_ptr<Property<std::string >>data_p=std::make_shared<Property<std::string>>("data","",_data);
    this->getOutputList()->add(data_p);
    return 0;

}

void FileIsExist::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->fileIsExist(_path))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int FileIsExist::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;


}

int FileIsExist::handleOutput()
{
    std::shared_ptr<Property<bool>>exist_p=std::make_shared<Property<bool>>("exist","",_exist);
    this->getOutputList()->add(exist_p);
    return 0;


}

void ExportDirectory::run(void *arg)
{
    std::cout<<"ExportDirectory run "<<std::endl;

    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->exportDirectory(_path,_target))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int ExportDirectory::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _target=this->getInputList()->get<std::string>("target");
    return 0;

}

void ImportCompressedFile::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->importCompressedFile(_path,_target))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int ImportCompressedFile::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    _target=this->getInputList()->get<std::string>("target");
    return 0;

}

void RequestDirectoryDetail::run(void *arg)
{
    std::shared_ptr<FileOperationPlugin> plug=std::static_pointer_cast<FileOperationPlugin>(this->getPlugin());
    if(!plug)
        return;

    if(0==plug->requestDirectoryDetail(_path,_stat))
    {
        this->setToEnd(StateTask::kStFinished);
        return;
    }
    this->setToEnd(StateTask::kStError);
}

int RequestDirectoryDetail::handleInput()
{
    _path=this->getInputList()->get<std::string>("path");
    return 0;
}

int RequestDirectoryDetail::handleOutput()
{
   PropertyList::Ptr list=std::make_shared<PropertyList>("list");
   for(int i=0;i<_stat.size();i++)
   {
     PropertyMap::Ptr m=std::make_shared<PropertyMap>(_stat[i].file);
     if(_stat[i].s.st_mode & S_IFDIR)
     {
         m->add("type","",0);
     }else {
         m->add("type","",1);
     }
     m->add("size","",(int)_stat[i].s.st_size);
     m->add("ctime","",(int)_stat[i].s.st_ctim.tv_sec);
     m->add("mtime","",(int)_stat[i].s.st_mtim.tv_sec);
     list->add(_stat[i].file,"",m);
   }
   this->getOutputList()->add("list","",list);
   return 0;

}




































}
