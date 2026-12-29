// CNewPoisonItemInfo (base build: NewPoisonItemInfo.obj): the table of NewPoisonItemInfo.lua, one global per table; the
// items41); names of locals and members are ours.
#include "stdafx.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include "NewPoisonItemInfo.h"
#include "Actor.h"
#include "ITPMgr.h"
#include "EStateTypeInfoMgr.h"
#include "SkillTypeInfoMgr.h"
#include "Path.h"
#include "ZoneProcessStuff.h"
#include "NLuaMonsterAIMgr.h"

extern CPathData g_pathData;

CNewPoisonItemInfo* CNewPoisonItemInfo::m_cpSelf = NULL;

// OFFSET: 0x0044E4C4
// FUNCTION: fn_02493
CNewPoisonItemInfo::CNewPoisonItemInfo()
	: m_isOK(false)
{
	if (Init())
		m_isOK = true;
}

// OFFSET: 0x0044E6F7
// FUNCTION: fn_02500
CNewPoisonItemInfo::~CNewPoisonItemInfo()
{
	m_makeSuccessPercent.clear();
	m_makeMinCount.clear();
	m_makeMaxCount.clear();
	m_makableItem.clear();
	m_material.clear();
	m_poisoningWeapon.clear();
	m_buffDelayTime.clear();
	m_magicMushroomSkill.clear();
}

// OFFSET: 0x0044E883
// FUNCTION: fn_02503
bool CNewPoisonItemInfo::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CNewPoisonItemInfo();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->m_isOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0044E8ED
// FUNCTION: fn_02504
void CNewPoisonItemInfo::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0044EAA4
// FUNCTION: fn_02513
bool CNewPoisonItemInfo::Init()
{
	lua_State* L = luaL_newstate();
	if (L == NULL)
		return false;

	bool result = luaL_loadfile(L, g_pathData.SetFileName("NewPoisonItemInfo.lua")) == 0 && lua_pcall(L, 0, 0, 0) == 0
		&& Load_MakeSuccessPercent(L) && Load_MakeMinCount(L) && Load_MakeMaxCount(L)
		&& Load_MakableItem(L) && Load_Materials(L) && Load_PoisoningWeaponList(L)
		&& Load_BuffDelayTimeList(L) && Load_MagicMushroomRandomSkillList(L);

	lua_close(L);
	return result;
}

// OFFSET: 0x0044EB5F
// FUNCTION: fn_02514
bool CNewPoisonItemInfo::IsApplyPosion(CActor* in_cpActor) const
{
	for (std::map<int, int>::const_iterator iter = m_poisoningWeapon.begin(); iter != m_poisoningWeapon.end(); ++iter)
	{
		if (in_cpActor->GetEffective(iter->second, 0) != 0)
			return true;
	}
	return false;
}

// OFFSET: 0x0044E905
// FUNCTION: fn_02505
int CNewPoisonItemInfo::GetDealyTime(int in_EStateID) const
{
	std::map<int, int>::const_iterator iter = m_buffDelayTime.find(in_EStateID);
	if (iter == m_buffDelayTime.end())
		return 0;
	return iter->second;
}

// OFFSET: 0x0044E937
// FUNCTION: fn_02506
int CNewPoisonItemInfo::GetEFSTid(int in_ITID) const
{
	std::map<int, int>::const_iterator iter = m_poisoningWeapon.find(in_ITID);
	if (iter == m_poisoningWeapon.end())
		return 0;
	return iter->second;
}

// FOLDED: fn_02523
bool CNewPoisonItemInfo::Load_KeyValue(lua_State* L, const char* in_Key, std::vector<short>* out_Values)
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

// OFFSET: 0x0044EE47
// FUNCTION: fn_02520
bool CNewPoisonItemInfo::Load_MakeSuccessPercent(lua_State* L)
{
	return Load_KeyValue(L, "ResearchNewPoison_MakeSuccessPercent", &m_makeSuccessPercent);
}

// OFFSET: 0x0044EE2F
// FUNCTION: fn_02519
bool CNewPoisonItemInfo::Load_MakeMinCount(lua_State* L)
{
	return Load_KeyValue(L, "ResearchNewPoison_MakeMinCount", &m_makeMinCount);
}

// OFFSET: 0x0044EE17
// FUNCTION: fn_02518
bool CNewPoisonItemInfo::Load_MakeMaxCount(lua_State* L)
{
	return Load_KeyValue(L, "ResearchNewPoison_MakeMaxCount", &m_makeMaxCount);
}

// OFFSET: 0x0044ED39
// FUNCTION: fn_02517
bool CNewPoisonItemInfo::Load_MakableItem(lua_State* L)
{
	lua_getglobal(L, "ResearchNewPoison_MakableItem");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isnumber(L, -2) || !lua_isstring(L, -1))
			return false;

		int level = static_cast<int>(lua_tonumber(L, -2));
		const char* name = lua_tostring(L, -1);
		lua_pop(L, 1);
		int ITID = g_itpMgr.GetITID(name);
		if (ITID == 0)
			return false;

		m_makableItem.insert(std::make_pair(level, ITID));
	}
	return true;
}

// OFFSET: 0x0044EE5F
// FUNCTION: fn_02521
bool CNewPoisonItemInfo::Load_Materials(lua_State* L)
{
	std::map<int, int>::iterator iter = m_makableItem.begin();
	while (iter != m_makableItem.end())
	{
		int poison = iter->second;
		char name[256] = {0};
		sprintf_s(name, sizeof(name), "NewPoison_%d", poison);

		std::list<NEWPOISON_MATERIAL> materialList;
		lua_getglobal(L, name);
		if (lua_type(L, -1) != LUA_TTABLE)
			return false;

		lua_pushnil(L);
		while (lua_next(L, -2) != 0)
		{
			if (!lua_isstring(L, -2))
				return false;
			if (!lua_isnumber(L, -1))
				return false;

			const char* itemName = lua_tostring(L, -2);
			int count = static_cast<int>(lua_tonumber(L, -1));
			lua_pop(L, 1);
			NEWPOISON_MATERIAL material;
			material.ITID = g_itpMgr.GetITID(itemName);
			material.num = static_cast<short>(count);
			if (material.ITID == 0)
				return false;

			materialList.push_back(material);
		}

		std::pair<std::map<int, std::list<NEWPOISON_MATERIAL> >::iterator, bool> result =
			m_material.insert(std::make_pair(poison, materialList));
		if (!result.second)
			return false;

		++iter;
	}
	return true;
}

// OFFSET: 0x0044F043
// FUNCTION: fn_02522
bool CNewPoisonItemInfo::Load_PoisoningWeaponList(lua_State* L)
{
	lua_getglobal(L, "PoisoningWeaponList");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isstring(L, -1))
			return false;

		const char* itemName = lua_tostring(L, -2);
		const char* stateName = lua_tostring(L, -1);
		lua_pop(L, 1);
		int ITID = g_itpMgr.GetITID(itemName);
		if (ITID == 0)
			return false;

		int estateID = EStateTypeInfoMgr::GetObj()->GetEStateID(stateName);
		if (estateID == -1)
			return false;

		m_poisoningWeapon.insert(std::make_pair(ITID, estateID));
	}
	return true;
}

// OFFSET: 0x0044EBA5
// FUNCTION: fn_02515
bool CNewPoisonItemInfo::Load_BuffDelayTimeList(lua_State* L)
{
	lua_getglobal(L, "BuffDelayTimeList");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isstring(L, -2) || !lua_isstring(L, -1))
			return false;

		const char* stateName = lua_tostring(L, -2);
		int delay = static_cast<int>(lua_tonumber(L, -1));
		lua_pop(L, 1);
		int estateID = EStateTypeInfoMgr::GetObj()->GetEStateID(stateName);
		if (estateID == -1)
			return false;

		m_buffDelayTime.insert(std::make_pair(estateID, delay));
	}
	return true;
}

// OFFSET: 0x0044EC89
// FUNCTION: fn_02516
bool CNewPoisonItemInfo::Load_MagicMushroomRandomSkillList(lua_State* L)
{
	lua_getglobal(L, "MagicMushroomRandomSkillList");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (!lua_isnumber(L, -2) || !lua_isstring(L, -1))
			return false;

		const char* skillName = lua_tostring(L, -1);
		lua_pop(L, 1);
		unsigned short SKID = g_skillTypeInfoMgr.GetSKID(skillName);
		if (0 == SKID)
			return false;

		m_magicMushroomSkill.push_back(SKID);
	}
	return true;
}

// OFFSET: 0x0044EA74
// FUNCTION: fn_02512
const std::list<CNewPoisonItemInfo::NEWPOISON_MATERIAL>* CNewPoisonItemInfo::GetNewPoisonMaterial(int in_ITID) const
{
	std::map<int, std::list<NEWPOISON_MATERIAL> >::const_iterator iter = m_material.find(in_ITID);
	if (iter == m_material.end())
		return NULL;
	return &iter->second;
}

// OFFSET: 0x0044E9E8
// FUNCTION: fn_02508
int CNewPoisonItemInfo::GetMakableNewPoisonByLevel(int in_Level)
{
	std::map<int, int>::iterator iter = m_makableItem.find(in_Level);
	if (iter != m_makableItem.end())
		return iter->second;
	return 0;
}

// OFFSET: 0x0044EA56
// FUNCTION: fn_02511
int CNewPoisonItemInfo::GetMakeSuccessPercentByLevel(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	return m_makeSuccessPercent[in_Level - 1];
}

// OFFSET: 0x0044EA38
// FUNCTION: fn_02510
int CNewPoisonItemInfo::GetMakableNewPoisonMinCount(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	return m_makeMinCount[in_Level - 1];
}

// OFFSET: 0x0044EA1A
// FUNCTION: fn_02509
int CNewPoisonItemInfo::GetMakableNewPoisonMaxCount(int in_Level)
{
	if (in_Level < 1 || in_Level > 10)
		return 0;
	return m_makeMaxCount[in_Level - 1];
}

// OFFSET: 0x0044E969
// FUNCTION: fn_02507
int CNewPoisonItemInfo::GetMagicMushroomRandomSKID()
{
	static int size = m_magicMushroomSkill.size();
	return m_magicMushroomSkill[GetServerRandom(0, 20000) % size];
}
