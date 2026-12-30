#include "stdafx.h"
#include "NLuaMonsterAIMgr.h"
#include "NCriticalErrorLog.h"
#include "CharacterMgr.h"
#include "NpcMob.h"
#include "NPCUpdater.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>
#include <string.h>
#include <vector>
#include "../../common/luautility/NLuaThread.h"

// the glue functions (NLuaMonsterAIGlueFunc.obj, no source yet): what the apps' scripts call
extern "C"
{
int LuaGlueFunc_Skill(lua_State* L);
int LuaGlueFunc_IsRechargeTime(lua_State* L);
int LuaGlueFunc_Attack(lua_State* L);
int LuaGlueFunc_Trace(lua_State* L);
int LuaGlueFunc_SummaryUpdate(lua_State* L);
int LuaGlueFunc_GetAttackRange(lua_State* L);
int LuaGlueFunc_Move(lua_State* L);
int LuaGlueFunc_GetCurPos(lua_State* L);
int LuaGlueFunc_Revival(lua_State* L);
int LuaGlueFunc_GetAsyncMsg(lua_State* L);
int LuaGlueFunc_GetNeighborNum(lua_State* L);
int LuaGlueFunc_timeGetTime(lua_State* L);
int LuaGlueFunc_PutMob(lua_State* L);
int LuaGlueFunc_DebugMsg(lua_State* L);
int LuaGlueFunc_GetObjects(lua_State* L);
int LuaGlueFunc_GetV(lua_State* L);
int LuaGlueFunc_Chat(lua_State* L);
int LuaGlueFunc_Emotion(lua_State* L);
int LuaGlueFunc_Teleport(lua_State* L);
int LuaGlueFunc_IsTarget(lua_State* L);
int LuaGlueFunc_GetOwnerAID(lua_State* L);
int LuaGlueFunc_IsServiceMap(lua_State* L);
}

extern "C" int AppIDCnt = 1;

NLuaMonsterAIMgr* NLuaMonsterAIMgr::m_cpSelf = NULL;

const NLuaMonsterAIMgr::tagLuaGlueFunc NLuaMonsterAIMgr::m_LuaGlueFuncTable[] = {
	{ LuaGlueFunc_Skill, "Skill" },
	{ LuaGlueFunc_IsRechargeTime, "IsRechargeTime" },
	{ LuaGlueFunc_Attack, "Attack" },
	{ LuaGlueFunc_Trace, "Trace" },
	{ LuaGlueFunc_SummaryUpdate, "SummaryUpdate" },
	{ LuaGlueFunc_GetAttackRange, "GetAttackRange" },
	{ LuaGlueFunc_Move, "move" },
	{ LuaGlueFunc_GetCurPos, "getcurpos" },
	{ LuaGlueFunc_Revival, "revival" },
	{ LuaGlueFunc_GetAsyncMsg, "GetAsyncMsg" },
	{ LuaGlueFunc_GetNeighborNum, "GetNeighborNum" },
	{ LuaGlueFunc_timeGetTime, "timeGetTime" },
	{ LuaGlueFunc_PutMob, "putmob" },
	{ LuaGlueFunc_DebugMsg, "DebugMsg" },
	{ LuaGlueFunc_GetObjects, "GetObjects" },
	{ LuaGlueFunc_GetV, "GetV" },
	{ LuaGlueFunc_Chat, "Chat" },
	{ LuaGlueFunc_Emotion, "Emotion" },
	{ LuaGlueFunc_Teleport, "Teleport" },
	{ LuaGlueFunc_IsTarget, "IsTarget" },
	{ LuaGlueFunc_GetOwnerAID, "GetOwnerAID" },
	{ LuaGlueFunc_IsServiceMap, "IsServiceMap" },
	{ NULL, NULL },
};

// OFFSET: 0x0073DF20
// FUNCTION: fn_20958
NLuaMonsterAIMgr::NLuaMonsterAIMgr()
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0073DF6E
// FUNCTION: fn_20959
NLuaMonsterAIMgr::~NLuaMonsterAIMgr()
{
	Destroy();
}

// OFFSET: 0x0073E331
// FUNCTION: fn_20965
void NLuaMonsterAIMgr::Destroy()
{
	std::map<int, NLuaMonsterAI*>::iterator it;
	while ((it = m_AppMap.begin()) != m_AppMap.end())
		DestroyApp(it->second->GetID());
}

// OFFSET: 0x0073E3D5
// FUNCTION: fn_20968
NLuaMonsterAI* NLuaMonsterAIMgr::GetAppPtr(const int in_ID) const
{
	std::map<int, NLuaMonsterAI*>::const_iterator iter = m_AppMap.find(in_ID);
	if (iter == m_AppMap.end())
		return NULL;
	return iter->second;
}

// OFFSET: 0x0073E47A
// FUNCTION: fn_20972
std::pair<bool, std::string> NLuaMonsterAIMgr::Init()
{
	if (luaL_loadfile(m_LuaState, "monster ai initialze.lua") != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));
	if (lua_pcall(m_LuaState, 0, 0, 0) != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));

	const char* GVarProtectCmd = "setmetatable( _G,{ __newindex = function( t, k, v ) error( \"global variable access denny\", 2 ) end })";
	if (luaL_loadbuffer(m_LuaState, GVarProtectCmd, strlen(GVarProtectCmd), "GVarProtectCmd") != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));
	if (lua_pcall(m_LuaState, 0, 0, 0) != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));

	lua_getfield(m_LuaState, LUA_GLOBALSINDEX, "main");
	if (lua_type(m_LuaState, -1) != LUA_TFUNCTION)
		return std::make_pair(false, "can't find main func");

	int result = lua_resume(m_LuaState, 0);
	if (result != 0)
	{
		if (result != LUA_YIELD)
			return std::make_pair(false, lua_tostring(m_LuaState, -1));
		while ((result = lua_resume(m_LuaState, lua_gettop(m_LuaState))) != 0)
		{
			if (result != LUA_YIELD)
				return std::make_pair(false, lua_tostring(m_LuaState, -1));
		}
	}

	const char* RemoveMainCmd = "main=nil";
	if (luaL_loadbuffer(m_LuaState, RemoveMainCmd, strlen(RemoveMainCmd), "main func remove") != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));
	if (lua_pcall(m_LuaState, 0, 0, 0) != 0)
		return std::make_pair(false, lua_tostring(m_LuaState, -1));

	return std::make_pair(true, "");
}

// OFFSET: 0x0073E081
// FUNCTION: fn_20962
bool NLuaMonsterAIMgr::Create()
{
	if (!m_LuaState.isOK())
		return false;

	luaL_openlibs(m_LuaState);
	lua_createtable(m_LuaState, 0, 0);
	if (lua_type(m_LuaState, -1) != LUA_TTABLE)
		return false;

	for (int i = 0; m_LuaGlueFuncTable[i].m_pFunc != NULL; ++i)
	{
		lua_pushstring(m_LuaState, m_LuaGlueFuncTable[i].m_pName);
		lua_pushcclosure(m_LuaState, m_LuaGlueFuncTable[i].m_pFunc, 0);
		lua_settable(m_LuaState, -3);
	}
	lua_setfield(m_LuaState, LUA_GLOBALSINDEX, "app");

	const char* AppProtectCmd = "setmetatable( app,{ __newindex = function( t, k, v ) error( \"global variable access denny\", 2 ) end })";
	if (luaL_loadbuffer(m_LuaState, AppProtectCmd, strlen(AppProtectCmd), NULL) != 0)
	{
		MessageBoxA(NULL, lua_tostring(m_LuaState, -1), "SvrScriptAppMgr", MB_OK);
		return false;
	}
	if (lua_pcall(m_LuaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(m_LuaState, -1), "SvrScriptAppMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0073E2C7
// FUNCTION: fn_20964
bool NLuaMonsterAIMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) NLuaMonsterAIMgr();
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

// OFFSET: 0x0073E3BD
// FUNCTION: fn_20967
void NLuaMonsterAIMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0073E407
// FUNCTION: fn_20969
int NLuaMonsterAIMgr::GetNewAppID()
{
	return AppIDCnt++;
}

// OFFSET: 0x0073DFF9
// FUNCTION: fn_20961
void NLuaMonsterAIMgr::AppResume(NLuaMonsterAI* in_pApp, const int in_nArgs)
{
	lua_State* L = in_pApp->GetStatePtr();
	int result = lua_resume(L, in_nArgs);
	if (result == 0)
	{
		in_pApp->SetProcessFuncStep(NLuaMonsterAI::PROCESSFUNC_STEP_EXIT);
	}
	else if (result != LUA_YIELD)
	{
		const char* errText = lua_tostring(L, -1);
		(void)errText;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 289, "%d - %s", result,
			lua_tostring(L, -1));
		in_pApp->SetProcessFuncStep(NLuaMonsterAI::PROCESSFUNC_STEP_ERROR);
	}
	else
	{
		in_pApp->SetProcessFuncStep(NLuaMonsterAI::PROCESSFUNC_STEP_EXEC);
	}
}

// OFFSET: 0x0073E696
// FUNCTION: fn_20975
void NLuaMonsterAIMgr::Process()
{
	// ASB6 walks a copy of the IDs and looks each up: a script may make or end another monster's app (0x66ef7c)
	std::vector<int> ids;
	ids.reserve(m_AppMap.size());
	for (std::map<int, NLuaMonsterAI*>::const_iterator iter = m_AppMap.begin(); iter != m_AppMap.end(); ++iter)
		ids.push_back(iter->first);

	std::vector<int> deadApps;
	for (std::vector<int>::const_iterator id = ids.begin(); id != ids.end(); ++id)
	{
		std::map<int, NLuaMonsterAI*>::iterator iter = m_AppMap.find(*id);
		if (iter == m_AppMap.end())
			continue;
		NLuaMonsterAI* pApp = iter->second;
		switch (pApp->GetProcessFuncStep())
		{
		case NLuaMonsterAI::PROCESSFUNC_STEP_EXEC:
			AppResume(pApp, lua_gettop(pApp->GetStatePtr()));
			continue;
		case NLuaMonsterAI::PROCESSFUNC_STEP_NONE:
		{
			lua_State* L = pApp->GetStatePtr();
			int top = lua_gettop(L);
			lua_getfield(L, LUA_GLOBALSINDEX, pApp->GetNamePtr());
			if (lua_type(L, -1) == LUA_TTABLE)
			{
				lua_pushstring(L, "main");
				lua_gettable(L, -2);
				if (lua_type(L, -1) == LUA_TFUNCTION)
				{
					lua_pushinteger(L, pApp->GetID());
					lua_pushinteger(L, pApp->GetAID());
					lua_createtable(L, 0, 0);
					AppResume(pApp, 3);
					continue;
				}
			}
			lua_settop(L, top);
			break;
		}
		case NLuaMonsterAI::PROCESSFUNC_STEP_EXIT:
			deadApps.push_back(pApp->GetID());
			break;
		case NLuaMonsterAI::PROCESSFUNC_STEP_ERROR:
			deadApps.push_back(pApp->GetID());
			break;
		}
	}

	unsigned long now = timeGetTime();
	for (std::vector<int>::const_iterator id = deadApps.begin(); id != deadApps.end(); ++id)
	{
		std::map<int, NLuaMonsterAI*>::iterator iter = m_AppMap.find(*id);
		if (iter == m_AppMap.end())
			continue;
		NLuaMonsterAI* pApp = iter->second;
		NLuaMonsterAI::enumProcessFuncStep step = pApp->GetProcessFuncStep();
		if (step != NLuaMonsterAI::PROCESSFUNC_STEP_EXIT && step != NLuaMonsterAI::PROCESSFUNC_STEP_ERROR)
			continue;
		if (now < pApp->GetProcessFuncStepTime() + 10000)
			continue;

		pApp->SetProcessFuncStep(step);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 393,
			"[Monster LuaAI] \xbf\xc0\xb7\xf9\xb9\xdf\xbb\xfd AID:%d AIName=%s", pApp->GetAID(), pApp->GetNamePtr());

		CCharacter* pChar = CCharacterMgr::GetObj()->FindCharacter(pApp->GetAID(), NPC_MOB_TYPE);
		if (pChar != NULL)
		{
			CNpcMob* pMob = static_cast<CNpcMob*>(pChar);
			if (pMob->GetSvrScriptAppID() == pApp->GetID())
			{
				int newID = CreateApp(pApp->GetAID(), pApp->GetNamePtr(), pApp->IsForceProcessing());
				if (newID != 0)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 402,
						"[Monster LuaAI] \xbb\xf5\xb7\xce\xbf\xee AI\xb8\xa6 \xb8\xb8\xb5\xe9\xbe\xee\xbc\xad "
						"\xc7\xd2\xb4\xe7\xc7\xd5\xb4\xcf\xb4\xd9.");
					pMob->m_npcUpdater.SetAccountID(newID);
					DestroyApp(pApp->GetID());
				}
				else
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 408,
						"[Monster LuaAI] \xbb\xf5\xb7\xce\xbf\xee AI\xbb\xfd\xbc\xba \xbd\xc7\xc6\xd0");
				}
			}
			else
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 413,
					"[Monster LuaAI] AppID\xb0\xaa\xc0\xcc \xc0\xcf\xc4\xa1\xc7\xcf\xc1\xf6 \xbe\xca\xbd\xc0\xb4\xcf\xb4\xd9");
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\luamonsterai\\nluamonsteraimgr.cpp", 418,
				"[Monster LuaAI] \xbf\xac\xb0\xe1\xb5\xc8 \xb8\xf3\xbd\xba\xc5\xcd\xb8\xa6 \xc3\xa3\xc1\xf6 "
				"\xb8\xf8\xc7\xdf\xbd\xc0\xb4\xcf\xb4\xd9");
		}
	}
}

// OFFSET: 0x0073E176
// FUNCTION: fn_20963
int NLuaMonsterAIMgr::CreateApp(const unsigned long in_AID, const std::string in_Name, const bool in_bForceProcessing)
{
	NLuaMonsterAI* pApp = new (std::nothrow) NLuaMonsterAI(GetNewAppID(), in_AID, in_bForceProcessing);
	if (pApp == NULL)
		return 0;

	std::pair<std::map<int, NLuaMonsterAI*>::iterator, bool> inserted = m_AppMap.insert(std::make_pair(pApp->GetID(), pApp));
	if (inserted.second == true)
	{
		int top = lua_gettop(m_LuaState);
		NLuaThread* pThread = new (std::nothrow) NLuaThread(m_LuaState);
		if (pThread != NULL && pThread->isOK() == true)
		{
			int ref = luaL_ref(m_LuaState, LUA_REGISTRYINDEX);
			pApp->Init(in_Name, pThread, ref);
			return pApp->GetID();
		}

		lua_settop(m_LuaState, top);
		m_AppMap.erase(inserted.first);
	}
	delete pApp;
	return 0;
}

// OFFSET: 0x0073E355
// FUNCTION: fn_20966
void NLuaMonsterAIMgr::DestroyApp(const int in_ID)
{
	std::map<int, NLuaMonsterAI*>::iterator iter = m_AppMap.find(in_ID);
	if (iter == m_AppMap.end())
		return;

	NLuaMonsterAI* pApp = iter->second;
	if (pApp->GetRef() != -1)
		luaL_unref(m_LuaState, LUA_REGISTRYINDEX, pApp->GetRef());
	delete pApp;
	m_AppMap.erase(iter);
}

// OFFSET: 0x0073E416
// FUNCTION: fn_20970
int NLuaMonsterAIMgr::GetUsedMemoryBytes()
{
	return ((lua_gc(m_LuaState, LUA_GCCOUNT, 0)) << 10) + lua_gc(m_LuaState, LUA_GCCOUNTB, 0);
}

// OFFSET: 0x0073E660
// FUNCTION: fn_20974
void NLuaMonsterAIMgr::InsertMSG_DEAD(const int in_ID, const unsigned long in_AID)
{
	std::map<int, NLuaMonsterAI*>::iterator iter = m_AppMap.find(in_ID);
	if (iter != m_AppMap.end())
		iter->second->InsertMSG_DEAD(in_AID);
}

// OFFSET: 0x0073E627
// FUNCTION: fn_20973
void NLuaMonsterAIMgr::InsertMSG_ATTACKED(const int in_ID, const unsigned long in_AID, const int in_Damage)
{
	std::map<int, NLuaMonsterAI*>::iterator iter = m_AppMap.find(in_ID);
	if (iter != m_AppMap.end())
		iter->second->InsertMSG_ATTACKED(in_AID, in_Damage);
}
