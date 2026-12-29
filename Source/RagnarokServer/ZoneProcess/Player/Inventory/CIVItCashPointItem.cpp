// IVItCashPointItem: a cash point item (base build: CIVItCashPointItem.obj, player/inventory/civitcashpointitem.cpp).
// Its InitReal is IVItNormalItem's and IVItQuestItem's twin, its empty CopyFromParData/CopyToParData each other's:
// the base build's ICF folds them. Parameter names are ours.
#include "IVItItem.h"
#include "CItemDBFmtBuffer.h"
#include "CReadBufferAddapter.h"

