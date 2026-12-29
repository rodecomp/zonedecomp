// CBigMonster: the monsters bigger than one cell (CBigMonster.cpp, base build PDB), read from BigMonster.lua's main(),
// which calls InsertTable(name, radius) once per monster: their job and radius. Members as the PDB declares them; a
// singleton made by the zone's startup (ZsvrStartup2st).
#pragma once
#include <map>

class CCharacter;
struct lua_State;
extern "C" int LuaGlueFunc_LoadBigMonster(lua_State* L);

class CBigMonster
{
public:
	int GetRadius(CCharacter* in_cpCharacter) const;
	bool InsertTable(const int in_Job, const int in_Radius);
	bool LoadLuaFile();
	static bool CreateInstance();
	static void DestroyInstance();
	bool isOK() { return m_bOK; }

private:
	friend CBigMonster* InstanceCBigMonster();
	static CBigMonster* m_cpSelf;

	std::map<int, int> m_mapBigMonster;
	bool m_bOK;

private:
	CBigMonster();
	~CBigMonster();
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CBigMonster* InstanceCBigMonster() { return CBigMonster::m_cpSelf; }
