// CLevelPenaltyMgr. LTCG passes the constructor's `this` in esi, Create's in eax, and GetExpRatio's and
// GetItemDropPercent's `this` in edi and their target in esi; LoadTbl doesn't use `this` and gets none.
#include <new>
#include <string.h>
#include <windows.h>
#include "LevelPenaltyMgr.h"
#include "NPC.h"
#include "ZoneEnums.h"
#include "NLuaMonsterAIMgr.h"

CLevelPenaltyMgr* CLevelPenaltyMgr::m_cpSelf = NULL;

// OFFSET: 0x005A251B
// FUNCTION: fn_09010
CLevelPenaltyMgr::CLevelPenaltyMgr()
	: m_bOK(false)
{
	memset(m_ExpTbl, 0, sizeof(m_ExpTbl));
	memset(m_MvpExpTbl, 0, sizeof(m_MvpExpTbl));
	memset(m_ItemDropTbl, 0, sizeof(m_ItemDropTbl));
	memset(m_MvpItemDropTbl, 0, sizeof(m_MvpItemDropTbl));
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x005A257D
// FUNCTION: fn_09011
CLevelPenaltyMgr::~CLevelPenaltyMgr()
{
}

// OFFSET: 0x005A25A9
// FUNCTION: fn_09013
bool CLevelPenaltyMgr::Create()
{
	if (!this->LoadTbl("Exp", m_ExpTbl))
		return false;
	if (!this->LoadTbl("MvpExp", m_MvpExpTbl))
		return false;
	if (!this->LoadTbl("ItemDrop", m_ItemDropTbl))
		return false;
	if (!this->LoadTbl("MvpItemDrop", m_MvpItemDropTbl))
		return false;
	return true;
}

// OFFSET: 0x005A260B
// FUNCTION: fn_09014
bool CLevelPenaltyMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CLevelPenaltyMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x005A2678
// FUNCTION: fn_09015
void CLevelPenaltyMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x005A2690
// FUNCTION: fn_09016
float CLevelPenaltyMgr::GetExpRatio(int in_Level, CCharacter* in_cpTarget) const
{
	if (in_cpTarget == NULL)
		return 1.0f;
	if (in_cpTarget->GetType() != NPC_MOB_TYPE)
		return 1.0f;

	int targetLevel = 0;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, targetLevel);
	double ratio;
	if (static_cast<CNPC*>(in_cpTarget)->m_characterInfo.attr & NPC_ATTR_MVP)
		ratio = m_MvpExpTbl[GetTblIdx(targetLevel - in_Level)] / 100.0;
	else
		ratio = m_ExpTbl[GetTblIdx(targetLevel - in_Level)] / 100.0;
	return static_cast<float>(ratio);
}

// OFFSET: 0x005A271F
// FUNCTION: fn_09017
int CLevelPenaltyMgr::GetItemDropPercent(int in_Level, CCharacter* in_cpTarget) const
{
	if (in_cpTarget == NULL)
		return 100;
	if (in_cpTarget->GetType() != NPC_MOB_TYPE)
		return 100;

	int targetLevel = 0;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, targetLevel);
	int levelDiff = targetLevel - in_Level;
	if (static_cast<CNPC*>(in_cpTarget)->m_characterInfo.attr & NPC_ATTR_MVP)
		return m_MvpItemDropTbl[GetTblIdx(levelDiff)];
	return m_ItemDropTbl[GetTblIdx(levelDiff)];
}

// OFFSET: 0x005A278F
// FUNCTION: fn_09018
bool CLevelPenaltyMgr::LoadTbl(const char* in_TblName, int* out_Tbl)
{
	NLuaState luaState;
	if (!luaState.isOK())
	{
		MessageBoxA(NULL, "state new fail", "CLevelPenaltyMgr", MB_OK);
		return false;
	}

	if (luaL_loadfile(luaState, "LevelPenalty.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "SvrScriptAppMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "SvrScriptAppMgr", MB_OK);
		return false;
	}

	lua_getfield(luaState, LUA_GLOBALSINDEX, in_TblName);
	if (lua_type(luaState, -1) != LUA_TTABLE)
		return false;

	bool result = true;

	// [0]: the default for every level difference
	lua_pushinteger(luaState, 0);
	lua_gettable(luaState, -2);
	switch (lua_type(luaState, -1))
	{
	case LUA_TNIL:
		break;
	case LUA_TNUMBER:
		{
			int value = lua_tointeger(luaState, -1);
			for (int i = 0; i < TBL_SIZE; ++i)
				out_Tbl[i] = value;
		}
		break;
	default:
		result = false;
		break;
	}
	lua_pop(luaState, 1);

	// [-1] .. [-40]: from that difference down
	for (int levelDiff = -1; levelDiff >= MIN_LEVEL_DIFF; --levelDiff)
	{
		lua_pushinteger(luaState, levelDiff);
		lua_gettable(luaState, -2);
		switch (lua_type(luaState, -1))
		{
		case LUA_TNIL:
			break;
		case LUA_TNUMBER:
			{
				int value = lua_tointeger(luaState, -1);
				for (int i = levelDiff; i >= MIN_LEVEL_DIFF; --i)
					out_Tbl[GetTblIdx(i)] = value;
			}
			break;
		default:
			result = false;
			break;
		}
		lua_pop(luaState, 1);
	}

	// [1] .. [40]: from that difference up
	for (int levelDiff = 1; levelDiff <= MAX_LEVEL_DIFF; ++levelDiff)
	{
		lua_pushinteger(luaState, levelDiff);
		lua_gettable(luaState, -2);
		switch (lua_type(luaState, -1))
		{
		case LUA_TNIL:
			break;
		case LUA_TNUMBER:
			{
				int value = lua_tointeger(luaState, -1);
				for (int i = levelDiff; i <= MAX_LEVEL_DIFF; ++i)
					out_Tbl[GetTblIdx(i)] = value;
			}
			break;
		default:
			result = false;
			break;
		}
		lua_pop(luaState, 1);
	}

	lua_pop(luaState, 1);
	return result;
}
