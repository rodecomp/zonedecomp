// CSKCastingApplyObjMgr: SKCastingApplyObj.lua is a script run once at startup; its table ApplyObjTbl lists, per
// entry number, the skill names an item applies to. The reserved numbers (any skill, Radius, Death Bound) are made in
// code before. The anonymous classes are the appliers; CAnytingApply's operator() is ICF-folded in the base build.
#include "AegisBuilds.h"
#include "CSKCastingApplyObjMgr.h"
#include "SkillTypeInfoMgr.h"
#include "PCSkill.h"
#include "SkillID.h"
#include <algorithm>
#include <new>
#include <vector>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

using SKcastingTMvarStuff::CApply;

CSKCastingApplyObjMgr* CSKCastingApplyObjMgr::m_cpSelf = NULL;

namespace
{
class CAnytingApply : public CApply
{
public:
	virtual bool operator()(const int in_SKID) const { return true; }
};

class CSpecializeApply : public CApply
{
public:
	// OFFSET: 0x0053412B
	// FUNCTION: fn_06511
	virtual bool operator()(const int in_SKID) const
	{
		return std::find(m_Skills.begin(), m_Skills.end(), in_SKID) != m_Skills.end();
	}
	CSpecializeApply(const std::vector<int>& in_Skills) : m_Skills(in_Skills) {}
	virtual __forceinline ~CSpecializeApply() {}
private:
	std::vector<int> m_Skills;
};

class CWL_RADIUSApply : public CApply
{
public:
	// OFFSET: 0x0053414F
	// FUNCTION: fn_06512
	virtual bool operator()(const int in_SKID) const { return g_skillTypeInfoMgr.IsWarlockSkill(in_SKID); }
};

class CRK_DEATHBOUNDApply : public CApply
{
public:
	// OFFSET: 0x0053411D
	// FUNCTION: fn_06510
	virtual bool operator()(const int in_SKID) const { return in_SKID == SKID_AL_TELEPORT; }
};

// OFFSET: 0x005343C7
// FUNCTION: fn_06521
int GetLuaTableMaxn(NLuaState& in_Lua, std::string in_TableName)
{
	lua_gettop(in_Lua);  // 0x5343de, answer not used
	lua_getglobal(in_Lua, "table");
	if (lua_type(in_Lua, -1) != LUA_TTABLE)
	{
		MessageBoxA(NULL, "can't found table", "CSKCastingApplyObjMgr", MB_OK);
		lua_pop(in_Lua, 1);
		return -1;
	}
	lua_pushstring(in_Lua, "maxn");
	lua_gettable(in_Lua, -2);
	lua_getglobal(in_Lua, in_TableName.c_str());
	if (lua_pcall(in_Lua, 1, 1, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(in_Lua, -1), "CSKCastingApplyObjMgr", MB_OK);
		lua_pop(in_Lua, 2);
		return -1;
	}
	int maxn = lua_tointeger(in_Lua, -1);
	lua_pop(in_Lua, 2);
	return maxn;
}
}

// OFFSET: 0x00533FCB
// FUNCTION: fn_06505
CSKCastingApplyObjMgr::CSKCastingApplyObjMgr()
{
	m_cpAnytingApply = new (std::nothrow) CAnytingApply();
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x005340D1
// FUNCTION: fn_06509
CSKCastingApplyObjMgr::~CSKCastingApplyObjMgr()
{
}

// OFFSET: 0x0053430E
// FUNCTION: fn_06518
bool CSKCastingApplyObjMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CSKCastingApplyObjMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00534378
// FUNCTION: fn_06519
void CSKCastingApplyObjMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00534390
// FUNCTION: fn_06520
__declspec(noinline) const CApply* CSKCastingApplyObjMgr::GetApplyer(unsigned int in_Type) const
{
	std::map<unsigned int, CApply*>::const_iterator iter = m_mapApplyer.find(in_Type);
	if (iter == m_mapApplyer.end())
		return m_cpAnytingApply;
	return iter->second;
}

// OFFSET: 0x00534258
// FUNCTION: fn_06517
bool CSKCastingApplyObjMgr::Create()
{
	std::tr1::tuple<bool, std::string> loaded = LoadFile(std::string("SKCastingApplyObj.lua"));
	if (!std::tr1::get<0>(loaded))
	{
		MessageBoxA(NULL, std::tr1::get<1>(loaded).c_str(), "CSKCastingApplyObjMgr", MB_OK);
		return false;
	}

	std::pair<bool, std::string> reserved = InsertReservedApplyer();
	if (!reserved.first)
	{
		MessageBoxA(NULL, reserved.second.c_str(), "CSKCastingApplyObjMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0053465E
// FUNCTION: fn_06523
std::tr1::tuple<bool, std::string> CSKCastingApplyObjMgr::LoadFile(std::string in_FileName)
{
	NLuaState lua;
	if (!lua.isOK())
		return std::tr1::tuple<bool, std::string>(false, "lua state init error");

	luaL_openlibs(lua);
	if (luaL_loadfile(lua, in_FileName.c_str()) != 0)
		return std::tr1::tuple<bool, std::string>(false, lua_tostring(lua, -1));
	if (lua_pcall(lua, 0, 0, 0) != 0)
		return std::tr1::tuple<bool, std::string>(false, lua_tostring(lua, -1));

	const int maxn = GetLuaTableMaxn(lua, std::string("ApplyObjTbl"));
	if (maxn <= 0)
		return std::tr1::tuple<bool, std::string>(true, "");

	lua_getglobal(lua, "ApplyObjTbl");
	if (lua_type(lua, -1) != LUA_TTABLE)
		return std::tr1::tuple<bool, std::string>(false, "not found table ApplyObjTbl");

	for (int index = 1; index <= maxn; ++index)
	{
		lua_pushinteger(lua, index);
		lua_gettable(lua, -2);
		if (lua_type(lua, -1) == LUA_TNIL)
		{
			lua_pop(lua, 1);
			continue;
		}
		if (lua_type(lua, -1) != LUA_TTABLE)
			return std::tr1::tuple<bool, std::string>(false, "not found table ApplyObjTbl");
		if (index <= 999)
			return std::tr1::tuple<bool, std::string>(false, "resrved apply number");

		std::vector<int> skills;
		for (int element = 1; ; ++element)
		{
			lua_pushinteger(lua, element);
			lua_gettable(lua, -2);
			if (lua_type(lua, -1) == LUA_TNIL)
				break;

			if (lua_type(lua, -1) != LUA_TSTRING)
				return std::tr1::tuple<bool, std::string>(false, "need string value");

			{
				std::string name = lua_tostring(lua, -1);
				const int SKID = g_skillTypeInfoMgr.GetSKID(name.c_str());
				if (SKID == 0)
					return std::tr1::tuple<bool, std::string>(false, name + std::string(" is unknown skill name"));
				skills.push_back(SKID);
				lua_pop(lua, 1);
			}
		}
		lua_pop(lua, 1);
		lua_pop(lua, 1);

		CApply* apply = new (std::nothrow) CSpecializeApply(skills);
		if (!m_mapApplyer.insert(std::make_pair(index, apply)).second)
			return std::tr1::tuple<bool, std::string>(false, "container insert error");
	}
	lua_pop(lua, 1);
	return std::tr1::tuple<bool, std::string>(true, "success");
}

// OFFSET: 0x005344BB
// FUNCTION: fn_06522
std::pair<bool, std::string> CSKCastingApplyObjMgr::InsertReservedApplyer()
{
	if (!m_mapApplyer.insert(std::make_pair(APPLYER_ANYTING, new (std::nothrow) CAnytingApply())).second)
		return std::pair<bool, std::string>(false, "applyer[APPLYER_ANYTING] insert error");
	if (!m_mapApplyer.insert(std::make_pair(APPLYER_WL_RADIUS, new (std::nothrow) CWL_RADIUSApply())).second)
		return std::pair<bool, std::string>(false, "applyer[APPLYER_ANYTING] insert error");
	if (!m_mapApplyer.insert(std::make_pair(APPLYER_RK_DEATHBOUND, new (std::nothrow) CRK_DEATHBOUNDApply())).second)
		return std::pair<bool, std::string>(false, "applyer[APPLYER_ANYTING] insert error");
	return std::pair<bool, std::string>(true, "");
}
