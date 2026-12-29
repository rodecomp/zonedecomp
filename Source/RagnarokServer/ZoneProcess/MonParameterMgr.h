// CMonParameterMgr: the monsters' parameters (MONPARAMETER: stats, drops, name, AI type) and spawn sets from the
// script database (script.dsn), keyed by job number, with the name tables of CMonsterParameterTable
// (MonParameterMgr.cpp, base build PDB; one object, g_monParameter). Members as the PDB declares them.
#pragma once
#include <map>
#include <string>
#include "AegisBuilds.h"
#include "ODBC.h"
#include "MonParameterTable.h"

struct MONITEMPERCENT
{
	ITEMID ITID;
	int percent;
	char optGroup[24];  // the random option group a dropped equipment item takes its options from; name ours
};

// a monster's drops as the item tables' rows give them (by item name)
struct MONITEMINFO
{
	char name[24];
	int percent;
	char optGroup[24];
};

struct TEMP_MONITEMINFO
{
	MONITEMINFO item[8];
};

struct MONPARAMETER
{
	int aRan;
	int LV;
	int HP;
	int SP;
	int str;
	int Int;
	int vit;
	int dex;
	int agi;
	int luk;
	int atk1;
	int atk2;
	int def;
	int exp;
	int jexp;
	int inc;
	int as;
	int es;
	int rechargeTime;
	int attackedMT;
	int mSpeed;
	int attackMT;
	int property;
	int scale;
	int _class;
	int race;
	int mdef;
	MONITEMPERCENT itemInfo[8];
	char name[24];
	int aiType;
	int attr;
};

struct MONSPAWN_SETINFO
{
	unsigned long spriteType;
	unsigned long npcType;
	int count;
};

class CMonParameterMgr : public CMonsterParameterTable  // no connection of its own (pooled sessions)
{
public:
	CMonParameterMgr();
	virtual ~CMonParameterMgr();

public:
	int GetJobID(const std::string in_name) const;
	void Init();
	MONPARAMETER* GetMonParameter(unsigned long monsterType);
	MONSPAWN_SETINFO* GetMonSpawnInfo(unsigned long spriteType);
	const char* GetMonsterName(unsigned long monsterType);
	std::string GetMonsterNameString(unsigned long monsterType);  // 0x44b7e7, name ours
	int GetMonsterType(unsigned long monsterType);
	bool SetMonsterNameAndAIType(unsigned long monsterType, const char* name, int aiType);

private:
	void Load(const char* name, const char* str);
	void LoadSpawnInfo();
	void InsertMonParameter(char* name, MONPARAMETER* par);
	bool LoadMonParameter();
	void LoadMonMakingItem();
	void AddMonParameter(unsigned long monsterType, MONPARAMETER* par);
	void Destroy();
	void LoadEventMonParameter();
	void LoadEventMonMakingItem();

private:
	std::map<unsigned long, MONPARAMETER*> m_parameter;
	std::map<unsigned long, MONSPAWN_SETINFO> m_spawnSetData;
};

extern CMonParameterMgr g_monParameter;
