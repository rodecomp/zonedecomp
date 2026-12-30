// CMonsterTransformMgr: the items that turn a character into a monster (CMonsterTransformMgr.cpp, base build PDB), read
// from MonsterTransform.lua's main(), which calls InsertTbl(item, monster, condition) per line. A condition is a job
// category (ARCHER, MAGICIAN) or a sex (FEMALE, MALE); IsTransform says whether a character may use an item. A
// singleton made by the zone's startup.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <map>
#include <string>
#include <tuple>

class CPC;
struct lua_State;
extern "C" int LuaGlueFunc_LoadMonsterTransform(lua_State* L);

class CMonsterTransformMgr
{
public:
	class lcData
	{
	public:
		std::string m_Condition;
		int m_MonsterJob;
		// OFFSET: 0x005942B3
		// FUNCTION: fn_08585
		lcData(const int in_MonsterJob, const std::string in_Condition)
			: m_Condition(in_Condition), m_MonsterJob(in_MonsterJob)
		{
		}
		// INLINED
		~lcData() {}
	};
	std::tr1::tuple<bool, bool, int> IsTransform(CPC* in_cpPlayer, int in_ITID) const;
	bool InsertTbl(ITEMID in_ITID, int in_MonsterJob, std::string in_Condition);
	bool LoadLuaFile();
	bool isOK() { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
private:
	friend CMonsterTransformMgr* InstanceCMonsterTransformMgr();
	static CMonsterTransformMgr* m_cpSelf;

	std::map<int, lcData> m_Table;
	bool m_bOK;
	CMonsterTransformMgr();
	~CMonsterTransformMgr();
};

inline CMonsterTransformMgr* InstanceCMonsterTransformMgr() { return CMonsterTransformMgr::m_cpSelf; }
