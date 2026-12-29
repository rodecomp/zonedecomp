// CPCExtraItemIV (PCExtraItemIV.cpp, base build PDB): an item list that also holds money (a mail's or an
// auction's items, CPCItemInventoryMgr's m_MailItem and m_AuctionItem).
#pragma once
#include "PCItemInventory.h"

class CPCExtraItemIV : public CPCItemInventory
{
public:
	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	void SetMoney(int money);
	int GetMoney();
	virtual void Reset();
	CPCExtraItemIV();
	virtual ~CPCExtraItemIV();
private:
	int m_money;  // +0x20
};
