// CommonItemInfo (base build PDB, 33 bytes): an item as the mail and auction systems carry it.
#pragma once
#include "EQUIPSLOTINFO.h"

#pragma pack(push, 1)
struct CommonItemInfo
{
	unsigned short ITID;
	int count;
	unsigned short ServerItemType;
	unsigned short Type;
	bool IsIdentified;
	bool IsDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
	__int64 UniqueSerialNum;
	long HireExpireDate;
};
#pragma pack(pop)
