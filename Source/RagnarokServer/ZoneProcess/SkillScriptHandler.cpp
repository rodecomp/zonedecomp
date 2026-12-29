// CSkillScriptHandler (base build: SkillScriptHandler.obj): the skill script's handler. Every function stores what the
// script gave in the skill's m_infoMap, keyed by token type; a second one of the same type is an error.
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <new>
#include <map>
#include "SkillScriptHandler.h"
#include "STRUCT_SK_INTVALUE.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "NCriticalErrorLog.h"
#include <algorithm>
#include <string>
#include <vector>
#include "ITPMgr.h"
#include "ZoneEnums.h"
#include "ThreadText.h"
#include "NLuaMonsterAIMgr.h"

#define LUA_RESULT(L, in_bOK, in_Msg) \
	{ \
		lua_pushboolean(L, in_bOK); \
		lua_pushstring(L, in_Msg); \
		return 2; \
	}

namespace
{
enum { SKILL_TABLE_SIZE = 10 };

// OFFSET: 0x0071D339
// FUNCTION: fn_20001
int LuaGlueFunc_GetSKID(lua_State* L)
{
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "LuaGlueFunc_GetSKID::argment 1st must be string", "LuaGlueFunc_GetSKID", MB_OK);
		lua_pushnumber(L, 0);
		return 1;
	}
	const std::string name = lua_tostring(L, -1);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	if (g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID) == NULL)
	{
		MessageBoxA(NULL, ThreadText("Odd Skill Name %s. Please Check GetSKID Func in SkillSpecial.lua file", name.c_str()), "LuaGlueFunc_GetSKID", MB_OK);
		lua_pushnumber(L, 0);
		return 1;
	}
	lua_pushnumber(L, SKID);
	return 1;
}

// OFFSET: 0x0071D263
// FUNCTION: fn_20000
int LuaGlueFunc_GetITID(lua_State* L)
{
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "LuaGlueFunc_GetITID::argment 1st must be string", "LuaGlueFunc_GetITID", MB_OK);
		lua_pushnumber(L, 0);
		return 1;
	}
	const std::string name = lua_tostring(L, -1);
	const __int64 ITID = (int)g_itpMgr.GetITID(name.c_str());
	if (0 == ITID)
	{
		MessageBoxA(NULL, ThreadText("Odd Item Name %s. Please Check GetITID Func in SkillSpecial.lua file", name.c_str()), "LuaGlueFunc_GetITID", MB_OK);
		lua_pushnumber(L, 0);
		return 1;
	}
	lua_pushnumber(L, ITID);
	return 1;
}

// OFFSET: 0x0071E5CF
// FUNCTION: fn_20013
int LuaGlueFunc_SetSkillMaxLevel(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillMaxLevel::argment 1st must be string");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "SetSkillMaxLevel::argment 2nd must be number");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	CSkillTypeInfo2* skill2 = dynamic_cast<CSkillTypeInfo2*>(skill);
	if (skill2 == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, cannot set max_level ( Object Type Is SkillTypeInfo )", name.c_str()));
	const int level = (int)lua_tointeger(L, -1);
	skill2->SetMaxLevel(level > SKILL_TABLE_SIZE ? SKILL_TABLE_SIZE : level);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071E013
// FUNCTION: fn_20008
int LuaGlueFunc_SetSkillIsEventSkill(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillIsEventType::argment 1st must be string");
	if (!lua_isboolean(L, -1))
		LUA_RESULT(L, false, "SetSkillIsEventType::argment 2nd must be boolean");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	skill->SetEventSkill(lua_toboolean(L, -1) ? true : false);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071E4D3
// FUNCTION: fn_20012
int LuaGlueFunc_SetSkillType(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillType::argment 1st must be string");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "SetSkillType::argment 2nd must be number");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	skill->SetType(lua_tointeger(L, -1));
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071E112
// FUNCTION: fn_20009
int LuaGlueFunc_SetSkillPattern(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillPattern::argment 1st must be string");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "SetSkillPattern::argment 2nd must be number");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	skill->SetPattern(lua_tointeger(L, -1));
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071D7B5
// FUNCTION: fn_20004
int LuaGlueFunc_SetSkillFlag(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillFlag::argment 1st must be string");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "SetSkillFlag::argment 2nd must be number");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	skill->AddFlag(lua_tointeger(L, -1));
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071E20A
// FUNCTION: fn_20010
int LuaGlueFunc_SetSkillProperty(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillProperty::argment 1st must be string");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "SetSkillProperty::argment 2nd must be number");
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	const int property = lua_tointeger(L, -1);
	skill->SetProperty(property);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071D419
// FUNCTION: fn_20002
int LuaGlueFunc_SetSkillCastFixedDelay(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillCastFixedDelay::argment 1st must be string");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillCastFixedDelay::argment 2nd must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, "SetSkillCastStatDelay::table must be smaller than max skill level(10)");
	std::vector<int> delays;
	delays.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const int delay = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (delay < 0)
			LUA_RESULT(L, false, "SkillCastFixedDelay must be bigger than 0");
		delays.push_back(delay);
	}
	lua_pop(L, 2);
	const std::string name = lua_tostring(L, -1);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	int level = 1;
	for (std::vector<int>::const_iterator iter = delays.begin(); iter != delays.end(); ++iter)
		skill->SetCastFixedDelay((short)level++, *iter);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071D5E7
// FUNCTION: fn_20003
int LuaGlueFunc_SetSkillCastStatDelay(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillCastStatDelay::argment 1st must be string");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillCastStatDelay::argment 2nd must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, "SetSkillCastStatDelay::table must be smaller than max skill level(10)");
	std::vector<int> delays;
	delays.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const int delay = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (delay < 0)
			LUA_RESULT(L, false, "SkillCastStatDelay must be bigger than 0");
		delays.push_back(delay);
	}
	lua_pop(L, 2);
	const std::string name = lua_tostring(L, -1);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	int level = 1;
	for (std::vector<int>::const_iterator iter = delays.begin(); iter != delays.end(); ++iter)
		skill->SetCastStatDelay((short)level++, *iter);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071E306
// FUNCTION: fn_20011
int LuaGlueFunc_SetSkillSinglePostDelay(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillSinglePostDelay::argment 1st must be string");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillSinglePostDelay::argment 2nd must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, "SetSkillCastStatDelay::table must be smaller than max skill level(10)");
	std::vector<int> delays;
	delays.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const int delay = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (delay < 0)
			LUA_RESULT(L, false, "SkillSinglePostDelay must be bigger than 0");
		delays.push_back(delay);
	}
	lua_pop(L, 2);
	const std::string name = lua_tostring(L, -1);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	int level = 1;
	for (std::vector<int>::const_iterator iter = delays.begin(); iter != delays.end(); ++iter)
		skill->SetSinglePostDelay((short)level++, *iter);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071DE45
// FUNCTION: fn_20007
int LuaGlueFunc_SetSkillGlobalPostDelay(lua_State* L)
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "SetSkillGlobalPostDelay::argment 1st must be string");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillGlobalPostDelay::argment 2nd must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, "SetSkillCastStatDelay::table must be smaller than max skill level(10)");
	std::vector<int> delays;
	delays.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const int delay = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (delay < 0)
			LUA_RESULT(L, false, "SkillGlobalPostDelay must be bigger than 0");
		delays.push_back(delay);
	}
	lua_pop(L, 2);
	const std::string name = lua_tostring(L, -1);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	int level = 1;
	for (std::vector<int>::const_iterator iter = delays.begin(); iter != delays.end(); ++iter)
		skill->SetGlobalPostDelay((short)level++, *iter);
	LUA_RESULT(L, true, "good");
}
}

#include "SkillSpecialLuaAsb7.inl"

// OFFSET: 0x00719EDB
// FUNCTION: fn_19929
CSkillScriptHandler::~CSkillScriptHandler() {}  // 0x719edb

// OFFSET: 0x00719A52
// FUNCTION: fn_19918
CSkillScriptHandler::CSkillScriptHandler()
	: m_skillTypeInfo(NULL), m_isError(false), m_eventCase(0)
{
	m_interpreter.RegisterHandler(this);
}

// OFFSET: 0x0071B728
// FUNCTION: fn_19965
bool CSkillScriptHandler::Run(CBinBuf* binBuf)
{
	m_interpreter.Scan(binBuf, 0);
	while (m_interpreter.Proc())
		;
	if (m_isError == true)
		return false;
	return true;
}

// OFFSET: 0x0071A4A1
// FUNCTION: fn_19949
void CSkillScriptHandler::EventLog(char* format, ...)
{
	char buf[1024];
	va_list args;
	va_start(args, format);
	vsprintf(buf, format, args);
	va_end(args);
	MessageBoxA(NULL, buf, "SkillSpecial.sc ERROR", MB_OK);
}

// OFFSET: 0x0071B389
// FUNCTION: fn_19963
bool CSkillScriptHandler::IsDuplicate(int key)
{
	std::map<unsigned long, STRUCT_SK*>::iterator it = m_skillTypeInfo->m_infoMap.find(key);
	if (it == m_skillTypeInfo->m_infoMap.end())
		return false;
	return true;
}

// OFFSET: 0x0071B3C8
// FUNCTION: fn_19964
bool CSkillScriptHandler::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	if (func == 0x2710)
	{
		// base: an invalid skill sets the error flag, as every other failure here
		if (FuncSetSkill(parm[0].GetNum()))
			return true;
		m_isError = true;
		return false;
	}
	if (m_skillTypeInfo == NULL)
	{
		EventLog("No Skill");
		m_isError = true;
		return false;
	}

	switch (func)
	{
	case 0xa5:
		return true;
	case 0x2711:
	case 0x2712:
		if (FuncOnEvent(func))
			return true;
		break;
	case 0:
		m_eventCase = 0;
		return true;
	case 0x2713:
		m_skillTypeInfo->SetType(parm[0].GetNum());
		return true;
	case 0x2714:
	{
		const int level = parm[0].GetNum();
		m_skillTypeInfo->SetMaxLevel(level > 10 ? 10 : level);
		return true;
	}
	case 0x2715:
	{
		TokenData& token = parm[0];
		m_skillTypeInfo->SetPattern(token.GetNum());
		return true;
	}
	case 0x2716:
		if (FuncSkillSplash(parm))
			return true;
		break;
	case 0x2722:
		if (2 == m_skillTypeInfo->GetVersion())
		{
			for (int i = 1; i <= 10; i++)
			{
				if (i <= parm.size())
					parm[i - 1].num *= 1000;
			}
			if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastFixedDelay))
				return true;
			break;
		}
		// the base build falls through
	case 0x2723:
		if (m_skillTypeInfo != NULL && 2 == m_skillTypeInfo->GetVersion())
		{
			for (int i = 1; i <= 10; i++)
			{
				if (i <= parm.size())
					parm[i - 1].num *= 1000;
			}
			if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetGlobalPostDelay))
				return true;
			break;
		}
		// falls through here too
	case 0x2717:
	case 0x2718:
	case 0x2719:
	case 0x271a:
	case 0x271c:
	case 0x2721:
	case 0x272c:
	case 0x272d:
	case 0x272e:
	case 0x272f:
	case 0x2731:  // the AP a skill takes: 0x71b5ba's table
		if (FuncSkillCommonIntValue(func, parm))
			return true;
		break;
	case 0x2730:
		if (FuncSkillStringValue(parm))
			return true;
		break;
	case 0x271b:
		for (int i = 0; i < parm.size(); i++)
		{
			int num = parm[i].GetNum();
			m_skillTypeInfo->AddFlag(num);
		}
		return true;
	case 0x271d:
		m_skillTypeInfo->SetProperty(parm[0].GetNum());
		return true;
	case 0x2727:
		m_skillTypeInfo->SetEventSkill(1);
		return true;
	case 0x2728:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastFixedDelay))
			return true;
		break;  // 0x71b60b
	case 0x2729:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastStatDelay))
			return true;
		break;  // 0x71b60b
	case 0x272a:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetGlobalPostDelay))
			return true;
		break;  // 0x71b60b
	case 0x272b:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetSinglePostDelay))
			return true;
		break;  // 0x71b60b
	case 0x271e:
		if (FuncSkillHandicap(parm))
			return true;
		break;
	case 0x271f:
		if (FuncSkillKnockBack(parm))
			return true;
		break;
	case 0x2720:
		if (FuncSkillNoDamage())
			return true;
		break;
	case 0x2724:
		if (FuncSkillResetHandicap(parm))
			return true;
		break;
	case 0x2725:
		if (FuncSkillEventIntValue(func, parm, "SkillDrainHP"))
			return true;
		break;
	case 0x2726:
		if (FuncSkillEventIntValue(func, parm, "SkillDrainSP"))
			return true;
		break;
	}
	m_isError = true;
	return false;
}

// OFFSET: 0x0071A625
// FUNCTION: fn_19951
bool CSkillScriptHandler::FuncSetSkill(int skillID)
{
	m_skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skillID);
	if (m_skillTypeInfo != NULL && 2 == m_skillTypeInfo->GetVersion())
		return true;
	m_skillTypeInfo = NULL;
	EventLog("FUNC_SETSKILL, Invalid Skill ID [%d]", skillID);
	return false;
}

// OFFSET: 0x0071B018
// FUNCTION: fn_19958
bool CSkillScriptHandler::FuncSkillSetInfo(ParmQ& parm, SetDelayFunc setter)
{
	int value = 0;
	for (int level = 1; level <= 10; level++)
	{
		if ((unsigned int)level <= parm.size())
			value = parm[level - 1].GetNum();
		(m_skillTypeInfo->*setter)(level, value);
	}
	return true;
}

#include "SkillScriptHandlerAsb7.inl"
