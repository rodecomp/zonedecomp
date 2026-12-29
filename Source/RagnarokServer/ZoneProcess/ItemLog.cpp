#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
// LTCG folds the one object, g_itemLog (CProcessMgr.cpp), into the record makers and AddLog, and passes the records'
// characters and items in registers. ConnectToDatabase is folded (ICF) into CMercenaryLog's.
#include "AegisChanges.h"
#include "ItemLog.h"
#include "PC.h"
#include "NPC.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "CommonItemInfo.h"
#include "CImportantItem.h"
#include "GVar.h"
#include "ServerInfo.h"
#include "CDateTime.h"
#include "ZoneEnums.h"
#include "InventoryItemType.h"
#include "NCriticalErrorLog.h"
#include <new>

extern char g_dbPWD[];

#include "AdvancedDBLog/AdvancedDBLogMgrAsb6.inl"
#include "AdvancedDBLog/LogDBWorksAsb6.inl"
