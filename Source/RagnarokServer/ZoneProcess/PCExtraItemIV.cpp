// CPCExtraItemIV: a mail's or an auction's items and money (base build: PCExtraItemIV.obj). Its Init, Add, Reset
// and GetMoney are CPCExchangeItemIV's twins (the base build's ICF folds them).
#include "PCExtraItemIV.h"

// OFFSET: 0x00531EF5
// FUNCTION: fn_06433
CPCExtraItemIV::CPCExtraItemIV()
{
}

// OFFSET: 0x00531F21
// FUNCTION: fn_06434
CPCExtraItemIV::~CPCExtraItemIV()
{
	m_money = 0;
	CPCItemInventory::Init();
}

// FOLDED: fn_06350
void CPCExtraItemIV::Init()
{
	m_money = 0;
	CPCItemInventory::Init();
}

// FOLDED: fn_06430
IVItItem* CPCExtraItemIV::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	return CPCItemInventory::Add(item, par1, 0);
}

// FOLDED: fn_06351
void CPCExtraItemIV::Reset()
{
	m_money = 0;
	CPCItemInventory::Reset();
}

int CPCExtraItemIV::GetMoney()
{
	int money = m_money;
	m_money = 0;
	return money;
}

void CPCExtraItemIV::SetMoney(int money)
{
	m_money = money;
}
