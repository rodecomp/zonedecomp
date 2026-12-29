// The one object, g_petLog, is defined here (its dynamic initializer is in this unit in the base build); LTCG folds it
// into AddPetLog and AddLog. ConnectToDatabase is folded (ICF) into CMercenaryLog's.
#include "PetLog.h"
#include "AegisBuilds.h"
#include "NCriticalErrorLog.h"

extern char g_dbPWD[];

CPetLog g_petLog;

