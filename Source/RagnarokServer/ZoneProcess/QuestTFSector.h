// CQuestTFSector: one quest block of QuestMission.txt, parsed line by line into a TQUEST_MISSION that
// g_questEventMgr takes (QuestTFSector.cpp, base build PDB). Members as the PDB declares them.
#pragma once
#include "AegisChanges.h"
#include "QVar.h"
#include "QuestMission.h"

class CQuestTFSector
{
public:
	CQuestTFSector();
	virtual ~CQuestTFSector();

	bool SetData(const char* buf, int size);
	bool Parse();

private:
	int LineComfile(const char* line, int size);
	int OnFunc(const char* name, CQVar* args);
	int OnFuncQuest(unsigned long questID, const char* questName);
	int OnFuncHunt(const char* spriteName, int count);
	int OnFuncHuntEx(const char* spriteName, const char* flags, int minLevel, int maxLevel, int count);  // 0x711b04, name ours
	int OnFuncTime(unsigned long time);
	int OnFuncFixedTime(int month, int day, const char* wday, int hour);  // 0x6362fd, name ours
	int OnFuncDropItem(const char* dbName, const char* itemName, int random);

private:
	char* m_buff;
	int m_size;
	int m_pos;
	CQVar m_var;
	TQUEST_MISSION m_questMission;
};
