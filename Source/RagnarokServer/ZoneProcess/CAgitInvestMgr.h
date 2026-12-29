// CAgitInvestMgr: the guild castles' investment cycle (CAgitInvestMgr.cpp, base build PDB), read from AgitInvest.lua's
// main(), which calls LoadCycleTBL(type, day of week, hour, minute, second) for INIT, START, END and ANNOUNCE. The
// castles schedule their next investment message from it. Members as the PDB declares them; a singleton made by the
// zone's startup (ZsvrStartup1st).
#pragma once
#include <map>

class CAgitMapRes;
struct lua_State;
extern "C" int LoadCycleTBL(lua_State* L);

class CAgitInvestMgr
{
public:
	enum { INIT = 0, START = 1, END = 2, ANNOUNCE = 3, LAST = 4 };
	enum { SUN = 0, MON = 1, TUE = 2, WED = 3, THU = 4, FRI = 5, SAT = 6 };

	class CAgitInvestTBL
	{
	public:
		int m_nDayOfWeek;
		int m_nHour;
		int m_nMin;
		int m_nSec;

	public:
		CAgitInvestTBL(const int in_nDayOfWeek, const int in_nHour, const int in_nMin, const int in_nSec)
			: m_nDayOfWeek(in_nDayOfWeek), m_nHour(in_nHour), m_nMin(in_nMin), m_nSec(in_nSec)
		{
		}
		virtual ~CAgitInvestTBL() {}
	};
	typedef std::map<int, CAgitInvestTBL> MAP_AGIT_INVEST;

public:
	bool isOK() { return m_bOK; }
	bool Init();
	bool SetCycleTBL(const int in_nType, const int in_nDayOfWeek, const int in_nHour, const int in_nMin,
		const int in_nSec);
	void SetSchedule(CAgitMapRes* in_cpAgitMapRes);
	const int GetAgitInvestMsg() { return m_nInvestState; }
	void SetAgitInvestMsg(const int in_nMsg) { m_nInvestState = in_nMsg; }
	long GetNextTM(const int in_nType);
	static bool CreateInstance();
	static void DestroyInstance();

private:
	void SaveInvestState();

private:
	MAP_AGIT_INVEST m_mapInvestCycle;
	friend CAgitInvestMgr* InstanceCAgitInvestMgr();
	static CAgitInvestMgr* m_cpSelf;
	bool m_bOK;
	int m_nInvestState;

private:
	CAgitInvestMgr(const CAgitInvestMgr&);
	CAgitInvestMgr();
	virtual ~CAgitInvestMgr();
	CAgitInvestMgr& operator=(const CAgitInvestMgr&);
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CAgitInvestMgr* InstanceCAgitInvestMgr() { return CAgitInvestMgr::m_cpSelf; }
