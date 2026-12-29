// PASERRET (base build PDB, 8 bytes): the result of CPCItemInventoryMgr's inventory parsers.
#pragma once

class PASERRET
{
public:
	enum enumError
	{
		ERROR_NONE = 0,
		ERROR_CRITICAL_MEMORY_ALLOC = 1,
		ERROR_CRITICAL_UNKNOWN_VERSION = 2,
		ERROR_CRITICAL_MISMATCH_TYPE = 3,
		ERROR_CRITICAL_UNKNOWN_PASING_TYPE = 4,
		ERROR_CRITICAL_ZIP_UNCOMPRESS = 5,
		ERROR_CRITICAL_NOTEXIST_TYPE = 6,
		ERROR_CRITICAL_UNKNOWN = 7,
		ERROR_ADD = 8,
	};

	PASERRET() : m_error(ERROR_NONE), m_used_bytes(0) {}
	PASERRET(const enumError in_error, const int in_used_bytes) : m_error(in_error), m_used_bytes(in_used_bytes) {}

	enumError m_error;
	int m_used_bytes;
};
