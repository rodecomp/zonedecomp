// CNeoPackageItem_Lua (base build: NeoPackageItem_Lua.obj): the package table loaders and their two Lua functions.
// MakeFormatString is the Lua loaders' copy-pasted helper (an anonymous-namespace copy per unit).
#include "AegisBuilds.h"
#include "NeoPackageItem_Lua.h"
#include "NeoPackageItem.h"
#include "ITPMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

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

using namespace NEO_PACKAGEITEM;

// InsertPackage(package, box, item, count, hour, onair, guid, probability): puts an item into a package's box
// OFFSET: 0x006A883E
// FUNCTION: fn_17192
extern "C" int NeoPackageItem_InsertPackage(lua_State* L)
{
	if (!lua_isstring(L, -8))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 1st is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -7))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 2st is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -6))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 3st is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -5))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 4st is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -4))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 5st is must number").c_str());
		return 2;
	}
	if (lua_type(L, -3) != LUA_TBOOLEAN)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 6nd is must boolean").c_str());
		return 2;
	}
	if (lua_type(L, -2) != LUA_TBOOLEAN)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 7rd is must boolean").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 8th is must number").c_str());
		return 2;
	}

	InItem item;
	memset(&item, 0, sizeof(item));
	item.Rndrate = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	item.bGUID = lua_toboolean(L, -1) != 0;
	lua_settop(L, -2);
	item.bBroadcasting = lua_toboolean(L, -1) != 0;
	lua_settop(L, -2);
	item.HireHour = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	item.Cnt = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	std::string strItem = lua_tostring(L, -1);
	lua_settop(L, -2);
	std::string strBox = lua_tostring(L, -1);
	lua_settop(L, -2);
	std::string strPackage = lua_tostring(L, -1);
	lua_settop(L, -2);

	if ((unsigned int)item.Rndrate >= INT_MAX)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("package [%s]  over values 'probability' ( INT_MAX: %d ) ",
			strPackage.c_str(), INT_MAX).c_str());
		return 2;
	}
	int packageID = g_itpMgr.GetITID(strPackage.c_str());
	if (packageID == 0)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("package [%s] is not found!", strPackage.c_str()).c_str());
		return 2;
	}
	const int itemID = g_itpMgr.GetITID(strItem.c_str());
	if (itemID == 0)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("package [%s] item[%s] not found!", strPackage.c_str(), strItem.c_str())
			.c_str());
		return 2;
	}
	if (strBox.empty())
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("package [%s] package Type NULL String!", strPackage.c_str()).c_str());
		return 2;
	}
	item.ITID = itemID;
	CActualNeoPackageItem::GetObj()->InsertItem(packageID, strBox.c_str(), item);
	lua_pushboolean(L, 1);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// SetGiftNumber(package ID, box, item ID, gift number)
// OFFSET: 0x006A8CBB
// FUNCTION: fn_17193
extern "C" int NeoPackageItem_SetGift_Number(lua_State* L)
{
	if (!lua_isnumber(L, -4))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 1st is must number").c_str());
		return 2;
	}
	if (!lua_isstring(L, -3))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 2st is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -2))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 3st is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, MakeFormatString("argment 4st is must number").c_str());
		return 2;
	}

	int giftNumber = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	int itemID = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	std::string strBox = lua_tostring(L, -1);
	lua_settop(L, -2);
	int packageID = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);

	CActualNeoPackageItem::GetObj()->SetGiftNumber(packageID, strBox.c_str(), itemID, giftNumber);
	lua_pushboolean(L, 1);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// FOLDED: fn_00181
CNeoPackageItem_Lua::CNeoPackageItem_Lua()
{
}

// FOLDED: fn_00591
CNeoPackageItem_Lua::~CNeoPackageItem_Lua()
{
}

// OFFSET: 0x006A86CF
// FUNCTION: fn_17191
bool CNeoPackageItem_Lua::Load_PackageItem()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertPackage", ::NeoPackageItem_InsertPackage);

	if (luaL_loadfile(luaState, PackageItemLuaFileName) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Load_PackageItem()", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Load_PackageItem()", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Load_PackageItem()", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "Load_PackageItem()", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "Load_PackageItem()", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x006A8533
// FUNCTION: fn_17190
bool CNeoPackageItem_Lua::Load_Gift_NumberInfo()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "SetGiftNumber", ::NeoPackageItem_SetGift_Number);

	if (luaL_loadfile(luaState, GiftNumberInfoFileName) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem_lua.cpp", 292,
			"error  CNeoPackageItem_Lua::Load_Gift_NumberInfo() [1]");
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem_lua.cpp", 302,
			"error  CNeoPackageItem_Lua::Load_Gift_NumberInfo() [2]");
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem_lua.cpp", 310,
			"error  CNeoPackageItem_Lua::Load_Gift_NumberInfo() [3]");
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem_lua.cpp", 317,
			"error  CNeoPackageItem_Lua::Load_Gift_NumberInfo() [4]");
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\neopackageitem_lua.cpp", 325,
			"error  CNeoPackageItem_Lua::Load_Gift_NumberInfo() [%s]", msg.c_str());
		return false;
	}
	return true;
}
