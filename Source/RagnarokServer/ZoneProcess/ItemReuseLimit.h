#pragma once
#include <map>
#include "../shared/FuncResult.h"

// ITEMREUSE (base build PDB): an item's reuse limit, the effect state it sets and for how long (ms)
struct ITEMREUSE
{
	int estateID;
	int time;
};

// CItemReuseLimit (ItemReuseLimit.cpp, base build PDB): the items that can't be used again for a while
// (ItemReuseLimit.txt), one global (g_itemReuseLimit)
class CItemReuseLimit
{
public:
	FUNC_RESULT Init();  // 0x5a227c
	bool GetItemReuseLimit(unsigned long in_ItemID, ITEMREUSE& out_Reuse);

private:
	std::map<unsigned long, ITEMREUSE> m_map;
};

extern CItemReuseLimit g_itemReuseLimit;
