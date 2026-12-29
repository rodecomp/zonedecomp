// CPCExchangeItemIV (PCExchangeItemIV.cpp, base build PDB): the items and money a character offers in a trade
// (CPCItemInventoryMgr's m_exchangeItem).
#pragma once
#include "PCItemInventory.h"

class CPCExchangeItemIV : public CPCItemInventory
{
public:
	CPCExchangeItemIV();
	virtual ~CPCExchangeItemIV();
	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	void SetMoney(int money);
	int GetMoney();
	virtual void Reset();
	virtual void Clear();

	int m_money;  // +0x20
};
