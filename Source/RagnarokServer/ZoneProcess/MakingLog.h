// CMakingLog: the items characters make (forge, brew), logged to the database.
#pragma once
#include "DatabaseLog.h"

class CPC;

// ASB6 has no CMakingLog: the ADL (AdvancedDBLog/) writes these records
class CMakingLog
{
public:
	void AddMakingLog(CPC* pc, unsigned char success, unsigned long itemID, unsigned long material1,
		unsigned long material2, unsigned long material3);
};

#include "AdvancedDBLog/LogDBWorks.h"
