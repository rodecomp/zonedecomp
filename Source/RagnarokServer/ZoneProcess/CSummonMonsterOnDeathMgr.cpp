// CSummonMonsterOnDeathMgr (ASB7, see the header).
#include "PC.h"  // first: winsock2.h before windows.h
#include "CSummonMonsterOnDeathMgr.h"

#include "MonParameterMgr.h"
#include "NLuaMonsterAIMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>

CSummonMonsterOnDeathMgr* CSummonMonsterOnDeathMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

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

// 0x5358cc: InsertTbl(monster, monster that appears, count)
// OFFSET: 0x005358CC
// FUNCTION: fn_06570
static int LuaGlueFunc_InsertTbl(lua_State* L)
{
	if (!lua_isstring(L, -3))
		LUA_RESULT(L, false, MakeFormatString("argment 1 is must string").c_str())
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, MakeFormatString("argment 2 is must string").c_str())
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, MakeFormatString("argment 3 is must number").c_str())
	const unsigned int count = lua_tointeger(L, -1);
	const std::string summonName = lua_tostring(L, -2);
	const std::string mobName = lua_tostring(L, -3);
	const int job = g_monParameter.GetJobID(mobName);
	const int summonJob = g_monParameter.GetJobID(summonName);
	if (job == -1)
		LUA_RESULT(L, false, MakeFormatString("Invalid MobName name -> [%s] is not found", mobName.c_str()).c_str())
	if (summonJob == -1)
		LUA_RESULT(L, false, MakeFormatString("Invalid SummonMobName name -> [%s] is not found", summonName.c_str()).c_str())
	if (count - 1 < 0 || count - 1 > 99)
		LUA_RESULT(L, false, MakeFormatString("Invalid count    over 100  or below 0   -> count[%d]", count).c_str());
	CSummonMonsterOnDeathMgr::GetObj()->Insert(job, summonJob, (unsigned char)count);
	LUA_RESULT(L, true, MakeFormatString("good").c_str());
}

// OFFSET: 0x005355E7
// FUNCTION: fn_06561
CSummonMonsterOnDeathMgr::CSummonMonsterOnDeathMgr()
	: m_bOK(true)
{
}

// OFFSET: 0x00535688
// FUNCTION: fn_06564
bool CSummonMonsterOnDeathMgr::CreateInstance()
{
	m_cpSelf = new (std::nothrow) CSummonMonsterOnDeathMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
		return false;
	if (!m_cpSelf->LoadLuaFile())
		return false;
	return true;
}

// OFFSET: 0x005356DE
// FUNCTION: fn_06565
void CSummonMonsterOnDeathMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x005357C0
// FUNCTION: fn_06569
bool CSummonMonsterOnDeathMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertTbl", LuaGlueFunc_InsertTbl);

	// 0x5357c0: each fault has its own message
	if (luaL_loadfile(L, "SummonMonsterOnDeath.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, SummonMonsterOnDeath.lua", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "failed lua_pcall(LuaState, 0, 0, 0)", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_pcall(LuaState,0,1,0)", NULL, MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> second return value is not string...", "luaL_loadfile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_toboolean(LuaState, -1)", NULL, MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00535761
// FUNCTION: fn_06567
void CSummonMonsterOnDeathMgr::Insert(int in_Job, int in_SummonJob, unsigned char in_Count)
{
	m_Table[in_Job].push_back(lcSummon(in_SummonJob, in_Count));
}

// OFFSET: 0x00535796
// FUNCTION: fn_06568
bool CSummonMonsterOnDeathMgr::IsExist(int in_Job) const
{
	return m_Table.find(in_Job) != m_Table.end();
}

// OFFSET: 0x005356F6
// FUNCTION: fn_06566
std::vector<CSummonMonsterOnDeathMgr::lcSummon> CSummonMonsterOnDeathMgr::Get(int in_Job) const
{
	std::vector<lcSummon> list;
	const std::map<int, std::vector<lcSummon> >::const_iterator iter = m_Table.find(in_Job);
	if (iter != m_Table.end())
		list = iter->second;
	return list;
}
