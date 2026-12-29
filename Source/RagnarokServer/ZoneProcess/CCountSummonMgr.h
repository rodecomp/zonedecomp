// CCountSummonMgr (ASB7): a monster that appears on a map when enough monsters have died there (CountSummonEvent.lua, its
// function "CountSummon_InsertMonsterInfo"). CNPC::OnDead counts. ASB7 only. The class name, the file and the Lua
// function are Gravity's (RTTI, strings); the others are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <vector>

class CCountSummonMgr  // 0x28 bytes
{
public:
	enum enumPosition
	{
		POSITION_RANDOM = 0,  // and every other value
		POSITION_LAST_DEAD = 1,  // where the last monster died
		POSITION_FIXED = 2
	};

	struct lcMob
	{
		unsigned short max;
		unsigned short count;
	};

	struct lcEvent  // 0x5c bytes
	{
		std::string mobName;  // +0x4: who appears
		std::string npcName;  // +0x1c: the NPC whose event CountSummon runs, "0": none
		std::map<int, lcMob> mobs;  // +0x34: the monsters to kill
		unsigned short playerMax;  // +0x3c: players that die there, 0: not used
		unsigned short playerCount;
		unsigned short allMax;  // +0x40: any monsters, 0: not used
		unsigned short allCount;
		unsigned short kindMax;  // +0x44: how many of the listed monsters must have their number
		unsigned short kindCount;
		unsigned short listedMax;  // +0x48: listed monsters together, 0: not used
		unsigned short listedCount;
		int positionType;  // +0x4c
		int xPos;  // +0x50
		int yPos;  // +0x54
		bool isEventOnly;  // +0x58: only the NPC's event, no monster
		bool isSummoned;  // +0x59: counting stops until that monster dies

		lcEvent();  // 0x422e79
		// OFFSET: 0x00423074
		// FUNCTION: fn_01070
		virtual ~lcEvent() {}
	};

	static bool CreateInstance();  // 0x4232d7
	static void DestroyInstance();  // 0x423352
	static CCountSummonMgr* GetObj() { return m_cpSelf; }

	void Insert(int in_MapID, const lcEvent& in_Event);  // 0x423178
	void PlayerDead(int in_MapID, int in_xPos, int in_yPos);  // 0x42363b
	void MobDead(int in_MapID, int in_Job, int in_xPos, int in_yPos);  // 0x4234f2

private:
	CCountSummonMgr();  // 0x422d6b
	// OFFSET: 0x00423006
	// FUNCTION: fn_01069
	virtual ~CCountSummonMgr() { m_Table.clear(); }
	bool Init();  // 0x42336a
	bool LoadLuaFile();  // 0x423375
	bool Count(unsigned short& inout_Count, unsigned short in_Max, lcEvent& in_Event, int in_xPos, int in_yPos,
		int in_MapID);  // 0x42320f
	bool Summon(const std::string& in_MobName, const char* in_NpcName, const int& in_PositionType, int in_xPos, int in_yPos,
		int in_MapID, bool in_isEventOnly);
	void Reset(lcEvent& in_Event);  // 0x423293

private:
	static CCountSummonMgr* m_cpSelf;  // 0x9767e8

	std::map<int, std::vector<lcEvent> > m_Table;  // +0x4: by map number
	std::string m_FileName;  // +0xc
	bool m_bOK;  // +0x24
};
