#pragma once
#ifdef _WIN32
// 构建动态库
#ifdef ZEPPLIN_SHARED
// 构建 Zepplin.dll
#ifdef ZEPPLIN_BUILD
#define ZEPPLIN_API __declspec(dllexport)
// 使用 Zepplin.dll
#else
#define ZEPPLIN_API __declspec(dllimport)
#endif

#elif ZEPPLIN_BUILD
// 构建静态库
#define ZEPPLIN_API
#else
#define ZEPPLIN_API
#endif
// 非 Windows 平台
#else
#define ZEPPLIN_API
#endif