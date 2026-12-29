// ASB6 only (AEGIS_ASB6_LOGIC): CSiegeMgr, the siege times by kind (the map's SIEGETIME_VERSION). The base build has two
// fixed sets of tables (g_Table, g_Table_v15); ASB6 keeps one entry per kind, filled from RO.inf (InitFromRoInf):
// 1 = [SIEGE], 2 = [SIEGE_V15], 3 = [SIEGE_LOWLEVEL]. Read from ASB6 0x67bc16-0x67c242. A kind without an entry is never
// in a siege and its next start is 0. The class name is in the exe's strings ("CSiegeMgr::CreateInstance()"); the member
// names are ours.
#pragma once
#include <map>

class CSiegeTime
{
public:
	CSiegeTime(int in_period, int in_seconds, const int* in_wait, const int* in_isDay, const int* in_next, const int* in_hour);
	bool IsSiege() const;
	long GetNext() const;
	int GetSeconds() const { return m_seconds; }

private:
	int m_period;  // hours
	int m_seconds;
	int m_wait[7];  // the days to wait for the next siege day
	int m_isDay[7];
	int m_next[7];  // the next siege day
	int m_hour[7];  // the start hour
};

// CSiegeMgr::Set's first two arguments: the text comes first in ASB6 (0x67be7d), the kind in ASB7
class CSiegeMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CSiegeMgr* GetObj() { return m_cpSelf; }

	bool Set(int in_kind, const char* in_str, int in_period);
	bool IsSiege(int in_kind);  // whether a siege of this kind runs
	long GetNext(int in_kind);
	int GetSeconds(int in_kind);
	bool IsExist(int in_kind) const { return m_map.find(in_kind) != m_map.end(); }  // the name is ours; folded with 0x595270

private:
	CSiegeMgr();
	~CSiegeMgr();
	bool Create();

	bool m_bOK;
	std::map<int, CSiegeTime> m_map;
	static CSiegeMgr* m_cpSelf;  // 0x860bfc
};
