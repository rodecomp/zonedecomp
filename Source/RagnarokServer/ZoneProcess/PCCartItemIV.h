// CPCCartItemIV (PCCartItemIV.cpp, base build PDB): the cart's items, a CPCItemInventory; removing items sends the
// cart's update packet through the owner. m_isFirstCartOn says the cart's items came from the DB this logon.
#pragma once
#include "PCItemInventory.h"

class CPCCartItemIV : public CPCItemInventory
{
public:
	CPCCartItemIV();
	virtual ~CPCCartItemIV();
	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	virtual int Delete(short index);
	virtual int Delete(short index, short count);
	virtual CARItemPtr Remove(short index, short count);
	void SetCartOnFlag(const bool in_isOn) { m_isFirstCartOn = in_isOn; }
	bool IsCartOn() const { return m_isFirstCartOn; }
	virtual void Reset();
private:
	bool m_isFirstCartOn;  // +0x20: 0x59b5a9 reads a byte
};
