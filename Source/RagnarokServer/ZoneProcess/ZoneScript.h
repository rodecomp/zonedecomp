// CZoneScript, CAttackPlusPowerInfo, CMatchTable and the summon tables (ZoneScript.cpp, base build PDB): the zone's
// script tables (making lists, id lists, item groups, summons, mob emotions, abracadabra, homunculus stats). One global
// of each: g_zoneScript (0x1b0 bytes), g_summonItemTable, g_summonMobBySkillTable, g_summonMonsterTable.
#pragma once
#include "AegisBuilds.h"
#include <list>
#include <map>
#include <string>
#include <vector>

struct lua_State;

// how many lists idtable.txt has, and the last one; ASB6 reads a list [20] (0x42f64c), which nothing asks for
#define ZONE_ID_LISTS 28  // 0x4741b0
#define ZONE_ID_LAST 27

enum MYCHECK_TYPE
{
	MYCHECK_TYPE_NONE,
	MYCHECK_TYPE_UNSIGNED = 0xffffffff  // the base build compares the type as unsigned
};

// an item of a making recipe or of an item group
struct extraITMInfo
{
	ITEMID id;
	unsigned short num;
};

// a list of monsters to summon
struct SummonMobList
{

	int num;
	typedef std::list<int> MOB_LIST;
	MOB_LIST summonMob;
};

struct MIN_MAX
{
	short min;
	short max;
};

// a homunculus's stat gain: a range per stat (0x20 bytes)
struct STAT_PLUSTABLE
{
	MIN_MAX maxHP;
	MIN_MAX maxSP;
	MIN_MAX Str;
	MIN_MAX Int;
	MIN_MAX Vit;
	MIN_MAX Dex;
	MIN_MAX Agi;
	MIN_MAX Luk;
};

// the damage bonus of an element against an element (0x7e4 bytes)
class CAttackPlusPowerInfo
{
public:
	CAttackPlusPowerInfo();
	virtual ~CAttackPlusPowerInfo();
	void Init(const char* fileName);
	void LoadScript(const char* fileName, int version);
	int GetAttackPlusPowerByProperty(int a, int b);
	int GetAttackPlusPowerByProperty_Variation(int a, int b, int damage);
	int GetpropertyID(char* name);
	void Reset();
	int m_info[0x7d0 / 4];  // +0x4
	std::map<std::string, int> m_propertyName;  // +0x7d4
};

class CZoneScript
{
public:
	CZoneScript();
	~CZoneScript();
	void Init();
	void Reset();
	std::map<int, std::vector<extraITMInfo> > GetMakingArrowItemInfo();
	std::map<int, std::vector<extraITMInfo> > GetMakingElementalInfo();
	int SearchID(char* id, MYCHECK_TYPE type);
	bool CheckAccount(const std::string in_ID, const unsigned long in_AID, const unsigned int in_Type);  // name ours
	void LoadMetamorphosisInfo();
	SummonMobList* GetMetamorphosis(unsigned long id);
	void LoadSummonSlaveInfo();
	SummonMobList* GetSummonSlaveList(unsigned long id);
	void LoadSummonMobInfo(const char* fileName, std::map<unsigned long, SummonMobList>& table);
	void LoadMobEmotionInfo();
	int GetMobEmotion(unsigned long id);
	void LoadAbracadabraInfo();
	unsigned short GetSkillByAbracadabra(short index, class CMapRes* in_cpMapRes, int in_ObjectType) const;
	unsigned long GetITMFromGroupID(int groupId);
private:
	bool LoadHomunStatTable(lua_State* L, const char* name, short key, std::map<short, STAT_PLUSTABLE>& table);
public:
	const STAT_PLUSTABLE* GetHomunLevelUpStatTable(int id);
	const STAT_PLUSTABLE* GetHomunEvolutionStatTable(int id);
	const STAT_PLUSTABLE* GetHomunMutationStatTable(int id);
private:
	int LoadMakingArrowInfo();
	int Load_MK_ElementalInfo();
	int LoadItemGroupInfo(const char* fileName);
	int LoadHomunInfo(const char* fileName);
	int CheckAvaibleID(char* id, MYCHECK_TYPE type);
	void LoadIDTable();
	void ClearIDTable();
	int GetITMGroupID(char* name);
	int GetField(lua_State* L, const char* name);
public:
	std::map<short, STAT_PLUSTABLE> m_homunLevelUp;  // +0x0
	std::map<short, STAT_PLUSTABLE> m_homunEvolution;  // +0x10
	std::map<short, STAT_PLUSTABLE> m_homunMutation;  // +0x20
	std::map<int, std::vector<extraITMInfo> > m_makingArrowInfo;  // +0x30
	std::map<int, std::vector<extraITMInfo> > m_makingElementalInfo;  // +0x40
	std::list<std::string> m_idTable[ZONE_ID_LISTS];  // +0x50
	CAttackPlusPowerInfo* m_attackPlusPowerInfo;  // +0x14c
	int GetAttackPlusPower(int in_TargetProperty, int in_Property, int in_Power)  // ASB6 0x45fcfb (name ours)
	{
		if (m_attackPlusPowerInfo == NULL)
			return 0;
		return m_attackPlusPowerInfo->GetAttackPlusPowerByProperty_Variation(in_TargetProperty, in_Property, in_Power);
	}
	std::map<unsigned long, SummonMobList> m_metamorphosisInfo;  // +0x150
	std::map<unsigned long, SummonMobList> m_summonSlaveInfo;  // +0x160
	std::map<short, std::map<unsigned short, short> > m_abracadabraInfo;  // +0x180
	std::map<std::string, int> m_itmGroupName;  // +0x190
	std::map<int, std::vector<extraITMInfo> > m_itmGroupInfo;  // +0x1a0
	std::map<unsigned long, int> m_mobEmotionInfo;  // not in ASB7's class (0x12c is its last map): ours still loads the table here
};


// the key word tables read from text files: the key and the result are words (StringToKey, StringToDest)
class CMatchTable
{
public:
	CMatchTable();
	~CMatchTable();
	void LoadFromFile(const char* fileName);
	int GetRandomMatch(int key);
	virtual int StringToKey(char* s) = 0;
	virtual int StringToDest(char* s) = 0;
	// OFFSET: 0x004728C2
	// FUNCTION: fn_03353
	bool IsExistKey(int key) const { return m_table.end() != m_table.find(key); }  // 0x4728c2, name ours

protected:
	std::map<int, std::vector<int>*> m_table;  // +0x4
};

class CSummonItemTable : public CMatchTable
{
public:
	virtual int StringToKey(char* s);
	virtual int StringToDest(char* s);
};

class CSummonMobBySkillTable : public CMatchTable
{
public:
	virtual int StringToKey(char* s);
	virtual int StringToDest(char* s);
};

class CSummonMonsterTable
{
public:
	struct SUMMON_MONSTER_INFO
	{
		int mob;
		int type;
	};

	CSummonMonsterTable();
	~CSummonMonsterTable();
	void LoadFromFile(const char* fileName);
	bool GetRandomMatch(int key, int& mob, int& type);

private:
	std::map<int, std::vector<SUMMON_MONSTER_INFO>*> m_table;
};

extern CZoneScript g_zoneScript;
extern CSummonItemTable g_summonItemTable;
extern CSummonMobBySkillTable g_summonMobBySkillTable;
extern CSummonMonsterTable g_summonMonsterTable;
