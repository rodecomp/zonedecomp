// CQuestMission: a quest's hunting mission (QuestMission.cpp, base build PDB): the monsters to hunt (up to three)
// and the play time, copied from and to TQUEST_MISSION. Members as the PDB declares them.
#pragma once
#include <string>
#include "AegisBuilds.h"
#include "QuestHuntIdent.h"
#include <string.h>

// 0x30 bytes. A hunt is for one monster (mobIdent), or for every monster with all the flags (CMonParameterFlagger) and
// a level in the range (0: no limit). The names of the new members are ours.
struct TDATA_HUNT
{
	__int64 huntIdent;
	unsigned long mobIdent;  // +0x8, 0 with an option
	std::string mobName;  // +0xc
	unsigned short minLevel;  // +0x24
	unsigned short maxLevel;  // +0x26
	unsigned int flag;  // +0x28
	int max_huntCount;  // +0x2c

	// OFFSET: 0x006BBD93
	// FUNCTION: fn_17460
	TDATA_HUNT()
	{
		huntIdent = 0;
		mobIdent = 0;
		mobName = "";
		minLevel = 0;
		maxLevel = 0;
		flag = 0;
		max_huntCount = 0;
	}
	bool HasOption() const { return flag != 0 || minLevel != 0 || maxLevel != 0; }  // ours
};

class TQUEST_HUNT
{
public:
	enum
	{
		HUNT_MAX = 3,
	};
	TQUEST_HUNT();
	virtual ~TQUEST_HUNT();
	TDATA_HUNT& operator[](const int in_Index);  // 0x710cb6

private:
	TDATA_HUNT m_Hunts[HUNT_MAX];  // +0x8
};

// ASB6: a mission that ends at a fixed time, "fixedtime(month, day, weekday, hour);" in QuestMission.txt (names ours)
struct TQUEST_FIXEDTIME
{
	struct TDATE  // name ours
	{
		unsigned short month;
		unsigned short day;
		unsigned short hour;
		unsigned short wday;
	};
	int kind = 0;  // 0 none, 1 weekday, 2 days to wait, 3 day of the month, 4 every day
	TDATE date = { 0, 0, 0, 0 };
};

struct TQUEST_MISSION
{
	unsigned long questID;
	std::string questName;
	int hunt_count;
	TQUEST_HUNT hunt;  /* 0020 */
	unsigned long time;
	TQUEST_FIXEDTIME fixedTime;  // +0xbc

	// OFFSET: 0x006BBE25
	// FUNCTION: fn_17462
	TQUEST_MISSION()  // 0x6bbe25
	{
		questID = 0;
		hunt_count = 0;
		time = 0;
	}
};

class CQuestMission
{
public:
	CQuestMission();
	virtual ~CQuestMission();

	struct THUNT
	{
		int m_ident;
		unsigned long m_mobIdent;
		char m_mobName[24];
		int m_maxCount;
	};

private:
	unsigned long m_questID;
	std::string m_questName;
	int m_huntCount;
	TQUEST_HUNT m_hunt;  /* 0028 */
	unsigned long m_playTime;
	TQUEST_FIXEDTIME m_fixedTime;  // +0xc4

public:
	bool ReplaceMonsterName();
	int SetQuest(unsigned long questID, TQUEST_MISSION* mission);
	bool GetQuest(TQUEST_MISSION* mission);
	int GetMobMaxCount(unsigned long mobIdent);
	QUEST_HUNT_IDENT GetMissionIdent(unsigned long mobIdent);
	const TDATA_HUNT* GetHunt(__int64 huntIdent);  // 0x710981, name ours
	int GetMaxCountByIdent(__int64 huntIdent);  // 0x7109b9, name ours
	std::string GetMobName(unsigned long mobIdent);
	unsigned long GetMissionPlayTime() { return m_playTime; }
	bool IsFixedTime() const { return m_fixedTime.kind > 0; }
	int GetFixedPlayTime(long in_startTime) const;  // 0x6356f5
};
