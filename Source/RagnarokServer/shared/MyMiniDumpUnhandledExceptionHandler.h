// CMyMiniDumpUnhandledExceptionHandler: the unhandled exception filter that writes a minidump and a stack dump, a
// singleton. Decompiled (the lobby server's copy is an empty file); names from the base build's PDB.
#pragma once
#include <windows.h>

class CMyMiniDumpUnhandledExceptionHandler
{
	static CMyMiniDumpUnhandledExceptionHandler* m_cpSelf;
	static char m_MoudleFilePath[MAX_PATH];
	static char m_MoudleFileName[MAX_PATH];
	static void (*m_pOutputFunc)();
	bool m_bOK;
	static LONG __stdcall UnhandledExceptionHandler(EXCEPTION_POINTERS* in_pExceptionInfo);
	static void DeleteOldDumps();  // name ours
public:
	static bool CreateInstance(void (*in_pOutputFunc)());
	static void DestroyInstance();
	bool isOK() const { return m_bOK; }
private:
	CMyMiniDumpUnhandledExceptionHandler(void (*in_pOutputFunc)());
};
