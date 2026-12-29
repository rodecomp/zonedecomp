// CRefiningLog: the refining (upgrading) of items, logged to the database through a stored procedure with bound
// parameters (decompiled; types and names from the base build's PDB).
#pragma once
#include "DatabaseLog.h"
#include "AegisChanges.h"

class CPC;

// ASB6 has no CRefiningLog: the ADL (AdvancedDBLog/) writes these records
class CRefiningLog
{
public:
	void AddRefiningLog(CPC* pPC, unsigned char bySuccess, unsigned long dwItemID, unsigned long dwItemLevel,
		__int64 dwItemSerialcode);
};

#include "AdvancedDBLog/LogDBWorks.h"
