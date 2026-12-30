// The database works of the bank (ASB7): an account's zeny. Class names from ASB7's RTTI; members are ours, the offsets
// ASB7's. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "NAsyncDBWork.h"

template <class T> class CObjectRecycleMgr;

const int BANKING_CHECKSUM = 0x294029;

enum enumBalance { BALANCE_OK = 0, BALANCE_ERROR = 1, BALANCE_CHECKSUM = 2 };

struct BANK_BALANCE
{
	/* 0000 */ enumBalance result;
	/* 0008 */ __int64 balance;

	// INLINED
	BANK_BALANCE(enumBalance in_Result, __int64 in_Balance) : result(in_Result), balance(in_Balance) {}
};

BANK_BALANCE GetBalance(unsigned long in_AID);

// usp_banking_get, 0x6c42ad: reads the balance
class CBankingCheckADBWork : public NAsyncDBWork
{
public:
	enum enumResult { RESULT_SUCCESS = 0, RESULT_ERROR = 3, RESULT_CHECKSUM = 4 };  // names ours

	unsigned long m_AID;  // +0x14
	__int64 m_Balance;  // +0x18
	int m_Result;  // +0x20

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID);  // 0x6c4496

private:
	CBankingCheckADBWork();
	virtual ~CBankingCheckADBWork();
	friend class CObjectRecycleMgr<CBankingCheckADBWork>;
};

// usp_banking_deposit, 0x6c4567: from the character to the bank; the procedure saves the character's zeny too
class CBankingDepositADBWork : public NAsyncDBWork
{
public:
	enum enumResult { RESULT_SUCCESS = 0, RESULT_OVER = 1, RESULT_REFUSED = 2, RESULT_ERROR = 3, RESULT_CHECKSUM = 4 };  // names ours

	unsigned long m_AID;  // +0x14
	unsigned long m_GID;
	int m_Money;  // +0x1c: the character's afterwards
	int m_MoneyCheckSum;  // +0x20
	int m_Amount;  // +0x24
	__int64 m_Balance;  // +0x28: the account's afterwards
	int m_Time;  // +0x30
	int m_Result;  // +0x34
	__int64 m_unknown38;  // +0x38: always 0 (0x41de21, 0x6c4836)

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_Money, const int in_MoneyCheckSum,
		const int in_Amount, const __int64 in_unknown38);  // 0x6c47fe

private:
	CBankingDepositADBWork();
	virtual ~CBankingDepositADBWork();
	friend class CObjectRecycleMgr<CBankingDepositADBWork>;
};

// usp_banking_withdraw2, 0x6c48fe: from the bank to the character
class CBankingWithdrawADBWork : public NAsyncDBWork
{
public:
	enum enumResult { RESULT_SUCCESS = 0, RESULT_NOT_ENOUGH = 1, RESULT_ERROR = 2, RESULT_CHECKSUM = 3 };  // names ours

	unsigned long m_AID;  // +0x14: as in the deposit's
	unsigned long m_GID;
	int m_Money;
	int m_MoneyCheckSum;
	int m_Amount;
	__int64 m_Balance;
	int m_Time;
	int m_Result;
	__int64 m_unknown38;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_Money, const int in_MoneyCheckSum,
		const int in_Amount, const __int64 in_unknown38);  // 0x6c47fe, folded with the deposit's

private:
	CBankingWithdrawADBWork();
	virtual ~CBankingWithdrawADBWork();
	friend class CObjectRecycleMgr<CBankingWithdrawADBWork>;
};
