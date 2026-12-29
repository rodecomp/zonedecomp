// CProgrammerSupportLog: the programmers' support log (logs\\ps(yyyymmdd).txt), written from the start, a singleton (base build PDB).
#pragma once
#include "NFileLog.h"

class CProgrammerSupportLog : public NFileLog
{
	bool m_bOK;
	static CProgrammerSupportLog* m_cpSelf;
public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
	static CProgrammerSupportLog* GetObj() { return m_cpSelf; }
private:
	CProgrammerSupportLog();
	// Not declared `virtual` (it is, through the base class): LTCG then passes `this` on the stack, as in the base build.
	~CProgrammerSupportLog();
};
