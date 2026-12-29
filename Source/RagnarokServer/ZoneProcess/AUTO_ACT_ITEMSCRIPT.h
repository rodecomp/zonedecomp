// AUTO_ACT_ITEMSCRIPT (base build PDB, 12 bytes): an item script run after a delay.
#pragma once

struct AUTO_ACT_ITEMSCRIPT
{
	unsigned long itemID;
	unsigned long time;
	unsigned char type;
};
