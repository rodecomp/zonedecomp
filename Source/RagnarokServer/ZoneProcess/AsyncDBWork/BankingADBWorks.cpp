// The bank's database works (ASB7, see the header).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"  // first: winsock2.h before windows.h
#include "BankingADBWorks.h"

#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include <time.h>

// OFFSET: 0x006C42F2
// FUNCTION: fn_17767
BANK_BALANCE GetBalance(unsigned long in_AID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_banking_get( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbankingcheckadbwork.cpp", 0x3c, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return BANK_BALANCE(BALANCE_ERROR, 0);
	}
	int checkSum = 0;
	SQLINTEGER cbCheckSum = 4;
	__int64 balance = 0;
	Handler.BindCol(1, SQL_C_SBIGINT, &balance, 0, &cbInt);
	Handler.BindCol(2, SQL_C_BINARY, &checkSum, sizeof(checkSum), &cbCheckSum);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbankingcheckadbwork.cpp", 0x4d, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return BANK_BALANCE(BALANCE_ERROR, 0);
	}
	if (0 != balance && ((int)balance ^ (int)in_AID ^ BANKING_CHECKSUM) != checkSum)
	{
		return BANK_BALANCE(BALANCE_CHECKSUM, 0);
	}
	return BANK_BALANCE(BALANCE_OK, balance);
}

// OFFSET: 0x006C420A
// FUNCTION: fn_17763
CBankingCheckADBWork::CBankingCheckADBWork()
	: NAsyncDBWork(TYPE_BANKING_CHECK), m_AID(0), m_Balance(0), m_Result(RESULT_ERROR)
{
}

// OFFSET: 0x006C4249
// FUNCTION: fn_17764
CBankingCheckADBWork::~CBankingCheckADBWork()
{
}

// FOLDED: fn_17768
void CBankingCheckADBWork::Init(const unsigned long in_AID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_AID = in_AID;
}

// OFFSET: 0x006C42AD
// FUNCTION: fn_17766
bool CBankingCheckADBWork::ExecQuery(NODBCCtrl&)
{
	const BANK_BALANCE& balance = GetBalance(m_AID);
	if (balance.result != BALANCE_OK)
	{
		m_Result = balance.result == BALANCE_CHECKSUM ? RESULT_CHECKSUM : RESULT_ERROR;
		return true;
	}
	m_Balance = balance.balance;
	m_Result = RESULT_SUCCESS;
	return true;
}
