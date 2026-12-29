// PKInfoMgr: a character's player-kill record in the database, through stored procedures.
#pragma once
#include "AegisChanges.h"
#include "ODBC.h"
#include "PKInfo.h"

class CPKInfoMgr  // no connection of its own (pooled sessions)
{
private:
	static CPKInfoMgr* m_cpSelf;  // ASB6 0x8607fc
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x414229
	static void DestroyInstance();  // ASB6 0x414290
	static CPKInfoMgr* GetObj() { return m_cpSelf; }

public:
	CPKInfoMgr();
	virtual ~CPKInfoMgr();

	int GetPKInfo(unsigned long GID, PKInfo& info);
	int UpdatePKInfo(unsigned long GID, PKInfo info);
};

inline CPKInfoMgr* InstanceCPKInfoMgr() { return CPKInfoMgr::GetObj(); }
