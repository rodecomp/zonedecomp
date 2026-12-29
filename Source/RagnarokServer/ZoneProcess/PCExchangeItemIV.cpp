// CPCExchangeItemIV: the items and money a character offers in a trade (base build: PCExchangeItemIV.obj). Its Init,
// Add, Reset and GetMoney are CPCExtraItemIV's twins (the base build's ICF folds them).
#include "PCExchangeItemIV.h"
#include "AegisChanges.h"


// OFFSET: 0x00531E02
// FUNCTION: fn_06427
CPCExchangeItemIV::CPCExchangeItemIV()
{
}

// OFFSET: 0x00531E2E
// FUNCTION: fn_06428
CPCExchangeItemIV::~CPCExchangeItemIV()
{
}

// FOLDED: fn_06350
void CPCExchangeItemIV::Init()
{
	m_money = 0;
	CPCItemInventory::Init();
}

// OFFSET: 0x00531E92
// FUNCTION: fn_06430
IVItItem* CPCExchangeItemIV::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	return CPCItemInventory::Add(item, par1, 0);
}

// FOLDED: fn_06351
void CPCExchangeItemIV::Reset()
{
	m_money = 0;
	CPCItemInventory::Reset();
}

// FOLDED: fn_01694
void CPCExchangeItemIV::Clear()  // the money stays
{
	CPCItemInventory::Clear();
}

// OFFSET: 0x00531EE0
// FUNCTION: fn_06431
int CPCExchangeItemIV::GetMoney()
{
	int money = m_money;
	m_money = 0;
	return money;
}

void CPCExchangeItemIV::SetMoney(int money)
{
	m_money = money;
}
