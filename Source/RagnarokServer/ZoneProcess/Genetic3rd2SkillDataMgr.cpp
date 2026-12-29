// CGenetic3rd2SkillDataMgr: Genetic3rd2SkillData.lua's InsertMixCookingRecipe, InsertMixCookingCompensationMemo,
// InsertBombRecipe and InsertPharmacyRecipe. A recipe is (manual, materials, product, difficulty); an item is the table
// {ITID, name, count}, its ITID checked against the name. The messages are Gravity's ("[InsertFoodRecipe]",
// "[InsertFailFoodMenu]", "elemnet"). MakeFormatString is the Lua loaders' copy-pasted helper: the base build's ICF
// keeps CCookingSystem's copy.
#include "Genetic3rd2SkillDataMgr.h"
#include "ITPMgr.h"
#include <algorithm>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

using CGenetic3rd2SkillDataMgrStuff::lcItem;
using CGenetic3rd2SkillDataMgrStuff::lcPharmacyRecipe;
using CGenetic3rd2SkillDataMgrStuff::lcBombRecipe;
using CGenetic3rd2SkillDataMgrStuff::lcMixCookingRecipe;
using CGenetic3rd2SkillDataMgrStuff::lcMixCookingCompensationItem;

CGenetic3rd2SkillDataMgr* CGenetic3rd2SkillDataMgr::m_cpSelf = NULL;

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

// OFFSET: 0x0059C589
// FUNCTION: fn_08825
CGenetic3rd2SkillDataMgr::CGenetic3rd2SkillDataMgr()
	: m_bOK(false)
{
	m_bOK = true;
}

// OFFSET: 0x0059C7F0
// FUNCTION: fn_08834
CGenetic3rd2SkillDataMgr::~CGenetic3rd2SkillDataMgr()
{
}

namespace
{
// OFFSET: 0x0059CE74
// FUNCTION: fn_08843
std::pair<lcItem, std::string> ReadItem(lua_State* L, const int in_Index)
{
	lua_pushinteger(L, 1);
	lua_gettable(L, in_Index - 1);
	const int ITID = static_cast<int>(lua_tonumber(L, -1));
	lua_pop(L, 1);
	lua_pushinteger(L, 2);
	lua_gettable(L, in_Index - 1);
	std::string name = lua_tostring(L, -1);
	lua_pop(L, 1);
	lua_pushinteger(L, 3);
	lua_gettable(L, in_Index - 1);
	const int count = static_cast<int>(lua_tonumber(L, -1));
	lua_pop(L, 1);
	return std::make_pair(lcItem(ITID, count), name);
}
}

extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingRecipe(lua_State* L)
{
	if (lua_type(L, -4) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFoodRecipe] 1st argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -3) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFoodRecipe] 2nd argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -2) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFoodRecipe] 3rd argment is mustbe table");
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFoodRecipe] 4th argment is mustbe number");
		return 2;
	}

	lcItem manual;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -4);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertFoodRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		manual = ret.first;
	}

	std::vector<lcItem> materials;
	for (int index = 1; ; ++index)
	{
		lua_pushinteger(L, index);
		lua_gettable(L, -4);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, "[InsertFoodRecipe] material elemnet is mustbe table");
			return 2;
		}

		std::pair<lcItem, std::string> ret = ReadItem(L, -1);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertFoodRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		lua_pop(L, 1);
		materials.push_back(ret.first);
	}
	lua_pop(L, 1);

	lcItem product;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -2);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertFoodRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		product = ret.first;
	}

	const int difficultFactor = static_cast<int>(lua_tonumber(L, -1));
	std::pair<bool, std::string> result =
		InstanceCGenetic3rd2SkillDataMgr()->InsertMixCookingRecipe(manual, materials, product, difficultFactor);
	if (!result.first)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, result.second.c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

// OFFSET: 0x0059D3EA
// FUNCTION: fn_08850
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingCompensationMemo(lua_State* L)
{
	if (!lua_isnumber(L, -4))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFailFoodMenu] 1st argment is number");
		return 2;
	}
	if (!lua_isstring(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFailFoodMenu] 2nd argment is string");
		return 2;
	}
	if (!lua_isnumber(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFailFoodMenu] 3rd argment is number");
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertFailFoodMenu] 4th argment is number");
		return 2;
	}

	const int ITID = static_cast<int>(lua_tonumber(L, -4));
	std::string name = lua_tostring(L, -3);
	const int count = static_cast<int>(lua_tonumber(L, -2));
	const int permillRandomFactor = static_cast<int>(lua_tonumber(L, -1));
	if (ITID != g_itpMgr.GetITID(name.c_str()))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("[InsertFailFoodMenu] item [%s] is not found!", name.c_str()).c_str());
		return 2;
	}

	std::pair<bool, std::string> result = InstanceCGenetic3rd2SkillDataMgr()->InsertMixCookingCompensationMemo(
		lcMixCookingCompensationItem(ITID, count, permillRandomFactor));
	if (!result.first)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, result.second.c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

// OFFSET: 0x0059D087
// FUNCTION: fn_08849
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertBombRecipe(lua_State* L)
{
	if (lua_type(L, -4) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertBombRecipe] 1st argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -3) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertBombRecipe] 2nd argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -2) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertBombRecipe] 3rd argment is mustbe table");
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertBombRecipe] 4th argment is mustbe number");
		return 2;
	}

	lcItem manual;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -4);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertBombRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		manual = ret.first;
	}

	std::vector<lcItem> materials;
	for (int index = 1; ; ++index)
	{
		lua_pushinteger(L, index);
		lua_gettable(L, -4);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, "[InsertBombRecipe] material elemnet is mustbe table");
			return 2;
		}

		std::pair<lcItem, std::string> ret = ReadItem(L, -1);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertBombRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		lua_pop(L, 1);
		materials.push_back(ret.first);
	}
	lua_pop(L, 1);

	lcItem product;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -2);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertBombRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		product = ret.first;
	}

	const int difficultFactor = static_cast<int>(lua_tonumber(L, -1));
	std::pair<bool, std::string> result =
		InstanceCGenetic3rd2SkillDataMgr()->InsertBombRecipe(manual, materials, product, difficultFactor);
	if (!result.first)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, result.second.c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertPharmacyRecipe(lua_State* L)
{
	if (lua_type(L, -4) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertPharmacyRecipe] 1st argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -3) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertPharmacyRecipe] 2nd argment is mustbe table");
		return 2;
	}
	if (lua_type(L, -2) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertPharmacyRecipe] 3rd argment is mustbe table");
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[InsertPharmacyRecipe] 4th argment is mustbe number");
		return 2;
	}

	lcItem manual;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -4);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertPharmacyRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		manual = ret.first;
	}

	std::vector<lcItem> materials;
	for (int index = 1; ; ++index)
	{
		lua_pushinteger(L, index);
		lua_gettable(L, -4);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, "[InsertPharmacyRecipe] material elemnet is mustbe table");
			return 2;
		}

		std::pair<lcItem, std::string> ret = ReadItem(L, -1);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertPharmacyRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		lua_pop(L, 1);
		materials.push_back(ret.first);
	}
	lua_pop(L, 1);

	lcItem product;
	{
		std::pair<lcItem, std::string> ret = ReadItem(L, -2);
		if (ret.first.m_ID != g_itpMgr.GetITID(ret.second.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("[InsertPharmacyRecipe] item [%s] is not found!", ret.second.c_str()).c_str());
			return 2;
		}
		product = ret.first;
	}

	const int difficultFactor = static_cast<int>(lua_tonumber(L, -1));
	std::pair<bool, std::string> result =
		InstanceCGenetic3rd2SkillDataMgr()->InsertPharmacyRecipe(manual, materials, product, difficultFactor);
	if (!result.first)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, result.second.c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

// OFFSET: 0x0059C95C
// FUNCTION: fn_08838
bool CGenetic3rd2SkillDataMgr::Init()
{
	NLuaState L;
	if (!L.isOK())
		return false;

	luaL_openlibs(L);

	struct
	{
		lua_CFunction func;
		const char* name;
	} glueFuncs[] = {
		{ ::Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingRecipe, "InsertMixCookingRecipe" },
		{ ::Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingCompensationMemo, "InsertMixCookingCompensationMemo" },
		{ ::Genetic3rd2SkillData_LuaGlueFunc_InsertBombRecipe, "InsertBombRecipe" },
		{ ::Genetic3rd2SkillData_LuaGlueFunc_InsertPharmacyRecipe, "InsertPharmacyRecipe" },
	};
	for (unsigned int i = 0; i < sizeof(glueFuncs) / sizeof(glueFuncs[0]); ++i)
		lua_register(L, glueFuncs[i].name, glueFuncs[i].func);

	if (luaL_loadfile(L, "Genetic3rd2SkillData.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CGenetic3rd2SkillDataMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CGenetic3rd2SkillDataMgr", MB_OK);
		return false;
	}

	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CGenetic3rd2SkillDataMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CGenetic3rd2SkillDataMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CGenetic3rd2SkillDataMgr", MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x0059CC85
// FUNCTION: fn_08841
std::pair<bool, std::string> CGenetic3rd2SkillDataMgr::InsertMixCookingRecipe(const lcItem& in_Manual,
	const std::vector<lcItem>& in_Materials, const lcItem& in_Product, const int in_DifficultFactor)
{
	std::map<int, lcMixCookingRecipe>::iterator iter;
	iter = m_MixCookingBook.find(in_Product.m_ID);
	if (iter != m_MixCookingBook.end())
		return std::make_pair(false, "double mixcooking recipe found");

	std::pair<std::map<int, lcMixCookingRecipe>::iterator, bool> insertRet = m_MixCookingBook.insert(std::make_pair(in_Product.m_ID,
		lcMixCookingRecipe(in_Manual, in_Materials, in_Product, in_DifficultFactor)));
	if (!insertRet.second)
		return std::make_pair(false, "insert mixcooking recipe");

	return std::make_pair(true, "");
}

// OFFSET: 0x0059CC08
// FUNCTION: fn_08840
std::pair<bool, std::string> CGenetic3rd2SkillDataMgr::InsertMixCookingCompensationMemo(
	const lcMixCookingCompensationItem& in_Item)
{
	if (std::find(m_MixCookingCompensationNote.begin(), m_MixCookingCompensationNote.end(), in_Item)
		!= m_MixCookingCompensationNote.end())
		return std::make_pair(false, "duplicate mixcooking compensation memo(item)");

	m_MixCookingCompensationNote.push_back(in_Item);
	return std::make_pair(true, "");
}

// OFFSET: 0x0059C8AB
// FUNCTION: fn_08836
bool CGenetic3rd2SkillDataMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CGenetic3rd2SkillDataMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0059C937
// FUNCTION: fn_08837
void CGenetic3rd2SkillDataMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0059CB0F
// FUNCTION: fn_08839
std::pair<bool, std::string> CGenetic3rd2SkillDataMgr::InsertBombRecipe(const lcItem& in_Manual,
	const std::vector<lcItem>& in_Materials, const lcItem& in_Product, const int in_DifficultFactor)
{
	std::map<int, lcBombRecipe>::iterator iter;
	iter = m_BombBook.find(in_Product.m_ID);
	if (iter != m_BombBook.end())
		return std::make_pair(false, "double bomb recipe found");

	std::pair<std::map<int, lcBombRecipe>::iterator, bool> insertRet = m_BombBook.insert(std::make_pair(in_Product.m_ID,
		lcBombRecipe(in_Manual, in_Materials, in_Product, in_DifficultFactor)));
	if (!insertRet.second)
		return std::make_pair(false, "insert bomb recipe");

	return std::make_pair(true, "");
}

// OFFSET: 0x0059CD7E
// FUNCTION: fn_08842
std::pair<bool, std::string> CGenetic3rd2SkillDataMgr::InsertPharmacyRecipe(const lcItem& in_Manual,
	const std::vector<lcItem>& in_Materials, const lcItem& in_Product, const int in_DifficultFactor)
{
	std::map<int, lcPharmacyRecipe>::iterator iter;
	iter = m_PharmacyBook.find(in_Product.m_ID);
	if (iter != m_PharmacyBook.end())
		return std::make_pair(false, "double pharmacy recipe found");

	std::pair<std::map<int, lcPharmacyRecipe>::iterator, bool> insertRet = m_PharmacyBook.insert(std::make_pair(in_Product.m_ID,
		lcPharmacyRecipe(in_Manual, in_Materials, in_Product, in_DifficultFactor)));
	if (!insertRet.second)
		return std::make_pair(false, "insert pharmacy recipe");

	return std::make_pair(true, "");
}
