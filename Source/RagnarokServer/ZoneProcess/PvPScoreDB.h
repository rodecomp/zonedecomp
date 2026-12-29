// PvPScoreDB: the PvP scores in the database, through stored procedures (MapName is guessed: the procedures'
// parameters are positional).
#pragma once
#include "AegisChanges.h"
#include "ODBC.h"

struct PVPSCORE_INFO
{
	unsigned long GID;
	unsigned long AID;
	int WinTime;  // its name is in a trace of the 2005 zone
	char MapName[16];
};

class CPvPScoreDB  // no connection of its own (pooled sessions)
{
private:
	static CPvPScoreDB* m_cpSelf;  // ASB6 0x860800
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x414602
	static void DestroyInstance();  // ASB6 0x414669
	static CPvPScoreDB* GetObj() { return m_cpSelf; }

public:
	CPvPScoreDB();
	virtual ~CPvPScoreDB();

	int Update(PVPSCORE_INFO* info);

private:
	int Insert(PVPSCORE_INFO* info);
};

inline CPvPScoreDB* InstanceCPvPScoreDB() { return CPvPScoreDB::GetObj(); }
