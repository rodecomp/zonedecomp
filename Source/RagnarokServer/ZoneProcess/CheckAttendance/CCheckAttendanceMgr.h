// CCheckAttendanceMgr: the attendance check (ASB7, CheckAttendance\CCheckAttendanceMgr.cpp): an account checks in once a
// day in the event's period, at most 20 days, and gets the day's reward by mail. CheckAttendance.lua fills it. ASB7 only.
// The names of the class, lcReward and the Lua functions are Gravity's (RTTI, strings); the others are ours.
// CAsyncWorkCheckAttendanceUpdate writes the check-in; CPCPacketHandler (PCPacketHandlerAsb7.inc) takes the packets.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <utility>

class CCheckAttendanceMgr  // 0x18 bytes
{
public:
	enum { MAX_COUNT = 20 };  // name ours

	static CCheckAttendanceMgr* GetObj() { return m_cpSelf; }

	class lcReward  // 0xc bytes
	{
	public:
		int m_ITID;  // +0x4
		int m_Count;  // +0x8
		lcReward(int in_ITID, int in_Count) : m_ITID(in_ITID), m_Count(in_Count) {}
		// OFFSET: 0x006E651D
		// FUNCTION: fn_18742
		virtual ~lcReward() {}
	};

	static bool CreateInstance();  // 0x6e65bc
	static void DestroyInstance();  // 0x6e663b

	static int GetToday();  // ours: the local date as year * 10000 + month * 100 + day, written out in each caller

	void SetStartDate(int in_Date);
	void SetEndDate(int in_Date);
	bool InsertReward(int in_Day, int in_ITID, int in_Count);  // 0x6e67e9: false if the day has one
	std::pair<int, int> GetReward(int in_Day) const;  // 0x6e6653: item number and count; 0, 0: none
	bool IsInPeriod(int in_Date) const;  // 0x6e66a0: the first and the last day too

private:
	CCheckAttendanceMgr();  // 0x6e63c3
	// OFFSET: 0x006E64D1
	// FUNCTION: fn_18741
	virtual ~CCheckAttendanceMgr() {}
	bool Init();  // 0x6e6695
	bool LoadLuaFile();  // 0x6e66ba

private:
	static CCheckAttendanceMgr* m_cpSelf;  // 0x97ef78

	bool m_bOK;  // +0x4
	int m_StartDate;  // +0x8
	int m_EndDate;  // +0xc
	std::map<int, lcReward> m_Reward;  // +0x10: by the count of days
};
