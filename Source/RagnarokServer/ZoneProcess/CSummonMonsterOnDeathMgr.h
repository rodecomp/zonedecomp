// CSummonMonsterOnDeathMgr (ASB7): the monsters that appear when a monster dies (SummonMonsterOnDeath.lua, its function
// "InsertTbl"). CNPC::OnDead summons them. ASB7 only. The class name and the Lua function are Gravity's (RTTI, strings);
// the others are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <vector>

class CSummonMonsterOnDeathMgr  // 0x10 bytes
{
public:
	struct lcSummon
	{
		int job;
		unsigned char count;

		// INLINED
		lcSummon(int in_Job, unsigned char in_Count) : job(in_Job), count(in_Count) {}
	};

	static bool CreateInstance();  // 0x535688
	static void DestroyInstance();  // 0x5356de
	static CSummonMonsterOnDeathMgr* GetObj() { return m_cpSelf; }

	void Insert(int in_Job, int in_SummonJob, unsigned char in_Count);  // 0x535761
	bool IsExist(int in_Job) const;  // 0x535796
	std::vector<lcSummon> Get(int in_Job) const;  // 0x5356f6

private:
	CSummonMonsterOnDeathMgr();  // 0x5355e7
	// OFFSET: 0x0053561A
	// FUNCTION: fn_06562
	virtual ~CSummonMonsterOnDeathMgr() {}
	bool LoadLuaFile();  // 0x5357c0

private:
	static CSummonMonsterOnDeathMgr* m_cpSelf;  // 0x9781d8

	std::map<int, std::vector<lcSummon> > m_Table;  // +0x4
	bool m_bOK;  // +0xc
};
