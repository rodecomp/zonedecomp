// LTCG folds the one object, g_presentLog (CProcessMgr.cpp), into AddPresentLog and AddLog, from AddPresentLog's
// one caller (CNpcEvent::FuncSavePPL), and passes pc in eax. ConnectToDatabase is folded (ICF) into
// CMercenaryLog's.
#include "PresentLog.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "AegisChanges.h"

extern char g_dbPWD[];

