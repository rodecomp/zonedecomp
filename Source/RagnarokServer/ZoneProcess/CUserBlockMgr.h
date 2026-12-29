// CUserBlockMgr: the accounts warned or blocked for cheating, logged to the database through a stored procedure
// (decompiled; types and names from the base build's PDB). Its one object, g_UserBlockMgr, is ZoneProcess2nd's.
#pragma once
#include "DatabaseLog.h"

class CUserBlock
{
public:
	enum enumTYPE
	{
		TYPE_WARNNING = 1,
		TYPE_BLOCK = 2,
	};

	enum enumREASON
	{
		REASON_UNKNOWN_PACKET = 1,
		REASON_CLIENT_INVALID = 2,
		REASON_CLIENT_MODIFYIMT_WINSOCK = 3,
		REASON_ZENY_ERROR = 4,
		REASON_CLIENT_MODIFYIMT_GDI32 = 5,
		REASON_CLIENT_DEBUGGING = 6,
		REASON_CLIENT_CHECKSUM_ERROR = 7,
		REASON_RESPONSE_TIMEOUT = 8,
		REASON_HACKSHIELD_ERROR = 9,
		REASON_BANKING_ERROR = 10,  // 0x6cfa9b; name ours
	};

	CUserBlock(const enumTYPE in_Type, const unsigned long in_AID, const enumREASON in_Reason, const long in_EndDate)
		: m_Type(in_Type), m_AID(in_AID), m_Reason(in_Reason), m_EndDate(in_EndDate)
	{
	}
	~CUserBlock() {}

	int m_Type;
	unsigned long m_AID;
	int m_Reason;
	long m_EndDate;
};

class CUserBlockMgr : public CDatabaseLog<CUserBlock*>
{
public:
	virtual void ConnectToDatabase(const char* in_DSN);
	void AddR2(const CUserBlock::enumTYPE in_Type, const CUserBlock::enumREASON in_Reason, const unsigned long in_AID,
		const int in_Second);
private:
	virtual int SaveToDatabase(void* in_hStmt, CUserBlock* in_cpUserBlock);
public:
	CUserBlockMgr();
	virtual ~CUserBlockMgr();
};

extern CUserBlockMgr g_UserBlockMgr;
