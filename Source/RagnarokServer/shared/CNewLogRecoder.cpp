// CNewLogRecoder: decompiled (the lobby server has only its predecessor, CLogRecorder in LogRecorder.h). Its thread
// saves every registered log's queued records to the database, one record per log in turn.
#include "stdafx.h"
#include <process.h>
#include "CNewLogRecoder.h"
#include "DatabaseLog.h"

// OFFSET: 0x0076743D
// FUNCTION: fn_22273
unsigned int __stdcall ThreadFunctionCaller(void* in_pParam)
{
	static_cast<CNewLogRecoder*>(in_pParam)->ThreadFunction();
	return 0;
}

// OFFSET: 0x007672EE
// FUNCTION: fn_22269
void CNewLogRecoder::Add(void* pDatabaseLog)
{
	m_listDatabaseLog.insert(m_listDatabaseLog.end(), pDatabaseLog);
}

// OFFSET: 0x00767303
// FUNCTION: fn_22270
void CNewLogRecoder::BeginSaveToDatabase()
{
	unsigned int threadID = 0;
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, &threadID);
	if (hThread == NULL)
	{
		MessageBoxA(NULL, "_beginthreadex() failed", "CNewLogRecoder::BeginSaveToDatabase()", MB_OK);
		ExitProcess(1);
	}
	m_bReqExit = false;
	ResumeThread(hThread);
	CloseHandle(hThread);
}

// OFFSET: 0x00767404
// FUNCTION: fn_22272
unsigned int CNewLogRecoder::ThreadFunction()
{
	while (!m_bReqExit)
	{
		for (std::list<void*>::iterator iDatabaseLog = m_listDatabaseLog.begin(); iDatabaseLog != m_listDatabaseLog.end(); ++iDatabaseLog)
		{
			CDatabaseLog<void*>* pDatabaseLog = static_cast<CDatabaseLog<void*>*>(*iDatabaseLog);
			if (pDatabaseLog == NULL)
				continue;
			pDatabaseLog->LogToDatabase();
			Sleep(10);
		}
	}
	return 0;
}
