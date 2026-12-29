#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "CUserBlockMgr.h"
#include "CDateTime.h"
#include "NCriticalErrorLog.h"
#include "CZoneProcessConfigMgr.h"
#include <new>
#include <time.h>

extern char g_GlobaldbPWD[];

// OFFSET: 0x006BF717
// FUNCTION: fn_17589
CUserBlockMgr::CUserBlockMgr()
	: CDatabaseLog<CUserBlock*>()
{
}

// OFFSET: 0x006BF82B
// FUNCTION: fn_17593
CUserBlockMgr::~CUserBlockMgr()
{
}

// OFFSET: 0x006BF945
// FUNCTION: fn_17598
void CUserBlockMgr::ConnectToDatabase(const char* in_DSN)
{
	Connect(in_DSN, CZoneProcessConfigMgr::GetObj()->GetGlobalInfoPwd().c_str());
}

// OFFSET: 0x006BF8DB
// FUNCTION: fn_17597
void CUserBlockMgr::AddR2(const CUserBlock::enumTYPE in_Type, const CUserBlock::enumREASON in_Reason,
	const unsigned long in_AID, const int in_Second)
{
	if (in_Second <= 0)
		return;

	CUserBlock* cpUserBlock = new (std::nothrow) CUserBlock(in_Type, in_AID, in_Reason, _time32(NULL) + in_Second);
	if (cpUserBlock == NULL)
		return;

	AddLog(cpUserBlock);
}

// OFFSET: 0x006BF98E
// FUNCTION: fn_17599
int CUserBlockMgr::SaveToDatabase(void*, CUserBlock* in_cpUserBlock)
{
	if (in_cpUserBlock == NULL)
		return TRUE;

	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_cpUserBlock->m_Type, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_cpUserBlock->m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_cpUserBlock->m_Reason, 0, &cbInt);
	TIMESTAMP_STRUCT EndDate = CDateTime(in_cpUserBlock->m_EndDate);
	SQLINTEGER cbDateTime = sizeof(TIMESTAMP_STRUCT);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &EndDate,
		sizeof(TIMESTAMP_STRUCT), &cbDateTime);

	SQLRETURN ret = Handler.ExecDirect("{ call usp_blockedUser_insert( ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cuserblockmgr.cpp", 80, NULL);
		Handler.Disconnect();
	}

	delete in_cpUserBlock;
	return TRUE;
}
