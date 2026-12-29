// CScriptMobTombInfo: MobTomb.lua's SetMobTombInfo takes the tomb NPC's name and its three dialog lines. MakeFormatString
// is the Lua loaders' copy-pasted helper: the base build's ICF keeps CCookingSystem's copy. "argment 2st"... are
// Gravity's.
#include "MobTombInfo.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CScriptMobTombInfo* CScriptMobTombInfo::m_cpSelf = NULL;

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

// OFFSET: 0x0053C58A
// FUNCTION: fn_06606
extern "C" int LoadMobTomb(lua_State* L)
{
	if (!lua_isstring(L, -4))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1st is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2st is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 3st is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 4nd is must string").c_str());
		return 2;
	}

	CScriptMobTombInfo::MobTombInfo info;
	info.DialogMsg[2] = lua_tostring(L, -1);
	lua_pop(L, 1);
	info.DialogMsg[1] = lua_tostring(L, -1);
	lua_pop(L, 1);
	info.DialogMsg[0] = lua_tostring(L, -1);
	lua_pop(L, 1);
	info.NpcName = lua_tostring(L, -1);
	lua_pop(L, 1);

	InstanceCScriptMobTombInfo()->SetMobTombInfo(info);
	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x0053C223
// FUNCTION: fn_06598
CScriptMobTombInfo::CScriptMobTombInfo()
	: m_bCreateInstance(false), m_FileName("MobTomb.lua")
{
	m_bCreateInstance = true;
}

// OFFSET: 0x0053C2C8
// FUNCTION: fn_06600
CScriptMobTombInfo::~CScriptMobTombInfo()
{
	m_bCreateInstance = false;
}

// OFFSET: 0x0053C379
// FUNCTION: fn_06602
bool CScriptMobTombInfo::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CScriptMobTombInfo();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->IsCreateInstance())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0053C3ED
// FUNCTION: fn_06603
void CScriptMobTombInfo::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0053C412
// FUNCTION: fn_06604
bool CScriptMobTombInfo::LoadLuaFIle()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "SetMobTombInfo", ::LoadMobTomb);

	if (luaL_loadfile(luaState, m_FileName.c_str()) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "LoadMobTombFile()", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "LoadMobTombFile()", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "LoadMobTombFile()", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "LoadMobTombFile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = lua_tostring(luaState, -1);
		MessageBoxA(NULL, msg.c_str(), "LoadMobTombFile()", MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x0053C553
// FUNCTION: fn_06605
void CScriptMobTombInfo::SetMobTombInfo(const MobTombInfo& in_Info)
{
	m_MobTombInfo.NpcName = in_Info.NpcName;
	for (int i = 0; i < DIALOGMSG_NUM; ++i)
		m_MobTombInfo.DialogMsg[i] = in_Info.DialogMsg[i];
}
