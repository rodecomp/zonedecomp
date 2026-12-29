// OptionInfo (base build PDB, 0x5c bytes): the item options of a player's battle state (CPCBattle::m_optionInfo)
#pragma once
#include "AegisBuilds.h"
#include "MSG_TYPE.h"

struct OptionInfo
{
	struct
	{
		int data1;
		int data2;
		int data3;
	} receiveZENYInfo;  // 12 bytes, so not MSG_TYPE2_THREEDWORD there
	int plusCRI_RANGE;  // +0xc
	bool receiveITMGROUP_ID[7];  // +0x10
	int reflectMagic;  // +0x18
	int damagePercent_CRI[2];  // +0x34
	int healHP_Kill;  // +0x3c
	int healSP_Kill;
	int healHP_Kill_Magic;
	int healSP_Kill_Magic;
	short plusStatusDEF;  // +0x4c
	short healSkillPercent;  // +0x4e
	short neverKnockBack;  // +0x50
	int reservedArmorProperty;  // +0x54
	int receiveItem_Equip;  // +0x58
	// new in ASB7; the names are after the script commands
	int healHP_KillRange;  // CPCBattle +0x4a0: AddHealAmount_KillRange
	int healSP_KillRange;
};
