// CNewLogRecoder: the zone's log recorder (the lobby's CLogRecorder, LogRecorder.h, rewritten as a thread of its own
// that can be asked to exit). Decompiled; layout from the base build's PDB: vftable, m_bReqExit, m_listDatabaseLog.
#pragma once
#include "stdafx.h"
#include <list>

class CNewLogRecoder
{
public:
	void Add(void* pDatabaseLog);
	void BeginSaveToDatabase();
	// CProcessMgr's ZsvrCleanupLog sets m_bReqExit (the name is the lobby CLogRecorder's guess; the cut inlines it)
	void EndSaveToDatabase() { m_bReqExit = true; }
	virtual unsigned int ThreadFunction();
	// --- end procmgr64 additions ---
	// OFFSET: 0x0068787D
	// FUNCTION: fn_16261
	CNewLogRecoder() : m_bReqExit(true) {}
	virtual ~CNewLogRecoder() {}
private:
	bool m_bReqExit;
	std::list<void*> m_listDatabaseLog;
};

extern CNewLogRecoder g_logRecorder;
