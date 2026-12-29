// CASH_BUY_ITEM (base build PDB, 10 bytes): one item of a cash shop purchase (CZ_SE_PC_BUY_CASHITEM_LIST)
#pragma once

#pragma pack(push, 1)
struct CASH_BUY_ITEM
{
	unsigned long itemID;
	int count;
	short tab;
};
#pragma pack(pop)
