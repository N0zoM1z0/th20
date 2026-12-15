#pragma once
// Win32 file API declarations. On non-Windows hosts these are stubs with the
// same 32-bit DWORD widths and argument order.
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#define TH20_FILE_NATIVE_NAME(path) (path).c_str()
#else
#include <cstdint>
using DWORD=std::uint32_t;
using LONG=std::int32_t;
using HANDLE=void*;
using LPWSTR=wchar_t*;
inline HANDLE const INVALID_HANDLE_VALUE=reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(-1));
inline constexpr DWORD GENERIC_WRITE=0x40000000, FILE_SHARE_READ=1,
    CREATE_ALWAYS=2, FILE_ATTRIBUTE_NORMAL=0x80, GENERIC_READ=0x80000000,
    OPEN_EXISTING=3, OPEN_ALWAYS=4, FILE_FLAG_SEQUENTIAL_SCAN=0x08000000,
    FILE_CURRENT=1, FILE_END=2;
extern "C" {
HANDLE CreateFileW(const wchar_t*, DWORD, DWORD, void*, DWORD, DWORD, HANDLE);
int WriteFile(HANDLE, const void*, DWORD, DWORD*, void*);
int ReadFile(HANDLE, void*, DWORD, DWORD*, void*);
DWORD GetFileSize(HANDLE, DWORD*);
DWORD SetFilePointer(HANDLE, LONG, LONG*, DWORD);
DWORD GetCurrentDirectoryW(DWORD, wchar_t*);
DWORD GetModuleFileNameW(HANDLE, wchar_t*, DWORD);
int MultiByteToWideChar(unsigned, DWORD, const char*, int, wchar_t*, int);
int CloseHandle(HANDLE);
DWORD GetLastError();
DWORD FormatMessageW(DWORD, const void*, DWORD, DWORD, LPWSTR, DWORD, void*);
void* LocalFree(void*);
}
// Non-Windows paths store char; convert to wide strings at the OS call.
#define TH20_FILE_NATIVE_NAME(path) (path).wstring().c_str()
#endif
