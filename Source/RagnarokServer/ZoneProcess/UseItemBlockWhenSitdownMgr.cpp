// CUseItemBlockWhenSitdownMgr: CCookingSystem's twin (the same Lua loader, the same singleton). Parameter names are
// ours.
#include "UseItemBlockWhenSitdownMgr.h"
#include "ITPMgr.h"
#include <algorithm>
#include <new>
#include <string>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CUseItemBlockWhenSitdownMgr* CUseItemBlockWhenSitdownMgr::m_cpSelf = NULL;

// OFFSET: 0x005A40C5
// FUNCTION: fn_09092
CUseItemBlockWhenSitdownMgr::CUseItemBlockWhenSitdownMgr()
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x00412701
// FUNCTION: fn_00698
CUseItemBlockWhenSitdownMgr::~CUseItemBlockWhenSitdownMgr()
{
}

// FOLDED: fn_00608
bool CUseItemBlockWhenSitdownMgr::Create()
{
	return true;
}

bool CUseItemBlockWhenSitdownMgr::IsBlockItem(const int in_ITID) const
{
	return std::find(m_ItemList.begin(), m_ItemList.end(), in_ITID) != m_ItemList.end();
}

// OFFSET: 0x005A4327
// FUNCTION: fn_09096
extern "C" int LuaGlueFunc_Add(lua_State* L)
{
	const int ITID = lua_tointeger(L, 1);
	const char* name = lua_tostring(L, 2);
	if (ITID != g_itpMgr.GetITID(name))
	{
		lua_pushboolean(L, false);
		return 1;
	}
	CUseItemBlockWhenSitdownMgr::GetObj()->Add(ITID);
	lua_pushboolean(L, true);
	return 1;
}

// OFFSET: 0x004A432B
// FUNCTION: fn_04458
void CUseItemBlockWhenSitdownMgr::Add(const int in_ITID)
{
	m_ItemList.push_back(in_ITID);
}

// OFFSET: 0x005A41AE
// FUNCTION: fn_09095
bool CUseItemBlockWhenSitdownMgr::Init()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "add", ::LuaGlueFunc_Add);

	if (luaL_loadfile(luaState, "UseItemBlockWhenSitdown.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CUseItemBlockWhenSitdownMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CUseItemBlockWhenSitdownMgr", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "UseItemBlockWhenSitdownMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "UseItemBlockWhenSitdownMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "UseItemBlockWhenSitdownMgr", MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x005A40FE
// FUNCTION: fn_09093
bool CUseItemBlockWhenSitdownMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CUseItemBlockWhenSitdownMgr();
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

// OFFSET: 0x005A4189
// FUNCTION: fn_09094
void CUseItemBlockWhenSitdownMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
