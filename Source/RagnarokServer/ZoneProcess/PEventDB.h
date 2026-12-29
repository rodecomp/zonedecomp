// PEventDB: the accounts' event points in the database, through stored procedures.
#pragma once
#include "ODBC.h"

class CPEventDB  // no connection of its own (pooled sessions)
{
private:
	static CPEventDB* m_cpSelf;  // ASB6 0x8607f8
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x413e42
	static void DestroyInstance();  // ASB6 0x413ea9
	static CPEventDB* GetObj() { return m_cpSelf; }

public:
	CPEventDB();
	virtual ~CPEventDB();

	int GetPointEvent(unsigned long AID, int& Point);
	bool AddPointEvent(unsigned long AID, int addPoint);
	bool DelPointEvent(unsigned long AID, int delPoint);
};

inline CPEventDB* InstanceCPEventDB() { return CPEventDB::GetObj(); }
