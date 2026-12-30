// CTWSSCashDB: the Taiwanese accounts' cash and points (usp_tw_ss_cash_get, usp_tw_ss_cash_minus on the "cash" sessions).
// ASB7 only; it stands where CCashItemShopDB was. The class name is Gravity's (RTTI), the members' are ours.
#pragma once
#include "AegisBuilds.h"


class CTWSSCashDB  // 8 bytes
{
public:
	struct lcCash
	{
		int Cash;
		int Point;

		lcCash(const int in_Cash, const int in_Point) : Cash(in_Cash), Point(in_Point) {}
	};
	struct lcMinusResult
	{
		enum enumResult
		{
			RESULT_OK = 1,
			RESULT_ERROR = 5
		};
		int BeforePoint;  // column 4
		int AfterPoint;  // column 5
		int BeforeCash;  // column 2
		int AfterCash;  // column 3
		int Result;  // column 1

		// INLINED
		lcMinusResult(const int in_BeforePoint, const int in_AfterPoint, const int in_BeforeCash, const int in_AfterCash, const int in_Result)
			: BeforePoint(in_BeforePoint), AfterPoint(in_AfterPoint), BeforeCash(in_BeforeCash), AfterCash(in_AfterCash), Result(in_Result)
		{
		}
	};

	static bool CreateInstance();  // 0x43c51b
	static void DestroyInstance();  // 0x43c585
	static CTWSSCashDB* GetObj() { return m_cpSelf; }

	lcCash Get(const int in_AID, const char* in_AccountName);  // 0x43c59d; the AID isn't used
	lcMinusResult Minus(const int in_AID, const char* in_AccountName, int in_Cash, int in_Point);  // 0x43c6fa

private:
	CTWSSCashDB();
	virtual ~CTWSSCashDB();

private:
	static CTWSSCashDB* m_cpSelf;  // 0x976870

	bool m_bOK;  // +0x4
};
