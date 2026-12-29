// MAKABLEITEM_INFO (base build PDB, 8 bytes): an item a player asks to make and the three materials it takes.
#pragma once
#include "AegisBuilds.h"  // ITEMID

struct MAKABLEITEM_INFO
{
	ITEMID ITID;
	ITEMID material_ID[3];
};
