// CDatabaseLog<T>: a log written to the database by a thread of its own. AddLog queues a record, LogToDatabase
// saves the queued ones through the derived class's SaveToDatabase, which deletes each record. Partial: the base
// build's PDB names AddLog, LogToDatabase, ConnectToDatabase, GetSize and SaveToDatabase; AddLog, LogToDatabase and
// GetSize are defined here so far (the log units instantiate AddLog; LogToDatabase's one copy is CNewLogRecoder's, ICF).
#pragma once
#include "AegisChanges.h"
#include "ExtendedODBC.h"
#include "CriticalSection.h"
#include <queue>

template <class T>
class CDatabaseLog : public CExtendedODBC
{
public:
	// OFFSET: 0x006BF6CF
	// FUNCTION: fn_17588
	CDatabaseLog() = default;

	// OFFSET: 0x006BF8B1
	// FUNCTION: fn_17596
	void AddLog(T log)
	{
		m_csLog.Enter();
		m_queLog.push(log);
		m_csLog.Leave();
	}

	// the lobby's, without its reconnection and its record memory pool
	// OFFSET: 0x0076735D
	// FUNCTION: fn_22271
	void LogToDatabase()
	{
		m_csLog.Enter();
		if (m_queLog.size() == 0)
		{
			m_csLog.Leave();
			return;
		}

		T log = m_queLog.front();
		m_queLog.pop();
		m_csLog.Leave();

		HSTMT hStmt = SQL_NULL_HSTMT;
		if (!AllocStmt(&hStmt))
		{
			MessageBoxA(NULL, "CDatabaseLog::AllocStmt() - AllocStmt() Fail!\n", "", MB_OK);
			return;
		}

		if (!SaveToDatabase(hStmt, log))
			MessageBoxA(NULL, "CDatabaseLog::LogToDatabase() - SaveToDatabase() Fail!", "", MB_OK);

		FreeStmt(&hStmt);
	}

	virtual void ConnectToDatabase(const char* dsn) = 0;

	int GetSize() const
	{
		CDatabaseLog* self = const_cast<CDatabaseLog*>(this);
		self->m_csLog.Enter();
		int size = self->m_queLog.size();
		self->m_csLog.Leave();
		return size;
	}

private:
	virtual int SaveToDatabase(void* hStmt, T log) = 0;

	std::queue<T> m_queLog;
	CCriticalSection m_csLog;
};

// SDATABASELOG: what every log record holds about the character
struct SDATABASELOG
{
	unsigned long m_dwAccountID;
	char m_szAccountName[26];
	unsigned long m_dwCharacterID;
	char m_szCharacterName[26];
	char m_szMapName[25];
	int m_nX;
	int m_nY;
};
