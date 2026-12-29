// CHomunLog: the homunculi's states (feeding, level ups...), logged to the database.
#pragma once
#include "DatabaseLog.h"
#include "MercenaryDB.h"
#include "AegisChanges.h"

class CNpcHomun;
class CPC;

// ASB6 has no CHomunLog: the ADL (AdvancedDBLog/) writes these records
class CHomunLog
{
public:
	void AddHomunLog(CNpcHomun* homun, HOMUN_DBINFO* info, short type);
};

#include "AdvancedDBLog/LogDBWorks.h"
