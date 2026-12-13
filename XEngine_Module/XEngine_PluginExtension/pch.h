// pch.h: 这是预编译标头文件。
// 下方列出的文件仅编译一次，提高了将来生成的生成性能。
// 这还将影响 IntelliSense 性能，包括代码完成和许多代码浏览功能。
// 但是，如果此处列出的文件中的任何一个在生成之间有更新，它们全部都将被重新编译。
// 请勿在此处添加要频繁更新的文件，这将使得性能优势无效。

#ifndef PCH_H
#define PCH_H
#ifdef _MSC_BUILD
// 添加要在此处预编译的标头
#define _CRT_SECURE_NO_WARNINGS
#include "framework.h"
#include <tchar.h>
//#define _XENGINE_BUILD_SWITCH_LUA
#ifdef _XENGINE_BUILD_SWITCH_LUA
#include <luajit/lua.hpp>
#endif
#else
#include <dlfcn.h>
#ifdef _XENGINE_BUILD_SWITCH_LUA
#include <lua.hpp>
#endif
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <list>
#include <thread>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>
using namespace std;
#include <XEngine_Include/XEngine_CommHdr.h>
#include <XEngine_Include/XEngine_Types.h>
#include <XEngine_Include/XEngine_ProtocolHdr.h>
#include <XEngine_Include/XEngine_BaseLib/BaseLib_Define.h>
#include <XEngine_Include/XEngine_BaseLib/BaseLib_Error.h>
#include "PluginExtension_Define.h"
#include "PluginExtension_Error.h"
/********************************************************************
//    Created:     2026/01/27  15:25:15
//    File Name:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension\pch.h
//    File Path:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension
//    File Base:   pch
//    File Ext:    h
//    Project:     XEngine
//    Author:      qyt
//    Purpose:     插件核心公有头文件
//    History:
*********************************************************************/
extern bool PluginExtension_IsErrorOccur;
extern XLONG PluginExtension_dwErrorCode;


#ifdef _MSC_BUILD
#pragma comment(lib,"XEngine_BaseLib/XEngine_BaseLib")
#define XFreeModule FreeLibrary
#else
#define XFreeModule dlclose
#endif

#endif //PCH_H