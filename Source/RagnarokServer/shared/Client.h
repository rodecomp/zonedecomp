// CClient: the lobby server's CClient_, as the zone build's PDB has it (renamed CClient, AddErrorCnt with the
// caller's file and line, Send virtual, Init sets the ban time).
#pragma once

#include <windows.h>
#include "AegisChanges.h"

class CAsyncStream;

enum {
	PC_CONNECTION_TYPE, HSERVER_CONNECTION_TYPE, ZSERVER_CONNECTION_TYPE, MCLIENT_CONNECTION_TYPE, UNKNOWN_CONNECTION_TYPE,
};

const int MAX_ERROR_TOLERANCE = 4;

class CClient
{
public:
	CClient();
	virtual ~CClient();
	virtual int GetType() { return UNKNOWN_CONNECTION_TYPE; }
	virtual int GetClientType() { return UNKNOWN_CONNECTION_TYPE; }  // ASB7 slot 8 (0x616f32; characters 0x429e88), name ours: the type the client is told
	virtual void AddErrorCnt(const char* filename, const int line, const unsigned long count, const unsigned long time);
	virtual void Init();
	// OFFSET: 0x0059AC3B
	// FUNCTION: fn_08787
	int IsErrorClient()  // inline: the base build emits it from CharacterMgr.obj
	{
		DWORD curTime = timeGetTime();
		if (m_dwErrorCount >= MAX_ERROR_TOLERANCE && curTime - m_nBanTime >= 4000)
			return 1;
		return 0;
	}
	int IsErrorServer();
	int Close();
	virtual void Send(int len, const char* buf);
	int GetErrorCount() { return m_dwErrorCount; }

protected:
	friend class CPCClientUpdater;  // Init clears the error count of the owner
	CAsyncStream* m_asyncStream;
	friend class CAcceptor;
	CRITICAL_SECTION m_disconnector_cs;
	unsigned long m_dwErrorCount;
	unsigned long m_nBanTime;
};
