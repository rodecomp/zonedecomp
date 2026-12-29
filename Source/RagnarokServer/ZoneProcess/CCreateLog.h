// CCreateLog (ASB6 only, 0x860864, name from its RTTI): what the item create command makes and summons
// (logs\\Createlog(yyyymmdd).txt), a singleton. The base build writes it with CErrorLog::CreateLog.
#pragma once
#include "NFileLog.h"

class CCreateLog : public NFileLog
{
private:
	bool m_bOK;
	static CCreateLog* m_cpSelf;

private:
	CCreateLog();
	virtual ~CCreateLog();

public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
	static CCreateLog* GetObj() { return m_cpSelf; }
};
