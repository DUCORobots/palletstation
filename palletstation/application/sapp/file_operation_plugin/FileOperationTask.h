#ifndef SAPP_FILE_OPERATION_TASK_H
#define SAPP_FILE_OPERATION_TASK_H
#include <string>
#include "task/ShortTask.h"
#include "file_operation_plugin/FileOperationPlugin.h"
#include "s/common/Core/Log.h"
namespace  sapp{
class RequestDirectory:public ShortTask
{
public:
    RequestDirectory():ShortTask("RequestDirectory"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RequestDirectory>(new RequestDirectory(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "RequestDirectory:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();
private:
    std::vector<std::string > _folder;
    std::vector<std::string > _file;
    std::string _path;



};

class CreateDirectory:public ShortTask
{
public:
    CreateDirectory():ShortTask("CreateDirectory"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<CreateDirectory>(new CreateDirectory(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "CreateDirectory:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

private:
    std::string _path;



};

class DeleteDirectory:public ShortTask
{
public:
    DeleteDirectory():ShortTask("DeleteDirectory"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<DeleteDirectory>(new DeleteDirectory(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "DeleteDirectory:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

private:
    std::string _path;




};

class RenameDirectory:public ShortTask
{
public:
    RenameDirectory():ShortTask("RenameDirectory"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RenameDirectory>(new RenameDirectory(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "RenameDirectory:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;
    std::string _target;


};

class CopyFile:public ShortTask
{
public:
    CopyFile():ShortTask("CopyFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<CopyFile>(new CopyFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "CopyFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;
    std::string _target;

};

class DeleteFile:public ShortTask
{
public:
    DeleteFile():ShortTask("DeleteFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<DeleteFile>(new DeleteFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "DeleteFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;


};

class WriteFile:public ShortTask
{
public:
    WriteFile():ShortTask("WriteFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<WriteFile>(new WriteFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "WriteFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;
    std::string _data;


};

class AppendFile:public ShortTask
{
public:
    AppendFile():ShortTask("AppendFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<AppendFile>(new AppendFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "AppendFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);
    virtual int handleInput();
private:
    std::string _path;
    std::string _data;


};

class RenameFile:public ShortTask
{
public:
    RenameFile():ShortTask("RenameFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RenameFile>(new RenameFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "RenameFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);
    virtual int handleInput();
private:
    std::string _path;
    std::string _target;


};

class ReadFile:public ShortTask
{
public:
    ReadFile():ShortTask("ReadFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ReadFile>(new ReadFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "ReadFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    std::string _path="";
    std::string _data="";


};

class FileIsExist:public ShortTask
{
public:
    FileIsExist():ShortTask("FileIsExist"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<FileIsExist>(new FileIsExist(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "FileIsExist:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();

private:
    std::string _path="";
    bool _exist="";


};

class ExportDirectory:public ShortTask
{
public:
    ExportDirectory():ShortTask("ExportDirectory"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ExportDirectory>(new ExportDirectory(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "ExportDirectory:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;
    std::string _target;

};

class ImportCompressedFile:public ShortTask
{
public:
    ImportCompressedFile():ShortTask("ImportCompressedFile"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<ImportCompressedFile>(new ImportCompressedFile(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "ImportCompressedFile:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();
private:
    std::string _path;
    std::string _target;



};

class RequestDirectoryDetail:public ShortTask
{
public:
    RequestDirectoryDetail():ShortTask("RequestDirectoryDetail"){}

    std::shared_ptr<Task>copy()
    {
        return std::shared_ptr<RequestDirectoryDetail>(new RequestDirectoryDetail(*this));
    }

    std::string getDescribe() {
        fmt::memory_buffer des;
        fmt::format_to(des, "RequestDirectoryDetail:FileOperation task:Project name:{}", s::common::Log::current_project);
        return fmt::to_string(des);
    }

    virtual void run(void* arg);

    virtual int handleInput();

    virtual int handleOutput();
private:
     std::vector<FileOperationPlugin::FileStat> _stat;
     std::string _path;



};


}

#endif




