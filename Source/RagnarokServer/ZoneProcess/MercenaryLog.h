// CMercenaryLog: the mercenaries' summons, logged to the database through a stored procedure with bound parameters
// (decompiled; types from the base build's PDB). The one object, g_MercenaryLog, is defined in MercenaryLog.cpp.
#pragma once
#include "DatabaseLog.h"

class CPC;
class CNpcMercenary;

class CMercenaryLogRecord
{
public:
	enum enumType
	{
		TYPE_UNKNOWN = 0,
	};

	CMercenaryLogRecord(enumType in_Type, CNpcMercenary* const in_cpMercenary, CPC* const in_cpPC);

	enumType m_Type;
	unsigned long m_AID;
	char m_AccountName[0x1c];
	unsigned long m_GID;
	char m_CharacterName[0x1c];
	int m_Job;
	int m_RemainLife;
	int m_Value;
};

// ASB6 has no CMercenaryLog: the ADL (AdvancedDBLog/) writes these records
class CMercenaryLog
{
public:
	void Add(CMercenaryLogRecord::enumType in_Type, CNpcMercenary* const in_cpMercenary, CPC* const in_cpPC);
};

extern CMercenaryLog g_MercenaryLog;

#include "AdvancedDBLog/LogDBWorks.h"
