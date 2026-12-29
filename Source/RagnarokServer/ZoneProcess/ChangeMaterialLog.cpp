// LTCG folds the one object, g_ChagneMaterialLog (the base build's spelling; CProcessMgr.cpp), into Add and AddLog and
// passes pc in ecx and item in edi. The log names this file as Gravity's build saw it.
#include "ChangeMaterialLog.h"
#include "PC.h"
#include "IVItItem.h"
#include "MapRes.h"
#include "ServerInfo.h"
#include "ZoneEnums.h"
#include "InventoryItemType.h"
#include "NCriticalErrorLog.h"
#include <new>
#include <stdio.h>

extern char g_dbPWD[];

