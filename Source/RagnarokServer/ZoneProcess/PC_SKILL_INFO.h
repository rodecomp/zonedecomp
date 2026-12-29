// PC_SKILL_INFO (base build PDB, 44 bytes): one skill of a player (CPCSkill's skill maps).
#pragma once

struct PC_SKILL_INFO
{
	// --- pc36 additions ---
	// OFFSET: 0x0047D505
	// FUNCTION: fn_03707
	PC_SKILL_INFO()  // base build PDB (PC.obj); type stays unset; ASB7: 0x47d505; type stays unset
		: level(0), typeBefore(-1), disposableLevel(0), orgDispLevel(0), imitationLevel(0), count(0), skillUseType(-1),
		  bDBupdateWhenLogout(false), Data(0), isInDB(false)
	{
	}
	// --- end pc36 additions ---

	int level;
	int type;
	int typeBefore;
	int disposableLevel;
	int orgDispLevel;
	int imitationLevel;
	int count;
	short skillUseType;
	bool bDBupdateWhenLogout;
	int Data;
	bool isInDB;  // +0x24, name ours: LoadSkill3rd_Parse 0x70a626 sets it, DeleteSkillFromItemServer 0x708494 asks
};
