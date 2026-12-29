// CSimpleCashShopScript (SimpleCashItemShopScript.cpp): see SimpleCashItemShopScript.h.
#include "SimpleCashItemShopScript.h"
#include <algorithm>
#include "ITPMgr.h"
#include "NLuaMonsterAIMgr.h"
#include <string>
#include <new>
#include <windows.h>

CSimpleCashShopScript* CSimpleCashShopScript::m_cpSelf;

// OFFSET: 0x006A51D4
// FUNCTION: fn_17080
CSimpleCashShopScript::CSimpleCashShopScript()
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x006A5219
// FUNCTION: fn_17081
CSimpleCashShopScript::~CSimpleCashShopScript()
{
}

// FOLDED: fn_00608
bool CSimpleCashShopScript::Create()
{
	return true;
}

// OFFSET: 0x006A543F
// FUNCTION: fn_17086
const std::vector<CASH_ITEM_LIST2>& CSimpleCashShopScript::GetTab(int tab)
{
	static const std::vector<CASH_ITEM_LIST2> ZeroInfo;

	std::map<short, std::vector<CASH_ITEM_LIST2>, std::greater<short> >::iterator iter;
	iter = m_map.find(tab);
	if (iter != m_map.end())
		return iter->second;
	return ZeroInfo;
}

// OFFSET: 0x006A53EF
// FUNCTION: fn_17085
int CSimpleCashShopScript::GetPrice(short tab, int ITID)
{
	std::map<short, std::vector<CASH_ITEM_LIST2>, std::greater<short> >::iterator iter;
	iter = m_map.find(tab);
	if (iter == m_map.end() || iter->second.size() < 1)
		return -1;

	std::vector<CASH_ITEM_LIST2>::iterator item = std::find(iter->second.begin(), iter->second.end(), CASH_ITEM_LIST2(ITID, 0));
	if (item == iter->second.end())
		return -1;
	return item->price;
}

// OFFSET: 0x006A568F
// FUNCTION: fn_17089
extern "C" int LuaGlueFunc_Add_Cash_Item(lua_State* L)
{
	short tab = (short)lua_tointeger(L, 1);
	const char* name = lua_tostring(L, 2);
	int price = lua_tointeger(L, 3);

	ITEMID ITID = g_itpMgr.GetITID(name);
	if (0 >= ITID)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	CSimpleCashShopScript::GetObj()->Add(tab, ITID, price);
	lua_pushboolean(L, true);
	return 1;
}

// 0x61f56d, name ours: add_limited_item(item name, number) only checks that the item exists; the number is read and
// not used
// OFFSET: 0x006A56F6
// FUNCTION: fn_17090
extern "C" int LuaGlueFunc_Add_Limited_Item(lua_State* L)
{
	std::string name = lua_tostring(L, -2);
	const ITEMID ITID = g_itpMgr.GetITID(name.c_str());
	if (0 == ITID)
		lua_pushboolean(L, 0);
	else
		lua_pushboolean(L, 1);
	return 1;
}

// OFFSET: 0x006A5276
// FUNCTION: fn_17082
void CSimpleCashShopScript::Add(const int tab, ITEMID ITID, int price)
{
	std::map<short, std::vector<CASH_ITEM_LIST2>, std::greater<short> >::iterator iter;
	iter = m_map.find(tab);
	if (iter != m_map.end())
	{
		iter->second.push_back(CASH_ITEM_LIST2(ITID, price));
	}
	else
	{
		std::vector<CASH_ITEM_LIST2> list;
		list.push_back(CASH_ITEM_LIST2(ITID, price));
		m_map.insert(std::make_pair(tab, list));
	}
	m_itemIDs.insert((int)ITID);
}

// OFFSET: 0x006A54D8
// FUNCTION: fn_17087
bool CSimpleCashShopScript::Init()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "add_cash_item", LuaGlueFunc_Add_Cash_Item);
	lua_register(luaState, "add_limited_item", LuaGlueFunc_Add_Limited_Item);

	if (luaL_loadfile(luaState, "SimpleCashShopScript.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CSimpleCashShopScript", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CSimpleCashShopScript", MB_OK);
		return false;
	}

	lua_getfield(luaState, LUA_GLOBALSINDEX, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CSimpleCashShopScript", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CSimpleCashShopScript", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "CSimpleCashShopScript", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x006A533E
// FUNCTION: fn_17083
bool CSimpleCashShopScript::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CSimpleCashShopScript();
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

// OFFSET: 0x006A53CA
// FUNCTION: fn_17084
void CSimpleCashShopScript::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
