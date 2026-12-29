// CZoneScript and its tables (ZoneScript.cpp): the zone's script tables. Written from the older ZoneProcess
// decompilation and fixed against the base build's cut: Lua 5.1 for the homunculus stats, message boxes for the load
// errors (no Trace), the summon monster table and the item group file are new.
#include "AegisChanges.h"
#include "stdafx.h"
#include "ZoneScript.h"
#include "ITPMgr.h"
#include "MonParameterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "FSMMgr.h"
#include "Path.h"
#include "RuneItemInfo.h"
#include "ZoneProcessStuff.h"
#include "MapRes.h"
#include "../../common/luautility/nlua.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern CPathData g_pathData;

CSummonItemTable g_summonItemTable;
CSummonMonsterTable g_summonMonsterTable;
CSummonMobBySkillTable g_summonMobBySkillTable;



CZoneScript::CZoneScript()
{
}

CZoneScript::~CZoneScript()
{
	Reset();
}

// OFFSET: 0x004726F4
// FUNCTION: fn_03352
void CZoneScript::Init()
{
	LoadMakingArrowInfo();
	Load_MK_ElementalInfo();
	LoadIDTable();
	m_attackPlusPowerInfo = new CAttackPlusPowerInfo;
	m_attackPlusPowerInfo->Init(g_pathData.SetFileName("attsuccesspercentinfo.scp"));
	LoadMetamorphosisInfo();
	LoadSummonSlaveInfo();
	LoadAbracadabraInfo();
	m_itmGroupName["ITMGROUP_ORE"] = 1;
	m_itmGroupName["ITMGROUP_GEM"] = 2;
	m_itmGroupName["ITMGROUP_HEAL"] = 3;
	m_itmGroupName["ITMGROUP_FOOD"] = 4;
	if (LoadItemGroupInfo(g_pathData.SetFileName("ItemGroupList.txt")) == 0)
		ExitProcess(0);
	if (LoadHomunInfo(g_pathData.SetFileName("Homun.scp")) == 0)
		ExitProcess(0);
	if (!g_runeItemInfo.Init())
	{
		MessageBoxA(NULL, "Initialize error", "g_runeItemInfo", 0);
		ExitProcess(0);
	}
}

// OFFSET: 0x0047413E
// FUNCTION: fn_03368
void CZoneScript::Reset()
{
	m_makingArrowInfo.clear();
	m_makingElementalInfo.clear();
	ClearIDTable();
	if (m_attackPlusPowerInfo != NULL)
	{
		m_attackPlusPowerInfo->Reset();
		delete m_attackPlusPowerInfo;
	}
	m_metamorphosisInfo.clear();
	m_summonSlaveInfo.clear();
	m_abracadabraInfo.clear();
	m_homunLevelUp.clear();
	m_homunEvolution.clear();
	m_homunMutation.clear();
}

// OFFSET: 0x004738C1
// FUNCTION: fn_03361
int CZoneScript::LoadMakingArrowInfo()
{
	char buf[256];
	FILE* fp = fopen(g_pathData.SetFileName("mkArrow.txt"), "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Error", "Load mkArrow.txt Failed!", 0);
		ExitProcess(0);
	}
	std::vector<extraITMInfo> items;
	while (fscanf(fp, "%s", buf) != -1)
	{
		if (strstr(buf, "//") != 0)
			fgets(buf, 256, fp);
		else if (strstr(buf, "/*") != 0)
		{
			do
			{
				if (fscanf(fp, "%s", buf) == -1)
				{
					fclose(fp);
					return 1;
				}
			} while (strstr(buf, "*/") == 0);
		}
		else
		{
			int key = atoi(buf);
			for (int i = 0; i < 3; i++)
			{
				extraITMInfo info;
				fscanf(fp, "%s", buf);
				info.id = atoi(buf);
				if (info.id == 0)
					break;
				fscanf(fp, "%s", buf);
				info.num = (unsigned short)atoi(buf);
				items.push_back(info);
			}
			m_makingArrowInfo.insert(std::make_pair(key, items));
			items.clear();
		}
	}
	fclose(fp);
	return 1;
}

// OFFSET: 0x00473F1F
// FUNCTION: fn_03366
int CZoneScript::Load_MK_ElementalInfo()
{
	char buf[256];
	FILE* fp = fopen(g_pathData.SetFileName("mkElemental.txt"), "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Error", "Load mkElemental.txt Failed!", 0);
		ExitProcess(0);
	}
	std::vector<extraITMInfo> items;
	while (fscanf(fp, "%s", buf) != -1)
	{
		if (strstr(buf, "//") != 0)
			fgets(buf, 256, fp);
		else if (strstr(buf, "/*") != 0)
		{
			do
			{
				if (fscanf(fp, "%s", buf) == -1)
				{
					fclose(fp);
					return 0;
				}
			} while (strstr(buf, "*/") == 0);
		}
		else
		{
			int key = atoi(buf);
			for (int i = 0; i < 3; i++)
			{
				extraITMInfo info;
				fscanf(fp, "%s", buf);
				info.id = atoi(buf);
				if (info.id == 0)
					break;
				fscanf(fp, "%s", buf);
				info.num = (unsigned short)atoi(buf);
				items.push_back(info);
			}
			m_makingElementalInfo.insert(std::make_pair(key, items));
			items.clear();
		}
	}
	fclose(fp);
	return 1;
}

// OFFSET: 0x0047363D
// FUNCTION: fn_03360
int CZoneScript::LoadItemGroupInfo(const char* fileName)
{
	char buf[256];
	char msg[256];
	int depth = 0;
	int groupId = 0;
	FILE* fp = fopen(fileName, "rt");
	if (fp == NULL)
	{
		sprintf_s(buf, sizeof(buf), "File not found! (%s)", fileName);
		MessageBoxA(NULL, "Error", buf, 0);
		return 0;
	}
	std::vector<extraITMInfo> items;
	while (fscanf(fp, "%s", buf) != -1)
	{
		if (strstr(buf, "//") != 0)
		{
			fgets(buf, 256, fp);
			continue;
		}
		if (strcmp(buf, "{") == 0)
		{
			if (depth > 0)
			{
				sprintf_s(buf, sizeof(buf), "Check this file.(%s)", fileName);
				MessageBoxA(NULL, buf, "syntax error!", 0);
				return 0;
			}
			depth++;
			items.clear();
			continue;
		}
		if (strcmp(buf, "}") == 0)
		{
			if (depth <= 0)
			{
				sprintf_s(buf, sizeof(buf), "Check this file.(%s)", fileName);
				MessageBoxA(NULL, buf, "syntax error!", 0);
				return 0;
			}
			depth--;
			m_itmGroupInfo.insert(std::make_pair(groupId, items));
			continue;
		}
		else if (depth == 0)
		{
			groupId = GetITMGroupID(buf);
			if (groupId == 0)
			{
				sprintf_s(msg, sizeof(msg), "Not exist ItemGroupID!! (%s)", buf);
				MessageBoxA(NULL, msg, "ItemGroupList", 0);
				return 0;
			}
		}
		else
		{
			int itid = g_itpMgr.GetITID(buf);
			if (itid == 0)
			{
				sprintf_s(msg, sizeof(msg), "not exist ItemName!! (%s)", buf);
				MessageBoxA(NULL, msg, "ItemGroupList", 0);
				return 0;
			}
			fscanf(fp, "%s", buf);
			extraITMInfo info;
			info.id = itid;
			info.num = (unsigned short)atoi(buf);
			items.push_back(info);
		}
	}
	fclose(fp);
	return 1;
}

// OFFSET: 0x0047327B
// FUNCTION: fn_03358
bool CZoneScript::LoadHomunStatTable(lua_State* L, const char* name, short key, std::map<short, STAT_PLUSTABLE>& table)
{
	char msg[256] = { 0 };
	lua_getfield(L, LUA_GLOBALSINDEX, name);
	if (lua_type(L, -1) != LUA_TTABLE)
	{
		sprintf_s(msg, sizeof(msg), "[%s] is not a table", name);
		MessageBoxA(NULL, msg, "ERROR Homun.scp", 0);
		lua_close(L);
		return false;
	}
	STAT_PLUSTABLE stat;
	stat.maxHP.min = GetField(L, "MIN_MAXHP");
	stat.maxHP.max = GetField(L, "MAX_MAXHP");
	stat.maxSP.min = GetField(L, "MIN_MAXSP");
	stat.maxSP.max = GetField(L, "MAX_MAXSP");
	stat.Str.min = GetField(L, "MIN_STR");
	stat.Str.max = GetField(L, "MAX_STR");
	stat.Int.min = GetField(L, "MIN_INT");
	stat.Int.max = GetField(L, "MAX_INT");
	stat.Vit.min = GetField(L, "MIN_VIT");
	stat.Vit.max = GetField(L, "MAX_VIT");
	stat.Dex.min = GetField(L, "MIN_DEX");
	stat.Dex.max = GetField(L, "MAX_DEX");
	stat.Agi.min = GetField(L, "MIN_AGI");
	stat.Agi.max = GetField(L, "MAX_AGI");
	stat.Luk.min = GetField(L, "MIN_LUK");
	stat.Luk.max = GetField(L, "MAX_LUK");
	if (!table.insert(std::make_pair(key, stat)).second)
	{
		sprintf_s(msg, sizeof(msg), "[%s], cannot insert table", name);
		MessageBoxA(NULL, msg, "ERROR Homun.scp", 0);
		lua_close(L);
		return false;
	}
	return true;
}

// OFFSET: 0x00472FD1
// FUNCTION: fn_03357
int CZoneScript::LoadHomunInfo(const char* fileName)
{
	if (fileName != NULL)
	{
		lua_State* L = luaL_newstate();
		if (L != NULL)
		{
			char msg[256] = { 0 };
			if (luaL_loadfile(L, fileName) == 0 && lua_pcall(L, 0, 0, 0) == 0)
			{
				if (!LoadHomunStatTable(L, "StatusTBL_LIF", 0x1771, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_AMISTR", 0x1772, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_FILIR", 0x1773, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_VANILMIRTH", 0x1774, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_EIRA", 0x17a0, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_BAYERI", 0x17a1, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_SERA", 0x17a2, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_DIETER", 0x17a3, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "StatusTBL_ELEANOR", 0x17a4, m_homunLevelUp))
					return 0;
				if (!LoadHomunStatTable(L, "EvolutaionTBL_LIF", 0x1771, m_homunEvolution))
					return 0;
				if (!LoadHomunStatTable(L, "EvolutaionTBL_AMISTR", 0x1772, m_homunEvolution))
					return 0;
				if (!LoadHomunStatTable(L, "EvolutaionTBL_FILIR", 0x1773, m_homunEvolution))
					return 0;
				if (!LoadHomunStatTable(L, "EvolutaionTBL_VANILMIRTH", 0x1774, m_homunEvolution))
					return 0;
				if (!LoadHomunStatTable(L, "MutationTBL_EIRA", 0x17a0, m_homunMutation))
					return 0;
				if (!LoadHomunStatTable(L, "MutationTBL_BAYERI", 0x17a1, m_homunMutation))
					return 0;
				if (!LoadHomunStatTable(L, "MutationTBL_SERA", 0x17a2, m_homunMutation))
					return 0;
				if (!LoadHomunStatTable(L, "MutationTBL_DIETER", 0x17a3, m_homunMutation))
					return 0;
				if (!LoadHomunStatTable(L, "MutationTBL_ELEANOR", 0x17a4, m_homunMutation))
					return 0;
				lua_close(L);
				return 1;
			}
			sprintf_s(msg, sizeof(msg), "cannot run file: %s", lua_tolstring(L, -1, NULL));
			MessageBoxA(NULL, msg, "BOOL CZoneScript :: LoadHomunInfo", 0);
			lua_close(L);
		}
	}
	return 0;
}

// OFFSET: 0x00471772
// FUNCTION: fn_03339
int CZoneScript::GetField(lua_State* L, const char* name)
{
	lua_pushstring(L, name);
	lua_gettable(L, -2);
	if (!lua_isnumber(L, -1))
		return 0;
	int value = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	return value;
}

// OFFSET: 0x00471859
// FUNCTION: fn_03342
const STAT_PLUSTABLE* CZoneScript::GetHomunMutationStatTable(int id)
{
	if (id < 0x17a0 || id > 0x17a4)
		return NULL;
	std::map<short, STAT_PLUSTABLE>::iterator it;
	if ((it = m_homunMutation.find((short)id)) != m_homunMutation.end())
		return &it->second;
	return NULL;
}

// OFFSET: 0x004717BF
// FUNCTION: fn_03340
const STAT_PLUSTABLE* CZoneScript::GetHomunEvolutionStatTable(int id)
{
	int t = id - 0x1771;
	if ((unsigned int)t > 0xf)
		return NULL;
	std::map<short, STAT_PLUSTABLE>::iterator it;
	if ((it = m_homunEvolution.find((short)(0x1771 + t % 4))) != m_homunEvolution.end())
		return &it->second;
	return NULL;
}

// OFFSET: 0x0047180C
// FUNCTION: fn_03341
const STAT_PLUSTABLE* CZoneScript::GetHomunLevelUpStatTable(int id)
{
	int t = id - 0x1771;
	if ((unsigned int)t <= 0xf)
		id = 0x1771 + t % 4;
	std::map<short, STAT_PLUSTABLE>::iterator it;
	if ((it = m_homunLevelUp.find((short)id)) != m_homunLevelUp.end())
		return &it->second;
	return NULL;
}

// OFFSET: 0x00471656
// FUNCTION: fn_03335
int CZoneScript::CheckAvaibleID(char* id, MYCHECK_TYPE type)
{
	if (id == NULL)
		return 0;
	for (std::list<std::string>::iterator it = m_idTable[type].begin(); it != m_idTable[type].end(); ++it)
	{
		if (strncmp(it->c_str(), id, 24) == 0)
			return 1;
	}
	return 0;
}

int CZoneScript::SearchID(char* id, MYCHECK_TYPE type)
{
	if (id == NULL || (unsigned int)type > ZONE_ID_LAST)
		return 0;
	return CheckAvaibleID(id, type);
}

// ASB6 0x4315d1: is the account in the list of idtable.txt
// OFFSET: 0x004741B0
// FUNCTION: fn_03369
bool CZoneScript::CheckAccount(const std::string in_ID, const unsigned long in_AID, const unsigned int in_Type)
{
	if (in_AID < 1 || in_Type > ZONE_ID_LAST)
		return false;
	return CheckAvaibleID((char*)in_ID.c_str(), (MYCHECK_TYPE)in_Type) != 0;
}

// OFFSET: 0x004734DD
// FUNCTION: fn_03359
void CZoneScript::LoadIDTable()
{
	char buf[512];
	ClearIDTable();
	FILE* fp = fopen(g_pathData.SetFileName("idtable.txt"), "r");
	if (fp == NULL)
		return;
	int type = -1;
	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		if (strstr(buf, "//") != 0)
			fgets(buf, 100, fp);
		else if (strcmp(buf, "*") == 0)
			break;
		else if (strstr(buf, "[") != 0)
		{
			char* p = buf + 1;
			type = atoi(p);
			while (*p != ']')
				p++;
		}
		else if (strcmp(buf, "::") != 0)
		{
			if (type == -1 || type >= ZONE_ID_LISTS)
				fgets(buf, 100, fp);
			else
				m_idTable[type].push_back(buf);
		}
	}
	fclose(fp);
}

// OFFSET: 0x004716A4
// FUNCTION: fn_03336
void CZoneScript::ClearIDTable()
{
	for (int i = 0; i < ZONE_ID_LISTS; i++)
		m_idTable[i].clear();
}

// OFFSET: 0x00471909
// FUNCTION: fn_03344
int CZoneScript::GetITMGroupID(char* name)
{
	std::map<std::string, int>::iterator it = m_itmGroupName.find(name);
	if (it != m_itmGroupName.end())
		return it->second;
	return 0;
}

// OFFSET: 0x00471899
// FUNCTION: fn_03343
unsigned long CZoneScript::GetITMFromGroupID(int groupId)
{
	std::map<int, std::vector<extraITMInfo> >::iterator it;
	if ((it = m_itmGroupInfo.find(groupId)) != m_itmGroupInfo.end())
	{
		std::vector<extraITMInfo>::iterator first = it->second.begin();
		extraITMInfo& item = *(first + GetServerRandom(0, 20000) % it->second.size());
		if (GetServerRandom(0, 20000) % 10000 < item.num)
			return item.id;
	}
	return 0;
}

// OFFSET: 0x00470F79
// FUNCTION: fn_03315
CAttackPlusPowerInfo::CAttackPlusPowerInfo()
{
}

// OFFSET: 0x00471365
// FUNCTION: fn_03329
CAttackPlusPowerInfo::~CAttackPlusPowerInfo()
{
}

// OFFSET: 0x004716BE
// FUNCTION: fn_03337
int CAttackPlusPowerInfo::GetAttackPlusPowerByProperty(int a, int b)
{
	int row;
	if ((unsigned int)a <= 9)
		row = 0;
	else if (a >= 0x14 && a <= 0x1d)
		row = 1;
	else if (a >= 0x28 && a <= 0x31)
		row = 2;
	else if (a >= 0x3c && a <= 0x45)
		row = 3;
	else if (a >= 0x50 && a <= 0x59)
		row = 4;
	else
		return 0;
	return m_info[a + (b + row * 8) * 10];
}

// OFFSET: 0x00471712
// FUNCTION: fn_03338
int CAttackPlusPowerInfo::GetAttackPlusPowerByProperty_Variation(int a, int b, int damage)
{
	int row;
	if ((unsigned int)a <= 9)
		row = 0;
	else if (a >= 0x14 && a <= 0x1d)
		row = 1;
	else if (a >= 0x28 && a <= 0x31)
		row = 2;
	else if (a >= 0x3c && a <= 0x45)
		row = 3;
	else if (a >= 0x50 && a <= 0x59)
		row = 4;
	else
		return 0;
	return (m_info[a + (b + row * 8) * 10] - 100) * damage / 100;
}

// OFFSET: 0x00471BAC
// FUNCTION: fn_03351
void CAttackPlusPowerInfo::Init(const char* fileName)
{
	m_propertyName["NOTHING"] = 0;
	m_propertyName["WATER"] = 1;
	m_propertyName["GROUND"] = 2;
	m_propertyName["FIRE"] = 3;
	m_propertyName["WIND"] = 4;
	m_propertyName["POISON"] = 5;
	m_propertyName["SAINT"] = 6;
	m_propertyName["DARKNESS"] = 7;
	m_propertyName["TELEKINESIS"] = 8;
	m_propertyName["UNDEAD"] = 9;
	m_propertyName["NOTHING_1"] = 0x14;
	m_propertyName["WATER_1"] = 0x15;
	m_propertyName["GROUND_1"] = 0x16;
	m_propertyName["FIRE_1"] = 0x17;
	m_propertyName["WIND_1"] = 0x18;
	m_propertyName["POISON_1"] = 0x19;
	m_propertyName["SAINT_1"] = 0x1a;
	m_propertyName["DARKNESS_1"] = 0x1b;
	m_propertyName["TELEKINESIS_1"] = 0x1c;
	m_propertyName["UNDEAD_1"] = 0x1d;
	m_propertyName["NOTHING_2"] = 0x28;
	m_propertyName["WATER_2"] = 0x29;
	m_propertyName["GROUND_2"] = 0x2a;
	m_propertyName["FIRE_2"] = 0x2b;
	m_propertyName["WIND_2"] = 0x2c;
	m_propertyName["POISON_2"] = 0x2d;
	m_propertyName["SAINT_2"] = 0x2e;
	m_propertyName["DARKNESS_2"] = 0x2f;
	m_propertyName["TELEKINESIS_2"] = 0x30;
	m_propertyName["UNDEAD_2"] = 0x31;
	m_propertyName["NOTHING_3"] = 0x3c;
	m_propertyName["WATER_3"] = 0x3d;
	m_propertyName["GROUND_3"] = 0x3e;
	m_propertyName["FIRE_3"] = 0x3f;
	m_propertyName["WIND_3"] = 0x40;
	m_propertyName["POISON_3"] = 0x41;
	m_propertyName["SAINT_3"] = 0x42;
	m_propertyName["DARKNESS_3"] = 0x43;
	m_propertyName["TELEKINESIS_3"] = 0x44;
	m_propertyName["UNDEAD_3"] = 0x45;
	m_propertyName["NOTHING_4"] = 0x50;
	m_propertyName["WATER_4"] = 0x51;
	m_propertyName["GROUND_4"] = 0x52;
	m_propertyName["FIRE_4"] = 0x53;
	m_propertyName["WIND_4"] = 0x54;
	m_propertyName["POISON_4"] = 0x55;
	m_propertyName["SAINT_4"] = 0x56;
	m_propertyName["DARKNESS_4"] = 0x57;
	m_propertyName["TELEKINESIS_4"] = 0x58;
	m_propertyName["UNDEAD_4"] = 0x59;
	LoadScript(fileName, 0x1317d93);
}

// OFFSET: 0x00471B53
// FUNCTION: fn_03350
int CAttackPlusPowerInfo::GetpropertyID(char* name)
{
	std::map<std::string, int>::iterator it;
	if ((it = m_propertyName.find(name)) != m_propertyName.end())
		return it->second;
	return -1;
}

// OFFSET: 0x00473AEE
// FUNCTION: fn_03363
void CAttackPlusPowerInfo::LoadScript(const char* fileName, int version)
{
	char buf[256];
	int fileVersion;
	FILE* fp = fopen(fileName, "rt");
	if (fp == NULL)
	{
		ExitProcess(0);
	}
	int count = 0;
	fscanf(fp, "%d\n", &fileVersion);
	if (fileVersion != version)
	{
		sprintf_s(buf, sizeof(buf), "%s old version?", fileName);
		MessageBoxA(NULL, buf, "error", 0);
	}
	int level = 0;
	while (1)
	{
		if (fscanf(fp, "%s", buf) == -1)
			break;
		if (strstr(buf, "//") != 0)
		{
			int c;
			do
			{
				c = getc(fp);
				if (c == -1)
				{
					fclose(fp);
					return;
				}
			} while (c != '\n');
		}
		else if (strstr(buf, "/*") != 0)
		{
			do
			{
				if (fscanf(fp, "%s", buf) == -1)
				{
					fclose(fp);
					return;
				}
			} while (strstr(buf, "*/") == 0);
		}
		else
		{
			int id = GetpropertyID(buf);
			for (int i = 0; i < 10; i++)
			{
				fscanf(fp, "%s", buf);
				m_info[(level * 10 + id) * 10 + i] = atoi(buf);
			}
			count++;
			if (count > 9)
			{
				count = 0;
				level++;
			}
		}
	}
	fclose(fp);
}

// OFFSET: 0x00474133
// FUNCTION: fn_03367
void CAttackPlusPowerInfo::Reset()
{
	m_propertyName.clear();
}

// OFFSET: 0x00473ABB
// FUNCTION: fn_03362
void CZoneScript::LoadMetamorphosisInfo()
{
	m_metamorphosisInfo.clear();
	LoadSummonMobInfo(g_pathData.SetFileName("MetamorphosisInfo.scp"), m_metamorphosisInfo);
}

// OFFSET: 0x00471960
// FUNCTION: fn_03345
SummonMobList* CZoneScript::GetMetamorphosis(unsigned long id)
{
	std::map<unsigned long, SummonMobList>::iterator it = m_metamorphosisInfo.find(id);
	if (it != m_metamorphosisInfo.end())
		return &it->second;
	return NULL;
}

// OFFSET: 0x00473EEC
// FUNCTION: fn_03365
void CZoneScript::LoadSummonSlaveInfo()
{
	m_summonSlaveInfo.clear();
	LoadSummonMobInfo(g_pathData.SetFileName("SlaveSummonInfo.scp"), m_summonSlaveInfo);
}

SummonMobList* CZoneScript::GetSummonSlaveList(unsigned long id)
{
	std::map<unsigned long, SummonMobList>::iterator it = m_summonSlaveInfo.find(id);
	if (it != m_summonSlaveInfo.end())
		return &it->second;
	return NULL;
}

// File: monster name, then the monster names it summons, then the count (a number ends the entry).
// logic read from the base build's code; found stays set once a count was read (it is not reset per entry).
// OFFSET: 0x00473CCD
// FUNCTION: fn_03364
void CZoneScript::LoadSummonMobInfo(const char* fileName, std::map<unsigned long, SummonMobList>& table)
{
	char buf[512];
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
		return;
	BOOL found = FALSE;
	SummonMobList info;
	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		if (strstr(buf, "//") != 0)
		{
			fgets(buf, 512, fp);
			continue;
		}
		unsigned long id = g_monParameter.GetJobID(buf);
		if (id == 0xffffffff)
		{
			fgets(buf, 512, fp);
			continue;
		}
		info.num = 0;
		info.summonMob.clear();
		while (!feof(fp))
		{
			fscanf(fp, "%s", buf);
			int mob = g_monParameter.GetJobID(buf);
			if (mob == -1)
			{
				int count = atoi(buf);
				if (count == 0)  // 0x4308de
				{
					char msg[256];
					sprintf_s(msg, sizeof(msg), "Check File [%s] Filed [NUM] is 0, Reason: check string(%s)", fileName, buf);
					MessageBoxA(NULL, msg, "error", MB_OK);
					fclose(fp);
					exit(0);
					return;
				}
				if (count != 0)
				{
					info.num = count;
					found = TRUE;
				}
				break;
			}
			info.summonMob.push_back(mob);
		}
		if (found)
			table.insert(std::make_pair(id, info));
	}
	fclose(fp);
}

void CZoneScript::LoadMobEmotionInfo()
{
	char line[256];
	char name[256];
	char emotion[128];
	m_mobEmotionInfo.clear();
	FILE* fp = fopen(g_pathData.SetFileName("MobEmotionInfo.scp"), "r");
	if (fp == NULL)
	{
		return;
	}
	while (!feof(fp))
	{
		fgets(line, 256, fp);
		if (strstr(line, "//") == 0)
		{
			sscanf(line, "%s %s", name, emotion);
			unsigned long id = g_monParameter.GetJobID(name);
			if (id != 0xffffffff)
			{
				unsigned char value = (unsigned char)atoi(emotion);
				m_mobEmotionInfo.insert(std::make_pair(id, value));
			}
		}
	}
	fclose(fp);
}

int CZoneScript::GetMobEmotion(unsigned long id)
{
	std::map<unsigned long, int>::iterator it = m_mobEmotionInfo.find(id);
	if (it != m_mobEmotionInfo.end())
		return it->second;
	return -1;
}

// OFFSET: 0x004728EC
// FUNCTION: fn_03354
void CZoneScript::LoadAbracadabraInfo()
{
	char line[256];
	FILE* fp = fopen(g_pathData.SetFileName("AbracadabraInfo.scp"), "r");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Load AbracadabraInfo.scp Failed!", "Error", 0);
		ExitProcess(0);
	}
	std::map<short, std::map<unsigned short, short> >::iterator it;
	std::map<unsigned short, short> tmp;
	while (!feof(fp))
	{
		fscanf(fp, "%s", line);
		if (strstr(line, "//") != 0)
			fgets(line, 256, fp);
		else
		{
			unsigned short skid = g_skillTypeInfoMgr.GetSKID(line);
			if (skid != 0)
			{
				for (short i = 1; i <= 10; i++)
				{
					fscanf(fp, "%s", line);
					short value = (short)atoi(line);
					if (value != 0)
					{
						it = m_abracadabraInfo.find(i);
						if (it == m_abracadabraInfo.end())
						{
							tmp.clear();
							tmp.insert(std::make_pair(skid, value));
							m_abracadabraInfo.insert(std::make_pair(i, tmp));
						}
						else
							it->second.insert(std::make_pair(skid, value));
					}
				}
			}
		}
	}
	fclose(fp);
}

// ASB6 0x430d73: a skill the map doesn't allow isn't drawn
// OFFSET: 0x00471A46
// FUNCTION: fn_03348
unsigned short CZoneScript::GetSkillByAbracadabra(short index, CMapRes* in_cpMapRes, int in_ObjectType) const
{
	std::map<short, std::map<unsigned short, short> >::const_iterator it = m_abracadabraInfo.find(index);
	if (it != m_abracadabraInfo.end())
	{
		const std::map<unsigned short, short>& m = it->second;
		for (std::map<unsigned short, short>::const_iterator j = m.begin(); j != m.end(); ++j)
		{
			if (GetServerRandom(0, 20000) % 10000 >= j->second)
				continue;
			unsigned short skill = j->first;
			if (in_cpMapRes == NULL || !in_cpMapRes->IsPropertyBlockSkill(skill, in_ObjectType))
				return skill;
		}
	}
	return 0;
}


CMatchTable::CMatchTable()
{
}

CMatchTable::~CMatchTable()
{
	while (!m_table.empty())
	{
		std::map<int, std::vector<int>*>::iterator it = m_table.begin();
		delete it->second;
		m_table.erase(it->first);
	}
}

// OFFSET: 0x00472B65
// FUNCTION: fn_03355
void CMatchTable::LoadFromFile(const char* fileName)
{
	char line[512];
	char key[512];
	char dest[512];
	char msg[256];
	int destStart = 0;

	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
		return;
	while (!feof(fp))
	{
		if (fgets(line, 512, fp) == NULL)
			continue;
		int started = 0;
		int gotDestStart = 0;
		int gotKey = 0;
		for (int i = 0; i < 512; i++)
		{
			if (!started)
			{
				if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
					started = 1;
				continue;
			}
			if (!gotKey)
			{
				if (line[i] == ' ' || line[i] == '\n' || line[i] == '\t')
				{
					gotKey = 1;
					memcpy_s(key, sizeof(key), line, i + 1);
					key[i] = '\0';
				}
				continue;
			}
			if (!gotDestStart)
			{
				gotDestStart = 1;
				destStart = i;
				continue;
			}
			if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
				continue;
			memcpy_s(dest, sizeof(dest), line + destStart, i + 1);
			dest[i - destStart] = '\0';
			break;
		}
		if (!gotKey)
		{
			sprintf_s(msg, 255, "Wrong Match File Format! filename :%s\n", fileName);
		}
		int k = StringToKey(key);
		int v = StringToDest(dest);
		std::map<int, std::vector<int>*>::iterator it = m_table.find(k);
		if (it != m_table.end())
			it->second->push_back(v);
		else
		{
			std::vector<int>* list = new std::vector<int>;
			list->clear();
			list->push_back(v);
			m_table[k] = list;
		}
	}
	fclose(fp);
}

// OFFSET: 0x00471993
// FUNCTION: fn_03346
int CMatchTable::GetRandomMatch(int key)
{
	std::map<int, std::vector<int>*>::iterator it = m_table.find(key);
	if (it != m_table.end())
	{
		std::vector<int>* list = it->second;
		int n = list->size();
		if (n > 0)
			return list->at(GetServerRandom(0, n - 1));
	}
	return -1;
}

int CSummonItemTable::StringToKey(char* s)
{
	return g_itpMgr.GetITID(s);
}

int CSummonItemTable::StringToDest(char* s)
{
	return atoi(s);
}

int CSummonMobBySkillTable::StringToKey(char* s)
{
	return g_skillTypeInfoMgr.GetSKID(s);
}

int CSummonMobBySkillTable::StringToDest(char* s)
{
	return g_monParameter.GetJobID(s);
}

CSummonMonsterTable::CSummonMonsterTable()
{
	m_table.clear();
}

// OFFSET: 0x00471443
// FUNCTION: fn_03331
CSummonMonsterTable::~CSummonMonsterTable()
{
	for (std::map<int, std::vector<SUMMON_MONSTER_INFO>*>::iterator it = m_table.begin(); it != m_table.end(); ++it)
	{
		if (it->second)
			delete it->second;
	}
	m_table.clear();
}

// OFFSET: 0x00472E13
// FUNCTION: fn_03356
void CSummonMonsterTable::LoadFromFile(const char* fileName)
{
	char line[1024];
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
		return;
	while (!feof(fp))
	{
		memset(line, 0, sizeof(line));
		if (fgets(line, sizeof(line), fp) == NULL)
			break;
		char* token = strtok(line, " \t\n");
		if (token == NULL || strstr(token, "//") != 0)
			continue;
		int key = g_itpMgr.GetITID(token);
		if (key == 0)
			continue;
		token = strtok(NULL, " \t\n");
		if (token == NULL)
			continue;
		int mob = g_monParameter.GetJobID(token);
		if (mob == -1)
			continue;
		int type = 9;
		token = strtok(NULL, " \t\n");
		if (token != NULL)
		{
			type = g_fsmMgr.GetKeyWord(token);
			if (type == -1)
				continue;
		}
		SUMMON_MONSTER_INFO info;
		info.mob = mob;
		info.type = type;
		std::map<int, std::vector<SUMMON_MONSTER_INFO>*>::iterator it = m_table.find(key);
		std::vector<SUMMON_MONSTER_INFO>* list;
		if (it == m_table.end())
		{
			list = new std::vector<SUMMON_MONSTER_INFO>;
			m_table[key] = list;
		}
		else
			list = it->second;
		list->push_back(info);
	}
	fclose(fp);
}

// OFFSET: 0x004719E5
// FUNCTION: fn_03347
bool CSummonMonsterTable::GetRandomMatch(int key, int& mob, int& type)
{
	std::map<int, std::vector<SUMMON_MONSTER_INFO>*>::iterator it = m_table.find(key);
	if (it == m_table.end())
		return false;

	std::vector<SUMMON_MONSTER_INFO>* list = it->second;
	if (list == NULL)
		return false;
	if (list->size() == 0)
		return false;
	const SUMMON_MONSTER_INFO& info = list->at(GetServerRandom(0, list->size() - 1));
	mob = info.mob;
	type = info.type;
	return true;
}

