// CCashItemShopDB: the cash item shop's cash (usp_cash_get, usp_cash_minus_v2) and purchase log
// (usp_insertcashitemshoplog), through stored procedures (CODBCV2). A singleton (GetObj). Names from the base build's
// PDB.
#pragma once
#include "ODBCV2.h"
#include "CashItemShopLogRecord.h"

class CPC;
class CNPC;
class IVItItem;

class CCashItemShopDB  // no connection of its own (pooled sessions)
{
private:
	static CCashItemShopDB* m_cpSelf;

private:
	bool InsertLog(CCashItemShopLogRecord& in_Record);

public:
	static CCashItemShopDB* GetObj() { return m_cpSelf; }
	static bool CreateInstance();  // ASB6 0x6196ad
	static void DestroyInstance();  // ASB6 0x61970e
	bool GetCash(int in_AID, const char* in_pAccountName, int& out_Error_code, int& out_Cash);
	bool MinusUpdateCash(int in_AID, const char* in_ID, int in_Cash, int in_FreeCash, int in_ItemID, int& out_Cash,
		int& out_FreeCash, int& out_Result);
	void Log(CCashItemShopLogRecord::enumACTION in_Action, CPC* in_cpPlayer, CNPC* in_cpShopNPC, IVItItem* in_cpItem,
		int in_ItemCashPrice, int in_ViewCash, int in_BeforeCash, int in_AfterCash);

private:
	CCashItemShopDB();
	virtual ~CCashItemShopDB();
	bool m_bOK;  // +4
};
