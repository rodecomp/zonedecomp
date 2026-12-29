// CZoneProcessLocalConfigMgr: ZoneProcess.Local.Config.lua's SetZsvrID and SetCharacterCount (the count kept within
// 30 and 2000). MakeFormatString is the Lua loaders' copy-pasted helper: the base build's ICF keeps CCookingSystem's
// copy, and Init's EH handler is CCookingSystem::LoadLuaFile's (identical).
#include "AegisBuilds.h"
#include "CZoneProcessLocalConfigMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CZoneProcessLocalConfigMgr* CZoneProcessLocalConfigMgr::m_cpSelf = NULL;

namespace
{
std::string MakeFormatString(const char* in_szFormat, ...)
{
	char buffer[2048 + 1] = { 0 };
	va_list va;
	va_start(va, in_szFormat);
	_vsnprintf(buffer, 2048, in_szFormat, va);
	va_end(va);
	return buffer;
}
}

// OFFSET: 0x0068CBE1
// FUNCTION: fn_16371
CZoneProcessLocalConfigMgr::CZoneProcessLocalConfigMgr()
	: m_bOK(false), m_ZSID(-1), m_MaxCharacterCount(2500)
{
	m_bOK = true;
}

// OFFSET: 0x0068CBF9
// FUNCTION: fn_16372
CZoneProcessLocalConfigMgr::~CZoneProcessLocalConfigMgr()
{
}

// OFFSET: 0x0068CC22
// FUNCTION: fn_16374
bool CZoneProcessLocalConfigMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CZoneProcessLocalConfigMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x0068CC8C
// FUNCTION: fn_16375
void CZoneProcessLocalConfigMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0068CEDA
// FUNCTION: fn_16378
extern "C" int ZoneProcessLocalConfigMgr_SetZsvrID(lua_State* L)
{
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("[SetZsvrID]argment is must number").c_str());
		return 2;
	}

	int zsid = static_cast<int>(lua_tonumber(L, -1));
	InstanceCZoneProcessLocalConfigMgr()->SetZSID(zsid);
	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x0068CE2F
// FUNCTION: fn_16377
extern "C" int ZoneProcessLocalConfigMgr_SetMaxCharacterCount(lua_State* L)
{
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("[SetCharacterCount] argment is must number").c_str());
		return 2;
	}

	int count = static_cast<int>(lua_tonumber(L, -1));
	count = count < 30 ? 30 : count;
	count = count < 2500 ? count : 2500;
	InstanceCZoneProcessLocalConfigMgr()->SetMaxCharacterCount(count);
	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x0068CCA4
// FUNCTION: fn_16376
bool CZoneProcessLocalConfigMgr::Init()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "SetZsvrID", ZoneProcessLocalConfigMgr_SetZsvrID);
	lua_register(luaState, "SetCharacterCount", ZoneProcessLocalConfigMgr_SetMaxCharacterCount);

	if (luaL_loadfile(luaState, "ZoneProcess.Local.Config.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CZoneProcessLocalConfigMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CZoneProcessLocalConfigMgr", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CZoneProcessLocalConfigMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CZoneProcessLocalConfigMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "CZoneProcessLocalConfigMgr", MB_OK);
		return false;
	}

	return true;
}
