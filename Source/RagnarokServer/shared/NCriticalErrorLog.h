// NCriticalErrorLog: the zone's critical error log (logs\CriticalError(yyyymmdd).txt), a singleton (base build PDB).
#pragma once
#include "NFileLog.h"

class NCriticalErrorLog : public NFileLog
{
	bool m_bOK;
	static NCriticalErrorLog* m_cpSelf;
public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
	static __forceinline NCriticalErrorLog* GetObj() { return m_cpSelf; }
private:
	NCriticalErrorLog();
	virtual ~NCriticalErrorLog();
};
