// CMemorialDungeonFileLog (ASB7, see the header).
#include "CMemorialDungeonFileLog.h"

#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

CMemorialDungeonFileLog* CMemorialDungeonFileLog::m_cpSelf = NULL;

// OFFSET: 0x0076AC5F
// FUNCTION: fn_22398
CMemorialDungeonFileLog::CMemorialDungeonFileLog() : NFileLog("logs", "MemorialDungeon", true), m_bInit(true)
{
}

// OFFSET: 0x0076AC9E
// FUNCTION: fn_22399
CMemorialDungeonFileLog::~CMemorialDungeonFileLog()
{
}

// OFFSET: 0x0076AD05
// FUNCTION: fn_22401
bool CMemorialDungeonFileLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMemorialDungeonFileLog();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bInit)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0076AD75
// FUNCTION: fn_22402
void CMemorialDungeonFileLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0076AD8D
// FUNCTION: fn_22403
void MemorialDungeon::WriteLog(CMemorialDungeonFileLog* in_cpLog, const char* in_pFile, const int in_Line,
	const int in_Request, const int in_PartyID, const char* in_pFormat, ...)
{
	if (in_cpLog == NULL || !in_cpLog->GetOutput())
		return;
	char text[0x800];
	memset(text, 0, sizeof(text));
	va_list args;
	va_start(args, in_pFormat);
	_vsnprintf_s(text, sizeof(text), _TRUNCATE, in_pFormat, args);
	va_end(args);
	in_cpLog->WriteFmt(in_pFile, in_Line, "[%05d] [%d] %s", in_Request, in_PartyID, text);
}
