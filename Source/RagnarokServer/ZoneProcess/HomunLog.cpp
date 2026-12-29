// LTCG folds the one object, g_homunLog (CProcessMgr.cpp), into AddHomunLog and AddLog. ConnectToDatabase is folded
// (ICF) into CMercenaryLog's. descMsg (the log's descriptions) is defined here: the base build keeps its three literals in this unit's .rdata (homun24).
#include "HomunLog.h"
#include "PC.h"
#include "NpcHomun.h"
#include "MapRes.h"
#include "ZoneEnums.h"
#include "AegisChanges.h"

extern char g_dbPWD[];
char* descMsg[3] = { "CREATED", "DELETED", "DISAPPEARED" };

