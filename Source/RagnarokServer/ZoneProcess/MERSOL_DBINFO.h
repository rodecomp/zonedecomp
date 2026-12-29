// MERSOL_DBINFO (base build PDB, 44 bytes): a player's mercenary as the database keeps it (CPCBattle's m_merceDBInfo).
#pragma once

struct MERSOL_DBINFO
{
	short faith;
	short job;
	short hp;
	short sp;
	short lifeTM;
	int exp;
	int property;
	int bodyState;
	int healthState;
	int effectState;
	int summonCount[3];
};
