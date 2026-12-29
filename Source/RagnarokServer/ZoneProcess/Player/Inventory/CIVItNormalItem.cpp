// IVItNormalItem: a stackable item (base build: CIVItNormalItem.obj, player/inventory/civitnormalitem.cpp). Its
// InitReal is IVItCashPointItem's and IVItQuestItem's twin; its CopyFromParData/CopyToParData are IVItItem's: the
// base build's ICF folds them. Parameter names are ours.
#include <string.h>
#include "AegisChanges.h"
#include "IVItItem.h"
#include "CItemDBFmtBuffer.h"
#include "CReadBufferAddapter.h"

