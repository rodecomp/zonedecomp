// HOMUN_DBINFO (base build PDB, 76 bytes): a homunculus as the database keeps it.
#pragma once
#include "AegisChanges.h"

struct HOMUN_DBINFO
{
	int exp;
	int bodystate;
	int healthstate;
	int effectstate;
	int fullness;
	int modified;
	float relation;
	short clevel;
	short job;
	short SKPoint;
	int hp;  // +0x24
	int maxhp;
	short sp;
	short maxsp;
	short accessory;
	short property;
	char name[24];
	unsigned char Str;
	unsigned char Agi;
	unsigned char Vit;
	unsigned char Int;
	unsigned char Dex;
	unsigned char Luk;
};
