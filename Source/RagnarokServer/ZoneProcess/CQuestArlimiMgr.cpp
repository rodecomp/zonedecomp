// CQuestArlimiMgr.obj: the quest notices above the NPCs (base build PDB).
#include "AegisBuilds.h"
#include "PC.h"
#include "NpcHomun.h"
#include "QuestArlimiMgr.h"
#include "ZoneEnums.h"
#include <new>

CQuestArlimiMgr* CQuestArlimiMgr::m_pSelf = 0;

namespace
{
// Whether a quest item count meets the proviso's comparison (0 equal, 1 different, 2 more than, 3 less than, 4 at
// least, 5 at most; with a second bound the first is the lower one)
// OFFSET: 0x0073871D
// FUNCTION: fn_20772
bool CheckQuestItemList(const CQuestProviso2::TPROVISO::tagItemInfo& in_Info, int in_Count)
{
	switch (in_Info.cmptype)
	{
	case 0:
		if (in_Info.cmp1 == in_Count)
			return true;
		break;
	case 1:
		if (in_Info.cmp1 != in_Count)
			return true;
		break;
	case 2:
		if (0 == in_Info.cmp2)
		{
			if (in_Info.cmp1 < in_Count)
				return true;
		}
		else
		{
			if (in_Info.cmp1 < in_Count && in_Count < in_Info.cmp2)
				return true;
		}
		break;
	case 3:
		if (0 == in_Info.cmp2 && in_Info.cmp1 > in_Count)
			return true;
		break;
	case 4:
		if (0 == in_Info.cmp2)
		{
			if (in_Info.cmp1 <= in_Count)
				return true;
		}
		else
		{
			if (in_Info.cmp1 <= in_Count && in_Count <= in_Info.cmp2)
				return true;
		}
		break;
	case 5:
		if (0 == in_Info.cmp2 && in_Info.cmp1 >= in_Count)
			return true;
		break;
	}
	return false;
}
}

// OFFSET: 0x0073860D
// FUNCTION: fn_20769
CQuestArlimiMgr::CQuestArlimiMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0073866A
// FUNCTION: fn_20770
CQuestArlimiMgr::~CQuestArlimiMgr()
{
	m_pcQueue.clear();
	m_pcMap.clear();
}

// OFFSET: 0x007387C4
// FUNCTION: fn_20773
bool CQuestArlimiMgr::CreateInstance()
{
	m_pSelf = new(std::nothrow) CQuestArlimiMgr();
	if (m_pSelf == 0 || !m_pSelf->m_bOK)
		return false;
	return true;
}

// OFFSET: 0x00738810
// FUNCTION: fn_20774
void CQuestArlimiMgr::DestroyInstance()
{
	if (m_pSelf != 0)
	{
		delete m_pSelf;
		m_pSelf = 0;
	}
}

// OFFSET: 0x007389F4
// FUNCTION: fn_20776
void CQuestArlimiMgr::Process(CPC* const in_cpPlayer, unsigned long in_Index)
{
	CArlimiMap2::T_ARLIMI_DATA* data = m_arlimiMap.GetArlimiData(in_Index);
	if (data == 0)
		return;
	int bestPriority = 9999;
	int effect = 0;
	for (std::vector<unsigned long>::iterator it = data->t_questList.begin(); it != data->t_questList.end(); ++it)
	{
		std::pair<int, int> result = ProvisoCalulation(in_cpPlayer, *it, data->t_npcID);
		if (result.first == -1)
			return;
		if (result.second < bestPriority)
		{
			bestPriority = result.second;
			effect = result.first;
		}
	}
	// base 0x6252fc pushes the effect last: the best priority is the 5th argument, the effect the 6th
	SendQuestEffect(in_cpPlayer, data->t_npcID, data->t_xPos, data->t_yPos, bestPriority, effect);
}

// ASB7 0x738828, name ours: whether the player meets one condition. in_state is IsBeginQuest's (0 not taken, 1 taken);
// a quest already taken shows only through a condition on finished or running quests. The item list of SetQuestItem
// (t_itemList) is no longer looked at.
// OFFSET: 0x00738828
// FUNCTION: fn_20775
bool CQuestArlimiMgr::IsMeetProviso(CPC* in_cpPlayer, int in_state, CQuestProviso2::TPROVISO* proviso)
{
	unsigned long level;
	int sex;
	int job;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, (int&)level);
	in_cpPlayer->GetParameterValue(VAR_SEX, sex);
	in_cpPlayer->GetParameterValue(VAR_JOB, job);
	if (proviso->t_hiLV < level || proviso->t_lowLV > level)
		return false;
	if (3 != proviso->t_sex && proviso->t_sex != sex)
		return false;
	if (proviso->t_jobList.size() != 0)
	{
		std::vector<unsigned long>::iterator found = proviso->t_jobList.begin();
		for (; found != proviso->t_jobList.end(); ++found)
		{
			if (*found == (unsigned long)job)
				break;
		}
		if (proviso->t_jobList.end() == found)
			return false;
	}
	for (std::vector<CQuestProviso2::TPROVISO::tagItemInfo>::iterator it = proviso->t_QuestItemList.begin();
		it != proviso->t_QuestItemList.end(); ++it)
	{
		int count = 0;
		in_cpPlayer->GetBodyItemCount(it->ITID, count);  // none is a count of 0 here, not a failure
		if (!CheckQuestItemList(*it, count))
			return false;
	}
	if (proviso->t_job_minLv > in_cpPlayer->m_characterInfo.joblevel
		|| proviso->t_job_maxLv < in_cpPlayer->m_characterInfo.joblevel)
		return false;
	if (-1 != proviso->t_homun_minLv || -1 != proviso->t_homun_evolution)
	{
		CNpcHomun* homun = in_cpPlayer->m_pcBattle.GetMyHomun();
		if (2 != in_cpPlayer->m_pcBattle.IsHomunState() || homun == 0)
			return false;
		if (-1 != proviso->t_homun_minLv)
		{
			int homunLevel = 0;
			homun->GetParameterValue(VAR_CLEVEL, homunLevel);
			if (homunLevel < proviso->t_homun_minLv || homunLevel > proviso->t_homun_maxLv)
				return false;
		}
		if (-1 != proviso->t_homun_evolution)
		{
			int homunJob = 0;
			homun->GetParameterValue(VAR_JOB, homunJob);
			int evolution = 2;
			if ((unsigned int)(homunJob - 6048) > 4)
				evolution = (unsigned int)(homunJob - 6009) > 7 ? 0 : 1;
			if (proviso->t_homun_evolution != evolution)
				return false;
		}
	}
	if (in_state == 0 && proviso->t_ExsitQuestInfo.empty())
		return true;
	if (proviso->t_ExsitQuestInfo.empty())
		return false;
	for (std::vector<CQuestProviso2::EXISTQIDINFO>::iterator it = proviso->t_ExsitQuestInfo.begin();
		proviso->t_ExsitQuestInfo.end() != it; ++it)
	{
		if ((unsigned char)in_cpPlayer->m_questEvent.GetQuestState(it->QuestID) != it->Status)
			return false;
	}
	return true;
}

// ASB7 0x738a75: the first of the NPC's conditions for the quest that the player meets
// OFFSET: 0x00738A75
// FUNCTION: fn_20777
std::pair<int, int> CQuestArlimiMgr::ProvisoCalulation(CPC* in_cpPlayer, unsigned long in_QuestID,
	unsigned long in_NpcID)
{
	if (in_cpPlayer == 0)
		return std::pair<int, int>(-1, -1);
	std::vector<CQuestProviso2::TPROVISO*> list = m_proviso.SelectProvisoList(in_QuestID, in_NpcID);
	if (list.empty())
		return std::pair<int, int>(-1, -1);
	int state = in_cpPlayer->m_questEvent.IsBeginQuest(in_QuestID);
	if (state != 2)
	{
		for (std::vector<CQuestProviso2::TPROVISO*>::iterator it = list.begin(); it != list.end(); ++it)
		{
			CQuestProviso2::TPROVISO* proviso = *it;
			if (proviso != 0 && IsMeetProviso(in_cpPlayer, state, proviso))
				return std::pair<int, int>(proviso->t_minimapType, proviso->EffectType);
		}
	}
	return std::pair<int, int>(0, 9999);
}

// OFFSET: 0x00738B3D
// FUNCTION: fn_20778
void CQuestArlimiMgr::SendQuestEffect(CPC* in_cpPlayer, unsigned long in_NpcID, unsigned long in_xPos,
	unsigned long in_yPos, int in_Type, unsigned long in_Effect)
{
	in_cpPlayer->SendQuestNotifyEffect(in_NpcID, (short)in_xPos, (short)in_yPos, (short)in_Type, (short)in_Effect);
}
