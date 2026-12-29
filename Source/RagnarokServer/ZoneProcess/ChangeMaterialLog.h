// CChangeMaterialLog: the materials characters change (the item, its slots and refining level), logged to the
// database through a stored procedure with bound parameters. Members as the base build's PDB declares them.
#pragma once
#include "DatabaseLog.h"

class CPC;
class IVItItem;

// ASB6 has no CChangeMaterialLog: the ADL (AdvancedDBLog/) writes these records
class CChangeMaterialLog
{
public:
	void Add(int action, CPC* pc, IVItItem* item, int count);
};

#include "AdvancedDBLog/LogDBWorks.h"
