// CQuestProviso2: the conditions under which a quest notice shows (level, job, sex, items, finished quests, a
// homunculus), one TPROVISO per NPC and quest (CQuestProviso2.cpp, base build PDB). Members as the PDB declares them.
#pragma once
#include <map>
#include <vector>
#include "../NetLib/MemoryMgr.h"
#include "AegisBuilds.h"

#undef SetJob  // winspool.h's macro (windows.h comes with MemoryMgr.h) would rename the function SetJobA

class CQuestProviso2
{
public:
	struct EXISTQIDINFO
	{
		EXISTQIDINFO() {}
		EXISTQIDINFO(const unsigned long in_QuestID, const unsigned char in_Status) : QuestID(in_QuestID), Status(in_Status) {}

		unsigned long QuestID;
		unsigned char Status;
	};

	struct TPROVISO
	{
		struct tagItemInfo
		{
			int ITID;
			unsigned short cmp1;
			unsigned short cmp2;
			unsigned char cmptype;

			tagItemInfo(const ITEMID in_ITID, const unsigned short in_Cmp1, const unsigned short in_Cmp2, const unsigned char in_CmpType)
				: ITID(in_ITID), cmp1(in_Cmp1), cmp2(in_Cmp2), cmptype(in_CmpType) {}
		};

		unsigned long t_qid;
		short t_minimapType;
		std::vector<EXISTQIDINFO> t_ExsitQuestInfo;
		unsigned long t_hiLV;
		unsigned long t_lowLV;
		short t_sex;
		short t_homun_minLv;
		short t_homun_maxLv;
		short t_homun_evolution;
		std::vector<unsigned long> t_jobList;
		std::map<unsigned long, int> t_itemList;
		std::map<unsigned long, int> t_completeItemList;
		std::vector<tagItemInfo> t_QuestItemList;
		short t_job_minLv;
		short t_job_maxLv;
		unsigned char EffectType;
	};
	CQuestProviso2();
	virtual ~CQuestProviso2();
	bool InsertProvisoFromNpc(unsigned long questID, unsigned long npcID, short effectType, int minimapType);  // questID first: the base passes arg 1 (edx) to IsQuest
	bool AddProviso(unsigned long npcID, const TPROVISO& in_proviso);  // ASB7 0x738e48, name ours
	std::vector<TPROVISO*> SelectProvisoList(unsigned long questID, unsigned long npcID);  // ASB7 0x7390d9, name ours
	bool SetSex(unsigned long questID, unsigned long npcID, short sex);
	bool SetLevel(unsigned long questID, unsigned long npcID, unsigned long lowLV, unsigned long hiLV);
	bool SetHomunLevel(unsigned long questID, unsigned long npcID, int minLv, int maxLv);
	bool SetEvolution(unsigned long questID, unsigned long npcID, int evolution);
	bool SetJob(unsigned long questID, unsigned long npcID, int job);
	bool SetItem(unsigned long questID, unsigned long npcID, int itid, int count);
	bool SetQuestItem(unsigned long questID, unsigned long npcID, int itid, int cmp1, int cmp2, int cmptype);
	bool SetJobLevel(unsigned long questID, unsigned long npcID, int minLv, int maxLv);
	bool SetQuestQuest(unsigned long questID, unsigned long npcID, int existQuestID, int status);
	TPROVISO* SelectProviso(unsigned long questID, unsigned long npcID);
private:
	std::multimap<__int64, TPROVISO*> m_proviso_map;  // an NPC can have several conditions for one quest
};
