// LTCG builds the constructor for its one object, g_stackdumpLog, and passes WriteFmt's file name in ebx and
// Write's `this` in esi. WriteStack's inline assembly leaves that function unoptimised, and its locals unordered by
// /GS: their slots follow their declarations (dwDisplacement declared where it's zeroed, pSymbol before it's set;
// the names are the base build PDB's).
#include <stdarg.h>
#include "StackDumpLog.h"
#include <imagehlp.h>

CStackDumpLog::CStackDumpLog()
{
	InitializeCriticalSection(&m_CS);
	m_bSymbolReady = false;
	SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
	if (SymInitialize(GetCurrentProcess(), NULL, TRUE) == TRUE)
		m_bSymbolReady = true;
}

CStackDumpLog::~CStackDumpLog()
{
	if (m_bSymbolReady == true)
		SymCleanup(GetCurrentProcess());
	DeleteCriticalSection(&m_CS);
}

void CStackDumpLog::WriteFmt(const char* in_pSourceFileName, int in_Line, const char* in_pFmt, ...)
{
	char buffer[2048 + 1] = { 0 };

	va_list va;
	va_start(va, in_pFmt);
	_vsnprintf(buffer, 2048, in_pFmt, va);
	va_end(va);

	Write(in_pSourceFileName, in_Line, buffer);
}

void CStackDumpLog::Write(const char* in_pSourceFileName, int in_Line, const char* in_pMessage)
{
	EnterCriticalSection(&m_CS);

	SYSTEMTIME now;
	GetLocalTime(&now);

	char fileName[260] = { 0 };
	wsprintfA(fileName, "stackdumplog.%02d%02d.txt", now.wYear, now.wMonth);

	FILE* fp = fopen(fileName, "a");
	if (fp != NULL)
	{
		fprintf(fp, "%s(%d) %02d-%02d-%02d %02d:%02d:%02d %s\n", in_pSourceFileName, in_Line, now.wYear, now.wMonth,
			now.wDay, now.wHour, now.wMinute, now.wSecond, in_pMessage);
		WriteStack(fp);
		fclose(fp);
	}

	LeaveCriticalSection(&m_CS);
}

void CStackDumpLog::WriteStack(FILE* in_fp) const
{
	if (m_bSymbolReady == false)
		return;

	HANDLE hProcess = GetCurrentProcess();
	HANDLE hThread = GetCurrentThread();

	CONTEXT context = { 0 };
	memset(&context, 0, sizeof(context));
	context.ContextFlags = CONTEXT_FULL;
	__asm
	{
		call CurrentEip
	CurrentEip:
		pop eax
		mov context.Eip, eax
		mov context.Ebp, ebp
		mov context.Esp, esp
	}

	STACKFRAME stackFrame = { 0 };
	stackFrame.AddrPC.Offset = context.Eip;
	stackFrame.AddrPC.Mode = AddrModeFlat;
	stackFrame.AddrStack.Offset = context.Esp;
	stackFrame.AddrStack.Mode = AddrModeFlat;
	stackFrame.AddrFrame.Offset = context.Ebp;
	stackFrame.AddrFrame.Mode = AddrModeFlat;

	DWORD dwDisplacement = 0;
	char chSymbol[256] = "";
	PIMAGEHLP_SYMBOL pSymbol;
	pSymbol = (PIMAGEHLP_SYMBOL)chSymbol;
	pSymbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
	pSymbol->MaxNameLength = 253;

	for (int count = 0; count < 512; ++count)
	{
		if (stackFrame.AddrPC.Offset == 0)
			break;

		if (!StackWalk(IMAGE_FILE_MACHINE_I386, hProcess, hThread, &stackFrame, &context, NULL,
				SymFunctionTableAccess, SymGetModuleBase, NULL))
			break;

		if (count <= 1)
			continue; // WriteStack and Write

		if (SymGetSymFromAddr(hProcess, stackFrame.AddrPC.Offset, &dwDisplacement, pSymbol) == TRUE)
			fprintf(in_fp, "\t0x%08x - %s() + %xh\n", stackFrame.AddrPC.Offset, pSymbol->Name,
				stackFrame.AddrPC.Offset - pSymbol->Address);
		else
			fprintf(in_fp, "\t0x%08x - [Unknown Symbol:Error %d]\n", stackFrame.AddrPC.Offset, GetLastError());
	}
}
