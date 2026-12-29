// CSectionLog, CGameGuardLog, CNpcEventLog: decompiled (no lobby copy).
#include "SectionLog.h"
#include <stdio.h>
#include <stdarg.h>
#include <new>

CSectionLog::CSectionLog()
{
	InitializeCriticalSection(&m_csCriticalError);
	m_fileName.clear();
}

CSectionLog::~CSectionLog()
{
	DeleteCriticalSection(&m_csCriticalError);
	m_fileName.clear();
}

void CSectionLog::Init(const char* in_pFileName)
{
	if (in_pFileName != NULL && strlen(in_pFileName) >= 1)
		m_fileName = in_pFileName;
}

void CSectionLog::Log(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...)
{
	if (m_fileName.size() == 0)
		return;

	EnterCriticalSection(&m_csCriticalError);

	char Buffer[2048 + 1] = {0};
	va_list va;
	va_start(va, in_pFmt);
	_vsnprintf(Buffer, 2048, in_pFmt, va);
	va_end(va);

	if (strrchr(in_pSourceFileName, '\\') != NULL)
		in_pSourceFileName = strrchr(in_pSourceFileName, '\\');

	FILE* fp = fopen(m_fileName.c_str(), "a");
	if (fp != NULL)
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		fprintf(fp, "%-30s(%04d) %02d-%02d-%02d %02d:%02d:%02d.%03d %s\n", in_pSourceFileName, in_SourceLineNum,
			st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, Buffer);
		fclose(fp);
	}

	LeaveCriticalSection(&m_csCriticalError);
}


CGameGuardLog* CGameGuardLog::m_isSelf;

CGameGuardLog::CGameGuardLog()
{
	this->CSectionLog::Init("GameGuardLog.txt");
}

CGameGuardLog::~CGameGuardLog()
{
}

bool CGameGuardLog::CreateInstance()
{
	if (m_isSelf == NULL)
	{
		m_isSelf = new(std::nothrow) CGameGuardLog();
		if (m_isSelf != NULL)
			return true;
	}
	return false;
}

void CGameGuardLog::DestroyInstance()
{
	if (m_isSelf != NULL)
	{
		delete m_isSelf;
		m_isSelf = NULL;
	}
}


CNpcEventLog* CNpcEventLog::m_isSelf;

CNpcEventLog::CNpcEventLog()
{
	this->CSectionLog::Init("NpcEventLog.txt");
}

CNpcEventLog::~CNpcEventLog()
{
}

bool CNpcEventLog::CreateInstance()
{
	if (m_isSelf == NULL)
	{
		m_isSelf = new(std::nothrow) CNpcEventLog();
		if (m_isSelf != NULL)
			return true;
	}
	return false;
}

void CNpcEventLog::DestroyInstance()
{
	if (m_isSelf != NULL)
	{
		delete m_isSelf;
		m_isSelf = NULL;
	}
}
