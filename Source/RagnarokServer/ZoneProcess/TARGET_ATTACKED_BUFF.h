// TARGET_ATTACKED_BUFF (base build PDB, 16 bytes): a buff given by chance when a player is attacked.
#pragma once

struct TARGET_ATTACKED_BUFF
{
	unsigned long percent;
	short who;
	unsigned short buffType;
	unsigned long time;
	unsigned long value;
};
