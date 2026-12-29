// NTraceLog: the zone's trace log (logs\\Trace(yyyymmdd).txt), a singleton (base build PDB).
#pragma once
#include "NFileLog.h"

class NTraceLog : public NFileLog
{
	bool m_bOK;
	static NTraceLog* m_cpSelf;
public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
	static NTraceLog* GetObj() { return m_cpSelf; }
private:
	NTraceLog();
	virtual ~NTraceLog();
};
