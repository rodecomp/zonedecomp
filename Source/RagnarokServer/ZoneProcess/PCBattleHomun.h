#pragma once
#include <map>
#include <vector>
#include "HomunDataStuff.h"
#include "AsyncDBWork/Effect3rd.h"

class CNpcHomun;

// CPCBattleHomun (PCBattleHomun.cpp, base build PDB): a player's homunculus' part of CPCBattle (0x20 bytes): its effect
// states and its skills, as the zone saves them
class CPCBattleHomun
{
public:
	// --- npc42 additions ---
	friend class CNpcHomun;  // SetModifiedState fills m_EfstList and m_Skill
	// --- end npc42 additions ---
	CPCBattleHomun();
	~CPCBattleHomun();

	void Reset();
	void SetHomunData(CNpcHomun* in_cpHomun);  // 0x593055
	void GetHomunDBFmt(CNpcHomun* in_cpHomun, HomunDataStuff::CHomunData& out_Data);
	void SetHomunDBFmt(const HomunDataStuff::CHomunData& in_Data);

private:
	friend class CPCBattle;  // battle40: CPCBattle's homunculus functions (PCBattle.cpp) read and fill both
	std::vector<Effect3rd::tagEffect3rdDBFmt> m_EfstList;
	std::map<unsigned short, HO_SKINFO> m_Skill;  // +0x10
};
