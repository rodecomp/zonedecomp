// CSectionLog: a text log file of its own, written line by line under a critical section, and its two singletons,
// CGameGuardLog and CNpcEventLog. Decompiled; names and layout from the base build's PDB.
#pragma once
#include "stdafx.h"
#include <string>

class CSectionLog
{
protected:
	CSectionLog();
	virtual ~CSectionLog();
	void Init(const char* in_pFileName);

public:
	virtual void Log(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);

private:
	RTL_CRITICAL_SECTION m_csCriticalError;
	std::string m_fileName;
};

class CGameGuardLog : public CSectionLog
{
private:
	static CGameGuardLog* m_isSelf;

private:
	CGameGuardLog();
	virtual ~CGameGuardLog();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CGameGuardLog* GetObj() { return m_isSelf; }
};

class CNpcEventLog : public CSectionLog
{
private:
	static CNpcEventLog* m_isSelf;

private:
	CNpcEventLog();
	virtual ~CNpcEventLog();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CNpcEventLog* GetObj() { return m_isSelf; }
};
