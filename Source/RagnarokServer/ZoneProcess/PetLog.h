// CPetLog: what happens to pets (captured, hatched, released...), logged to the database through a stored procedure
// with bound parameters (decompiled; types and names from the base build's PDB).
#pragma once
#include "DatabaseLog.h"
#include "PetDB.h"

// ASB6 has no CPetLog: the ADL (AdvancedDBLog/) writes these records
class CPetLog
{
public:
	void AddPetLog(const unsigned long in_GID, const PET_PROPERTY in_petProperty, const char* in_mapName,
		const int in_logType);
};

#include "AdvancedDBLog/LogDBWorks.h"
