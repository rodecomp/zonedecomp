// CPetEvolutionMgr (ASB7, see the header).
#include "stdafx.h"
#include "CPetEvolutionMgr.h"

#include "ITPMgr.h"
#include "PetDefaultValue.h"
#include "NLuaMonsterAIMgr.h"
#include "ThreadText.h"
#include <algorithm>
#include <new>
#include <stdio.h>

extern CITPMgr g_itpMgr;

// GLOBAL: gl_00546
CPetEvolutionMgr* CPetEvolutionMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

namespace
{
__forceinline bool IsPetEggItem(const int in_ITID)
{
	return g_itpMgr.GetITP(in_ITID) != NULL && g_petDefaultValue.IsPetEgg(in_ITID);
}
}

// (pet egg, the egg it becomes, material, count)
// OFFSET: 0x004389D4
// FUNCTION: fn_01772
static int LuaGlueFunc_InsertEvolutionRecipeLGU(lua_State* L)  // 0x4389d4
{
	if (!lua_isnumber(L, -4))
		LUA_RESULT(L, false, "argment 1st is must number")
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, "argment 2nd is must number")
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "argment 3th is must number")
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "argment 4th is must number")
	const int petEgg = (int)lua_tonumber(L, -4);
	const int evolutionPetEgg = (int)lua_tonumber(L, -3);
	const int material = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (!IsPetEggItem(petEgg))
		LUA_RESULT(L, false, ThreadText("PetEgg Item %d not found or not petegg", petEgg));
	if (!IsPetEggItem(evolutionPetEgg))
		LUA_RESULT(L, false, ThreadText("Revolutuion PetEgg Item %d not found or not petegg", evolutionPetEgg));
	if (g_itpMgr.GetITP(material) == NULL)
		LUA_RESULT(L, false, ThreadText("Material Item %d not found", material));
	if (count > 0 && (unsigned int)count <= 30000)
	{
		const std::pair<bool, std::string> result = CPetEvolutionMgr::GetObj()->InsertRecipe(petEgg, evolutionPetEgg, material, count);
		if (!result.first)
			LUA_RESULT(L, false, ThreadText("InsertRecipe : %s", result.second.c_str()));
		lua_pushboolean(L, true);
		lua_pushstring(L, "good");
		return 2;
	}
	LUA_RESULT(L, false, ThreadText("Material Item Cnt %d Error", count));
}

// OFFSET: 0x00438BE5
// FUNCTION: fn_01773
static int LuaGlueFunc_InsertPetAutoFeeding(lua_State* L)  // 0x438be5
{
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "argment 1st is must number")
	const int petEgg = (int)lua_tonumber(L, -1);
	if (!IsPetEggItem(petEgg))
		LUA_RESULT(L, false, ThreadText("PetEgg Item %d not found or not petegg", petEgg));
	CPetEvolutionMgr::GetObj()->InsertAutoFeeding(petEgg);
	LUA_RESULT(L, true, "good")
}

// OFFSET: 0x00438156
// FUNCTION: fn_01747
CPetEvolutionMgr::CPetEvolutionMgr()
{
	m_bOK = true;
}

// OFFSET: 0x004381E7
// FUNCTION: fn_01749
CPetEvolutionMgr::EVOLUTION::EVOLUTION(int in_PetEgg, int in_Material, int in_Count)
{
	PetEgg = in_PetEgg;
	Materials.push_back(MATERIAL(in_Material, in_Count));
}

// OFFSET: 0x00438423
// FUNCTION: fn_01757
bool CPetEvolutionMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CPetEvolutionMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x004384A2
// FUNCTION: fn_01758
void CPetEvolutionMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0043858E
// FUNCTION: fn_01760
bool CPetEvolutionMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertEvolutionRecipeLGU", LuaGlueFunc_InsertEvolutionRecipeLGU);
	lua_register(L, "InsertPetAutoFeeding", LuaGlueFunc_InsertPetAutoFeeding);

	if (luaL_loadfile(L, "PetEvolution.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPetEvolutionMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPetEvolutionMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPetEvolutionMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CPetEvolutionMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CPetEvolutionMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x004386DB
// FUNCTION: fn_01762
std::pair<bool, std::string> CPetEvolutionMgr::InsertRecipe(int in_PetEgg, int in_EvolutionPetEgg, int in_Material, int in_Count)
{
	std::vector<EVOLUTION>& evolutions = m_Recipe[in_PetEgg];
	std::vector<EVOLUTION>::iterator evolution = std::find_if(evolutions.begin(), evolutions.end(),
		[in_EvolutionPetEgg](const EVOLUTION& in_Evolution) { return in_Evolution.PetEgg == in_EvolutionPetEgg; });
	if (evolution == evolutions.end())
	{
		evolutions.push_back(EVOLUTION(in_EvolutionPetEgg, in_Material, in_Count));
		return std::make_pair(true, "good");
	}
	std::vector<EVOLUTION::MATERIAL>::iterator material = std::find_if(evolution->Materials.begin(), evolution->Materials.end(),
		[in_Material](const EVOLUTION::MATERIAL& in_Item) { return in_Item.ITID == in_Material; });
	if (material != evolution->Materials.end())
		return std::make_pair(false, "duplicate material ITID");
	evolution->Materials.push_back(EVOLUTION::MATERIAL(in_Material, in_Count));
	return std::make_pair(true, "good");
}

// OFFSET: 0x004386BD
// FUNCTION: fn_01761
void CPetEvolutionMgr::InsertAutoFeeding(int in_PetEgg)
{
	m_AutoFeeding.insert(in_PetEgg);
}

// OFFSET: 0x004384BA
// FUNCTION: fn_01759
std::pair<bool, std::vector<CPetEvolutionMgr::MATERIAL> > CPetEvolutionMgr::GetRecipe(int in_PetEgg, int in_EvolutionPetEgg) const
{
	std::vector<MATERIAL> materials;
	std::map<int, std::vector<EVOLUTION> >::const_iterator iter = m_Recipe.find(in_PetEgg);
	if (iter == m_Recipe.end())
		return std::make_pair(false, materials);
	std::vector<EVOLUTION>::const_iterator evolution = std::find_if(iter->second.begin(), iter->second.end(),
		[in_EvolutionPetEgg](const EVOLUTION& in_Evolution) { return in_Evolution.PetEgg == in_EvolutionPetEgg; });
	if (evolution == iter->second.end())
		return std::make_pair(false, materials);
	std::for_each(evolution->Materials.begin(), evolution->Materials.end(), [&materials](const EVOLUTION::MATERIAL& in_Material) { materials.push_back(MATERIAL(in_Material.ITID, in_Material.count)); });
	return std::make_pair(true, materials);
}

// OFFSET: 0x004387D7
// FUNCTION: fn_01763
bool CPetEvolutionMgr::IsAutoFeeding(int in_PetEgg) const
{
	if (m_AutoFeeding.find(in_PetEgg) != m_AutoFeeding.end())
		return true;
	return false;
}
