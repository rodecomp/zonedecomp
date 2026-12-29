// CQuestProviso2 (base build: CQuestProviso2.obj): the conditions of the quest notices, one TPROVISO per NPC and quest.
// The error text of the first unit linked that uses "NOTIFYQUEST ERROR" is dataonly/QuestArlimiTxt.cpp's.
#include "QuestProviso2.h"
#include "QuestEventMgr.h"
#include <windows.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include "AegisBuilds.h"
#include "StlWipe.h"

int GetMaxCharacterLevel();  // ExpParameter.h, which can't follow windows.h
#define MAX_LEVEL GetMaxCharacterLevel()

using namespace std;

namespace
{
__int64 MakeIndex(unsigned long questID, unsigned long npcID)
{
	return ((__int64)questID << 32) | npcID;
}
}

// OFFSET: 0x00738E48
// FUNCTION: fn_20785
bool CQuestProviso2::AddProviso(unsigned long npcID, const TPROVISO& in_proviso)
{
	const __int64 index = MakeIndex(in_proviso.t_qid, npcID);
	TPROVISO* proviso = new(std::nothrow) TPROVISO();
	if (proviso == NULL)
	{
		MessageBoxA(NULL, "CQuestProviso2::InsertProvisoFromNpc TPROVISO new Fail", "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}
	*proviso = in_proviso;
	m_proviso_map.insert(make_pair(index, proviso));
	return true;
}

// OFFSET: 0x007390D9
// FUNCTION: fn_20789
vector<CQuestProviso2::TPROVISO*> CQuestProviso2::SelectProvisoList(unsigned long questID, unsigned long npcID)
{
	vector<TPROVISO*> list;
	typedef multimap<__int64, TPROVISO*>::iterator ITER;
	pair<ITER, ITER> range = m_proviso_map.equal_range(MakeIndex(questID, npcID));
	for (ITER it = range.first; it != range.second; ++it)
		list.push_back(it->second);
	return list;
}

// OFFSET: 0x00738CAE
// FUNCTION: fn_20781
CQuestProviso2::CQuestProviso2()
{
}

// OFFSET: 0x00738CD9
// FUNCTION: fn_20782
CQuestProviso2::~CQuestProviso2()
{
	DeleteSecond(m_proviso_map);
	m_proviso_map.clear();
}

// OFFSET: 0x00738EFD
// FUNCTION: fn_20786
bool CQuestProviso2::InsertProvisoFromNpc(unsigned long questID, unsigned long npcID, short effectType, int minimapType)
{
	if (!g_questEventMgr.IsQuest(questID))
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "Not Exist Quest %d", questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}

	if (SelectProviso(questID, npcID) == NULL)
	{
		const __int64 index = MakeIndex(questID, npcID);
		TPROVISO* proviso = new(std::nothrow) TPROVISO();
		if (proviso == NULL)
		{
			MessageBoxA(NULL, "CQuestArlimiTxt::AddProviso Memory Alloc Fail", "NOTIFYQUEST ERROR", MB_OK);
			return false;
		}

		proviso->t_qid = questID;
		proviso->t_minimapType = effectType;
		proviso->t_sex = 3;
		proviso->t_hiLV = MAX_LEVEL;
		proviso->t_lowLV = 0;
		proviso->t_itemList.clear();
		proviso->t_jobList.clear();
		proviso->t_completeItemList.clear();
		proviso->t_homun_evolution = -1;
		proviso->t_homun_maxLv = -1;
		proviso->t_homun_minLv = -1;
		proviso->t_job_minLv = 0;
		proviso->t_job_maxLv = MAX_LEVEL;
		proviso->EffectType = (unsigned char)minimapType;
		m_proviso_map.insert(make_pair(index, proviso));
	}
	return true;
}

// OFFSET: 0x00739557
// FUNCTION: fn_20798
bool CQuestProviso2::SetSex(unsigned long questID, unsigned long npcID, short sex)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso != NULL)
	{
		proviso->t_sex = sex;
		return true;
	}

	char buf[128] = { 0 };
	sprintf_s(buf, sizeof(buf), "CQuestProviso::InsertSex Find not Found %d", questID);
	MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
	return false;
}

// OFFSET: 0x0073937D
// FUNCTION: fn_20795
bool CQuestProviso2::SetLevel(unsigned long questID, unsigned long npcID, unsigned long lowLV, unsigned long hiLV)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso != NULL)
	{
		proviso->t_hiLV = hiLV;
		proviso->t_lowLV = lowLV;
		return true;
	}

	char buf[128] = { 0 };
	sprintf_s(buf, sizeof(buf), "CQuestProviso::InsertLevel Find not Found %d", questID);
	MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
	return false;
}

// OFFSET: 0x0073925B
// FUNCTION: fn_20793
bool CQuestProviso2::SetJob(unsigned long questID, unsigned long npcID, int job)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso == NULL)
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "CQuestProviso::AddJob() Find not QID(%d)", questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}
	proviso->t_jobList.push_back(job);
	return true;
}

// OFFSET: 0x007391A3
// FUNCTION: fn_20792
bool CQuestProviso2::SetItem(unsigned long questID, unsigned long npcID, int itid, int count)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso == NULL)
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "CQuestProviso::AddItem() Find not QID(%d) ITID(%d)", questID, itid);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}
	proviso->t_itemList.insert(make_pair((unsigned long)itid, count));
	return true;
}

// OFFSET: 0x00739405
// FUNCTION: fn_20796
bool CQuestProviso2::SetQuestItem(unsigned long questID, unsigned long npcID, int itid, int cmp1, int cmp2, int cmptype)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso == NULL)
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "CQuestProviso::AddQuestItem() Find not QID(%d)", questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}

	TPROVISO::tagItemInfo info(itid, (unsigned short)cmp1, (unsigned short)cmp2, (unsigned char)cmptype);
	proviso->t_QuestItemList.push_back(info);
	return true;
}

// OFFSET: 0x007392F0
// FUNCTION: fn_20794
bool CQuestProviso2::SetJobLevel(unsigned long questID, unsigned long npcID, int minLv, int maxLv)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso == NULL)
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "CQuestProviso::AddJobLevel() Find not QID(%d)", questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}
	proviso->t_job_minLv = (short)minLv;
	proviso->t_job_maxLv = (short)maxLv;
	return true;
}

// OFFSET: 0x007394B9
// FUNCTION: fn_20797
bool CQuestProviso2::SetQuestQuest(unsigned long questID, unsigned long npcID, int existQuestID, int status)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso == NULL)
	{
		char buf[128] = { 0 };
		sprintf_s(buf, sizeof(buf), "CQuestProviso::SetQuestQuest() Find not QID(%d)", questID);
		MessageBoxA(NULL, buf, "NOTIFYQUEST ERROR", MB_OK);
		return false;
	}

	proviso->t_ExsitQuestInfo.push_back(EXISTQIDINFO(existQuestID, (unsigned char)status));
	return true;
}

// OFFSET: 0x0073909B
// FUNCTION: fn_20788
CQuestProviso2::TPROVISO* CQuestProviso2::SelectProviso(unsigned long questID, unsigned long npcID)
{
	map<__int64, TPROVISO*>::iterator it;
	it = m_proviso_map.find(MakeIndex(questID, npcID));
	if (it != m_proviso_map.end())
		return it->second;
	return NULL;
}

// OFFSET: 0x00739177
// FUNCTION: fn_20791
bool CQuestProviso2::SetHomunLevel(unsigned long questID, unsigned long npcID, int minLv, int maxLv)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso != NULL)
	{
		proviso->t_homun_maxLv = (short)maxLv;
		proviso->t_homun_minLv = (short)minLv;
		return true;
	}
	return false;
}

// OFFSET: 0x00739153
// FUNCTION: fn_20790
bool CQuestProviso2::SetEvolution(unsigned long questID, unsigned long npcID, int evolution)
{
	TPROVISO* proviso = SelectProviso(questID, npcID);
	if (proviso != NULL)
	{
		proviso->t_homun_evolution = (short)evolution;
		return true;
	}
	return false;
}
