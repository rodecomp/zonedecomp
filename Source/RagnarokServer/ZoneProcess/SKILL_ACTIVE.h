// SKILL_ACTIVE (base build PDB, 16 bytes): a skill an item activates.
#pragma once

struct SKILL_ACTIVE
{
	unsigned long itemID;
	unsigned long SKID;
	unsigned long percent;
	unsigned long time;
	int count;  // +0x10, name ours: how many items of this kind are on
};
