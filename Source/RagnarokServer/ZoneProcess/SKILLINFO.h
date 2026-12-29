// SKILLINFO (base build PDB, 37 bytes): one skill as CSkillTypeInfoMgr::AddSkill passes it to the character
// (CM_ADDSKILL).
#pragma once

#pragma pack(push, 1)
struct SKILLINFO
{
	unsigned short SKID;  // +0x0
	int type;  // +0x2
	short level;  // +0x6
	short spcost;  // +0x8
	short attackRange;  // +0xa
	char skillName[24];  // +0xc
	bool upgradable;  // +0x24
};
#pragma pack(pop)
