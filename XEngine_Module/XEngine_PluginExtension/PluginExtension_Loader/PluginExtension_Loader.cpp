#include "pch.h"
#include "PluginExtension_Loader.h"
/********************************************************************
//    Created:     2026/01/27  15:26:09
//    File Name:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension\PluginExtension_Loader\PluginExtension_Loader.cpp
//    File Path:   D:\XEngine_OPenSource\XEngine_Module\XEngine_PluginExtension\PluginExtension_Loader
//    File Base:   PluginExtension_Loader
//    File Ext:    cpp
//    Project:     XEngine
//    Author:      qyt
//    Purpose:     插件加载工具
//    History:
*********************************************************************/
CPluginExtension_Loader::CPluginExtension_Loader()
{
}
CPluginExtension_Loader::~CPluginExtension_Loader()
{
}
//////////////////////////////////////////////////////////////////////////
//                       公有函数
//////////////////////////////////////////////////////////////////////////
/********************************************************************
函数名称：PluginExtension_Loader_Init
函数功能：初始化插件加载器
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Init()
{
	PluginExtension_LibCore_Init();
	PluginExtension_LuaCore_Init();

	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_Insert
函数功能：插入一个模块到加载器
 参数.一：lpszModuleName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：插件路径
 参数.二：nType
  In/Out：In
  类型：整数型
  可空：N
  意思：0为lib,1为lua
 参数.三：pSt_PluginParameter
  In/Out：In
  类型：数据结构指针
  可空：Y
  意思：输入插件初始化参数
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Insert(LPCXSTR lpszModuleName, int nType, XENGINE_PLUGINPARAM* pSt_PluginParameter /* = NULL */)
{
    PluginExtension_IsErrorOccur = false;

    if (NULL == lpszModuleName)
    {
        PluginExtension_IsErrorOccur = true;
        PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
        return false;
    }
	PLUGINCORE_LOADER st_PluginLoader = {};

	st_PluginLoader.nType = nType;
    _tcsxcpy(st_PluginLoader.tszModuleFile, lpszModuleName);

	std::shared_lock<std::shared_mutex> stl_Lock(st_Locker);
	auto stl_Result = stl_MapLoader.insert(make_pair(st_PluginLoader.tszModuleFile, st_PluginLoader));
	if (!stl_Result.second)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NAMEEXIST;
		return false;
	}

	if (0 == nType)
	{
		if (!PluginExtension_LibCore_Insert(&stl_Result.first->second.xhToken, lpszModuleName, pSt_PluginParameter))
		{
			stl_MapLoader.erase(stl_Result.first);
			return false;
		}
		PluginExtension_LibCore_Get(stl_Result.first->second.xhToken, stl_Result.first->second.tszModuleFile, stl_Result.first->second.tszModuleName, stl_Result.first->second.tszModuleVer, stl_Result.first->second.tszModuleAuthor, stl_Result.first->second.tszModuleDesc);
	}
	else
	{
		if (!PluginExtension_LuaCore_Insert(&stl_Result.first->second.xhToken, lpszModuleName, pSt_PluginParameter))
		{
			stl_MapLoader.erase(stl_Result.first);
			return false;
		}
		PluginExtension_LuaCore_Get(stl_Result.first->second.xhToken, stl_Result.first->second.tszModuleFile, stl_Result.first->second.tszModuleName, stl_Result.first->second.tszModuleVer, stl_Result.first->second.tszModuleAuthor, stl_Result.first->second.tszModuleDesc);
	}
    return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_Delete
函数功能：卸载删除一个插件从管理器中
 参数.一：lpszModuleName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：插件路径
 参数.二：nType
  In/Out：In
  类型：整数型
  可空：N
  意思：0为lib,1为lua
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Delete(LPCXSTR lpszModuleName, int nType)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszModuleName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	std::unique_lock<std::shared_mutex> st_Lock(st_Locker);
	unordered_map<string, PLUGINCORE_LOADER>::iterator stl_MapIterator = stl_MapLoader.find(lpszModuleName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		return false;
	}
	if (0 == stl_MapIterator->second.nType)
	{
		if (!PluginExtension_LibCore_Delete(stl_MapIterator->second.xhToken))
		{
			return false;
		}
	}
	else
	{
		if (!PluginExtension_LuaCore_Delete(stl_MapIterator->second.xhToken))
		{
			return false;
		}
	}
	stl_MapLoader.erase(stl_MapIterator);
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_Find
函数功能：查找方法是否注册
 参数.一：lpszMethodName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：输入要执行的方法
 参数.二：pInt_Type
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出获取到的模块类型
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Find(LPCXSTR lpszMethodName, int* pInt_Type)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszMethodName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	st_Locker.lock_shared();
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszMethodName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}
	if (NULL != pInt_Type)
	{
		*pInt_Type = stl_MapIterator->second.nType;
	}
	st_Locker.unlock_shared();
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_List
函数功能：获取插件列表
 参数.一：pppszListStr
  In/Out：Out
  类型：三级指针
  可空：N
  意思：输出插件列表
 参数.二：pInt_ListCount
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出列表个数
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_List(XCHAR*** pppszListStr, int* pInt_ListCount)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == pppszListStr || NULL == pInt_ListCount)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	std::shared_lock<std::shared_mutex> stl_Lock(st_Locker);

	*pInt_ListCount = stl_MapLoader.size();
	BaseLib_Memory_Malloc((XPPPMEM)pppszListStr, stl_MapLoader.size(), XPATH_MID);

	int i = 0;
	for (auto stl_MapIterator = stl_MapLoader.begin(); stl_MapIterator != stl_MapLoader.end(); stl_MapIterator++, i++)
	{
		_tcsxcpy((*pppszListStr)[i], stl_MapIterator->second.tszModuleFile);
	}
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_RegisterType
函数功能：获取注册插件类型
 参数.一：lpszMethodName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：输入模块名称
返回值
  类型：整数型
  意思：返回注册类型,-1 失败
备注：
*********************************************************************/
int CPluginExtension_Loader::PluginExtension_Loader_RegisterType(LPCXSTR lpszMethodName)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszMethodName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	st_Locker.lock_shared();
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszMethodName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}
	int nRegisterTypeCount = 0;
	if (0 == stl_MapIterator->second.nType)
	{
		nRegisterTypeCount = PluginExtension_LibCore_RegisterType(stl_MapIterator->second.xhToken);
	}
	else
	{
		nRegisterTypeCount = PluginExtension_LuaCore_RegisterType(stl_MapIterator->second.xhToken);
	}
	st_Locker.unlock_shared();
	return nRegisterTypeCount;
}
/********************************************************************
函数名称：PluginExtension_LibCore_Get
函数功能：获取插件基础信息函数
 参数.一：lpszMethodName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：要操作的模块句柄
 参数.二：ptszPluginFile
  In/Out：Out
  类型：字符指针
  可空：N
  意思：模块文件路径
 参数.三：ptszPluginName
  In/Out：Out
  类型：字符指针
  可空：N
  意思：处理名称
 参数.四：ptszPluginVersion
  In/Out：Out
  类型：字符指针
  可空：N
  意思：版本号.使用x.x.x.x 格式
 参数.五：ptszPluginAuthor
  In/Out：Out
  类型：字符指针
  可空：N
  意思：作者
 参数.六：ptszPluginDesc
  In/Out：Out
  类型：字符指针
  可空：N
  意思：插件描述
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Get(LPCXSTR lpszMethodName, XCHAR* ptszPluginFile /* = NULL */, XCHAR* ptszPluginName /* = NULL */, XCHAR* ptszPluginVersion /* = NULL */, XCHAR* ptszPluginAuthor /* = NULL */, XCHAR* ptszPluginDesc /* = NULL */)
{
	PluginExtension_IsErrorOccur = false;

	bool bFound = false;
	std::shared_lock<std::shared_mutex> stl_Lock(st_Locker);
	for (auto stl_MapIterator = stl_MapLoader.begin(); stl_MapIterator != stl_MapLoader.end(); stl_MapIterator++)
	{
		if (0 == _tcsxnicmp(lpszMethodName, stl_MapIterator->second.tszModuleName, _tcsxlen(stl_MapIterator->second.tszModuleName)))
		{
			if (NULL != ptszPluginFile)
			{
				_tcsxcpy(ptszPluginFile, stl_MapIterator->second.tszModuleFile);
			}
			if (NULL != ptszPluginName)
			{
				_tcsxcpy(ptszPluginName, stl_MapIterator->second.tszModuleName);
			}
			if (NULL != ptszPluginVersion)
			{
				_tcsxcpy(ptszPluginVersion, stl_MapIterator->second.tszModuleVer);
			}
			if (NULL != ptszPluginAuthor)
			{
				_tcsxcpy(ptszPluginAuthor, stl_MapIterator->second.tszModuleAuthor);
			}
			if (NULL != ptszPluginDesc)
			{
				_tcsxcpy(ptszPluginDesc, stl_MapIterator->second.tszModuleDesc);
			}
			bFound = true;
			break;
		}
	}

	if (!bFound)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		return false;
	}
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_GetForModule
函数功能：通过模块名称获取模块信息
 参数.一：lpszModuleName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：要操作的模块名称
 参数.二：ptszPluginFile
  In/Out：Out
  类型：字符指针
  可空：N
  意思：模块文件路径
 参数.三：ptszPluginName
  In/Out：Out
  类型：字符指针
  可空：N
  意思：处理名称
 参数.四：ptszPluginVersion
  In/Out：Out
  类型：字符指针
  可空：N
  意思：版本号.使用x.x.x.x 格式
 参数.五：ptszPluginAuthor
  In/Out：Out
  类型：字符指针
  可空：N
  意思：作者
 参数.六：ptszPluginDesc
  In/Out：Out
  类型：字符指针
  可空：N
  意思：插件描述
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_GetForModule(LPCXSTR lpszModuleName, XCHAR* ptszPluginFile /* = NULL */, XCHAR* ptszPluginName /* = NULL */, XCHAR* ptszPluginVersion /* = NULL */, XCHAR* ptszPluginAuthor /* = NULL */, XCHAR* ptszPluginDesc /* = NULL */)
{
	PluginExtension_IsErrorOccur = false;

	std::shared_lock<std::shared_mutex> stl_Lock(st_Locker);
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszModuleName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}
	if (NULL != ptszPluginFile)
	{
		_tcsxcpy(ptszPluginFile, stl_MapIterator->second.tszModuleFile);
	}
	if (NULL != ptszPluginName)
	{
		_tcsxcpy(ptszPluginName, stl_MapIterator->second.tszModuleName);
	}
	if (NULL != ptszPluginVersion)
	{
		_tcsxcpy(ptszPluginVersion, stl_MapIterator->second.tszModuleVer);
	}
	if (NULL != ptszPluginAuthor)
	{
		_tcsxcpy(ptszPluginAuthor, stl_MapIterator->second.tszModuleAuthor);
	}
	if (NULL != ptszPluginDesc)
	{
		_tcsxcpy(ptszPluginDesc, stl_MapIterator->second.tszModuleDesc);
	}
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_Exec
函数功能：执行一次插件
 参数.一：lpszMethodName
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：输入要执行的方法
 参数.二：pppHDRList
  In/Out：In
  类型：三级指针
  可空：N
  意思：HTTP请求的URL参数列表
 参数.三：nListCount
  In/Out：In
  类型：整数型
  可空：N
  意思：输入列表个数
 参数.四：ptszMsgBuffer
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出负载的内容
 参数.五：pInt_MsgLen
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出内容大小
 参数.六：pInt_HTTPCode
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出返回的HTTPCODE值
 参数.七：lpszMsgBufer
  In/Out：In
  类型：常量字符指针
  可空：Y
  意思：输入要传递的内容
 参数.八：nMsgLen
  In/Out：In
  类型：整数型
  可空：Y
  意思：输入传递内容大小
 参数.九：pInt_HTTPCode
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出返回的HTTPCODE值
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Exec(LPCXSTR lpszMethodName, XCHAR* ptszMsgBuffer, int* pInt_MsgLen, LPCXSTR lpszMsgBufer /* = NULL */, int nMsgLen /* = 0 */, XCHAR*** pppInputParameters /* = NULL */, int nInputPCount /* = 0 */, XCHAR*** pppOutputParameters /* = NULL */, int* pInt_OutputPCount /* = NULL */)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszMethodName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	st_Locker.lock_shared();
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszMethodName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}

	if (0 == stl_MapIterator->second.nType)
	{
		if (!PluginExtension_LibCore_Exec(stl_MapIterator->second.xhToken, ptszMsgBuffer, pInt_MsgLen, lpszMsgBufer, nMsgLen, pppInputParameters, nInputPCount, pppOutputParameters, pInt_OutputPCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	else
	{
		if (!PluginExtension_LuaCore_Exec(stl_MapIterator->second.xhToken, ptszMsgBuffer, pInt_MsgLen, lpszMsgBufer, nMsgLen, pppInputParameters, nInputPCount, pppOutputParameters, pInt_OutputPCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	st_Locker.unlock_shared();
	return true;
}
bool CPluginExtension_Loader::PluginExtension_Loader_Exec2(LPCXSTR lpszMethodName, XHANDLE*** pppInhBuffer, XHANDLE*** pppOuthBuffer, int* pInt_ListCount)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszMethodName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	st_Locker.lock_shared();
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszMethodName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}
	if (0 == stl_MapIterator->second.nType)
	{
		if (!PluginExtension_LibCore_Exec2(stl_MapIterator->second.xhToken, pppInhBuffer, pppOuthBuffer, pInt_ListCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	else
	{
		if (!PluginExtension_LuaCore_Exec2(stl_MapIterator->second.xhToken, pppInhBuffer, pppOuthBuffer, pInt_ListCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	st_Locker.unlock_shared();
	return true;
}
bool CPluginExtension_Loader::PluginExtension_Loader_Exec3(LPCXSTR lpszMethodName, XHANDLE phBuffer, XHANDLE*** ppphBuffer, int* pInt_ListCount)
{
	PluginExtension_IsErrorOccur = false;

	if (NULL == lpszMethodName)
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_PARAMENT;
		return false;
	}
	st_Locker.lock_shared();
	unordered_map<string, PLUGINCORE_LOADER>::const_iterator stl_MapIterator = stl_MapLoader.find(lpszMethodName);
	if (stl_MapIterator == stl_MapLoader.end())
	{
		PluginExtension_IsErrorOccur = true;
		PluginExtension_dwErrorCode = ERROR_XENGINE_THIRDPART_PLUGIN_NOTFOUND;
		st_Locker.unlock_shared();
		return false;
	}
	if (0 == stl_MapIterator->second.nType)
	{
		if (!PluginExtension_LibCore_Exec3(stl_MapIterator->second.xhToken, phBuffer, ppphBuffer, pInt_ListCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	else
	{
		if (!PluginExtension_LuaCore_Exec3(stl_MapIterator->second.xhToken, phBuffer, ppphBuffer, pInt_ListCount))
		{
			st_Locker.unlock_shared();
			return false;
		}
	}
	st_Locker.unlock_shared();
	return true;
}
/********************************************************************
函数名称：PluginExtension_Loader_Destory
函数功能：销毁加载器
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPluginExtension_Loader::PluginExtension_Loader_Destory()
{
	PluginExtension_IsErrorOccur = false;

	PluginExtension_LibCore_Destroy();
	PluginExtension_LuaCore_Destroy();

	st_Locker.lock();
	stl_MapLoader.clear();
	st_Locker.unlock();
	return true;
}