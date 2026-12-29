// CChangeMaterialMgr: the recipes of the item material change, read from ChangeMaterial.lua. Library key: the
// sorted material ids. A recipe matches when its materials are the input's by a whole multiple (ChangeMaterial
// divides the first count); the chance and the products' rates are per mille of GetServerRandom. The Lua loader
// is Cooking's copy-pasted one. PriceTest writes ChagneMaterialsRecipePrice.txt (material price sum vs product).
#include "ChangeMaterialMgr.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "ZoneProcessStuff.h"
#include <algorithm>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

using namespace CChangeMaterialMgrStuff;

CChangeMaterialMgr* CChangeMaterialMgr::m_cpSelf = NULL;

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

// OFFSET: 0x005965DD
// FUNCTION: fn_08668
bool lcRecipe::operator==(const lcRecipe& in_Other) const
{
	if (m_Materials.size() != in_Other.m_Materials.size())
		return false;
	for (size_t i = 0; i < m_Materials.size(); ++i)
	{
		if (m_Materials[i].m_ID != in_Other.m_Materials[i].m_ID)
			return false;
		if (m_Materials[i].m_Cnt != in_Other.m_Materials[i].m_Cnt)
			return false;
	}
	return true;
}

// OFFSET: 0x00596CE9
// FUNCTION: fn_08675
std::pair<bool, std::string> lcBook::InsertRecipe(const std::vector<lcItem> in_Materials,
	const std::vector<lcProduct> in_Products, const int in_Chance)
{
	lcRecipe recipe(in_Materials, in_Products, in_Chance);
	for (std::vector<lcRecipe>::const_iterator iter = m_Recipes.begin(); iter != m_Recipes.end(); ++iter)
	{
		if (recipe == *iter)
			return std::make_pair(false, "found same recipe");
	}
	m_Recipes.push_back(recipe);
	return std::make_pair(true, "");
}

// OFFSET: 0x005962EE
// FUNCTION: fn_08658
lcClassification::lcClassification(const std::vector<lcItem>& in_Materials)
{
	for (std::vector<lcItem>::const_iterator iter = in_Materials.begin(); iter != in_Materials.end(); ++iter)
		m_IDs.push_back(iter->m_ID);
}

// OFFSET: 0x00596631
// FUNCTION: fn_08669
bool lcClassification::operator<(const lcClassification& in_Other) const
{
	const int count = (int)m_IDs.size();
	const int otherCount = (int)in_Other.m_IDs.size();
	for (int i = 0; i < (count > otherCount ? count : otherCount); ++i)
	{
		int a = i < count ? m_IDs[i] : 0;
		int b = i < otherCount ? in_Other.m_IDs[i] : 0;
		if (a < b)
			return true;
		if (a > b)
			return false;
	}
	return false;
}

// OFFSET: 0x005962C4
// FUNCTION: fn_08657
CChangeMaterialMgr::CChangeMaterialMgr() : m_bInit(true) {}

// OFFSET: 0x00596510
// FUNCTION: fn_08665
CChangeMaterialMgr::~CChangeMaterialMgr() {}

// OFFSET: 0x00596997
// FUNCTION: fn_08671
bool CChangeMaterialMgr::CreateInstance()
{
	if (m_cpSelf)
		return false;
	m_cpSelf = new (std::nothrow) CChangeMaterialMgr;
	if (!m_cpSelf)
		return false;
	if (!m_cpSelf->m_bInit)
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
	m_cpSelf->PriceTest();
	return true;
}

// OFFSET: 0x00596A2E
// FUNCTION: fn_08672
void CChangeMaterialMgr::DestroyInstance()
{
	if (m_cpSelf)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00596A53
// FUNCTION: fn_08673
bool CChangeMaterialMgr::Init()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertRecipe", ::ChangeMaterialMgrLuaGlueFunc_InsertRecipe);

	if (luaL_loadfile(luaState, "ChangeMaterial.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CChangeMaterialMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CChangeMaterialMgr", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CChangeMaterialMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CChangeMaterialMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "CChangeMaterialMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00596BC2
// FUNCTION: fn_08674
std::pair<bool, std::string> CChangeMaterialMgr::InsertRecipe(std::vector<lcItem> in_Materials,
	const std::vector<lcProduct>& in_Products, const int in_Chance)
{
	std::sort(in_Materials.begin(), in_Materials.end());
	const lcClassification cls(in_Materials);
	std::map<lcClassification, lcBook>::iterator iter = m_Library.find(cls);
	if (iter == m_Library.end())
	{
		std::pair<std::map<lcClassification, lcBook>::iterator, bool> ins =
			m_Library.insert(std::make_pair(cls, lcBook()));
		if (!ins.second)
			return std::make_pair(false, "error m_Library.insert()");
		iter = ins.first;
	}
	lcBook& book = iter->second;
	return book.InsertRecipe(in_Materials, in_Products, in_Chance);
}

// OFFSET: 0x00596698
// FUNCTION: fn_08670
std::pair<int, std::vector<lcItem> > CChangeMaterialMgr::ChangeMaterial(
	std::vector<lcItem>& in_Materials)
{
	std::sort(in_Materials.begin(), in_Materials.end());
	lcClassification cls(in_Materials);
	std::map<lcClassification, lcBook>::const_iterator found = m_Library.find(cls);
	if (found == m_Library.end())
		return std::make_pair(CMR_FAIL, std::vector<lcItem>());

	const lcBook& book = found->second;
	for (std::vector<lcRecipe>::const_iterator rit = book.m_Recipes.begin(); rit != book.m_Recipes.end(); ++rit)
	{
		if (in_Materials.size() != rit->m_Materials.size())
			continue;
		// no zero-count guard in the base: a recipe with m_Cnt 0 divides by zero there too
		if (in_Materials[0].m_Cnt % rit->m_Materials[0].m_Cnt != 0)
			continue;
		int multiple = in_Materials[0].m_Cnt / rit->m_Materials[0].m_Cnt;
		bool same = true;
		for (size_t i = 0; i < in_Materials.size(); ++i)
		{
			if (in_Materials[i].m_ID != rit->m_Materials[i].m_ID ||
				in_Materials[i].m_Cnt != rit->m_Materials[i].m_Cnt * multiple)
			{
				same = false;
				break;
			}
		}
		if (!same)
			continue;

		// base: a failed chance roll reports CMR_NOTHING, not CMR_FAIL
		if (GetServerRandom(0, 20000) % 1000 > rit->m_Chance)
			return std::make_pair(CMR_NOTHING, std::vector<lcItem>());

		std::vector<lcItem> result;
		for (std::vector<lcProduct>::const_iterator pit = rit->m_Products.begin(); pit != rit->m_Products.end(); ++pit)
		{
			if (GetServerRandom(0, 20000) % 1000 <= pit->m_Rate)
				result.push_back(lcItem(pit->m_ID, pit->m_Cnt * multiple));
		}
		if (result.empty())
			return std::make_pair(CMR_NOTHING, std::vector<lcItem>());
		return std::make_pair(CMR_PRODUCTS, result);
	}
	return std::make_pair(CMR_FAIL, std::vector<lcItem>());
}

// OFFSET: 0x00596DC8
// FUNCTION: fn_08676
void CChangeMaterialMgr::PriceTest() const
{
	FILE* fp = fopen("ChagneMaterialsRecipePrice.txt", "wt");
	if (fp == NULL)
		return; // base: no file, no report (and no fclose(NULL))
	for (std::map<lcClassification, lcBook>::const_iterator bit = m_Library.begin(); bit != m_Library.end(); ++bit)
	{
		for (std::vector<lcRecipe>::const_iterator rit = bit->second.m_Recipes.begin();
			rit != bit->second.m_Recipes.end(); ++rit)
		{
			std::string matStr = "";
			int matSum = 0;
			for (std::vector<lcItem>::const_iterator it = rit->m_Materials.begin(); it != rit->m_Materials.end(); ++it)
			{
				const lcItem& item = *it;
				CITP* itp = g_itpMgr.GetITP((ITEMID)item.m_ID);
				if (!itp)
					continue;
				char buf[0x104] = { 0 };
				sprintf_s(buf, sizeof(buf), "%sx%d(%d) ", itp->m_name, item.GetCount(), itp->GetPrice() * item.GetCount());
				matStr += std::string(buf);
				matSum += itp->GetPrice() * item.GetCount();
			}
			std::string prodStr = "";
			int prodSum = 0;
			for (std::vector<lcProduct>::const_iterator it = rit->m_Products.begin(); it != rit->m_Products.end(); ++it)
			{
				const lcProduct& item = *it;
				CITP* itp = g_itpMgr.GetITP((ITEMID)item.m_ID);
				if (!itp)
					continue;
				char buf[0x104] = { 0 };
				sprintf_s(buf, sizeof(buf), "%sx%d(%d) ", itp->m_name, item.GetCount(), itp->GetPrice() * item.GetCount());
				prodStr += std::string(buf);
				prodSum += itp->GetPrice() * item.GetCount();
			}
			char buf2[0x104] = { 0 };
			sprintf_s(buf2, sizeof(buf2), "%7d %2s %7d", matSum, matSum <= prodSum ? "<=" : ">", prodSum);
			fprintf(fp, "%s : materials:%s products:%s \n", buf2, matStr.c_str(), prodStr.c_str());
		}
	}
	fclose(fp);
}

// OFFSET: 0x005973A9
// FUNCTION: fn_08689
extern "C" int ChangeMaterialMgrLuaGlueFunc_InsertRecipe(lua_State* L)
{
	if (lua_type(L, -3) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1st is must table").c_str());
		return 2;
	}
	if (lua_type(L, -2) != LUA_TTABLE)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2nd is must table").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 3rd is must number").c_str());
		return 2;
	}
	int chance = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);

	std::vector<lcItem> mats;

	for (int idx = 1; ; ++idx)
	{
		lua_pushinteger(L, idx);
		lua_gettable(L, -3);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("Material element(%d) is must table", idx).c_str());
			return 2;
		}
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		int id = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		std::string name = lua_tostring(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 3);
		lua_gettable(L, -2);
		int cnt = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pop(L, 1);

		if (id != g_itpMgr.GetITID(name.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("item [%s] is not found!", name.c_str()).c_str());
			return 2;
		}
		mats.push_back(lcItem(id, cnt));
	}
	lua_pop(L, 1);

	std::vector<lcProduct> prods;
	for (int idx = 1; ; ++idx)
	{
		lua_pushinteger(L, idx);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("Product element(%d) is must table", idx).c_str());
			return 2;
		}
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		int id = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		std::string name = lua_tostring(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 3);
		lua_gettable(L, -2);
		int cnt = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 4);
		lua_gettable(L, -2);
		int rate = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pop(L, 1);

		if (id != g_itpMgr.GetITID(name.c_str()))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("item [%s] not found", name.c_str()).c_str());
			return 2;
		}
		if (g_itpMgr.GetITP((ITEMID)id) == NULL)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("item [%s] not found", name.c_str()).c_str());
			return 2;
		}
		prods.push_back(lcProduct(id, cnt, rate));
	}
	lua_pop(L, 1);

	CChangeMaterialMgr::GetObj()->InsertRecipe(mats, prods, chance);

	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}
