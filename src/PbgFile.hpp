#pragma once
#include <cstdint>
#include "Win32FileApi.hpp"

// Class names come from RTTI; operation and field names are inferred.
namespace Pbg {
class IFile {
public:
    IFile();
    virtual bool open(const char*, const char*)=0;
    virtual void close()=0;
    virtual std::uint32_t read(void*, std::uint32_t)=0;
    virtual bool write(const void*, std::uint32_t)=0;
    virtual std::uint32_t position()=0;
    virtual std::uint32_t size()=0;
    virtual bool seek(std::int32_t, std::uint32_t)=0;
    virtual ~IFile();
};
class File : public IFile {
public:
    File();
    bool open(const char*, const char*) override;
    void close() override;
    std::uint32_t read(void*, std::uint32_t) override;
    bool write(const void*, std::uint32_t) override;
    std::uint32_t position() override;
    std::uint32_t size() override;
    bool seek(std::int32_t, std::uint32_t) override;
    ~File() override;
    void* read_buffer(std::uint32_t maximum_size);
    HANDLE handle;
    DWORD access;
};
static_assert(sizeof(void*)!=4 || sizeof(File)==12);
// Converts a CP932 name to a wide path with the module prefix.
void convert_filename(wchar_t* destination,const char* name);
} // namespace Pbg
