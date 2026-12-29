// SKILL_ACTIVE_OPTION (base build PDB, 12 bytes): a skill an item deactivates.
#pragma once

struct SKILL_ACTIVE_OPTION
{
	unsigned long itemID;
	unsigned long SKID;
	unsigned long time;
};
