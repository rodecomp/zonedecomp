// CStatusLog: the characters' (and homunculi's) status point changes, logged to the database.
#pragma once
#include "DatabaseLog.h"

class CCharacter;

// ASB6 has no CStatusLog: the ADL (AdvancedDBLog/) writes these records
class CStatusLog
{
public:
	void AddStatusLog(CCharacter* pc, unsigned long str, unsigned long agi, unsigned long vit, unsigned long intel,
		unsigned long dex, unsigned long luk, unsigned long jobPoint);
};

#include "AdvancedDBLog/LogDBWorks.h"
