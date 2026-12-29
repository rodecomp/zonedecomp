// CPCCartItemIV: the cart's items (base build: PCCartItemIV.obj).
#include "AegisBuilds.h"
#include <winsock2.h>  // before the windows.h that the async DB works bring
#include "PCCartItemIV.h"
#include "PCItemInventoryMgr.h"

#pragma pack(push, 1)
struct PACKET_CART_UPDATE
{
	short header;
	short index;
	int count;
};
#pragma pack(pop)

// OFFSET: 0x0052EB40
// FUNCTION: fn_06365
CPCCartItemIV::CPCCartItemIV()
{
}

// OFFSET: 0x0052EB6C
// FUNCTION: fn_06366
CPCCartItemIV::~CPCCartItemIV()
{
}

// Init and Reset clear the flag (base 0x4c3a45, 0x4c39bb: ICF twins of CPCBodyItemIV's); the constructor does not.
// OFFSET: 0x0052EC83
// FUNCTION: fn_06371
void CPCCartItemIV::Init()
{
	m_isFirstCartOn = 0;
	CPCItemInventory::Init();
}

// OFFSET: 0x0052ED03
// FUNCTION: fn_06373
void CPCCartItemIV::Reset()
{
	m_isFirstCartOn = 0;
	CPCItemInventory::Reset();
}

// OFFSET: 0x0052EBD0
// FUNCTION: fn_06368
IVItItem* CPCCartItemIV::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	return CPCItemInventory::Add(item, 0, 1);
}

// The base build's cart unit holds this body (named CPCStoreItemIV::Delete there, folded with the store's identical
// copy): it sends the 0xf6 delete packet. Same wire layout as PACKET_CART_UPDATE.
// OFFSET: 0x0052EC26
// FUNCTION: fn_06370
int CPCCartItemIV::Delete(short index, short count)
{
	if (CPCItemInventory::Delete(index, count))
	{
		PACKET_CART_UPDATE packet;
		packet.header = 0xf6;
		packet.index = index;
		packet.count = count;
		Request request;
		request.SetID(9);
		request.par1 = 8;
		request.par2 = (int)&packet;
		m_owner->OnMediatorRequest(&request);
		return 1;
	}
	return 0;
}

// OFFSET: 0x0052EC1D
// FUNCTION: fn_06369
int CPCCartItemIV::Delete(short index)
{
	return CPCItemInventory::Delete(index);
}

// OFFSET: 0x0052EC8C
// FUNCTION: fn_06372
CARItemPtr CPCCartItemIV::Remove(short index, short count)
{
	CARItemPtr item = CPCItemInventory::Remove(index, count);
	if ((item).get() != NULL)
	{
		PACKET_CART_UPDATE packet;
		packet.header = 0x125;
		packet.index = index;
		packet.count = count;
		Request request;
		request.SetID(9);
		request.par1 = 8;
		request.par2 = (int)&packet;
		m_owner->OnMediatorRequest(&request);
	}
	return item;
}
