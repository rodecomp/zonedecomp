// GlobalVarDB: the scripts' global variables (numbers and strings) in the database, through stored procedures
// (parameter and local names from the base build's PDB).
#pragma once
#include "ODBC.h"

class CGlobalVarDB  // no connection of its own (pooled sessions)
{
private:
	static CGlobalVarDB* m_cpSelf;  // ASB6 0x8607e0
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x40f611
	static void DestroyInstance();  // ASB6 0x40f678
	static CGlobalVarDB* GetObj() { return m_cpSelf; }

public:
	CGlobalVarDB();
	virtual ~CGlobalVarDB();

	int CreateGlobalVar(const char* name, int value);
	int GetGlobalVar(const char* name, int& value);
	int SetGlobalVar(const char* name, int value);
	int IncGlobalVar(const char* in_Name, int in_nValue);
	int DecGlobalVar(const char* in_Name, int in_nValue);
	bool CreateGlobalStr(const char* name, char* value);
	bool GetGlobalStr(const char* name, char* value);
	bool SetGlobalStr(const char* name, char* value);
};

inline CGlobalVarDB* InstanceCGlobalVarDB() { return CGlobalVarDB::GetObj(); }
