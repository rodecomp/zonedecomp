// CPresentLog: the presents (items) the NPC event scripts hand out, logged to the database.
#pragma once
#include "DatabaseLog.h"

class CPC;

// ASB6 has no CPresentLog: the ADL (AdvancedDBLog/) writes these records
class CPresentLog
{
public:
	void AddPresentLog(CPC* pc, unsigned long itemID);
};

#include "AdvancedDBLog/LogDBWorks.h"
