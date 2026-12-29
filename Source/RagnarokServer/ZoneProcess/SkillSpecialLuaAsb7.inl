// The skill script's second half (ASB7, 0x71c90d-0x71e70a; the names of the C++ functions are ours, those Lua sees are the
// exe's): SkillSpecial.lua, run after SkillSpecial.sc, sets a skill's level, type, pattern, flags, property, delays and data
// table. The zone first writes the constants it knows into SkillSpecial_Defination.lua, which the script reads.
// Included by SkillScriptHandler.cpp.
#include <algorithm>
#include <string>
#include <vector>
#include "ITPMgr.h"
#include "ZoneEnums.h"
#include "../shared/ThreadText.h"
#include "../../common/luautility/NLuaState.h"

extern CITPMgr g_itpMgr;

// name ours: every function gives back whether it went well and a text
#define LUA_RESULT(L, in_bOK, in_Msg) \
	{ \
		lua_pushboolean(L, in_bOK); \
		lua_pushstring(L, in_Msg); \
		return 2; \
	}

namespace
{
enum { SKILL_TABLE_SIZE = 10 };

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
	skill->SetProperty(lua_tointeger(L, -1));
	LUA_RESULT(L, true, "good");
}

// The four tables of delays: no delay may be negative, and the levels the table does not name keep what they had. All four
// name SetSkillCastStatDelay when the table is too long, as in the exe.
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
	lua_pop(L, 2);  // the nil and the table: the name is on top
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
	lua_pop(L, 2);  // the nil and the table: the name is on top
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
	lua_pop(L, 2);  // the nil and the table: the name is on top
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
	lua_pop(L, 2);  // the nil and the table: the name is on top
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

// The data tables: a skill's name, the token type (FUNC_SKILLDATA1 ...) and the values of the levels. A table the skill
// already has is replaced.
// OFFSET: 0x0071D8B1
// FUNCTION: fn_20005
int CSkillScriptHandler::LuaGlueFunc_SetSkillFuncIntData(lua_State* L)
{
	if (!lua_isstring(L, -3))
		LUA_RESULT(L, false, "SetSkillFuncData::argment 1st must be string");
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "SetSkillFuncData::argment 2nd must be number");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillFuncData::argment 3th must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, ThreadText("SetSkillFuncData::table must be smaller than max skill level(%d)", SKILL_TABLE_SIZE));
	std::vector<int> list;
	list.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const int value = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		list.push_back(value);
	}
	lua_pop(L, 2);  // the nil and the table: the token type is on top
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	CSkillTypeInfo2* skill2 = dynamic_cast<CSkillTypeInfo2*>(skill);
	if (skill2 == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, cannot set skill_StructerData ( Object Type Is SkillTypeInfo )", name.c_str()));
	STRUCT_SK_INTVALUE info("unknown");
	short index = 0;
	std::for_each(list.begin(), list.end(), [&index, &info](const int in_Value) { info.value.SetValue(index++, in_Value); });
	const int level = lua_tointeger(L, -1);
	skill2->SetInfo(level, info);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0071DB63
// FUNCTION: fn_20006
int CSkillScriptHandler::LuaGlueFunc_SetSkillFuncStringData(lua_State* L)
{
	if (!lua_isstring(L, -3))
		LUA_RESULT(L, false, "SetSkillFuncStringData::argment 1st must be string");
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "SetSkillFuncStringData::argment 2nd must be number");
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "SetSkillFuncStringData::argment 3th must be table");
	if ((int)lua_objlen(L, -1) > SKILL_TABLE_SIZE)
		LUA_RESULT(L, false, ThreadText("SetSkillFuncStringData::table must be smaller than max skill level(%d)", SKILL_TABLE_SIZE));
	std::vector<std::string> list;
	list.reserve(SKILL_TABLE_SIZE);
	for (int i = 1; ; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_isnil(L, -1))
			break;
		const std::string value = lua_tostring(L, -1);
		lua_pop(L, 1);
		list.push_back(value);
	}
	lua_pop(L, 2);  // the nil and the table: the token type is on top
	const std::string name = lua_tostring(L, -2);
	const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
	CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (skill == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, SKID : %d, does not exist ", name.c_str(), SKID));
	CSkillTypeInfo2* skill2 = dynamic_cast<CSkillTypeInfo2*>(skill);
	if (skill2 == NULL)
		LUA_RESULT(L, false, ThreadText("SkillName : %s, cannot set skill_StructerData ( Object Type Is SkillTypeInfo )", name.c_str()));
	STRUCT_SK_STRINGVALUE info("unknown");
	short index = 0;
	std::for_each(list.begin(), list.end(), [&index, &info](const std::string in_Value) { info.value.SetValue(index++, in_Value); });
	const int level = lua_tointeger(L, -1);
	skill2->SetInfo(level, info);
	LUA_RESULT(L, true, "good");
}

// 0x71cbe0: SkillSpecial_Defination.lua, the constants for the script; the text is the exe's
// OFFSET: 0x0071CBE0
// FUNCTION: fn_19998
bool CSkillScriptHandler::WriteLuaDefinition()
{
	FILE* fp = NULL;
	const errno_t error = fopen_s(&fp, "SkillSpecial_Defination.lua", "wt");
	if (fp == NULL || error != 0)
		return false;
	fprintf_s(fp, "--\260\242 \305\327\300\314\272\355 \276\310\300\307 \272\257\274\366 \300\314\270\247\300\272 \274\255\271\366\277\241 \300\326\264\302 \272\257\274\366\270\355\260\372 \265\277\300\317\307\325\264\317\264\331.\n");
	fprintf_s(fp, "SKILLTYPE = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_PASSIVE", 0));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOCHARACTER", 1));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOGROUND", 2));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOME", 4));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOITEM", 8));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOALL", 16));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLTYPE_TOSKILL", 32));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "SKILLSPASH_RANGE = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "LINE", 1));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SQUARE", 2));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "SKILLPATTERN = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLPATT_NONE", 0));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLPATT_DIRECTATTACK", 1));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLPATT_ATTACKSPELL", 2));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKILLPATT_TRAP", 3));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "SKILLFLAG = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_NODISPEL", 1));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_QUESTSKILL", 2));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_NOREDUCT", 4));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_CASTING_DISTANCE", 8));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_UNABLE_TOBOSS", 16));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_APPLY_PLUSRNG", 32));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_IGNORE_SAFETYWALL", 64));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_PLUS_TRAP_RANGE_RA_RESEARCHTRAP", 128));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_DISTINCT_DAMAGE_FORMULA", 256));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_CANCELCASTING_WHEN_EQUIP_CHANGED", 1024));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_EF_WARNING_PLANE", 2048));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "SKFLAG_DISABLE_FIXEDCASTING_REDUCTION", 4096));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "SKILLPROP = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_NOTHING", 0));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_WATER", 1));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_GROUND", 2));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_FIRE", 3));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_WIND", 4));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_POISON", 5));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_SAINT", 6));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_DARKNESS", 7));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_TELEKINESIS", 8));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "PROPERTY_UNDEAD", 9));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "SKILLDATA_KEY = {\n");
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLHITPERCENT", 0x2717));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLATKPERCENT", 0x2718));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA1", 0x2719));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA2", 0x271a));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLRANGE", 0x271c));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLSP", 0x2721));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA3", 0x272c));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA4", 0x272d));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA5", 0x272e));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATA6", 0x272f));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLDATASTRING", 0x2730));
	fprintf_s(fp, ThreadText("\t%s = %d,\n", "FUNC_SKILLAMOUNT_AP", 0x2731));
	fprintf_s(fp, "};\n\n");
	fprintf_s(fp, "local function MakeReadOnlyTable( TableName )\n");
	fprintf_s(fp, "\treturn setmetatable( {}, \n");
	fprintf_s(fp, "\t{\n");
	fprintf_s(fp, "\t\t__index = TableName,\n");
	fprintf_s(fp, "\t\t__newindex = function( TableName, key, value ) error(\"cannot modify table\") end \n");
	fprintf_s(fp, "\t} );\n");
	fprintf_s(fp, "end\n\n");
	fprintf_s(fp, "--\273\363\274\366\260\252\265\351\300\273 \260\241\301\370 \260\242 \305\327\300\314\272\355\265\351\300\273 \265\356\267\317\307\325\264\317\264\331.\n");
	fprintf_s(fp, "SKILLTYPE = MakeReadOnlyTable( SKILLTYPE );\n");
	fprintf_s(fp, "SKILLSPASH_RANGE = MakeReadOnlyTable( SKILLSPASH_RANGE );\n");
	fprintf_s(fp, "SKILLPATTERN = MakeReadOnlyTable( SKILLPATTERN );\n");
	fprintf_s(fp, "SKILLFLAG = MakeReadOnlyTable( SKILLFLAG );\n");
	fprintf_s(fp, "SKILLPROP = MakeReadOnlyTable( SKILLPROP );\n");
	fprintf_s(fp, "SKILLDATA_KEY = MakeReadOnlyTable( SKILLDATA_KEY );\n");
	if (fp != NULL)
		fclose(fp);
	return true;
}

// 0x71c90d: SkillSpecial.lua's main gives back whether all went well and a text
// OFFSET: 0x0071C90D
// FUNCTION: fn_19997
bool CSkillScriptHandler::RunLua()
{
	if (WriteLuaDefinition() != true)
		return false;
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "GlueFunc_GetSKID", LuaGlueFunc_GetSKID);
	lua_register(L, "GlueFunc_GetITID", LuaGlueFunc_GetITID);
	lua_register(L, "GlueFunc_SetSkillMaxLevel", LuaGlueFunc_SetSkillMaxLevel);
	lua_register(L, "GlueFunc_SetSkillIsEventSkill", LuaGlueFunc_SetSkillIsEventSkill);
	lua_register(L, "GlueFunc_SetSkillType", LuaGlueFunc_SetSkillType);
	lua_register(L, "GlueFunc_SetSkillPattern", LuaGlueFunc_SetSkillPattern);
	lua_register(L, "GlueFunc_SetSkillFlag", LuaGlueFunc_SetSkillFlag);
	lua_register(L, "GlueFunc_SetSkillProperty", LuaGlueFunc_SetSkillProperty);
	lua_register(L, "GlueFunc_SetSkillCastFixedDelay", LuaGlueFunc_SetSkillCastFixedDelay);
	lua_register(L, "GlueFunc_SetSkillCastStatDelay", LuaGlueFunc_SetSkillCastStatDelay);
	lua_register(L, "GlueFunc_SetSkillSinglePostDelay", LuaGlueFunc_SetSkillSinglePostDelay);
	lua_register(L, "GlueFunc_SetSkillGlobalPostDelay", LuaGlueFunc_SetSkillGlobalPostDelay);
	lua_register(L, "GlueFunc_SetSkillFuncIntData", LuaGlueFunc_SetSkillFuncIntData);
	lua_register(L, "GlueFunc_SetSkillFuncStringData", LuaGlueFunc_SetSkillFuncStringData);
	if (luaL_loadfile(L, "SkillSpecial.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, SkillSpecial.lua", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "Failed lua_pcall( LuaState, 0, 0, 0 )", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "Failed lua_pcall - main function, Check If SkillSpecial.lua has a function as main", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "SkillSpecial.lua::Failed LoadLuaFile -> second return value is not string...", "luaL_loadfile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = lua_tostring(L, -1);
		MessageBoxA(NULL, ThreadText("SkillSpecial.lua::function return false! err msg : %s", msg.c_str()), NULL, MB_OK);
		return false;
	}
	return true;
}
