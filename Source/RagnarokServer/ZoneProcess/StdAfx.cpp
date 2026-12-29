// The zone's StdAfx.cpp: the precompiled header's unit, with two small helpers (names from the base build's PDB;
// their declarations were in the zone's own stdafx.h, which isn't in source: the shared library's StdAfx.h stands
// in for it). ModifyVar gets var in eax and val in ecx from LTCG, and max (150) folded in from its only caller,
// CNpcHomun::UpgradeStatus_LevelUp.
#include "stdafx.h"

// OFFSET: 0x0068DF36
// FUNCTION: fn_16428
int GetIndexFromBitFlag(int bitFlag)
{
	int index = 0;
	while (bitFlag != 0)
	{
		++index;
		bitFlag >>= 1;
	}
	if (index != 0)
		--index;
	return index;
}

// OFFSET: 0x0068DF51
// FUNCTION: fn_16429
void ModifyVar(int& var, int val, int max)
{
	var += val;
	if (var < 0)
		var = 0;
	if (var > max)
		var = max;
}
