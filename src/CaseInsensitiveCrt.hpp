#pragma once
#include <cstring>
// _stricmp comes from the Windows CRT; other platforms must provide it.
#if !defined(_WIN32)
extern "C" int _stricmp(const char*, const char*);
#endif
