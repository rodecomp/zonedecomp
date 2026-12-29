// CIdentifyEnterTraceLog (ASB7): logs\\IdentifyEnterTraceLog(yyyymmdd).txt, a singleton. Nothing writes to it; the window has a
// button that turns it on and off. The name is Gravity's (RTTI).
#pragma once
#include "AegisBuilds.h"

#include "../shared/NFileLog.h"

class CIdentifyEnterTraceLog : public NFileLog
{
	bool m_bOK;
	static CIdentifyEnterTraceLog* m_cpSelf;  // 0x976804
public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();  // 0x424eca
	static void DestroyInstance();  // 0x424f3a
	static CIdentifyEnterTraceLog* GetObj() { return m_cpSelf; }
private:
	CIdentifyEnterTraceLog();  // 0x424e17
	virtual ~CIdentifyEnterTraceLog();
};
