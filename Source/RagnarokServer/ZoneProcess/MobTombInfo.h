// CScriptMobTombInfo: the MVP tomb NPC's name and dialog (MobTombInfo.cpp, base build PDB), read from MobTomb.lua's
// main(), which calls SetMobTombInfo(name, msg1, msg2, msg3). Members as the PDB declares them; a singleton made by the
// zone's startup (ZsvrStartup2st).
#pragma once
#include <string>

struct lua_State;
extern "C" int LoadMobTomb(lua_State* L);

class CScriptMobTombInfo
{
public:
	enum { DIALOGMSG_NUM = 3 };

	struct MobTombInfo
	{
		std::string NpcName;
		std::string DialogMsg[DIALOGMSG_NUM];
	};

public:
	bool LoadLuaFIle();
	static bool CreateInstance();
	static void DestroyInstance();
	bool IsCreateInstance() { return m_bCreateInstance; }
	const MobTombInfo& GetMobTombInfo() { return m_MobTombInfo; }
	void SetMobTombInfo(const MobTombInfo& in_Info);

private:
	friend CScriptMobTombInfo* InstanceCScriptMobTombInfo();
	static CScriptMobTombInfo* m_cpSelf;

	bool m_bCreateInstance;
	MobTombInfo m_MobTombInfo;
	const std::string m_FileName;

private:
	CScriptMobTombInfo();
	~CScriptMobTombInfo();
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CScriptMobTombInfo* InstanceCScriptMobTombInfo() { return CScriptMobTombInfo::m_cpSelf; }
