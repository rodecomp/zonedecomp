// CCompositionLog: the cards characters compound into equipment, logged to the database (decompiled; types from the
// base build's PDB).
#pragma once
#include "DatabaseLog.h"

class CPC;

// ASB6 has no CCompositionLog: the ADL (AdvancedDBLog/) writes these records
class CCompositionLog
{
public:
	void AddCompositionLog(CPC* pc, unsigned long cardID, unsigned long slot1, unsigned long slot2,
		unsigned long slot3, unsigned long slot4, unsigned short equipItem, __int64 serial);
};

#include "AdvancedDBLog/LogDBWorks.h"
