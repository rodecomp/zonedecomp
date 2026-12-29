// AgitDB: the guild castles (agits) in the database, through stored procedures (decompiled; types from the base
// build's PDB).
#pragma once
#include "ODBC.h"
#include <vector>

struct AGIT_DBINFO
{
	char mapName[16];
	char agitName[24];
	int guildID;
	int economy;
	int defense;
	int triggerE;
	int triggerD;
	long nextTime;
	long payTime;
	long createTime;
	unsigned char visibleC;
	unsigned char visibleG[8];
};

class CAgitDB  // no connection of its own (pooled sessions)
{
private:
	static CAgitDB* m_cpSelf;  // ASB6 0x8607d0
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x40ae10
	static void DestroyInstance();  // ASB6 0x40ae77
	static CAgitDB* GetObj() { return m_cpSelf; }

public:
	CAgitDB();
	virtual ~CAgitDB();

	int Update(const char* mapName, AGIT_DBINFO* pInfo);
	std::pair<bool, std::vector<AGIT_DBINFO> > Get();
};

inline CAgitDB* InstanceCAgitDB() { return CAgitDB::GetObj(); }
