// CPCQuestEvent: a player's quest log (PCQuestEvent.cpp, base build PDB; the DB side is PCQuestEventDB.cpp). The
// members and methods as the PDB declares them; parameter names are ours.
#pragma once
#include <list>
#include <map>
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "PCHuntIndex.h"
#include "Mission_Hunt.h"
#include "PCQuestRelationship.h"

class CPC;
class CQuestEventInfo;

class CPCQuestEvent
{
public:
	CPCQuestEvent();
	virtual ~CPCQuestEvent();
	bool InIt(CPC* in_cpOwner);
	void Reset();
	bool AsyncDBRenewal_LoadQuest(std::list<CLogonPermitADBWork::CQuestEventData::tQuest>& in_list);  // PCQuestEventDB.cpp
	bool AsyncDBRenewal_LoadQuest_EX(std::list<CLogonPermitADBWork::CQuestExData::tQuest>& in_list);  // 0x6bde29
	int Insert_Quest_DB(unsigned long in_QuestID);  // PCQuestEventDB.cpp
	void Erase_Quest_DB(unsigned long in_QuestID);  // PCQuestEventDB.cpp
	void Update_Quest_DB();  // PCQuestEventDB.cpp
	int OnMessage(int in_msg, int in_a, int in_b);
	void UpdateMission_Hunt(unsigned long in_MobID);
	int GetQuestState(unsigned long in_QuestID);
	int IsBeginQuest(unsigned long in_QuestID);
	int CheckQuest_Hunting(unsigned long in_QuestID);
	int CheckQuest_PlayTime(unsigned long in_QuestID);
	void OnActiveQuest(unsigned long in_QuestID, bool in_active);
private:
	bool InsertQuest(unsigned int in_QuestID, bool in_active, bool in_complete);
	bool Add_HuntingMission(unsigned long in_QuestID, unsigned long in_mobIdent, int in_count);
	bool Add_HuntingMissionEx(unsigned long in_QuestID, __int64 in_huntIdent, int in_count);  // 0x6bc483, name ours
	void Erase_QuestEx_DB(unsigned long in_QuestID);  // 0x6bdf2e, name ours
	bool Add_TimeMission(unsigned long in_QuestID, long in_startTime);
	int AddQuest(unsigned long in_QuestID);
	void DeleteHuntList(unsigned long in_QuestID);
	int FuncSetQuest(unsigned long in_QuestID);
	bool FuncCompleteQuest(unsigned long in_QuestID);
	bool FuncEraseQuest(unsigned long in_QuestID);
	bool FuncChangQuest(unsigned long in_oldID, unsigned long in_newID);
	bool FuncCompleteQuest_Between(unsigned long in_lo, unsigned long in_hi);
	bool FuncRecall_ComplereQuest(unsigned long in_QuestID);
	bool SendAllQuest();
	void OnScheduler_SendAllQuest();
public:
	void SendHuntingQuest(bool in_flag, unsigned long in_QuestID);
private:
	bool SendQuest(unsigned int in_QuestID, CQuestEventInfo* in_cpInfo);
	bool SetQuestDefalultInfo(unsigned int in_QuestID, CQuestEventInfo* in_cpInfo);
	CQuestEventInfo* FindCompleteQuestInfo(unsigned long in_QuestID);
	bool SetCompleteQuest(unsigned long in_QuestID);
	bool FindCompleteQuest(unsigned long in_QuestID);
	bool IsQuest(unsigned long in_QuestID);
	CQuestEventInfo* FindQuestInfo(unsigned long in_QuestID);
	CPC* m_owner;
	CPCQuestRelationShip m_hunt_relation;
	CPCHuntIndex m_huntIndex;
	CPCHuntMissionMgr m_huntMgr;
	CPCHuntIndexEX m_huntIndexEx;  // +0x34
	std::map<unsigned long, CQuestEventInfo*> m_map;
public:
	std::map<unsigned long, CQuestEventInfo*>& GetMap() { return m_map; }  // ours: the monsters' quest drops walk it
	bool m_isUpdateData;
};
