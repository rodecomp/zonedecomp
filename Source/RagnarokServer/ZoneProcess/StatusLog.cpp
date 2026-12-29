// LTCG folds the one object, g_statusLog (CProcessMgr.cpp), into AddStatusLog and AddLog and passes the character
// in eax. ConnectToDatabase is folded (ICF) into CMercenaryLog's. Type 8 is a homunculus: the base build stores its
// fullness and relation as the ids.
#include "StatusLog.h"
#include "PC.h"
#include "NpcHomun.h"
#include "ZoneEnums.h"
#include "AegisChanges.h"

extern char g_dbPWD[];

