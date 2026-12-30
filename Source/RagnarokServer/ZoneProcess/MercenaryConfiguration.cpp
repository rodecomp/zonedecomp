// CMercenaryConfiguration. Parameter names are ours.
#include "MercenaryConfiguration.h"
#include "ITPMgr.h"
#include "NCriticalErrorLog.h"
#include "Path.h"
#include <new>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"

extern CPathData g_pathData;

CMercenaryConfiguration* CMercenaryConfiguration::m_cpSelf = NULL;

// OFFSET: 0x00570574
// FUNCTION: fn_07671
CMercenaryConfiguration::CMercenaryConfiguration()
	: m_ConfigurationFileName("mercenary.lua")
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x005705BD
// FUNCTION: fn_07672
CMercenaryConfiguration::~CMercenaryConfiguration()
{
}

// OFFSET: 0x005707FF
// FUNCTION: fn_07677
bool CMercenaryConfiguration::isScroll(int in_ITID)
{
	SCROLL_CONTAINER_ITER iter = m_ScrollContainer.find(in_ITID);
	if (iter == m_ScrollContainer.end())
		return false;
	return true;
}

// OFFSET: 0x0057062B
// FUNCTION: fn_07674
bool CMercenaryConfiguration::Create()
{
	lua_State* L = luaL_newstate();
	if (L == NULL)
		return false;

	if (luaL_loadfile(L, g_pathData.SetFileName(m_ConfigurationFileName)) != 0 || lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), m_ConfigurationFileName, MB_OK);
		lua_close(L);
		return false;
	}

	lua_getfield(L, LUA_GLOBALSINDEX, "scroll_list");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		const char* name = lua_tostring(L, -2);
		int ITID = static_cast<int>(lua_tonumber(L, -1));
		lua_pop(L, 1);
		if (ITID != g_itpMgr.GetITID(name))
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mercenaryconfiguration.cpp", 63, "ItemID(%d) or ItemName(%s) Miss",
				ITID, name);
			lua_close(L);
			return false;
		}
		if (!m_ScrollContainer.insert(std::make_pair(ITID, name)).second)
		{
			lua_close(L);
			return false;
		}
	}

	lua_close(L);
	return true;
}

// OFFSET: 0x0057077D
// FUNCTION: fn_07675
bool CMercenaryConfiguration::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMercenaryConfiguration();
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

// OFFSET: 0x005707E7
// FUNCTION: fn_07676
void CMercenaryConfiguration::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
