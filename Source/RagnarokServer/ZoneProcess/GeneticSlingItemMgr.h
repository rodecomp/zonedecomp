// CGeneticSlingItemMgr (GeneticSlingItemMgr.cpp, base build PDB): what a Genetic's sling items do when thrown or used up
// (bombs, lumps, food, cocktails and potions). A singleton like CZoneSkillGroupUniqueIDGenerator: its only member is the
// construction flag.
#pragma once
#include "AegisBuilds.h"

// The bomb's hit carries the thrown item with its damage, as the bomb's effects wait for the hit (0x4243af, 0x424242)

class CActor;
class CPC;

class CGeneticSlingItemMgr
{
	bool m_bOK;
	static CGeneticSlingItemMgr* m_cpSelf;
public:
	void OnThrow(int in_ITID, CActor* in_cpThrower, CActor* in_cpTarget);
	void OnConsume(int in_ITID, CPC* in_cpPlayer);
	static bool CreateInstance();
	static void DestroyInstance();
	static CGeneticSlingItemMgr* GetObj() { return m_cpSelf; }
	CGeneticSlingItemMgr();
};
