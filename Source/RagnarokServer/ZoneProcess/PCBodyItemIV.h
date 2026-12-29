// CPCBodyItemIV (PCBodyItemIV.cpp, base build PDB): a character's body item list, a CPCItemInventory. Quest items
// are counted apart (m_questItemCount, at most 1000, left out of GetSize); arrows and the like merge with the
// equipped arrow's index; every addition tells the hire item control.
#pragma once
#include <vector>
#include "PCItemInventory.h"

class CPCBodyItemIV : public CPCItemInventory
{
public:
	CPCBodyItemIV();
	virtual ~CPCBodyItemIV();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	int IdentifyItem(short index);
	std::vector<short> GetIsMergeItemList() const;
	virtual void Init();
	virtual void Reset();
	virtual int Delete(short index);
	virtual int Delete(short index, short count);
	virtual int GetSize();
private:
	int m_questItemCount;
};
