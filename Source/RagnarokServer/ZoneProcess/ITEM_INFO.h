// ITEM_INFO (base build PDB, 0x68 bytes): an item dropped on a map, as CItem::Init takes it.
#pragma once
#include <string.h>

#include "AegisChanges.h"
#include "EQUIPSLOTINFO.h"
#include "ItemRandomOption/ItemRandomOption.h"

class CMapRes;

struct ITEM_INFO
{
	unsigned long MoveReqLastTime;
	unsigned long state;
	ITEMID ITID;  // +0x8
	unsigned short type;
	unsigned short count;  // +0xc
	bool IsIdentified;
	__int64 unique_identity_numberV2;  // +0x10
	long hire_expire_date;  // +0x18
	bool IsDamaged;  // +0x1c
	unsigned char RefiningLevel;
	EQUIPSLOTINFO slot;  // +0x1e
	int xPos;  // +0x28
	int yPos;  // +0x2c
	unsigned char subX;
	unsigned char subY;
	CMapRes* mapRes;  // +0x34
	char name[24];
	char DropMonsterName[24];
	// each function with an ITEM_INFO clears these first (2013: 0x4d674f, 0x4f091e; ASB6: 0x664b6f, 0x4f4728)
	bool hasOption;  // +0x78; names ours
	ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];  // +0x79
	int dropMonsterJob;  // +0x94: -1 when no monster dropped it

	// OFFSET: 0x0047D4DA
	// FUNCTION: fn_03706
	ITEM_INFO()  // 0x47d4da
	{
		unique_identity_numberV2 = 0;
		hire_expire_date = 0;
		hasOption = false;
		DropMonsterName[0] = '\0';
		SecureZeroMemory(option, sizeof(option));
		dropMonsterJob = -1;
	}
};
