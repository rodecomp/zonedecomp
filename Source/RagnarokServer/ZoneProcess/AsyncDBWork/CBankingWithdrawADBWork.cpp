#define _USE_32BIT_TIME_T
#include "PC.h"
#include "BankingADBWorks.h"

#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include <time.h>

// OFFSET: 0x006C4846
// FUNCTION: fn_17774
CBankingWithdrawADBWork::CBankingWithdrawADBWork()
	: NAsyncDBWork(TYPE_BANKING_WITHDRAW), m_AID(0), m_GID(0), m_Money(0), m_MoneyCheckSum(0), m_Amount(0), m_Balance(0),
	m_Time(0), m_Result(2), m_unknown38(0)
{
}

// OFFSET: 0x006C489A
// FUNCTION: fn_17775
CBankingWithdrawADBWork::~CBankingWithdrawADBWork()
{
}

// FOLDED: fn_17773
void CBankingWithdrawADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const int in_Money,
	const int in_MoneyCheckSum, const int in_Amount, const __int64 in_unknown38)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_Money = in_Money;
	m_MoneyCheckSum = in_MoneyCheckSum;
	m_AID = in_AID;
	m_Amount = in_Amount;
	m_Time = (int)time(NULL);
	m_unknown38 = in_unknown38;
}

// OFFSET: 0x006C48FE
// FUNCTION: fn_17777
bool CBankingWithdrawADBWork::ExecQuery(NODBCCtrl&)
{
	const BANK_BALANCE& balance = GetBalance(m_AID);
	if (balance.result != BALANCE_OK)
	{
		m_Result = balance.result == BALANCE_CHECKSUM ? RESULT_CHECKSUM : RESULT_ERROR;
		return true;
	}
	if (m_Amount < 0 || balance.balance < 0 || balance.balance < m_Amount)
	{
		m_Result = RESULT_NOT_ENOUGH;
		return true;
	}
	__int64 newBalance = balance.balance - m_Amount;
	int balanceCheckSum = m_AID ^ (int)newBalance ^ BANKING_CHECKSUM;
	int moneyCheckSum = m_MoneyCheckSum;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBalance = 4;
	SQLINTEGER cbMoney = 4;
	int procResult = 1;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &procResult, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Money, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_BINARY, 4, 0, &moneyCheckSum, 0, &cbMoney);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &newBalance, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_BINARY, 4, 0, &balanceCheckSum, 0, &cbBalance);
	SQLRETURN ret = Handler.ExecDirect("{ ? = call usp_banking_withdraw2( ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbankingwithdrawadbwork.cpp", 0xc4, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		m_Result = RESULT_ERROR;
		return true;
	}
	while (true)
	{
		ret = Handler.MoreResults();
		if (SQL_NO_DATA == ret)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbankingwithdrawadbwork.cpp", 209, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
			m_Result = RESULT_ERROR;
			return true;
		}
	}
	if (procResult == 1)
	{
		m_Result = RESULT_ERROR;
		return true;
	}
	m_Result = RESULT_SUCCESS;
	m_Balance = newBalance;
	return true;
}
