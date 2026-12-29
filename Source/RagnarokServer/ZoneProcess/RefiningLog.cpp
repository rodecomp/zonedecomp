// LTCG folds the one object, g_refiningLog (CProcessMgr.cpp), into AddRefiningLog and AddLog and passes pPC in eax.
// ConnectToDatabase is folded (ICF) into CMercenaryLog's.
#include "RefiningLog.h"
#include "AegisBuilds.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "AegisChanges.h"
#include "NCriticalErrorLog.h"
#include <stdlib.h>

extern char g_dbPWD[];

