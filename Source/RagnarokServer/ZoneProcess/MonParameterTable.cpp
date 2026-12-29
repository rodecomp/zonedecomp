// CMonsterParameterTable: g_mobTable's sprite names and g_mobTable2's monster and sprite names, then
// NPCIdentitySvr.lua's main(), which calls settable (CMonsterParameterTable_SetTable) for each further name.
// MakeFormatString is the Lua loaders' copy-pasted helper (CCookingSystem, CZoneProcessLocalConfigMgr...): the base
// build's ICF keeps CCookingSystem's copy. SaveToFileMobName writes m_spriteName as SaveToFileNpcSpr does (one
// function in the base build, ICF).
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "AegisChanges.h"
#include "MonParameterTable.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "MobTable.h"
#include "NLuaMonsterAIMgr.h"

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

// OFFSET: 0x0044D3E8
// FUNCTION: fn_02458
CMonsterParameterTable::CMonsterParameterTable()
{
}

// OFFSET: 0x0044D41F
// FUNCTION: fn_02459
CMonsterParameterTable::~CMonsterParameterTable()
{
}

// NPCIdentitySvr.lua: ASB5.5 has the two tables only
// OFFSET: 0x0044D53F
// FUNCTION: fn_02463
std::pair<bool, std::string> CMonsterParameterTable::SetTable(const int in_Job, const std::string in_SpriteName,
	const std::string in_MobName)
{
	m_spriteName[in_SpriteName.c_str()] = in_Job;
	if (in_MobName.size() != 0)
		m_mobName[in_MobName.c_str()] = in_Job;
	return std::make_pair(true, "good");
}

static std::string s_lastSpriteName;  // the last sprite name taken from the table (0x41eca5; name ours)

// OFFSET: 0x0044D8BE
// FUNCTION: fn_02466
extern "C" int CMonsterParameterTable_SetTable(lua_State* L)
{
	if (!lua_isnumber(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString(" argment 1st is must number\n Check Next Line From (%s) -> in NPCIdentitySvr.lua\n find JT_name  in NPCIdentity.lua ",
			s_lastSpriteName.c_str()).c_str());
		return 2;
	}
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString(" argment 2nd is must string\n Check Next Line From (%s)-> in NPCIdentitySvr.lua ",
			s_lastSpriteName.c_str()).c_str());
		return 2;
	}
	if (!lua_isstring(L, -1) && lua_type(L, -1) != LUA_TNIL)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString(" argment 3rd is must string or nil\n Check Next Line From (%s)-> in NPCIdentitySvr.lua ",
			s_lastSpriteName.c_str()).c_str());
		return 2;
	}

	const int job = static_cast<int>(lua_tonumber(L, -3));
	const char* spriteName = lua_tostring(L, -2);
	s_lastSpriteName = spriteName;
	const char* mobName = lua_type(L, -1) == LUA_TNIL ? "" : lua_tostring(L, -1);
	std::pair<bool, std::string> ret = g_monParameter.SetTable(job, spriteName, mobName);
	lua_pushboolean(L, ret.first);
	lua_pushstring(L, ret.second.c_str());
	return 2;
}

namespace
{
// OFFSET: 0x0044D74F
// FUNCTION: fn_02465
bool SetTableFromLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "settable", CMonsterParameterTable_SetTable);

	if (luaL_loadfile(luaState, "NPCIdentitySvr.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), __FUNCTION__, MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), __FUNCTION__, MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), __FUNCTION__, MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", __FUNCTION__, MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), __FUNCTION__, MB_OK);
		return false;
	}

	return true;
}
}

// OFFSET: 0x0044D61A
// FUNCTION: fn_02464
void CMonsterParameterTable::SetTable()
{
	for (int i = 0; g_mobTable[i].name != NULL; ++i)
		m_spriteName[g_mobTable[i].name] = g_mobTable[i].num;

	for (int i = 0; g_mobTable2[i].name1 != NULL; ++i)
	{
		m_mobName[g_mobTable2[i].name1] = g_mobTable2[i].num;
		m_spriteName[g_mobTable2[i].name2] = g_mobTable2[i].num;
	}

	if (!SetTableFromLuaFile())
	{
		MessageBoxA(NULL, "check NPCIdentity.lua file and NPCIdentitySvr.lua file", __FUNCTION__, MB_OK);
		exit(0);
	}
}

// OFFSET: 0x0044D4A5
// FUNCTION: fn_02461
void CMonsterParameterTable::Clear()
{
	if (m_spriteName.size() != 0)
		m_spriteName.erase(m_spriteName.begin(), m_spriteName.end());
	if (m_mobName.size() != 0)
		m_mobName.erase(m_mobName.begin(), m_mobName.end());
}

// OFFSET: 0x0044D4DD
// FUNCTION: fn_02462
void CMonsterParameterTable::SaveToFileMobName(const char* fileName)
{
	FILE* fp = fopen(fileName, "w");
	if (fp == NULL)
		return;

	for (std::map<std::string, unsigned long>::iterator iter = m_spriteName.begin(); iter != m_spriteName.end(); ++iter)
		fprintf(fp, "%s %d\n", iter->first.c_str(), iter->second);

	fclose(fp);
}

// FOLDED: fn_02462
void CMonsterParameterTable::SaveToFileNpcSpr(const char* fileName)
{
	FILE* fp = fopen(fileName, "w");
	if (fp == NULL)
		return;

	for (std::map<std::string, unsigned long>::iterator iter = m_spriteName.begin(); iter != m_spriteName.end(); ++iter)
		fprintf(fp, "%s %d\n", iter->first.c_str(), iter->second);

	fclose(fp);
}
