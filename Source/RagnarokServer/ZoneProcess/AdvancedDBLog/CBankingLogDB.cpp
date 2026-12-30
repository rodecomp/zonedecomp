#define _USE_32BIT_TIME_T
#include "AegisChanges.h"
#include "ItemLog.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include <time.h>

// OFFSET: 0x004090E1
// FUNCTION: fn_00420
CBankingLogDB::~CBankingLogDB()
{
}

// OFFSET: 0x0040931A
// FUNCTION: fn_00428
void CBankingLogDB::Init()
{
	m_AID = 0;
	m_GID = 0;
	m_Money = 0;
	m_Amount = 0;
	m_Balance = 0;
	m_Type = 0;
	SecureZeroMemory(m_MapName, sizeof(m_MapName));
}

// OFFSET: 0x0040927E
// FUNCTION: fn_00427
void CBankingLogDB::SetBankingLog(int in_AID, int in_GID, std::string in_MapName, int in_Money, int in_Amount,
	__int64 in_Balance, short in_Type, __int64)
{
	m_Key = static_cast<int>(time(NULL));
	m_AID = in_AID;
	m_GID = in_GID;
	memcpy_s(m_MapName, sizeof(m_MapName), in_MapName.c_str(), sizeof(m_MapName));
	m_Money = in_Money;
	m_Amount = in_Amount;
	m_Balance = in_Balance;
	m_Type = in_Type;
}

// OFFSET: 0x00409343
// FUNCTION: fn_00429
int CBankingLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbLong = 0;
	SQLINTEGER nts = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_AID, 0, &cbLong);
	handler.BindParameter(2, SQL_C_SLONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_MapName)), m_MapName, 0, &nts);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_Money, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_Amount, 0, &cbLong);
	handler.BindParameter(6, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Balance, 0, &cbLong);
	handler.BindParameter(7, SQL_C_SHORT, SQL_TINYINT, 0, &m_Type, 0, &cbLong);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, &cbLong);
	SQLRETURN ret = handler.ExecDirect("{ call usp_add_banking_log( ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\adl(advanced database log)\\cbankinglogdb.cpp", 0x54, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}
