// EQUIPSLOTINFO (base build PDB): an item's four card slots. Its header in Gravity's tree isn't identified.
#pragma once
#include "AegisBuilds.h"

#pragma pack(push, 1)
struct EQUIPSLOTINFO
{
	ITEMID info[4];
};

// The slots as saved before item DB version 6 and as some packets still have them: 2 bytes each. Name ours.
struct EQUIPSLOTINFO16
{
	unsigned short info[4];
};
#pragma pack(pop)
