// PetDB: the pets in the database, through stored procedures (member, local and parameter names from the base
// build's PDB).
#pragma once
#include "AegisChanges.h"
#include "ODBC.h"

struct PET_PROPERTY
{
	int dbkey;
	char name[24];
	int modified;
	int spriteType;
	int level;
	int fullness;
	int relationship;
	int accessary;
};

class CPetDB  // no connection of its own (pooled sessions)
{
private:
	static CPetDB* m_cpSelf;  // ASB6 0x8607f4
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x413680
	static void DestroyInstance();  // ASB6 0x4136e7
	static CPetDB* GetObj() { return m_cpSelf; }

public:
	CPetDB();
	virtual ~CPetDB();

	int Delete(int dbkey);
	bool Insert_WithGID(PET_PROPERTY* pInfo, unsigned long GID);
	bool Get_WithGID(PET_PROPERTY* pInfo, unsigned long& GID);
	bool Update_WithGID(PET_PROPERTY* pInfo, unsigned long GID);
	bool UpdateGID(int dbkey, unsigned long GID);
};

inline CPetDB* InstanceCPetDB() { return CPetDB::GetObj(); }
