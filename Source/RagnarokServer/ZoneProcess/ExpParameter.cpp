// LTCG folds g_expParameter, the one object (ZoneProcess2nd.cpp's in the base build), in for `this`, and Homun.scp
// in for InitExpTable_Homun's file name. The tables are read once at startup (Init) from the script database
// (script.dsn) and Homun.scp, a Lua file.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include <stdio.h>
#include "Path.h"
#include "DSNFiles.h"
#include "../../common/luautility/nlua.h"
#include "MonParameterMgr.h"
#include "NCriticalErrorLog.h"

#define SQL_C_PARAMVALUE SQL_C_SBIGINT

extern char g_GlobaldbPWD[];
extern CPathData g_pathData;


// OFFSET: 0x004426FF
// FUNCTION: fn_02183
CExpParameter::CExpParameter()
	: m_maxLevel(0), m_maxHomunLevel(0)
{
}

// OFFSET: 0x004428AE
// FUNCTION: fn_02187
CExpParameter::~CExpParameter()
{
}

// OFFSET: 0x00444D53
// FUNCTION: fn_02216
void CExpParameter::Init()
{
	this->GetExpParameter();
	this->GetNoviceExpParameter();
	this->GetSecondExpParameter();
	this->GetFirstJobExpParameter();
	this->GetGuildExpParameter();
	this->GetExpParameter2();
	this->GetNoviceExpParameter2();
	this->GetFirstJobExpParameter2();
	this->GetSecondJobExpParameter2();
	this->Get_Ninja_Gunner_JobExpParameter();
	this->InitExpTable_Homun("Homun.scp");
	this->GetExpParameter3();
	this->GetThirdJobExpParameter();
	std::pair<bool, std::string> ret = this->LoadJobExp();
	if (!ret.first)
	{
		MessageBoxA(NULL, ret.second.c_str(), "FALIED", MB_OK);
		exit(0);
	}
	std::pair<bool, std::string> tribeRet = this->GetTribeExp();
	if (!tribeRet.first)
	{
		MessageBoxA(NULL, tribeRet.second.c_str(), "GetTribeExp() FALIED", MB_OK);  // 0x444dee
		exit(0);
}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 124, "         MAX HOMUN Level: %d        ",
		this->GetMaxHomunLevel(JT_RUNE_KNIGHT));
}
#include "ExpParameterAsb7.inl"
#include "ExpParameterAsb6.inl"


// OFFSET: 0x004435AF
// FUNCTION: fn_02200
int CExpParameter::GetGuildNextExp(short level)
{
	if (level >= 99)
		return 99999999;

	std::map<short, int>::const_iterator iter = m_guildexpValue.find(level + 1);
	if (iter != m_guildexpValue.end())
		return iter->second;
	return 0;
}




// OFFSET: 0x00444E52
// FUNCTION: fn_02217
void CExpParameter::InitExpTable_Homun(char* fileName)
{
	if (NULL == fileName)
		return;

	char buf[256];
	lua_State* L = luaL_newstate();
	if (luaL_loadfile(L, g_pathData.SetFileName(fileName)) || lua_pcall(L, 0, 0, 0))
	{
		sprintf_s(buf, sizeof(buf), "cannot run cofig file: %s", lua_tostring(L, -1));
		MessageBoxA(NULL, buf, "void CExpParameter :: InitExpTable_Homun", MB_OK);
		lua_close(L);
		return;
	}
	lua_getfield(L, LUA_GLOBALSINDEX, "MaxLevel");
	if (!lua_isnumber(L, -1))
	{
		sprintf_s(buf, sizeof(buf), "'MaxLevel' should be a number\n");
		MessageBoxA(NULL, buf, "void CExpParameter :: InitExpTable_Homun", MB_OK);
		lua_close(L);
		return;
	}
	const int maxLevel = (int)lua_tonumber(L, -1);

	lua_getfield(L, LUA_GLOBALSINDEX, "ExpTable");
	if (!lua_istable(L, -1))
	{
		sprintf_s(buf, sizeof(buf), "'ExpTable' should be a table\n");
		MessageBoxA(NULL, buf, "void CExpParameter :: InitExpTable_Homun", MB_OK);
		lua_close(L);
		return;
	}

	for (int level = 1; level <= maxLevel; ++level)
	{
		lua_pushnumber(L, level);
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
		{
			sprintf_s(buf, sizeof(buf), "ExpTable[%d] invalid\n", level);
			MessageBoxA(NULL, buf, "void CExpParameter :: InitExpTable_Homun", MB_OK);
			lua_close(L);
			return;
		}
		int exp = (int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		m_expVal_Homun[level] = exp;
	}
	m_maxHomunLevel = maxLevel;  // the state isn't closed after a good load (0x444fd0)
}

// OFFSET: 0x00443DD7
// FUNCTION: fn_02207
int CExpParameter::GetNextExp_Homun(short in_Level, int in_OwnerJob)
{
	const int maxLevel = this->GetMaxHomunLevel(in_OwnerJob);
	if (in_Level >= maxLevel)
		return 99999999;

	std::map<short, int>::iterator it = m_expVal_Homun.find(in_Level);
	if (it != m_expVal_Homun.end())
		return it->second;
	return 0;
}

