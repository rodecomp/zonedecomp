// SKILL_AUTOSPELL (base build PDB, 12 bytes): a spell cast by chance after a skill.
#pragma once

struct SKILL_AUTOSPELL
{
	unsigned long percent;
	unsigned long SKID;
	short who;
	short level;
};
