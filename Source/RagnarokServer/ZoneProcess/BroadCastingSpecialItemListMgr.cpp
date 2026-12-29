// CBroadCastingSpecialItemListMgr: BroadCastingSpecialItemList.lua's InsertItem takes a table of an item's ID and its
// name; both must agree. MakeFormatString is the Lua loaders' copy-pasted helper (see CBigMonster.cpp).
#include "BroadCastingSpecialItemListMgr.h"
#include "ITPMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CBroadCastingSpecialItemListMgr* CBroadCastingSpecialItemListMgr::m_cpSelf = NULL;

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

// OFFSET: 0x00595004
// FUNCTION: fn_08612
CBroadCastingSpecialItemListMgr::CBroadCastingSpecialItemListMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0059529A
// FUNCTION: fn_08618
extern "C" int BroadCastingSpecialItemList_InsertItem(lua_State* L)
{
	if (!lua_istable(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment is must table").c_str());
		return 2;
	}

	lua_pushinteger(L, 1);
	lua_gettable(L, -2);
	const int itemID = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);

	lua_pushinteger(L, 2);
	lua_gettable(L, -2);
	std::string name = lua_tostring(L, -1);
	lua_pop(L, 1);

	if (itemID != g_itpMgr.GetITID(name.c_str()))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("item [%s] is not found!", name.c_str()).c_str());
		return 2;
	}

	if (!InstanceCBroadCastingSpecialItemListMgr()->InsertItem(itemID))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("container insert fail!", name.c_str()).c_str());
		return 2;
	}

	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x004712D6
// FUNCTION: fn_03327
CBroadCastingSpecialItemListMgr::~CBroadCastingSpecialItemListMgr()
{
}

// OFFSET: 0x00595030
// FUNCTION: fn_08613
bool CBroadCastingSpecialItemListMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CBroadCastingSpecialItemListMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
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

// OFFSET: 0x005950BB
// FUNCTION: fn_08614
void CBroadCastingSpecialItemListMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00595270
// FUNCTION: fn_08617
bool CBroadCastingSpecialItemListMgr::IsBroadCast(int in_ItemID) const
{
	std::set<int>::const_iterator iter = m_setItem.find(in_ItemID);
	return iter != m_setItem.end();
}

// OFFSET: 0x0059524F
// FUNCTION: fn_08616
bool CBroadCastingSpecialItemListMgr::InsertItem(const int in_ItemID)
{
	return m_setItem.insert(in_ItemID).second;
}

// OFFSET: 0x005950E0
// FUNCTION: fn_08615
bool CBroadCastingSpecialItemListMgr::Init()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertItem", ::BroadCastingSpecialItemList_InsertItem);

	if (luaL_loadfile(luaState, "BroadCastingSpecialItemList.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CBroadCastingSpecialItemListMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CBroadCastingSpecialItemListMgr", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CBroadCastingSpecialItemListMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CBroadCastingSpecialItemListMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "CBroadCastingSpecialItemListMgr", MB_OK);
		return false;
	}

	return true;
}
