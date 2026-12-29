// ITEM_RANDOM_OPTION: a random option of an equipment item (ASB7, __GR_ITEM_RANDOM_OPTION). In a header of its own,
// because the item classes, the item DB format and the packets hold it. Names ours.
#pragma once

#pragma pack(push, 1)
struct ITEM_RANDOM_OPTION  // one option of an item: 5 bytes, five to an item
{
	short index;  // EnumVAR's number (EnumVar.lua), 0: none
	short value;
	unsigned char param;
};
#pragma pack(pop)

enum { MAX_ITEM_RANDOM_OPTION = 5 };

struct ITEM_RANDOM_OPTIONS  // an item's five, as a value
{
	ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];
};
