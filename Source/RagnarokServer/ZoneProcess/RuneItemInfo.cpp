// CRuneItemInfo (base build: RuneItemInfo.obj): the tables of RuneItemInfo.lua, one global per table. The base build's
// items42); names of locals and members are ours.
#include "stdafx.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "RuneItemInfo.h"
#include "ITPMgr.h"
#include "Path.h"
#include "ZoneProcessStuff.h"
#include "NCriticalErrorLog.h"
#include "NLuaMonsterAIMgr.h"
#include "AegisChanges.h"

extern CPathData g_pathData;

CRuneItemInfo g_runeItemInfo;

// OFFSET: 0x00463A6A
// FUNCTION: fn_02858
CRuneItemInfo::CRuneItemInfo()
{
}

// OFFSET: 0x00463C2A
// FUNCTION: fn_02863
CRuneItemInfo::~CRuneItemInfo()
{
	m_rankType.clear();
	m_runeRankList.clear();
	m_rankSuccessPercent.clear();
	m_rawRuneSuccessPercent.clear();
	m_makeSuccessPercent.clear();
	m_makeMinCount.clear();
	m_makeMaxCount.clear();
	m_useSuccessPercent.clear();
	m_makableItem.clear();
	m_itemMaxCount.clear();
	m_runeMaterial.clear();
}

// OFFSET: 0x00463F21
// FUNCTION: fn_02873
bool CRuneItemInfo::Init()
{
	lua_State* L = luaL_newstate();
	if (L == NULL)
		return false;

	bool result = luaL_loadfile(L, g_pathData.SetFileName("RuneItemInfo.lua")) == 0 && lua_pcall(L, 0, 0, 0) == 0
		&& Load_RankType(L) && Load_RuneRankList(L) && Load_RankSuccessPercent(L)
		&& Load_RawRundSuccessPercent(L) && Load_RuneMastery_MakeSuccessPercent(L) && Load_RuneMastery_MakeMinCount(L)
		&& Load_RuneMastery_MakeMaxCount(L) && Load_RuneMastery_UseSuccessPercent(L) && Load_RuneMasteryLevel_MakableItem(L)
		&& Load_RuneItem_MaxCount(L) && Load_RuneMaterial(L);

	lua_close(L);
	return result;
}

// OFFSET: 0x004640F6
// FUNCTION: fn_02875
bool CRuneItemInfo::Load_KeyValue(lua_State* L, const char* in_Key, std::map<int, short>* out_Map)
{
	lua_getglobal(L, in_Key);
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isnumber(L, -1))
			return false;

		const char* name = lua_tolstring(L, -2, NULL);
		int value = static_cast<int>(lua_tonumber(L, -1));
		lua_settop(L, -2);

		int ITID = g_itpMgr.GetITID(name);
		if (ITID == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\runeiteminfo.cpp", 82, "unknown item [%s]", name);
			return false;
		}
		out_Map->insert(std::make_pair(ITID, value));
	}
	return true;
}

// OFFSET: 0x004641F3
// FUNCTION: fn_02876
bool CRuneItemInfo::Load_KeyValue(lua_State* L, const char* in_Key, std::map<std::string, short>* out_Map)
{
	lua_getglobal(L, in_Key);
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isnumber(L, -1))
			return false;

		const char* name = lua_tolstring(L, -2, NULL);
		int value = static_cast<int>(lua_tonumber(L, -1));
		lua_settop(L, -2);

		out_Map->insert(std::make_pair(name, value));
	}
	return true;
}

// OFFSET: 0x00464008
// FUNCTION: fn_02874
bool CRuneItemInfo::Load_KeyValue(lua_State* L, const char* in_Key, std::list<RUNE_MATERIAL>* out_List)
{
	lua_getglobal(L, in_Key);
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isnumber(L, -1))
			return false;

		const char* name = lua_tolstring(L, -2, NULL);
		int count = static_cast<int>(lua_tonumber(L, -1));
		lua_settop(L, -2);

		RUNE_MATERIAL material;
		material.ITID = g_itpMgr.GetITID(name);
		material.count = static_cast<short>(count);
		if (material.ITID == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\runeiteminfo.cpp", 156, "unknown item [%s]", name);
			return false;
		}
		out_List->push_back(material);
	}
	return true;
}

// OFFSET: 0x0044F13C
// FUNCTION: fn_02523
bool CRuneItemInfo::Load_KeyValue(lua_State* L, const char* in_Key, std::vector<short>* out_Values)
{
	lua_getglobal(L, in_Key);
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isnumber(L, -2) || !lua_isnumber(L, -1))
			return false;

		
		int value = static_cast<int>(lua_tonumber(L, -1));
		lua_pop(L, 1);
		out_Values->push_back(static_cast<short>(value));
	}
	if (out_Values->size() == 10)
		return true;
	return false;
}

// OFFSET: 0x004643C2
// FUNCTION: fn_02878
bool CRuneItemInfo::Load_RankType(lua_State* L)
{
	return Load_KeyValue(L, "RankType", &m_rankType);
}

// OFFSET: 0x004646D1
// FUNCTION: fn_02887
bool CRuneItemInfo::Load_RuneRankList(lua_State* L)
{
	return Load_KeyValue(L, "RuneRankList", &m_runeRankList);
}

// OFFSET: 0x004642B7
// FUNCTION: fn_02877
bool CRuneItemInfo::Load_RankSuccessPercent(lua_State* L)
{
	lua_getglobal(L, "RankSuccessPercent");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isnumber(L, -1))
			return false;

		const char* name = lua_tolstring(L, -2, NULL);
		int percent = static_cast<int>(lua_tonumber(L, -1));
		lua_settop(L, -2);

		std::map<std::string, short>::iterator iter = m_rankType.find(name);
		if (iter == m_rankType.end())
			return false;

		m_rankSuccessPercent.insert(std::make_pair(static_cast<int>(iter->second), percent));
	}
	return true;
}

// OFFSET: 0x004643DA
// FUNCTION: fn_02879
bool CRuneItemInfo::Load_RawRundSuccessPercent(lua_State* L)
{
	return Load_KeyValue(L, "RawRuneSuccessPercent", &m_rawRuneSuccessPercent);
}

// OFFSET: 0x00464594
// FUNCTION: fn_02884
bool CRuneItemInfo::Load_RuneMastery_MakeSuccessPercent(lua_State* L)
{
	return Load_KeyValue(L, "RuneMastery_MakeSuccessPercent", &m_makeSuccessPercent);
}

// OFFSET: 0x0046457C
// FUNCTION: fn_02883
bool CRuneItemInfo::Load_RuneMastery_MakeMinCount(lua_State* L)
{
	return Load_KeyValue(L, "RuneMastery_MakeMinCount", &m_makeMinCount);
}

// OFFSET: 0x00464564
// FUNCTION: fn_02882
bool CRuneItemInfo::Load_RuneMastery_MakeMaxCount(lua_State* L)
{
	return Load_KeyValue(L, "RuneMastery_MakeMaxCount", &m_makeMaxCount);
}

// OFFSET: 0x004645AC
// FUNCTION: fn_02885
bool CRuneItemInfo::Load_RuneMastery_UseSuccessPercent(lua_State* L)
{
	return Load_KeyValue(L, "RuneMastery_UseSuccessPercent", &m_useSuccessPercent);
}

// OFFSET: 0x0046440A
// FUNCTION: fn_02881
bool CRuneItemInfo::Load_RuneMasteryLevel_MakableItem(lua_State* L)
{
	lua_getglobal(L, "RuneMasteryLevel_MakableItem");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isnumber(L, -2) || !lua_isstring(L, -1))
			return false;

		int level = static_cast<int>(lua_tonumber(L, -2));
		const char* name = lua_tolstring(L, -1, NULL);
		lua_settop(L, -2);

		RUNE_ITEM item;
		item.ITID = g_itpMgr.GetITID(name);
		if (item.ITID == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\runeiteminfo.cpp", 244, "unknown item [%s]", name);
			return false;
		}
		item.name = name;
		m_makableItem.insert(std::make_pair(level, item));
	}
	return true;
}

// OFFSET: 0x004643F2
// FUNCTION: fn_02880
bool CRuneItemInfo::Load_RuneItem_MaxCount(lua_State* L)
{
	return Load_KeyValue(L, "RuneItem_MaxCount", &m_itemMaxCount);
}

// OFFSET: 0x004645C4
// FUNCTION: fn_02886
bool CRuneItemInfo::Load_RuneMaterial(lua_State* L)
{
	std::map<int, RUNE_ITEM>::iterator iter = m_makableItem.begin();
	while (iter != m_makableItem.end())
	{
		const RUNE_ITEM& item = iter->second;
		// The table name and the material key are the item's ITID, not the level key (base 0x4158e6: [node+0x10]).
		char name[256] = {0};
		sprintf_s(name, sizeof(name), "Rune_%d", item.ITID);

		std::list<RUNE_MATERIAL> materials;
		if (!Load_KeyValue(L, name, &materials))
			return false;

		std::pair<std::map<int, std::list<RUNE_MATERIAL> >::iterator, bool> ret = m_runeMaterial.insert(std::make_pair(item.ITID, materials));
		if (ret.second == false)
			return false;
		++iter;
	}
	return true;
}

// OFFSET: 0x00463E86
// FUNCTION: fn_02870
std::list<CRuneItemInfo::RUNE_MATERIAL>* CRuneItemInfo::GetRuneMaterial(int in_ITID)
{
	std::map<int, std::list<RUNE_MATERIAL> >::iterator iter = m_runeMaterial.find(in_ITID);
	if (iter == m_runeMaterial.end())
		return NULL;
	return &iter->second;
}

// OFFSET: 0x00463E24
// FUNCTION: fn_02868
int CRuneItemInfo::GetRawRuneSuccessPercent(int in_ITID)
{
	std::map<int, short>::iterator iter = m_rawRuneSuccessPercent.find(in_ITID);
	if (iter != m_rawRuneSuccessPercent.end())
		return iter->second;
	return 0;
}

// OFFSET: 0x00463EB6
// FUNCTION: fn_02871
int CRuneItemInfo::GetRuneRankSuccessPercent(int in_ITID)
{
	std::map<int, short>::iterator rune = m_runeRankList.find(in_ITID);
	if (rune != m_runeRankList.end())
	{
		std::map<short, short>::iterator rank = m_rankSuccessPercent.find(rune->second);
		if (rank != m_rankSuccessPercent.end())
			return rank->second;
	}
	return 0;
}

// OFFSET: 0x00463DA0
// FUNCTION: fn_02865
int CRuneItemInfo::GetMakableRuneItemByLevel(int in_Level)
{
	std::map<int, RUNE_ITEM>::iterator iter = m_makableItem.find(in_Level);
	if (iter != m_makableItem.end())
		return iter->second.ITID;
	return -1;
}

// OFFSET: 0x00463E06
// FUNCTION: fn_02867
int CRuneItemInfo::GetMakeSuccessPercentByLevel(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	return m_makeSuccessPercent[in_Level - 1];
}

// OFFSET: 0x00463F03
// FUNCTION: fn_02872
int CRuneItemInfo::GetUseSuccessPercentByLevel(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	return m_useSuccessPercent[in_Level - 1];
}

// OFFSET: 0x00463DD3
// FUNCTION: fn_02866
int CRuneItemInfo::GetMakableRuneItemRandomCount(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	const int minCount = m_makeMinCount[in_Level - 1];
	const int maxCount = m_makeMaxCount[in_Level - 1];
	return GetServerRandom(minCount, maxCount);
}

// OFFSET: 0x00463E55
// FUNCTION: fn_02869
int CRuneItemInfo::GetRuneItemMaxCount(int itemID)
{
	std::map<int, short>::iterator iter = m_itemMaxCount.find(itemID);
	if (iter == m_itemMaxCount.end())
		return 0;
	return iter->second;
}
