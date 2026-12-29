// CQuestEventMgr: the quests' missions (QuestMission.txt, one CQuestMission per quest) and the monsters' quest drop
// items (QuestEventMgr.cpp, base build PDB; one object, g_questEventMgr). Members as the PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>
#include <tuple>
#include "QuestMission.h"

class CQuestEventMgr
{
public:
	// one drop: the item and its chance (percent)
	class CDropItem
	{
	public:
		CDropItem() {}
		CDropItem(ITEMID itid, int random) : m_ITID(itid), m_nRandom(random) {}
		// OFFSET: 0x0070F9AC
		// FUNCTION: fn_19701
		virtual ~CDropItem() {}

		ITEMID m_ITID;
		int m_nRandom;
	};
	bool AddDropItem(int mobID, unsigned long questID, ITEMID itid, int random);
	bool IsDropItemMonster(int mobID);
	std::tr1::tuple<bool, int, ITEMID> FindDropItem(int mobID, unsigned long questID);
	bool AddDropItemMonsterAll(unsigned long questID, ITEMID itid, int random);  // 0x70fcfb
	bool IsDropItemAllMonster(unsigned long questID);  // 0x710699, name ours
	std::tr1::tuple<bool, int, ITEMID> FindDropItemAllMonster(unsigned long questID);  // 0x710036, name ours
	CQuestEventMgr();
	virtual ~CQuestEventMgr();
	bool Initialize();
	void Filnalize();
	bool ReplaceAllMonsterName();
	bool AddQuest(unsigned long questID, TQUEST_MISSION* mission);
	bool GetQuest(unsigned long questID, TQUEST_MISSION* mission);
	int GetMobMaxCount(unsigned long questID, unsigned long mobIdent);
	QUEST_HUNT_IDENT GetMissionIdent(unsigned long questID, unsigned long mobIdent);
	const TDATA_HUNT* GetHunt(unsigned long questID, __int64 huntIdent);  // 0x7100bb, name ours
	int GetMaxCountByIdent(unsigned long questID, __int64 huntIdent);  // 0x710100, name ours
	unsigned long GetMissionPlayTime(unsigned long questID);
	bool IsFixedTime(unsigned long questID);  // 0x634649, names ours
	int GetFixedPlayTime(unsigned long questID, long startTime);  // 0x634684
	std::string GetMobName(unsigned long questID, unsigned long mobIdent);
	bool IsQuest(unsigned long questID);
	// ASB7 makes the manager at the start (the program calls the class CQuestMgr), and reads the missions with it
	static bool CreateInstance();  // 0x70fefa
	static void DestroyInstance();  // 0x70ffb2
	static CQuestEventMgr* GetObj() { return m_cpSelf; }
private:
	bool Init();  // always true; name ours
	static CQuestEventMgr* m_cpSelf;  // 0x97f880
	bool m_bOK;  // +0x4
	std::map<int, std::map<unsigned long, CDropItem> > m_mapDropItem;
	std::map<unsigned long, CDropItem> m_mapDropItemAllMonster;  // +0x10
	std::map<unsigned long, CQuestMission*> m_map;
};

#define g_questEventMgr (*CQuestEventMgr::GetObj())
