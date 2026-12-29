// LottoDB: the lotto draws in the database, through stored procedures.
#pragma once
#include "ODBC.h"

struct _LOTTO_NUMBERS
{
	int Index;
	int Number[6];
};

class CLottoDB  // no connection of its own (pooled sessions)
{
private:
	static CLottoDB* m_cpSelf;  // ASB6 0x8607ec
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x411fef
	static void DestroyInstance();  // ASB6 0x412056
	static CLottoDB* GetObj() { return m_cpSelf; }

public:
	CLottoDB();
	virtual ~CLottoDB();

	int GetLotto(int lottoID, _LOTTO_NUMBERS& numbers);
	int InsertLotto(int lottoID, _LOTTO_NUMBERS& numbers);
};

inline CLottoDB* InstanceCLottoDB() { return CLottoDB::GetObj(); }
