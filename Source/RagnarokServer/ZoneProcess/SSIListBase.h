// The search store item list's entries (SSIListBase.cpp, base build PDB): a store's item (SSIListInfo), allocated from
// a pool (gAllocatorSSIListInfo) and held by AllocSSIListInfoData; ResultItemInfo is the search result's packet form.
#pragma once
#include "AegisBuilds.h"  // ITEMID

#include <string>
#include <windows.h>
#include "EQUIPSLOTINFO.h"
#include "ItemRandomOption/ItemRandomOption.h"
#include "CMemoryAllocator.h"

#pragma pack(push, 1)
struct ResultItemInfo
{
	unsigned int SSI_ID;
	unsigned int AID;
	char StoreName[80];
	ITEMID ITID;
	unsigned char ItemType;
	int price;
	unsigned short count;
	unsigned char refiningLevel;
	EQUIPSLOTINFO CardSlot;
	unsigned char randomOption[25];  // +0x74, name ours: the item's random options (0x73fd93)

	// OFFSET: 0x0073FB35
	// FUNCTION: fn_21011
	ResultItemInfo()
	{
		SecureZeroMemory(StoreName, sizeof(StoreName));
		SecureZeroMemory(&CardSlot, sizeof(CardSlot));
		SecureZeroMemory(randomOption, sizeof(randomOption));
		SSI_ID = 0;
		AID = 0;
		ITID = 0;
		ItemType = 0;
		price = 0;
		count = 0;
		refiningLevel = 0;
	}

	// the store's name copied with a terminator in its last byte
	// OFFSET: 0x0073FAC4
	// FUNCTION: fn_21010
	ResultItemInfo(const ResultItemInfo& other)
	{
		memcpy_s(StoreName, sizeof(StoreName), other.StoreName, sizeof(StoreName) - 1);
		StoreName[sizeof(StoreName) - 1] = '\0';
		SSI_ID = other.SSI_ID;
		AID = other.AID;
		ITID = other.ITID;
		ItemType = other.ItemType;
		price = other.price;
		count = other.count;
		CardSlot = other.CardSlot;
		refiningLevel = other.refiningLevel;
		*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(other.randomOption);
	}
};
#pragma pack(pop)

struct SSIListInfo
{
	unsigned int SSI_ID;
	unsigned int AID;
	std::string StoreName;
	short x;
	short y;
	int price;
	ITEMID ITID;
	unsigned char ItemType;
	unsigned short count;
	unsigned char refiningLevel;
	EQUIPSLOTINFO CardSlot;

	SSIListInfo() { Clear(); }

	void Clear()
	{
		SSI_ID = 0;
		AID = 0;
		StoreName.clear();
		x = 0;
		y = 0;
		price = 0;
		ITID = 0;
		ItemType = 0;
		count = 0;
		refiningLevel = 0;
		CardSlot.info[0] = 0;
		CardSlot.info[1] = 0;
		CardSlot.info[2] = 0;
		CardSlot.info[3] = 0;
	}

};

extern CMemoryAllocator<SSIListInfo> gAllocatorSSIListInfo;

struct AllocSSIListInfoData
{
	AllocSSIListInfoData();
	virtual ~AllocSSIListInfoData();

	SSIListInfo* operator->() { return m_pData; }
	operator SSIListInfo*() { return m_pData; }

	SSIListInfo* m_pData;
};
