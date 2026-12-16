#pragma once
#include <cwchar>
// Declarations of the secure wide-string CRT calls for non-Windows hosts.
#if !defined(_WIN32)
extern "C" int wcscpy_s(wchar_t*, std::size_t, const wchar_t*);
extern "C" int wcscat_s(wchar_t*, std::size_t, const wchar_t*);
#endif
