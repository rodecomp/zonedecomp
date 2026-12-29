// CPCQuestEvent's database half (PCQuestEventDB.cpp, base build PDB): a player's quests written through the async DB
// works (insert, update, erase) and loaded back from the logon work's list.
#include "stdafx.h"
#include "CPCQuestEvent.h"
#include "PC.h"
#include "QuestEventInfo.h"
#include "ObjectRecycleMgr.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/InsertQuestDBWork.h"
#include "AsyncDBWork/UpdateQuestDBWork.h"
#include "AsyncDBWork/EraseQuestDBWork.h"
#include "NCriticalErrorLog.h"

namespace
{
	struct HuntSlot
	{
		int mobGID;
		short count;
	};
	struct HuntSlotEx
	{
		__int64 ident;
		short count;
	};
}

// OFFSET: 0x006BDD8A
// FUNCTION: fn_17513
bool CPCQuestEvent::AsyncDBRenewal_LoadQuest(std::list<CLogonPermitADBWork::CQuestEventData::tQuest>& in_list)
{
	while (!in_list.empty())
	{
		CLogonPermitADBWork::CQuestEventData::tQuest quest = in_list.front();
		in_list.pop_front();
		if (!this->InsertQuest(quest.m_qid, quest.m_active, quest.m_complete))
			return false;
		if (!quest.m_complete)
		{
			this->Add_HuntingMission(quest.m_qid, quest.m_hunt_1_mob, quest.m_hunt_1_count);
			this->Add_HuntingMission(quest.m_qid, quest.m_hunt_2_mob, quest.m_hunt_2_count);
			this->Add_HuntingMission(quest.m_qid, quest.m_hunt_3_mob, quest.m_hunt_3_count);
			if (!this->Add_TimeMission(quest.m_qid, quest.m_playTime))
				return false;
		}
	}
	this->SendAllQuest();
	return true;
}

// OFFSET: 0x006BDE29
// FUNCTION: fn_17514
bool CPCQuestEvent::AsyncDBRenewal_LoadQuest_EX(std::list<CLogonPermitADBWork::CQuestExData::tQuest>& in_list)
{
	while (!in_list.empty())
	{
		CLogonPermitADBWork::CQuestExData::tQuest quest = in_list.front();
		in_list.pop_front();
		if (!this->InsertQuest(quest.m_qid, quest.m_active, quest.m_complete))
			return false;
		if (!quest.m_complete)
		{
			this->Add_HuntingMissionEx(quest.m_qid, quest.m_hunt_1_target, quest.m_hunt_1_count);
			this->Add_HuntingMissionEx(quest.m_qid, quest.m_hunt_2_target, quest.m_hunt_2_count);
			this->Add_HuntingMissionEx(quest.m_qid, quest.m_hunt_3_target, quest.m_hunt_3_count);
			if (!this->Add_TimeMission(quest.m_qid, quest.m_playTime))
				return false;
		}
	}
	this->SendAllQuest();
	return true;
}

// 0x6be19d: a quest with a hunt that goes by an option is saved in the extended table, with the hunts' numbers
// OFFSET: 0x006BE19D
// FUNCTION: fn_17523
int CPCQuestEvent::Insert_Quest_DB(unsigned long in_QuestID)
{
	std::map<unsigned long, CQuestEventInfo*>::iterator iter = m_map.find(in_QuestID);
	if (iter == m_map.end())
		return 1;
	CQuestEventInfo* info = iter->second;
	if (info == NULL)
		return -1;
	HuntSlot hunt[3] = { 0 };
	HuntSlotEx huntEx[3] = { 0 };
	const unsigned long questID = info->m_qID;
	const bool isActive = info->m_active;
	const short active = isActive;
	const long playTime = info->GetPlayStartTime();
	bool isEx = false;
	std::list<__int64> idents;
	m_hunt_relation.SelectPrimaryKeyForgineKey(questID, idents);
	if (idents.size() > 3)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 408, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 409,
			"[QuestEx] fail GID %d QID %d ", m_owner != NULL ? m_owner->GetCharacterID() : 0, in_QuestID);
		return -1;
	}
	for (unsigned int i = 0; i < _countof(hunt); ++i)
	{
		if (i >= _countof(huntEx) || idents.empty())
			break;
		const __int64 ident = idents.front();
		idents.pop_front();
		CHuntInfo* hunting = m_huntMgr.Get(ident);
		if (hunting == NULL)
			return -1;
		if (hunting->GetMobGID() != 0)
		{
			hunt[i].mobGID = hunting->GetMobGID();
			hunt[i].count = (short)hunting->GetCount();
		}
		else if (hunting->GetFlag() == 0 && hunting->GetMinLevel() == 0 && hunting->GetMaxLevel() == 0)
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 466,
				"[QuestEx] fail GID %d QID %d ", m_owner != NULL ? m_owner->GetCharacterID() : 0, in_QuestID);
		else
		{
			isEx = true;
			huntEx[i].ident = hunting->GetHuntIdent();
			huntEx[i].count = (short)hunting->GetCount();
		}
	}

	if (isEx)
	{
		CInsertQuestDBWorkEX* work = CObjectRecycleMgr<CInsertQuestDBWorkEX>::Instance()->Get();
		if (work == NULL)
			return -1;
		work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), questID, active, 0, huntEx[0].ident,
			huntEx[0].count, huntEx[1].ident, huntEx[1].count, huntEx[2].ident, huntEx[2].count, playTime);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertQuestDBWorkEX>::Instance()->Put(work);
			return -1;
		}
	}
	else
	{
		CInsertQuestDBWork* work = CObjectRecycleMgr<CInsertQuestDBWork>::Instance()->Get();
		if (work == NULL)
			return -1;
		work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), questID, active, 0, hunt[0].mobGID,
			hunt[0].count, hunt[1].mobGID, hunt[1].count, hunt[2].mobGID, hunt[2].count, playTime);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertQuestDBWork>::Instance()->Put(work);
			return -1;
		}
	}
	return 1;
}

// OFFSET: 0x006BDF2E
// FUNCTION: fn_17516
void CPCQuestEvent::Erase_QuestEx_DB(unsigned long in_QuestID)
{
	CEraseQuestDBWorkEX* work = CObjectRecycleMgr<CEraseQuestDBWorkEX>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), in_QuestID);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
			CObjectRecycleMgr<CEraseQuestDBWorkEX>::Instance()->Put(work);
	}
}

// 0x6be46d
// OFFSET: 0x006BE46D
// FUNCTION: fn_17524
void CPCQuestEvent::Update_Quest_DB()
{
	for (std::map<unsigned long, CQuestEventInfo*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		CQuestEventInfo* info = iter->second;
		if (info == NULL || !info->m_isUpdate)
			continue;
		HuntSlot hunt[3] = { 0 };
		HuntSlotEx huntEx[3] = { 0 };
		const unsigned long questID = info->m_qID;
		const bool active = info->m_active;
		const long playTime = info->GetPlayStartTime();
		const bool complete = info->m_complete;
		bool isMob = false;
		bool isEx = false;
		std::list<__int64> idents;
		m_hunt_relation.SelectPrimaryKeyForgineKey(questID, idents);
		if (idents.size() > 3)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 719, 4, timeGetTime());
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 720,
				"[QuestEx] fail GID %d QID %d ", m_owner != NULL ? m_owner->GetCharacterID() : 0, questID);
			return;
		}
		for (unsigned int i = 0; i < _countof(hunt); ++i)
		{
			if (i >= _countof(huntEx) || idents.empty())
				break;
			const __int64 ident = idents.front();
			idents.pop_front();
			CHuntInfo* hunting = m_huntMgr.Get(ident);
			if (hunting == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 743,
					"[QuestEx] GID:%d  QID:%d", m_owner->GetCharacterID(), questID);
				return;
			}
			if (hunting->GetMobGID() != 0)
			{
				if (isEx == true)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 790,
						"[QuestEx] fail at Update_Quest_DB_EX QID: %d has complex huntlist", questID);
				isMob = true;
				hunt[i].mobGID = hunting->GetMobGID();
				hunt[i].count = (short)hunting->GetCount();
			}
			else if (hunting->GetFlag() == 0 && hunting->GetMinLevel() == 0 && hunting->GetMaxLevel() == 0)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 811,
					"[QuestEx] fail at Update_Quest_DB_EX QID: %d has unvalid huntlistID: %I64d", questID,
					hunting->GetHuntIdent());
			else
			{
				if (isMob == true)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquesteventdb.cpp", 800,
						"[QuestEx] fail at Update_Quest_DB_EX QID: %d has complex huntlist", questID);
				isEx = true;
				huntEx[i].ident = hunting->GetHuntIdent();
				huntEx[i].count = (short)hunting->GetCount();
			}
		}

		if (isEx)
		{
			CUpdateQuestDBWorkEX* work = CObjectRecycleMgr<CUpdateQuestDBWorkEX>::Instance()->Get();
			if (work == NULL)
				return;
			work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), questID, complete, active,
				huntEx[0].ident, huntEx[0].count, huntEx[1].ident, huntEx[1].count, huntEx[2].ident, huntEx[2].count,
				playTime);
			if (!NAsyncDBMgr::GetObj()->RequestWork(work))
			{
				CObjectRecycleMgr<CUpdateQuestDBWorkEX>::Instance()->Put(work);
				return;
			}
			continue;
		}
		CUpdateQuestDBWork* work = CObjectRecycleMgr<CUpdateQuestDBWork>::Instance()->Get();
		if (work == NULL)
			return;
		work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), questID, complete, active,
			hunt[0].mobGID, hunt[0].count, hunt[1].mobGID, hunt[1].count, hunt[2].mobGID, hunt[2].count, playTime);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CUpdateQuestDBWork>::Instance()->Put(work);
			return;
		}
	}
}

// OFFSET: 0x006BDED5
// FUNCTION: fn_17515
void CPCQuestEvent::Erase_Quest_DB(unsigned long in_QuestID)
{
	CEraseQuestDBWork* work = CObjectRecycleMgr<CEraseQuestDBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), in_QuestID);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
			CObjectRecycleMgr<CEraseQuestDBWork>::Instance()->Put(work);
	}
}

