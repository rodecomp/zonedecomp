// CSmeltingSystem (ASB7, see the header).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "CSmeltingSystem.h"

#include "ITP.h"
#include "ITPMgr.h"
#include "SkillID.h"
#include "NLuaMonsterAIMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>

extern CITPMgr g_itpMgr;

CSmeltingSystem* CSmeltingSystem::m_cpSelf = NULL;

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

__forceinline void PushElement(lua_State* L, const int in_Index)
{
	lua_pushinteger(L, in_Index);
	lua_gettable(L, -2);
}
}

// (name, {{from}, {to}, {from}, {to}...})
// OFFSET: 0x004272AE
// FUNCTION: fn_01250
static int LuaGlueFunc_InsertRankTblName(lua_State* L)  // 0x4272ae
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, MakeFormatString("argment 1nd is must string").c_str())
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, MakeFormatString("argment 2th is must table").c_str())
	std::vector<int> ranges;
	int i = 1;
	for (PushElement(L, i); lua_type(L, -1) != LUA_TNIL; PushElement(L, ++i))
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, MakeFormatString("Smelting element(%d) is must table", i).c_str())
		PushElement(L, 1);
		const int value = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		ranges.push_back(value);
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	const std::string name = lua_tostring(L, -1);
	lua_pop(L, 1);
	CSmeltingSystem::GetObj()->InsertRankTable(name, ranges);
	LUA_RESULT(L, true, MakeFormatString("good").c_str())
}

// (item name, level, {{material's name, count}...})
// OFFSET: 0x004274CB
// FUNCTION: fn_01251
static int LuaGlueFunc_InsertSmeltingInfo(lua_State* L)  // 0x4274cb
{
	if (!lua_isstring(L, -3))
		LUA_RESULT(L, false, MakeFormatString("argment 1nd is must string").c_str())
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, MakeFormatString("argment 2rd is must number").c_str())
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, MakeFormatString("argment 3th is must table").c_str())
	std::vector<CSmeltingSystem::lcMaterial> materials;
	int i = 1;
	for (PushElement(L, i); lua_type(L, -1) != LUA_TNIL; PushElement(L, ++i))
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, MakeFormatString("Smelting element(%d) is must table", i).c_str())
		PushElement(L, 1);
		const std::string name = lua_tostring(L, -1);
		CSmeltingSystem::lcMaterial material;
		material.ITID = g_itpMgr.GetITID(name.c_str());
		lua_pop(L, 1);
		PushElement(L, 2);
		material.Count = (short)(int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pop(L, 1);
		if (material.ITID == 0)
			LUA_RESULT(L, false, MakeFormatString("item [%s] is not found!", name.c_str()).c_str())
		materials.push_back(material);
	}
	lua_pop(L, 2);
	const int level = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	const std::string name = lua_tostring(L, -1);
	lua_pop(L, 1);
	const int ITID = g_itpMgr.GetITID(name.c_str());
	if (ITID == 0)
		LUA_RESULT(L, false, MakeFormatString("SmeltingItem [%s] is not found!", name.c_str()).c_str())
	CSmeltingSystem::GetObj()->Insert(ITID, level, materials);
	LUA_RESULT(L, true, MakeFormatString("good").c_str())
}

// OFFSET: 0x00426C2B
// FUNCTION: fn_01232
bool CSmeltingSystem::CreateInstance()
{
	m_cpSelf = new (std::nothrow) CSmeltingSystem;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
		return false;
	if (!m_cpSelf->LoadLuaFile())
		return false;
	return true;
}

// OFFSET: 0x00426C80
// FUNCTION: fn_01233
void CSmeltingSystem::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00426F0C
// FUNCTION: fn_01240
bool CSmeltingSystem::LoadLuaFile()
{
	const char* const title = "CSmeltingSystem::LoadLuaFile()";
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertRankTblName", LuaGlueFunc_InsertRankTblName);
	lua_register(L, "InsertSmeltingInfo", LuaGlueFunc_InsertSmeltingInfo);
	if (luaL_loadfile(L, m_FileName.c_str()))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), title, MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), title, MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), title, MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", title, MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), title, MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00426EBA
// FUNCTION: fn_01239
void CSmeltingSystem::Insert(int in_ITID, int in_Level, const std::vector<lcMaterial>& in_Materials)
{
	m_Materials[in_ITID] = in_Materials;
	m_Levels[in_ITID] = (short)in_Level;
}

// OFFSET: 0x00426DB8
// FUNCTION: fn_01237
const std::vector<CSmeltingSystem::lcMaterial>& CSmeltingSystem::GetMaterials(int in_ITID)
{
	static const std::vector<lcMaterial> empty;
	if (m_Materials.end() != m_Materials.find(in_ITID))
		return m_Materials[in_ITID];
	return empty;
}

// OFFSET: 0x00426D20
// FUNCTION: fn_01235
int CSmeltingSystem::GetLevel(int in_ITID) const
{
	const std::map<int, short>::const_iterator iter = m_Levels.find(in_ITID);
	if (iter == m_Levels.end())
		return 0;
	return (unsigned short)iter->second;
}

// OFFSET: 0x00426D51
// FUNCTION: fn_01236
int CSmeltingSystem::GetSkill(int in_ITID) const
{
	CITP* const itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return 0;
	switch (itp->GetClass())
	{
	case WEAPONTYPE_SWORD: return SKID_BS_SWORD;
	case WEAPONTYPE_SHORTSWORD: return SKID_BS_DAGGER;
	case WEAPONTYPE_TWOHANDSWORD: return SKID_BS_TWOHANDSWORD;
	case WEAPONTYPE_SPEAR:
	case WEAPONTYPE_TWOHANDSPEAR: return SKID_BS_SPEAR;
	case WEAPONTYPE_AXE:
	case WEAPONTYPE_TWOHANDAXE: return SKID_BS_AXE;
	case WEAPONTYPE_MACE: return SKID_BS_MACE;
	case WEAPONTYPE_KNUKLE: return SKID_BS_KNUCKLE;
	default: return 0;
	}
}

// OFFSET: 0x00426CA5
// FUNCTION: fn_01234
std::string CSmeltingSystem::GetRankTableName(int in_Value) const
{
	std::string name;
	for (std::map<std::string, std::vector<int> >::const_iterator iter = m_RankTables.begin(); iter != m_RankTables.end(); ++iter)
	{
		for (std::vector<int>::const_iterator range = iter->second.begin(); range != iter->second.end(); ++range)
		{
			const int from = *range++;
			const int to = *range;
			if (from <= in_Value && to >= in_Value)
			{
				name = iter->first;
				break;
			}
		}
	}
	return name;
}
