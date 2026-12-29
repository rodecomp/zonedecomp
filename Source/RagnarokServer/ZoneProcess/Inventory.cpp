// LTCG passes the constructor's `this` in eax. Delete, Load, Save and OnRequest are folded by the base build's
// linker into identical functions of other units.
#include "Inventory.h"
#include "AegisChanges.h"

// OFFSET: 0x0052E40D
// FUNCTION: fn_06338
CInventory::CInventory()
{
}

// OFFSET: 0x0052E416
// FUNCTION: fn_06339
CInventory::~CInventory()
{
}

// OFFSET: 0x0042AA08
// FUNCTION: fn_01372
void CInventory::Delete(Request* request)
{
}

// FOLDED: fn_01372
void CInventory::Load(Request* request)
{
}

// FOLDED: fn_01372
void CInventory::Save(Request* request)
{
}

// FOLDED: fn_00180
int CInventory::OnRequest(Request* request)
{
	return 0;
}
