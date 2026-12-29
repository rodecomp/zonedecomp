// NLuaMonsterAIMgr (NLuaMonsterAIMgr.cpp, base build PDB): the monsters' Lua AI apps, a singleton (0x24 bytes). It owns
// the Lua state the apps' threads run in, runs the apps (Process), and makes and destroys them by ID.
#pragma once
#include <map>
#include <string>
#include <utility>
#include "NLuaMonsterAI.h"
#include "../../common/luautility/NLuaState.h"

class NLuaMonsterAIMgr
{
	struct tagLuaGlueFunc
	{
		lua_CFunction m_pFunc;
		const char* m_pName;
	};

	static NLuaMonsterAIMgr* m_cpSelf;
	static const tagLuaGlueFunc m_LuaGlueFuncTable[];
	bool Create();
	void Destroy();
	int GetNewAppID();
	void AppResume(NLuaMonsterAI* in_pApp, const int in_nArgs);
public:
	int CreateApp(const unsigned long in_AID, const std::string in_Name, const bool in_bForceProcessing);
	void DestroyApp(const int in_ID);
	std::pair<bool, std::string> Init();
	void Process();
	int GetUsedMemoryBytes();
	NLuaMonsterAI* GetAppPtr(const int in_ID) const;
	void InsertMSG_ATTACKED(const int in_ID, const unsigned long in_AID, const int in_Damage);
	void InsertMSG_DEAD(const int in_ID, const unsigned long in_AID);
	static bool CreateInstance();
	static void DestroyInstance();
	static NLuaMonsterAIMgr* GetObj() { return m_cpSelf; }
private:
	NLuaMonsterAIMgr();
	virtual ~NLuaMonsterAIMgr();

	bool m_bOK;  // +0x4
	NLuaState m_LuaState;  // +0x8
	std::map<int, NLuaMonsterAI*> m_AppMap;  // +0x14
};
