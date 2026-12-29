// CNpcMobRecycleMgr (NpcMobRecycleMgr.cpp, base build PDB): the monsters taken back for reuse, a list of ready CNpcMobs
// of at most `recycle object generator num` (NPCMOB, the zone's inf file), refilled by Process.
#pragma once
#include <list>

class CNpcMob;

class CNpcMobRecycleMgr
{
	static CNpcMobRecycleMgr* m_cpSelf;
public:
	static CNpcMobRecycleMgr* GetObj() { return m_cpSelf; }
	CNpcMob* Get();
	void Put(CNpcMob* in_cpNpcMob);
	void Process();
	static bool CreateInstance();
	static void DestroyInstance();
private:
	CNpcMobRecycleMgr(int in_Max);
	~CNpcMobRecycleMgr();

	std::list<CNpcMob*> m_List;  // +0 (0xc bytes)
	bool m_bInit;  // +0xc
	int m_Max;  // +0x10
	int m_Count;  // +0x14
};
