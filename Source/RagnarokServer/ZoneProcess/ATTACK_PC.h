// ATTACK_PC (base build PDB, 20 bytes): a player who attacked an NPC, in CNPCUpdater's list (+8)
#pragma once

struct ATTACK_PC
{
	unsigned long AID;
	int damage;
	int attdamage;
	unsigned long GRID;
	unsigned long GID;
};
