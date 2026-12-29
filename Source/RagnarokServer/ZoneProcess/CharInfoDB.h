// CharInfoDB: a character's manner points, hunting and time lists and shortcut keys in the database, through stored
// procedures (members from the base build's PDB; the functions the base build dropped, which nothing called, are
// left out: UpdateItemStoreMoney, DeleteItem, GetCharacterName, DeleteMP, InsertNewMP, UpdatePVPEvent, GetPVPEvent).
#pragma once
#include "ODBC.h"
#include <list>

struct MannerPointData
{
	unsigned long otherGID;
	unsigned long type;
};

class CCharInfoDB  // no connection of its own (pooled sessions)
{
private:
	static CCharInfoDB* m_cpSelf;  // ASB6 0x8607d8
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x40c346
	static void DestroyInstance();  // ASB6 0x40c3ad
	static CCharInfoDB* GetObj() { return m_cpSelf; }

public:
	CCharInfoDB();
	virtual ~CCharInfoDB();
	int LoadMPInfo(unsigned long GID, std::list<MannerPointData>* info, int& point);
	int GetCharacterID(char* name, unsigned long& AID, unsigned long& GID);
	int GetShortCutKey(unsigned long GID, unsigned char* buf);
	int UpdateShortCutKey(unsigned long GID, unsigned char* buf);
private:
	int InsertHuntingList(int GID);
	int InsertTimeList(int GID);
public:
	int SelectHuntingList(unsigned long GID, unsigned char* buf);
	int UpdateHuntingList(unsigned long GID, unsigned char* buf, int length);
	int SelectTimeList(unsigned long GID, unsigned char* buf);
	int UpdateTimeList(unsigned long GID, unsigned char* buf, int length);
};

inline CCharInfoDB* InstanceCCharInfoDB() { return CCharInfoDB::GetObj(); }
