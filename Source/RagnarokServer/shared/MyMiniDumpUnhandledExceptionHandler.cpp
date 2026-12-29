// CMyMiniDumpUnhandledExceptionHandler: decompiled. On an unhandled exception it writes <module>.<time>.dmp through
// DBGHELP.DLL's MiniDumpWriteDump (the module's folder first), appends the registers, a walk of the stack and its
// first 256 bytes to StackDump.txt, then calls the output function it was created with.
#include "MyMiniDumpUnhandledExceptionHandler.h"
#include <imagehlp.h>
#include <stdio.h>
#include <stdarg.h>
#include <new>
#include <io.h>
#include <algorithm>
#include <functional>
#include <string>
#include <vector>

typedef BOOL (WINAPI *MINIDUMPWRITEDUMP)(HANDLE hProcess, DWORD dwPid, HANDLE hFile, MINIDUMP_TYPE DumpType,
	CONST PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam, CONST PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam,
	CONST PMINIDUMP_CALLBACK_INFORMATION CallbackParam);

CMyMiniDumpUnhandledExceptionHandler* CMyMiniDumpUnhandledExceptionHandler::m_cpSelf;
char CMyMiniDumpUnhandledExceptionHandler::m_MoudleFilePath[MAX_PATH];
char CMyMiniDumpUnhandledExceptionHandler::m_MoudleFileName[MAX_PATH];
void (*CMyMiniDumpUnhandledExceptionHandler::m_pOutputFunc)();

namespace
{
	class CMyFile
	{
	public:
		HANDLE m_hFile;

	public:
		CMyFile(HANDLE in_hFile) : m_hFile(in_hFile) {}
		// OFFSET: 0x0076829C
		// FUNCTION: fn_22306
		~CMyFile()
		{
			if (m_hFile != INVALID_HANDLE_VALUE)
			{
				CloseHandle(m_hFile);
				m_hFile = INVALID_HANDLE_VALUE;
			}
		}

		// OFFSET: 0x00768BE5
		// FUNCTION: fn_22312
		BOOL Write(const char* in_pFmt, ...)
		{
			char buffer[1024] = {0};
			va_list va;
			va_start(va, in_pFmt);
			_vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, va);
			va_end(va);

			DWORD dwWritten = 0;
			WriteFile(m_hFile, buffer, strlen(buffer), &dwWritten, NULL);
			return dwWritten;
		}
	};

	inline const char* GetSystemTimeFmtStr(const SYSTEMTIME& in_st)
	{
		static char buffer[20];
		_snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%04d%02d%02d%02d%02d%02d", in_st.wYear, in_st.wMonth,
			in_st.wDay, in_st.wHour, in_st.wMinute, in_st.wSecond);
		return buffer;
	}
}

// OFFSET: 0x00768218
// FUNCTION: fn_22305
CMyMiniDumpUnhandledExceptionHandler::CMyMiniDumpUnhandledExceptionHandler(void (*in_pOutputFunc)())
: m_bOK(false)
{
	m_pOutputFunc = in_pOutputFunc;
	GetModuleFileNameA(NULL, m_MoudleFilePath, MAX_PATH);
	if (strrchr(m_MoudleFilePath, '\\') == NULL)
		return;

	strncpy_s(m_MoudleFileName, MAX_PATH, strrchr(m_MoudleFilePath, '\\') + 1, _TRUNCATE);
	*strrchr(m_MoudleFilePath, '\\') = '\0';
	*strrchr(m_MoudleFileName, '.') = '\0';
	SetUnhandledExceptionFilter(UnhandledExceptionHandler);
	m_bOK = true;
}

// OFFSET: 0x00768325
// FUNCTION: fn_22308
bool CMyMiniDumpUnhandledExceptionHandler::CreateInstance(void (*in_pOutputFunc)())
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CMyMiniDumpUnhandledExceptionHandler(in_pOutputFunc);
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	m_cpSelf->DeleteOldDumps();
	return true;
}

namespace
{
// 0x6964c7: the newest name first
struct DUMP_FILE_ORDER : public std::binary_function<std::string, std::string, bool>
{
	// OFFSET: 0x007682DF
	// FUNCTION: fn_22307
	bool operator()(std::string in_Left, std::string in_Right) const { return in_Left.compare(in_Right) > 0; }
};
}  // namespace

// 0x696304: keeps the two newest dumps of this exe (the time is in the name)
// OFFSET: 0x00768399
// FUNCTION: fn_22309
void CMyMiniDumpUnhandledExceptionHandler::DeleteOldDumps()
{
	char szFind[MAX_PATH] = "unknown.dmp";
	_snprintf_s(szFind, MAX_PATH, _TRUNCATE, "%s\\%s.*.dmp", m_MoudleFilePath, m_MoudleFileName);

	std::vector<std::string> files;
	WIN32_FIND_DATAA data = {0};
	HANDLE hFind = FindFirstFileA(szFind, &data);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			files.push_back(data.cFileName);
		} while (FindNextFileA(hFind, &data));
		FindClose(hFind);
	}

	std::sort(files.begin(), files.end(), DUMP_FILE_ORDER());
	for (int i = 1; (size_t)i <= files.size(); ++i)
	{
		if (i <= 2)
			continue;
		char szPath[MAX_PATH] = {0};
		_snprintf_s(szPath, MAX_PATH, _TRUNCATE, "%s\\%s", m_MoudleFilePath, files[i - 1].c_str());
		_unlink(szPath);
	}
}

// OFFSET: 0x00768556
// FUNCTION: fn_22310
void CMyMiniDumpUnhandledExceptionHandler::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00768571
// FUNCTION: fn_22311
LONG __stdcall CMyMiniDumpUnhandledExceptionHandler::UnhandledExceptionHandler(EXCEPTION_POINTERS* in_pExceptionInfo)
{
	int i;
	SYSTEMTIME st;
	GetLocalTime(&st);

	LONG ret = EXCEPTION_CONTINUE_SEARCH;

	char szDbgHelpPath[MAX_PATH] = {0};
	_snprintf_s(szDbgHelpPath, MAX_PATH, _TRUNCATE, "%s\\DBGHELP.DLL", m_MoudleFilePath);
	HMODULE hDll = LoadLibraryA(szDbgHelpPath);
	if (hDll == NULL)
		hDll = LoadLibraryA("DBGHELP.DLL");

	if (hDll != NULL)
	{
		MINIDUMPWRITEDUMP pDump = (MINIDUMPWRITEDUMP)GetProcAddress(hDll, "MiniDumpWriteDump");
		if (pDump != NULL)
		{
			char szDumpPath[MAX_PATH] = "unknown.dmp";
			_snprintf_s(szDumpPath, MAX_PATH, _TRUNCATE, "%s\\%s.%s.dmp", m_MoudleFilePath, m_MoudleFileName,
				GetSystemTimeFmtStr(st));
			HANDLE hFile = CreateFileA(szDumpPath, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS,
				FILE_ATTRIBUTE_NORMAL, NULL);
			if (hFile != INVALID_HANDLE_VALUE)
			{
				MINIDUMP_EXCEPTION_INFORMATION ExInfo;
				ExInfo.ThreadId = GetCurrentThreadId();
				ExInfo.ExceptionPointers = in_pExceptionInfo;
				ExInfo.ClientPointers = FALSE;
				if (pDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpWithFullMemory, &ExInfo, NULL, NULL))  // 0x7686dc
					ret = EXCEPTION_EXECUTE_HANDLER;
				CloseHandle(hFile);
			}
		}
	}

	SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
	if (SymInitialize(GetCurrentProcess(), NULL, TRUE))
	{
		CMyFile file(CreateFileA("StackDump.txt", GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL));
		if (file.m_hFile == INVALID_HANDLE_VALUE)
			goto LOutput;
		{
			SetFilePointer(file.m_hFile, 0, NULL, FILE_END);
			file.Write("*------------------------------------------------------------*\r\n");
			// "날짜:%d년%d월%d일_%d시%d분%d초" in the Korean code page
			file.Write("\xb3\xaf\xc2\xa5:%d\xb3\xe2%d\xbf\xf9%d\xc0\xcf_%d\xbd\xc3%d\xba\xd0%d\xc3\xca\r\n", st.wYear,
				st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
			file.Write("Process:%x\r\n", GetCurrentProcessId());
			file.Write("Thread:%x\r\n", GetCurrentThreadId());
			file.Write("\r\n");
			file.Write("Exception Type:0x%08x\r\n", in_pExceptionInfo->ExceptionRecord->ExceptionCode);

			HANDLE hProcess = GetCurrentProcess();
			HANDLE hThread = GetCurrentThread();
			CONTEXT* pContext = in_pExceptionInfo->ContextRecord;

			STACKFRAME sf = {0};
			sf.AddrPC.Offset = pContext->Eip;
			sf.AddrPC.Mode = AddrModeFlat;
			sf.AddrStack.Offset = pContext->Esp;
			sf.AddrStack.Mode = AddrModeFlat;
			sf.AddrFrame.Offset = pContext->Ebp;
			sf.AddrFrame.Mode = AddrModeFlat;

			file.Write("\r\n");
			file.Write("eax: 0x%08x\tebx: 0x%08x\r\n", pContext->Eax, pContext->Ebx);
			file.Write("ecx: 0x%08x\tedx: 0x%08x\r\n", pContext->Ecx, pContext->Edx);
			file.Write("esi: 0x%08x\tedi: 0x%08x\r\n", pContext->Esi, pContext->Edi);
			file.Write("ebp: 0x%08x\tesp: 0x%08x\r\n", pContext->Ebp, pContext->Esp);
			file.Write("\r\n");

			for (i = 0; i < 512; ++i)
			{
				if (sf.AddrPC.Offset == 0)
					break;
				if (!StackWalk(IMAGE_FILE_MACHINE_I386, hProcess, hThread, &sf, pContext, NULL,
						SymFunctionTableAccess, SymGetModuleBase, NULL))
					break;

				DWORD dwDisplacement = 0;
				BYTE symbolBuffer[256] = {0};
				IMAGEHLP_SYMBOL* pSymbol = reinterpret_cast<IMAGEHLP_SYMBOL*>(symbolBuffer);
				pSymbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
				pSymbol->MaxNameLength = sizeof(symbolBuffer) - 3;
				if (SymGetSymFromAddr(hProcess, sf.AddrPC.Offset, &dwDisplacement, pSymbol))
					file.Write("0x%08x - %s() + %xh\r\n", sf.AddrPC.Offset, pSymbol->Name,
						sf.AddrPC.Offset - pSymbol->Address);
				else
					file.Write("0x%08x - [Unknown Symbol:Error %d]\r\n", sf.AddrPC.Offset, GetLastError());

				IMAGEHLP_MODULE module = { sizeof(IMAGEHLP_MODULE), 0 };
				if (SymGetModuleInfo(hProcess, sf.AddrPC.Offset, &module))
				{
					file.Write("\t\t\t\tImageName:%s\r\n", module.ImageName);
					file.Write("\t\t\t\tLoadedImageName:%s\r\n", module.LoadedImageName);
				}

				IMAGEHLP_LINE line = { sizeof(IMAGEHLP_LINE), 0 };
				for (int j = 0; j < 512; ++j)
				{
					if (SymGetLineFromAddr(hProcess, sf.AddrPC.Offset - j, &dwDisplacement, &line))
					{
						file.Write("\t\t\t\tFileName:%s\r\n", line.FileName);
						file.Write("\t\t\t\tLineNumber:%d\r\n", line.LineNumber);
						break;
					}
				}
			}

			DWORD dwStack = pContext->Esp;
			file.Write("\r\n");
			file.Write("stack %08x - %08x\r\n", dwStack, dwStack + 1024);
			for (int row = 0; row < 16; ++row)
			{
				file.Write("%08X : ", dwStack);
				for (i = 0; i < 16; ++i)
					file.Write("%02X ", ((BYTE*)dwStack)[i]);
				file.Write("\r\n");
				dwStack += 16;
			}

			SymCleanup(hProcess);
		}
	}

LOutput:
	if (m_pOutputFunc != NULL)
		m_pOutputFunc();

	return ret;
}
