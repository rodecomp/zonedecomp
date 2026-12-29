// CAgitInvestMgr: AgitInvest.lua's LoadCycleTBL; the schedule messages 10 to 13 are CAgitMapRes's for INIT, START, END
// and ANNOUNCE. MakeFormatString is the Lua loaders' copy-pasted helper: the base build's ICF keeps CCookingSystem's
// copy. Gravity's time_t is 32 bits (_time32, _localtime32).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "CAgitInvestMgr.h"
#include "AgitMapRes.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <time.h>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CAgitInvestMgr* CAgitInvestMgr::m_cpSelf = NULL;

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

// OFFSET: 0x006C1C5D
// FUNCTION: fn_17687
inline CAgitInvestMgr::CAgitInvestTBL::~CAgitInvestTBL()
{
}

// OFFSET: 0x006C1ADA
// FUNCTION: fn_17681
CAgitInvestMgr::CAgitInvestMgr()
	: m_nInvestState(END)
{
	m_bOK = true;
}

// OFFSET: 0x006C1C11
// FUNCTION: fn_17686
CAgitInvestMgr::~CAgitInvestMgr()
{
}

// OFFSET: 0x006C1CFC
// FUNCTION: fn_17691
bool CAgitInvestMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAgitInvestMgr();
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

// OFFSET: 0x006C1D66
// FUNCTION: fn_17692
void CAgitInvestMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006C2295
// FUNCTION: fn_17702
extern "C" int LoadCycleTBL(lua_State* L)
{
	if (!lua_isnumber(L, -5))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1 is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -4))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2 is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 3 is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 4 is must number").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 5 is must number").c_str());
		return 2;
	}

	const int sec = lua_tointeger(L, -1);
	const int min = lua_tointeger(L, -2);
	const int hour = lua_tointeger(L, -3);
	const int dayOfWeek = lua_tointeger(L, -4);
	const int type = lua_tointeger(L, -5);
	if (type < CAgitInvestMgr::INIT || type >= CAgitInvestMgr::LAST)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Agit Invest Type is incorrect(%d)", type).c_str());
		return 2;
	}

	if (!InstanceCAgitInvestMgr()->SetCycleTBL(type, dayOfWeek, hour, min, sec))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("failed InstanceCAgitInvestMgr->SetCycleTBL").c_str());
		return 2;
	}

	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x006C2087
// FUNCTION: fn_17696
bool CAgitInvestMgr::SetCycleTBL(const int in_nType, const int in_nDayOfWeek, const int in_nHour, const int in_nMin,
	const int in_nSec)
{
	if (in_nType < INIT || in_nType >= LAST)
		return false;
	return m_mapInvestCycle.insert(MAP_AGIT_INVEST::value_type(in_nType,
		CAgitInvestTBL(in_nDayOfWeek, in_nHour, in_nMin, in_nSec))).second;
}

// OFFSET: 0x006C1F7B
// FUNCTION: fn_17695
void CAgitInvestMgr::SaveInvestState()
{
	if (m_mapInvestCycle.size() != LAST)
	{
		MessageBoxA(NULL, "AgitInvest.lua file error.", "CAgitInvestMgr", MB_OK);
		return;
	}

	time_t now = time(NULL);
	struct tm* t = localtime(&now);
	const unsigned long curTM = ((t->tm_wday * 24 + t->tm_hour) * 60 + t->tm_min) * 60 + t->tm_sec;

	// the scan has no break, so lastState ends as the last entry
	std::map<unsigned long, int> tmMap;
	for (MAP_AGIT_INVEST::iterator iter = m_mapInvestCycle.begin(); iter != m_mapInvestCycle.end(); ++iter)
	{
		const int setTM = ((iter->second.m_nDayOfWeek * 24 + iter->second.m_nHour) * 60 + iter->second.m_nMin) * 60
			+ iter->second.m_nSec;
		tmMap.insert(std::map<unsigned long, int>::value_type(setTM, iter->first));
	}

	int lastState = -1;
	int state = -1;
	for (std::map<unsigned long, int>::iterator iter = tmMap.begin(); iter != tmMap.end(); ++iter)
	{
		const int setTM = iter->first;
		lastState = iter->second;
		if (curTM >= (unsigned long)setTM)
			state = lastState;
	}
	if (state == -1)
		state = lastState;
	m_nInvestState = state;
}

// OFFSET: 0x006C2106
// FUNCTION: fn_17697
void CAgitInvestMgr::SetSchedule(CAgitMapRes* in_cpAgitMapRes)
{
	if (in_cpAgitMapRes == NULL)
		return;

	this->SaveInvestState();
	for (MAP_AGIT_INVEST::iterator iter = m_mapInvestCycle.begin(); iter != m_mapInvestCycle.end(); ++iter)
	{
		int msg;
		switch (iter->first)
		{
		case INIT: msg = 10; break;
		case START: msg = 11; break;
		case END: msg = 12; break;
		case ANNOUNCE: msg = 13; break;
		default: continue;
		}
		in_cpAgitMapRes->Schedule(this->GetNextTM(iter->first), msg);
	}
}

// OFFSET: 0x006C1D7E
// FUNCTION: fn_17693
long CAgitInvestMgr::GetNextTM(const int in_nType)
{
	MAP_AGIT_INVEST::iterator iter = m_mapInvestCycle.find(in_nType);
	time_t now = time(NULL);
	struct tm* t = localtime(&now);
	const unsigned long curTM = (t->tm_hour * 60 + t->tm_min) * 60 + t->tm_sec;
	const unsigned long setTM = (iter->second.m_nHour * 60 + iter->second.m_nMin) * 60 + iter->second.m_nSec;
	const int setDay = iter->second.m_nDayOfWeek;
	const int curDay = t->tm_wday;
	unsigned long remain;
	if (curDay < setDay)
		remain = (setDay - curDay) * 86400 - curTM + setTM;
	else if (curDay == setDay)
	{
		remain = setTM - curTM;
		if (curTM < setTM)
			return now + remain;
		now += 7 * 86400;
	}
	else
		remain = (setDay - curDay + 7) * 86400 - curTM + setTM;
	return now + remain;
}

// OFFSET: 0x006C1E0C
// FUNCTION: fn_17694
bool CAgitInvestMgr::Init()
{
	NLuaState L;
	if (!L.isOK())
		return false;

	luaL_openlibs(L);
	lua_register(L, "LoadCycleTBL", ::LoadCycleTBL);

	if (luaL_loadfile(L, "AgitInvest.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAgitInvestMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAgitInvestMgr", MB_OK);
		return false;
	}

	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAgitInvestMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CAgitInvestMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CAgitInvestMgr", MB_OK);
		return false;
	}

	return true;
}
