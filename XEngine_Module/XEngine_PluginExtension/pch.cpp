#include "pch.h"
#include "PluginExtension_LibCore/PluginExtension_LibCore.h"
#include "PluginExtension_LuaCore/PluginExtension_LuaCore.h"
#include "PluginExtension_Loader/PluginExtension_Loader.h"
/********************************************************************
//    Created:     2026/01/27  15:36:26
//    File Name:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension\pch.cpp
//    File Path:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension
//    File Base:   pch
//    File Ext:    cpp
//    Project:     XEngine
//    Author:      qyt
//    Purpose:     插件核心导出函数实现
//    History:
*********************************************************************/
bool PluginExtension_IsErrorOccur = false;
XLONG PluginExtension_dwErrorCode = 0;
//////////////////////////////////////////////////////////////////////////
CPluginExtension_LibCore m_PluginLib;
CPluginExtension_LuaCore m_PluginLua;
CPluginExtension_Loader m_PluginLoader;
//////////////////////////////////////////////////////////////////////////
//                       导出函数实现
//////////////////////////////////////////////////////////////////////////
extern "C" XLONG PluginExtension_GetLastError(int* pInt_SysError)
{
	if (NULL != pInt_SysError)
	{
		*pInt_SysError = errno;
	}
	return PluginExtension_dwErrorCode;
}
/*********************************************************************************
*                        插件框架导出函数定义                                       *
*********************************************************************************/
extern "C" bool PluginExtension_LibCore_Init()
{
	return m_PluginLib.PluginExtension_LibCore_Init();
}
extern "C" bool PluginExtension_LibCore_Insert(XNETHANDLE* pxhModule, LPCXSTR lpszPluginFile, XENGINE_PLUGINPARAM* pSt_PluginParameter)
{
	return m_PluginLib.PluginExtension_LibCore_Insert(pxhModule, lpszPluginFile, pSt_PluginParameter);
}
extern "C" bool PluginExtension_LibCore_Delete(XNETHANDLE xhModule)
{
	return m_PluginLib.PluginExtension_LibCore_Delete(xhModule);
}
extern "C" int PluginExtension_LibCore_RegisterType(XNETHANDLE xhModule)
{
	return m_PluginLib.PluginExtension_LibCore_RegisterType(xhModule);
}
extern "C" bool PluginExtension_LibCore_Exec(XNETHANDLE xhModule, XCHAR* ptszMsgBuffer, int* pInt_MsgLen, LPCXSTR lpszMsgBufer, int nMsgLen, XCHAR*** pppInputParameters, int nInputPCount, XCHAR*** pppOutputParameters, int* pInt_OutputPCount)
{
	return m_PluginLib.PluginExtension_LibCore_Exec(xhModule, ptszMsgBuffer, pInt_MsgLen, lpszMsgBufer, nMsgLen, pppInputParameters, nInputPCount, pppOutputParameters, pInt_OutputPCount);
}
extern "C" bool PluginExtension_LibCore_Exec2(XNETHANDLE xhModule, XHANDLE*** pppInhBuffer, XHANDLE*** pppOuthBuffer, int* pInt_ListCount)
{
	return m_PluginLib.PluginExtension_LibCore_Exec2(xhModule, pppInhBuffer, pppOuthBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_LibCore_Exec3(XNETHANDLE xhModule, XHANDLE phBuffer, XHANDLE*** ppphBuffer, int* pInt_ListCount)
{
	return m_PluginLib.PluginExtension_LibCore_Exec3(xhModule, phBuffer, ppphBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_LibCore_Get(XNETHANDLE xhModule, XCHAR* ptszPluginFile, XCHAR* ptszPluginName, XCHAR* ptszPluginVersion, XCHAR* ptszPluginAuthor, XCHAR* ptszPluginDesc)
{
	return m_PluginLib.PluginExtension_LibCore_Get(xhModule, ptszPluginFile, ptszPluginName, ptszPluginVersion, ptszPluginAuthor, ptszPluginDesc);
}
extern "C" bool PluginExtension_LibCore_Destroy()
{
	return m_PluginLib.PluginExtension_LibCore_Destroy();
}
/*********************************************************************************
*                        LUA插件框架导出函数定义                                 *
*********************************************************************************/
extern "C" bool PluginExtension_Loader_Init()
{
	return m_PluginLoader.PluginExtension_Loader_Init();
}
extern "C" bool PluginExtension_LuaCore_Init()
{
	return m_PluginLua.PluginExtension_LuaCore_Init();
}
extern "C" bool PluginExtension_LuaCore_Insert(XNETHANDLE* pxhModule, LPCXSTR lpszPluginFile, XENGINE_PLUGINPARAM* pSt_PluginParameter)
{
	return m_PluginLua.PluginExtension_LuaCore_Insert(pxhModule, lpszPluginFile, pSt_PluginParameter);
}
extern "C" bool PluginExtension_LuaCore_Delete(XNETHANDLE xhModule)
{
	return m_PluginLua.PluginExtension_LuaCore_Delete(xhModule);
}
extern "C" int PluginExtension_LuaCore_RegisterType(XNETHANDLE xhModule)
{
	return m_PluginLua.PluginExtension_LuaCore_RegisterType(xhModule);
}
extern "C" bool PluginExtension_LuaCore_Exec(XNETHANDLE xhModule, XCHAR* ptszMsgBuffer, int* pInt_MsgLen, LPCXSTR lpszMsgBufer, int nMsgLen, XCHAR*** pppInputParameters, int nInputPCount, XCHAR*** pppOutputParameters, int* pInt_OutputPCount)
{
	return m_PluginLua.PluginExtension_LuaCore_Exec(xhModule, ptszMsgBuffer, pInt_MsgLen, lpszMsgBufer, nMsgLen, pppInputParameters, nInputPCount, pppOutputParameters, pInt_OutputPCount);
}
extern "C" bool PluginExtension_LuaCore_Exec2(XNETHANDLE xhModule, XHANDLE*** pppInhBuffer, XHANDLE*** pppOuthBuffer, int* pInt_ListCount)
{
	return m_PluginLua.PluginExtension_LuaCore_Exec2(xhModule, pppInhBuffer, pppOuthBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_LuaCore_Exec3(XNETHANDLE xhModule, XHANDLE phBuffer, XHANDLE*** ppphBuffer, int* pInt_ListCount)
{
	return m_PluginLua.PluginExtension_LuaCore_Exec3(xhModule, phBuffer, ppphBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_LuaCore_Get(XNETHANDLE xhModule, XCHAR* ptszPluginFile, XCHAR* ptszPluginName, XCHAR* ptszPluginVersion, XCHAR* ptszPluginAuthor, XCHAR* ptszPluginDesc)
{
	return m_PluginLua.PluginExtension_LuaCore_Get(xhModule, ptszPluginFile, ptszPluginName, ptszPluginVersion, ptszPluginAuthor, ptszPluginDesc);
}
extern "C" bool PluginExtension_LuaCore_Destroy()
{
	return m_PluginLua.PluginExtension_LuaCore_Destroy();
}
/*********************************************************************************
*                        加载器导出函数定义                                      *
*********************************************************************************/
extern "C" bool PluginExtension_Loader_Insert(LPCXSTR lpszModuleName, int nType, XENGINE_PLUGINPARAM* pSt_PluginParameter)
{
	return m_PluginLoader.PluginExtension_Loader_Insert(lpszModuleName, nType, pSt_PluginParameter);
}
extern "C" bool PluginExtension_Loader_Delete(LPCXSTR lpszModuleName, int nType)
{
	return m_PluginLoader.PluginExtension_Loader_Delete(lpszModuleName, nType);
}
extern "C" bool PluginExtension_Loader_Find(LPCXSTR lpszMethodName, int* pInt_Type)
{
	return m_PluginLoader.PluginExtension_Loader_Find(lpszMethodName, pInt_Type);
}
extern "C" bool PluginExtension_Loader_List(XCHAR*** pppszListStr, int* pInt_ListCount)
{
	return m_PluginLoader.PluginExtension_Loader_List(pppszListStr, pInt_ListCount);
}
extern "C" int PluginExtension_Loader_RegisterType(LPCXSTR lpszMethodName)
{
	return m_PluginLoader.PluginExtension_Loader_RegisterType(lpszMethodName);
}
extern "C" bool PluginExtension_Loader_Get(LPCXSTR lpszModuleFile, XCHAR* ptszPluginFile, XCHAR* ptszPluginName, XCHAR* ptszPluginVersion, XCHAR* ptszPluginAuthor, XCHAR* ptszPluginDesc)
{
	return m_PluginLoader.PluginExtension_Loader_Get(lpszModuleFile, ptszPluginFile, ptszPluginName, ptszPluginVersion, ptszPluginAuthor, ptszPluginDesc);
}
extern "C" bool PluginExtension_Loader_GetForModule(LPCXSTR lpszMethodName, XCHAR* ptszPluginFile, XCHAR* ptszPluginName, XCHAR* ptszPluginVersion, XCHAR* ptszPluginAuthor, XCHAR* ptszPluginDesc)
{
	return m_PluginLoader.PluginExtension_Loader_GetForModule(lpszMethodName, ptszPluginFile, ptszPluginName, ptszPluginVersion, ptszPluginAuthor, ptszPluginDesc);
}
extern "C" bool PluginExtension_Loader_Exec(LPCXSTR lpszMethodName, XCHAR* ptszMsgBuffer, int* pInt_MsgLen, LPCXSTR lpszMsgBufer, int nMsgLen, XCHAR*** pppInputParameters, int nInputPCount, XCHAR*** pppOutputParameters, int* pInt_OutputPCount)
{
	return m_PluginLoader.PluginExtension_Loader_Exec(lpszMethodName, ptszMsgBuffer, pInt_MsgLen, lpszMsgBufer, nMsgLen, pppInputParameters, nInputPCount, pppOutputParameters, pInt_OutputPCount);
}
extern "C" bool PluginExtension_Loader_Exec2(LPCXSTR lpszMethodName, XHANDLE*** pppInhBuffer, XHANDLE*** pppOuthBuffer, int* pInt_ListCount)
{
	return m_PluginLoader.PluginExtension_Loader_Exec2(lpszMethodName, pppInhBuffer, pppOuthBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_Loader_Exec3(LPCXSTR lpszMethodName, XHANDLE phBuffer, XHANDLE*** ppphBuffer, int* pInt_ListCount)
{
	return m_PluginLoader.PluginExtension_Loader_Exec3(lpszMethodName, phBuffer, ppphBuffer, pInt_ListCount);
}
extern "C" bool PluginExtension_Loader_Destory()
{
	return m_PluginLoader.PluginExtension_Loader_Destory();
}