// StorePasswordDB: the storage and cash shop passwords of the accounts in the database, through stored procedures
// (member and parameter names from the base build's PDB; the structs' Init and InitPosition, inlined everywhere in
// the base build, are written out in the queries).
#pragma once
#include "ODBC.h"
#include "PCPasswordInfo.h"

class CStorePasswordDB  // no connection of its own (pooled sessions)
{
private:
	static CStorePasswordDB* m_cpSelf;  // ASB6 0x860808
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x4162ac
	static void DestroyInstance();  // ASB6 0x416313
	static CStorePasswordDB* GetObj() { return m_cpSelf; }

public:
	CStorePasswordDB();
	virtual ~CStorePasswordDB();

	int GetStorePassword(int aid, _STORE_PASSWORD_INFO& info);
	int UpdateStorePassword(int aid, _STORE_PASSWORD_INFO& info);
	int GetCashPassword(int aid, _CASHSHOP_PASSWORD_INFO& info);
	int UpdateCashPassword(int aid, _CASHSHOP_PASSWORD_INFO& info);

private:
	int InsertStorePassword(int aid);
	int InsertCashPassword(int aid);
};

inline CStorePasswordDB* InstanceCStorePasswordDB() { return CStorePasswordDB::GetObj(); }
