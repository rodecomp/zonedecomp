// CRefiningPercentage (ASB7, see the header).
#include "../PC.h"  // first: winsock2.h before windows.h
#include "CRefiningPercentage.h"

#include "../CZoneProcessConfigMgr.h"
#include "../../shared/NCriticalErrorLog.h"
#include "../../shared/ThreadText.h"
#include "../../../common/luautility/NLuaState.h"
#include <new>
#include <stdio.h>

extern int g_Free_Server;

CRefiningPercentage* CRefiningPercentage::m_cpSelf = NULL;

namespace
{
const char g_rpFile[] = "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\refining\\crefiningpercentage.cpp";

enum { REFINE_LEVELS = 20 };

bool IsFreeServer()  // 0x71317e
{
	return g_Free_Server != 0;
}
}

// OFFSET: 0x00713539
// FUNCTION: fn_19813
static int LuaGlueFunc_RefiningPercentageSet(lua_State* L)  // 0x713539
{
	if (!lua_istable(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, ThreadText("2nd argment is must table"));
		return 2;
	}
	if (!lua_isnumber(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, ThreadText("1st argment is must number"));
		return 2;
	}

	const int itemLevel = (int)lua_tonumber(L, -2);
	std::vector<int> table;
	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		const int percent = (int)lua_tonumber(L, -1);
		lua_tonumber(L, -2);  // the key, not used
		table.push_back(percent);
		lua_pop(L, 1);
	}
	const FUNC_RESULT result = CRefiningPercentage::GetObj()->Set(itemLevel, table);
	if (!std::get<0>(result))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, FuncResultText(result));
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

// OFFSET: 0x0071368C
// FUNCTION: fn_19814
static int LuaGlueFunc_RefiningPercentageSetAdvanced(lua_State* L)  // 0x71368c
{
	if (!lua_istable(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, ThreadText("2nd argment is must table"));
		return 2;
	}
	if (!lua_isnumber(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, ThreadText("1st argment is must number"));
		return 2;
	}

	const int itemLevel = (int)lua_tonumber(L, -2);
	std::vector<int> table;
	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		const int percent = (int)lua_tonumber(L, -1);
		lua_tonumber(L, -2);  // the key, not used
		table.push_back(percent);
		lua_pop(L, 1);
	}
	const FUNC_RESULT result = CRefiningPercentage::GetObj()->SetAdvanced(itemLevel, table);
	if (!std::get<0>(result))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, FuncResultText(result));
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, "good");
	return 2;
}

// OFFSET: 0x00712D05
// FUNCTION: fn_19801
CRefiningPercentage::CRefiningPercentage(const char* in_File)
	: m_File(in_File)
{
	m_bOK = true;
}

// OFFSET: 0x00712EB1
// FUNCTION: fn_19805
bool CRefiningPercentage::CreateInstance()
{
	const char* file;
	if (IsFreeServer())
		file = CZoneProcessConfigMgr::GetObj()->IsRefiningEvent() ? "RefiningPercentagefree(event).lua" : "RefiningPercentagefree.lua";
	else
		file = CZoneProcessConfigMgr::GetObj()->IsRefiningEvent() ? "RefiningPercentage(event).lua" : "RefiningPercentage.lua";

	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CRefiningPercentage(file);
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
	m_cpSelf->WriteLog();
	return true;
}

// OFFSET: 0x00712B75
// FUNCTION: fn_19793
void CRefiningPercentage::DestroyInstance()
{
	DeleteInstance();
}

// OFFSET: 0x00712B92
// FUNCTION: fn_19795
int CRefiningPercentage::GetPercent(int in_ItemLevel, int in_RefineLevel, bool in_Advanced) const
{
	return GetObj()->GetPercentage(in_ItemLevel, in_RefineLevel, in_Advanced);
}

// OFFSET: 0x00712F7B
// FUNCTION: fn_19806
void CRefiningPercentage::DeleteInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00712F93
// FUNCTION: fn_19807
int CRefiningPercentage::GetPercentage(int in_ItemLevel, int in_RefineLevel, bool in_Advanced) const
{
	const PercentTable& table = in_Advanced ? m_Advanced : m_Normal;
	PercentTable::const_iterator iter = table.find(in_ItemLevel);
	if (iter == table.end())
		return 0;
	if (in_RefineLevel < 0)
		return 0;
	if (in_RefineLevel >= iter->second.size())
		return 0;
	return iter->second[in_RefineLevel];
}

// OFFSET: 0x007132BD
// FUNCTION: fn_19811
FUNC_RESULT CRefiningPercentage::Set(int in_ItemLevel, std::vector<int> in_Table)
{
	if (in_Table.size() != REFINE_LEVELS)
		return FUNC_RESULT(false, "percentage table size not 20.", g_rpFile, 0x6d);
	if (in_ItemLevel < 0)
		return FUNC_RESULT(false, "item level less than zero.", g_rpFile, 0x6e);
	if (in_ItemLevel > 4)
		return FUNC_RESULT(false, "item level greater than 4.", g_rpFile, 0x6f);
	m_Normal[in_ItemLevel] = in_Table;
	return FUNC_RESULT(true, "good", g_rpFile, 0x73);
}

// OFFSET: 0x007133FB
// FUNCTION: fn_19812
FUNC_RESULT CRefiningPercentage::SetAdvanced(int in_ItemLevel, std::vector<int> in_Table)
{
	if (in_Table.size() != REFINE_LEVELS)
		return FUNC_RESULT(false, "percentage table size not 20.", g_rpFile, 0x7c);
	if (in_ItemLevel < 0)
		return FUNC_RESULT(false, "item level less than zero.", g_rpFile, 0x7d);
	if (in_ItemLevel > 4)
		return FUNC_RESULT(false, "item level greater than 4.", g_rpFile, 0x7e);
	m_Advanced[in_ItemLevel] = in_Table;
	return FUNC_RESULT(true, "good", g_rpFile, 0x82);
}

// OFFSET: 0x00712FE1
// FUNCTION: fn_19808
bool CRefiningPercentage::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "RefiningPercentageSet", LuaGlueFunc_RefiningPercentageSet);
	lua_register(L, "RefiningPercentageSetAdvanced", LuaGlueFunc_RefiningPercentageSetAdvanced);

	if (luaL_loadfile(L, m_File.c_str()) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningPercentage", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningPercentage", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningPercentage", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CRefiningPercentage", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CRefiningPercentage", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00713189
// FUNCTION: fn_19810
void CRefiningPercentage::WriteLog() const
{
	// OFFSET: 0x00712DC8
	// FUNCTION: fn_19803
	auto writeTable = [](const PercentTable in_Table)  // 0x712dc8
	{
		for (PercentTable::const_iterator iter = in_Table.begin(); iter != in_Table.end(); ++iter)
		{
			std::string line = ThreadText("%2d ItemLevel", iter->first);
			for (std::vector<int>::const_iterator percent = iter->second.begin(); percent != iter->second.end(); ++percent)
				line += ThreadText(",%3d", *percent);
			NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x15a, "%s", line.c_str());
		}
	};

	const bool output = NCriticalErrorLog::GetObj()->GetOutput();
	NCriticalErrorLog::GetObj()->SetOutput(true);
	NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x160, "refining percentage file name : %s", m_File.c_str());
	NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x161, "refining free server: %d", IsFreeServer());
	NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x162, "Refining Percentage Increase Event:%d",
		CZoneProcessConfigMgr::GetObj()->IsRefiningEvent());
	NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x163, "refining rate tbl(normal)");
	writeTable(m_Normal);
	NCriticalErrorLog::GetObj()->WriteFmt(g_rpFile, 0x165, "refining rate tbl(advance or cash)");
	writeTable(m_Advanced);
	NCriticalErrorLog::GetObj()->SetOutput(output);
}
