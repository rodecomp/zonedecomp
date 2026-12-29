// CMonsterTransformMgr: MonsterTransform.lua's InsertTbl. MakeFormatString is the Lua loaders' copy-pasted helper: the
// base build's ICF keeps CCookingSystem's copy.
#include "CMonsterTransformMgr.h"
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "ITPMgr.h"
#include "PC.h"
#include "ZoneEnums.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CMonsterTransformMgr* CMonsterTransformMgr::m_cpSelf = NULL;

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

// std::string's compare(const char*) as the base build has it inlined: the length of the literal first
__forceinline bool IsCondition(const std::string& in_Condition, const char* in_Literal)
{
	return in_Condition == in_Literal;
}
}

// OFFSET: 0x00594244
// FUNCTION: fn_08583
CMonsterTransformMgr::CMonsterTransformMgr()
{
	m_bOK = false;
	m_Table.clear();
	m_bOK = true;
}

// OFFSET: 0x005943D6
// FUNCTION: fn_08589
CMonsterTransformMgr::~CMonsterTransformMgr()
{
}

// OFFSET: 0x00594419
// FUNCTION: fn_08590
bool CMonsterTransformMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMonsterTransformMgr();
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

// OFFSET: 0x0059448E
// FUNCTION: fn_08591
void CMonsterTransformMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00594644
// FUNCTION: fn_08594
bool CMonsterTransformMgr::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertTbl", ::LuaGlueFunc_LoadMonsterTransform);

	if (luaL_loadfile(luaState, "MonsterTransform.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, MonsterTransform.lua", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "failed lua_pcall(LuaState, 0, 0, 0)", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_pcall(LuaState,0,1,0)", NULL, MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> second return value is not string...", "luaL_loadfile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Failed LoadLuaFile -> lua_toboolean(LuaState, -2)", MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x005944B3
// FUNCTION: fn_08592
bool CMonsterTransformMgr::InsertTbl(const ITEMID in_ITID, int in_MonsterJob, std::string in_Condition)
{
	return m_Table.insert(std::make_pair(in_ITID, lcData(in_MonsterJob, in_Condition))).second;
}

// OFFSET: 0x0059454C
// FUNCTION: fn_08593
std::tr1::tuple<bool, bool, int> CMonsterTransformMgr::IsTransform(CPC* in_cpPlayer, int in_ITID) const
{
	std::map<int, lcData>::const_iterator iter = m_Table.find(in_ITID);
	if (iter == m_Table.end())
		return std::tr1::tuple<bool, bool, int>(false, false, 0);

	const std::string& condition = iter->second.m_Condition;
	if (IsCondition(condition, "ARCHER"))
	{
		if (in_cpPlayer->GetCategoryFirstJob() != JT_ARCHER)
			return std::tr1::tuple<bool, bool, int>(true, false, 0x757);
	}
	else if (IsCondition(condition, "MAGICIAN"))
	{
		if (in_cpPlayer->GetCategoryFirstJob() != JT_MAGICIAN)
			return std::tr1::tuple<bool, bool, int>(true, false, 0x757);
	}
	else if (IsCondition(condition, "FEMALE"))
	{
		int sex = 0;
		if (!in_cpPlayer->GetParameterValue(VAR_SEX, sex))
			return std::tr1::tuple<bool, bool, int>(true, false, 0x758);
		if (sex != 0)
			return std::tr1::tuple<bool, bool, int>(true, false, 0x758);
	}
	else if (IsCondition(condition, "MALE"))
	{
		int sex = 1;
		if (!in_cpPlayer->GetParameterValue(VAR_SEX, sex))
			return std::tr1::tuple<bool, bool, int>(true, false, 0x758);
		if (sex != 1)
			return std::tr1::tuple<bool, bool, int>(true, false, 0x758);
	}
	return std::tr1::tuple<bool, bool, int>(true, true, 0);
}

// OFFSET: 0x0059488B
// FUNCTION: fn_08600
extern "C" int LuaGlueFunc_LoadMonsterTransform(lua_State* L)
{
	if (!lua_isstring(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1 is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2 is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 3 is must string").c_str());
		return 2;
	}

	// InsertTbl(item, condition, monster): the monster name is the last argument (base 0x51b8a5: -1 goes to GetJobID).
	std::string monsterName = lua_tostring(L, -1);
	std::string condition = lua_tostring(L, -2);
	std::string itemName = lua_tostring(L, -3);

	ITEMID itid = g_itpMgr.GetITID(itemName.c_str());
	if (0 == itid)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Invalid MTF Item -> [%s] is not found", itemName.c_str()).c_str());
		return 2;
	}
	int job = g_monParameter.GetJobID(monsterName.c_str());
	if (job == -1)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Invalid monster name -> [%s] is not found", monsterName.c_str()).c_str());
		return 2;
	}
	if (!InstanceCMonsterTransformMgr()->InsertTbl(itid, job, condition))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("fail InsertTbl()").c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}
