// SKILL_HANDICAP (base build PDB, 8 bytes): a skill's chance to give a bad state.
#pragma once

struct SKILL_HANDICAP
{
	short who;
	short state;
	int percent;
};
