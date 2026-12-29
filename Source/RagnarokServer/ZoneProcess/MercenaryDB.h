// MercenaryDB: the homunculi in the database, through stored procedures (decompiled; types from the base build's
// PDB).
#pragma once
#include "ODBC.h"
#include "HOMUN_DBINFO.h"

class CMerceDB  // no connection of its own (pooled sessions)
{
private:
	static CMerceDB* m_cpSelf;  // ASB6 0x8607e8
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x411392
	static void DestroyInstance();  // ASB6 0x4113f9
	static CMerceDB* GetObj() { return m_cpSelf; }

public:
	CMerceDB();
	virtual ~CMerceDB();

	int InsertHomunInfo(int GID, HOMUN_DBINFO* info);
	int SaveHomunInfo(int GID, HOMUN_DBINFO* info);
	void DeleteHomunInfo(int GID);
};

inline CMerceDB* InstanceCMerceDB() { return CMerceDB::GetObj(); }
