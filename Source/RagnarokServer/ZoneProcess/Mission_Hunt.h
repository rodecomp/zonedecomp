// CHuntInfo, CPCHuntMissionMgr: a character's hunting missions of the quest system (CPCQuestEvent's member).
// Members as the base build's PDB declares them.
#pragma once
#include <map>
#include "QuestHuntIdent.h"

class CHuntInfo
{
public:
	CHuntInfo();
	virtual ~CHuntInfo();

public:
	bool SetMission(QUEST_HUNT_IDENT_U in_huntIdent, unsigned int in_questID, unsigned long in_mobGID, int in_maxCount,
		int in_count);
	bool SetMissionEx(__int64 in_huntIdent, unsigned int in_questID, unsigned long in_mobGID, int in_minLevel,
		int in_maxLevel, unsigned int in_flag, int in_maxCount, int in_count);  // 0x6be9ba, name ours
	unsigned short GetMinLevel() const { return m_minLevel; }
	unsigned short GetMaxLevel() const { return m_maxLevel; }
	unsigned int GetFlag() const { return m_flag; }
	bool HasOption() const { return m_flag != 0 || m_minLevel != 0 || m_maxLevel != 0; }  // ours
	int GetCount();
	int PlusOneCount();
	int GetMaxCount() { return m_maxCount; }
	unsigned long GetMobGID() { return m_mobGID; }
	unsigned int GetQuestID() { return m_questID; }
	QUEST_HUNT_IDENT_U GetHuntIdent() { return m_huntIdent; }
	bool GetCompleteHunting();

private:
	unsigned int m_questID;
	QUEST_HUNT_IDENT_U m_huntIdent;
	short m_huntCount;
	short m_maxCount;
	unsigned long m_mobGID;
	unsigned short m_minLevel;  // +0x20
	unsigned short m_maxLevel;  // +0x22
	unsigned int m_flag;  // +0x24
};

class CPCHuntMissionMgr
{
public:
	CPCHuntMissionMgr();
	virtual ~CPCHuntMissionMgr();

public:
	void Reset();
	CHuntInfo* Get(QUEST_HUNT_IDENT_U in_questID);
	void Del(QUEST_HUNT_IDENT_U in_questID);

private:
	std::map<QUEST_HUNT_IDENT_U, CHuntInfo*> m_map;
};
