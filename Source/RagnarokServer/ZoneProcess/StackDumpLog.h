// CStackDumpLog: writes a message and the calling thread's stack to stackdumplog.<year><month>.txt
// (StackDumpLog.cpp, base build PDB). Parameter names are ours.
#pragma once

#include <windows.h>
#include <stdio.h>

class CStackDumpLog
{
	void WriteStack(FILE* in_fp) const;
public:
	void WriteFmt(const char* in_pSourceFileName, int in_Line, const char* in_pFmt, ...);
	void Write(const char* in_pSourceFileName, int in_Line, const char* in_pMessage);
	CStackDumpLog();
	virtual ~CStackDumpLog();
private:
	bool m_bSymbolReady;
	CRITICAL_SECTION m_CS;
};

extern CStackDumpLog g_stackdumpLog;
