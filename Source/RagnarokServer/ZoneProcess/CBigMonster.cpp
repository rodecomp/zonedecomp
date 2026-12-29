// CBigMonster: BigMonster.lua's InsertTable takes a monster's name and its radius. MakeFormatString is the Lua
// loaders' copy-pasted helper: the base build's ICF keeps CCookingSystem's copy. LoadLuaFile's messages are Gravity's
// (copied from other loaders: "Collection.lua", "lua_pcall(LuaState,0,1,0)").
#include "CBigMonster.h"
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "Character.h"
#include "ITPMgr.h"
#include "ZoneEnums.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CBigMonster* CBigMonster::m_cpSelf = NULL;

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

// OFFSET: 0x00594B11
// FUNCTION: fn_08601
CBigMonster::CBigMonster()
	: m_bOK(false)
{
	m_mapBigMonster.clear();
	m_bOK = true;
}

// OFFSET: 0x00594B46
// FUNCTION: fn_08602
CBigMonster::~CBigMonster()
{
}

// OFFSET: 0x00594D9B
// FUNCTION: fn_08608
extern "C" int LuaGlueFunc_LoadBigMonster(lua_State* L)
{
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1 is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2 is must number").c_str());
		return 2;
	}

	const int radius = lua_tointeger(L, -1);
	std::string name = lua_tostring(L, -2);
	if (radius < 0)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Monster radius is incorrect(%d)", radius).c_str());
		return 2;
	}

	const int job = g_monParameter.GetJobID(name.c_str());
	if (job == -1)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Monster name is incorrect(%s)", name.c_str()).c_str());
		return 2;
	}

	if (!InstanceCBigMonster()->InsertTable(job, radius))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("fail InstanceCBigMonster()->InsertTable()").c_str());
		return 2;
	}

	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x00594B89
// FUNCTION: fn_08603
bool CBigMonster::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CBigMonster();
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

// OFFSET: 0x00594BFE
// FUNCTION: fn_08604
void CBigMonster::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00594C8F
// FUNCTION: fn_08607
bool CBigMonster::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertTable", ::LuaGlueFunc_LoadBigMonster);

	if (luaL_loadfile(luaState, "BigMonster.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, Collection.lua", MB_OK);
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
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_toboolean(LuaState, -1)", NULL, MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x00594C64
// FUNCTION: fn_08606
bool CBigMonster::InsertTable(const int in_Job, const int in_Radius)
{
	return m_mapBigMonster.insert(std::map<int, int>::value_type(in_Job, in_Radius)).second;
}

// OFFSET: 0x00594C23
// FUNCTION: fn_08605
int CBigMonster::GetRadius(CCharacter* in_cpCharacter) const
{
	if (in_cpCharacter != NULL)
	{
		int job;
		in_cpCharacter->GetParameterValue(VAR_JOB, job);
		std::map<int, int>::const_iterator iter = m_mapBigMonster.find(job);
		if (iter != m_mapBigMonster.end())
			return iter->second;
	}
	return 0;
}

namespace
{
// OFFSET: 0x0059376E
// FUNCTION: fn_08568
bool GetCollectionITID(lua_State* L, std::string in_Name, ITEMID& out_ITID)
{
	const ITEMID ITID = g_itpMgr.GetITID(in_Name.c_str());
	if (0 == ITID)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("[%s] is not found", in_Name.c_str()).c_str());
		return false;
	}
	out_ITID = ITID;
	return true;
}
}

#include "MapTypeProperty.h"
#include "CollectionAsb6.inl"  // its twin, ASB6 only
