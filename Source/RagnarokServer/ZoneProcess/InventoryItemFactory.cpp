// LTCG passes the constructor's `this` in eax (`mov dword ptr [eax], offset vftable; ret`).
#include "InventoryItemFactory.h"

CInventoryItemFactory::CInventoryItemFactory()
{
}

CInventoryItemFactory::~CInventoryItemFactory()
{
}
