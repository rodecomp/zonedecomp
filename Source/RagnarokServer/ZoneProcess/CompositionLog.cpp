// LTCG folds the one object, g_compositionLog (CProcessMgr.cpp), into AddCompositionLog and AddLog and passes pc in
// eax. ConnectToDatabase connects to the log DSN whatever it is given. With g_compositionLogVersion neither 1
// nor 2, SaveToDatabase returns an uninitialized result, as in the base build.
#include "CompositionLog.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "AegisChanges.h"

extern char g_dbPWD[];
extern int g_compositionLogVersion;
static const char LOG_DSN_FILE[] = "log.dsn"; // internal to this unit, as in the base build

