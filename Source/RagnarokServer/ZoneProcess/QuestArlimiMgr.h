// CQuestArlimiMgr (CQuestArlimiMgr.cpp, base build PDB): the quest notices shown above the NPCs a player can take a
// quest from: for an NPC of the arlimi map the quest with the best (lowest) priority whose proviso the player meets.
#pragma once
#include <list>
#include <map>
#include <utility>
#include "QuestProviso2.h"
#include "ArlimiMap2.h"

class CPC;

class CQuestArlimiMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CQuestArlimiMgr* GetObj() { return m_pSelf; }
	std::pair<int, int> ProvisoCalulation(CPC* in_cpPlayer, unsigned long in_QuestID, unsigned long in_NpcID);
	void SendQuestEffect(CPC* in_cpPlayer, unsigned long in_NpcID, unsigned long in_xPos, unsigned long in_yPos,
		int in_Type, unsigned long in_Effect);
	CQuestProviso2& GetProviso() { return m_proviso; }
	CArlimiMap2& GetArlimiMap() { return m_arlimiMap; }
	void Process(CPC* const in_cpPlayer, unsigned long in_Index);
private:
	bool IsMeetProviso(CPC* in_cpPlayer, int in_state, CQuestProviso2::TPROVISO* proviso);  // 0x738828, name ours
	CQuestArlimiMgr();
	virtual ~CQuestArlimiMgr();  // private virtual in the base build (E in its mangled name)

	std::list<unsigned long> m_pcQueue;  // +0x4
	std::map<unsigned long, int> m_pcMap;  // +0x10
	CQuestProviso2 m_proviso;  // +0x20
	CArlimiMap2 m_arlimiMap;  // +0x58
	bool m_bOK;  // +0xc8

	static CQuestArlimiMgr* m_pSelf;
};
