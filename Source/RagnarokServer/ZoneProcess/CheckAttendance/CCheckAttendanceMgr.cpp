// CCheckAttendanceMgr (ASB7, see the header).
#include "PC.h"  // first: winsock2.h before windows.h
#include "CCheckAttendanceMgr.h"

#include "ITPMgr.h"
#include "NLuaMonsterAIMgr.h"
#include "ThreadText.h"
#include <new>
#include <stdio.h>
#include <string>

extern CITPMgr g_itpMgr;

CCheckAttendanceMgr* CCheckAttendanceMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

// (first day, last day), as year * 10000 + month * 100 + day
// OFFSET: 0x006E6993
// FUNCTION: fn_18758
static int LuaGlueFunc_InsertCheckAttendanceConfig(lua_State* L)  // 0x6e6993
{
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "[InsertCheckAttendanceConfig] argument 1st is must number")
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "[InsertCheckAttendanceConfig] argument 2nd is must number")
	const int startDate = (int)lua_tonumber(L, -2);
	const int endDate = (int)lua_tonumber(L, -1);
	CCheckAttendanceMgr::GetObj()->SetStartDate(startDate);
	CCheckAttendanceMgr::GetObj()->SetEndDate(endDate);
	LUA_RESULT(L, true, "good")
}

// (day, item number, count)
// OFFSET: 0x006E6A3B
// FUNCTION: fn_18759
static int LuaGlueFunc_InsertCheckAttendanceReward(lua_State* L)  // 0x6e6a3b
{
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, "[InsertCheckAttendanceReward] argument 1st is must number")
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "[InsertCheckAttendanceReward] argument 2nd is must number")
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "[InsertCheckAttendanceReward] argument 3rd is must number")
	const int day = (int)lua_tonumber(L, -3);
	const int ITID = (int)lua_tonumber(L, -2);

	if (g_itpMgr.GetITP(ITID) == NULL)
		LUA_RESULT(L, false, ThreadText("[InsertCheckAttendanceReward] Check ITID : %d", ITID))
	const int count = (int)lua_tonumber(L, -1);
	if (count <= 0)
		LUA_RESULT(L, false, ThreadText("[InsertCheckAttendanceReward] Check ItemCnt : %d x %d", ITID, count))
	if (!CCheckAttendanceMgr::GetObj()->InsertReward(day, ITID, count))
		LUA_RESULT(L, false, ThreadText("[InsertCheckAttendanceReward] Check RewardInfo : %d %d %d", day, ITID, count))
	LUA_RESULT(L, true, "good")
}

// OFFSET: 0x006E63C3
// FUNCTION: fn_18737
CCheckAttendanceMgr::CCheckAttendanceMgr()
	: m_StartDate(0), m_EndDate(0)
{
	m_bOK = true;
}

// OFFSET: 0x006E65BC
// FUNCTION: fn_18746
bool CCheckAttendanceMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CCheckAttendanceMgr;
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

// OFFSET: 0x006E663B
// FUNCTION: fn_18747
void CCheckAttendanceMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006E6695
// FUNCTION: fn_18749
bool CCheckAttendanceMgr::Init()
{
	if (LoadLuaFile() == false)
		return false;
	return true;
}

// OFFSET: 0x006E66BA
// FUNCTION: fn_18751
bool CCheckAttendanceMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertCheckAttendanceConfig", LuaGlueFunc_InsertCheckAttendanceConfig);
	lua_register(L, "InsertCheckAttendanceReward", LuaGlueFunc_InsertCheckAttendanceReward);

	if (luaL_loadfile(L, "CheckAttendance.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCheckAttendanceMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCheckAttendanceMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCheckAttendanceMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CCheckAttendanceMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CCheckAttendanceMgr", MB_OK);
		return false;
	}
	return true;
}

int CCheckAttendanceMgr::GetToday()
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	return (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
}

// OFFSET: 0x006E67E9
// FUNCTION: fn_18752
bool CCheckAttendanceMgr::InsertReward(int in_Day, int in_ITID, int in_Count)
{
	const std::pair<std::map<int, lcReward>::iterator, bool> result = m_Reward.insert(std::make_pair(in_Day, lcReward(in_ITID, in_Count)));
	return result.second != false;
}

// FOLDED: fn_01718
void CCheckAttendanceMgr::SetStartDate(int in_Date)
{
	m_StartDate = in_Date;
}

// FOLDED: fn_16867
void CCheckAttendanceMgr::SetEndDate(int in_Date)
{
	m_EndDate = in_Date;
}

// OFFSET: 0x006E6653
// FUNCTION: fn_18748
std::pair<int, int> CCheckAttendanceMgr::GetReward(int in_Day) const
{
	std::map<int, lcReward>::const_iterator iter = m_Reward.find(in_Day);
	if (iter != m_Reward.end())
		return std::make_pair(iter->second.m_ITID, iter->second.m_Count);
	return std::make_pair(0, 0);
}

// OFFSET: 0x006E66A0
// FUNCTION: fn_18750
bool CCheckAttendanceMgr::IsInPeriod(int in_Date) const
{
	return in_Date >= m_StartDate && in_Date <= m_EndDate;
}
