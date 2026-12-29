// IVItItem: an inventory item (player/inventory/civititem.cpp and its siblings, base build PDB; Gravity's headers are
// cinventoryitem.h, civititem.h, civitequipitem.h, civitmoneyitem.h...): the item classes'
// members at the base build's PDB offsets, their virtual functions in vftable order, and the item data records the
// inventory saves and loads (packed, as the PDB lays them out). The header's inline functions are the ones the base
// build keeps outside the units' own code (GetType, InitVirtual, the destructors, the empty IBData_* of IVItItem).
// IVItItem's destructor is the compiler's (it leaves the vftable pointer as it is), the others are declared. GetType
// returns an unsigned long (the PDB's type; callers' switches compare unsigned), an enumInventoryItemType value.
#pragma once
#include "InventoryItemType.h"
#include "EQUIPSLOTINFO.h"
#include "AegisBuilds.h"

class CItemDBFmtBuffer;
class CReadBufferAddapter;


// The bits of an equipped item's effect mask: set while the effect is in force, so taking the item off (or a map that
// blocks it) undoes only what was applied. Values from Add 0x4e1f8f and CheckBlockEquipItem 0x459104, names ours.
enum ITEMEFFECT
{
	ITEMEFFECT_SPECIAL = 0x2,  // the item's own special effect (specialitem.dll)
	ITEMEFFECT_CARD1 = 0x4,
	ITEMEFFECT_CARD2 = 0x8,
	ITEMEFFECT_CARD3 = 0x10,
	ITEMEFFECT_CARD4 = 0x20,
	ITEMEFFECT_STATUS = 0x40  // attack, defence and status values
};

// the bit of the card in a slot (0 to 3); 1 for another number, as the exe has it
__forceinline int GetCardItemEffect(int in_Slot)
{
	switch (in_Slot)
	{
	case 0: return ITEMEFFECT_CARD1;
	case 1: return ITEMEFFECT_CARD2;
	case 2: return ITEMEFFECT_CARD3;
	case 3: return ITEMEFFECT_CARD4;
	}
	return 1;
}

#include "IVItItemAsb7.h"
