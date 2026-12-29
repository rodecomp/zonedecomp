// CObjectAIDGenerator: the one pool of account IDs of everything on the maps that isn't a player: NPCs, monsters, floor
// items and skill objects (ASB7 0x41ed65-0x41ef40). ASB7 only; before it CCharacterMgr had the numbers up to 50000 and
// CStaticNPCAIDGenerator those above for the scripts' NPCs. The class name is Gravity's (RTTI), its members are
// CStaticNPCAIDGenerator's.
#pragma once
#include "AegisBuilds.h"

#include <list>

class CObjectAIDGenerator  // 0x18 bytes
{
public:
	static bool CreateInstance(const int in_MinimumAID, const int in_MaximumAID);  // 0x41ee76
	static void DestroyInstance();  // 0x41eee6
	static CObjectAIDGenerator* GetObj() { return m_cpSelf; }

	int Alloc();  // 0x41ee34, 0: none left
	void Free(const int in_AID);  // 0x41eefe, 0 is let through

private:
	CObjectAIDGenerator(const int in_MinimumAID, const int in_MaximumAID);  // 0x41ed65
	virtual ~CObjectAIDGenerator();

private:
	static CObjectAIDGenerator* m_cpSelf;  // 0x9767bc

	bool m_bOK;  // +0x4
	const unsigned long m_MinimumAID;  // +0x8
	const unsigned long m_MaximumAID;  // +0xc
	std::list<int> m_AIDPool;  // +0x10
};
