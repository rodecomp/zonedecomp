// CPCQuestEvent: a player's quest log (hunting and timed missions, completion, the quest lists sent to the client).
// Logic checked against the cut; the quest packets are built here as packed structs (no packet header has them).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "AegisChanges.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "ExpParameter.h"
#include "CPCQuestEvent.h"
#include "QuestEventInfo.h"
#include "CRecycleQuestEventObjectMgr.h"
#include "QuestEventMgr.h"
#include "Actor.h"
#include "ActorScheduler.h"
#include "MapRes.h"
#include "NCriticalErrorLog.h"
#include "CVarLenPacketPtr.h"
#include "CMonParameterFlagger.h"
#include "MonParameterMgr.h"
#include <new>
#include <map>
#include <list>
#include <vector>
#include <string>
#include <string.h>
#include <time.h>

#pragma pack(push, 1)
struct ALL_QUEST_LIST2_INFO  // 15 bytes
{
	unsigned long questID;
	unsigned char active;
	long startTime;
	long endTime;
	short huntCount;
};

struct PACKET_ZC_ALL_QUEST_LIST2  // 8 bytes, then the quests
{
	short PacketType;
	short PacketLength;
	int QuestCount;
};

struct PACKET_ZC_HUNTING_QUEST_INFO  // 4 bytes, then PACKET_QUEST_HUNT_PROGRESS entries
{
	short PacketType;
	short PacketLength;
};

struct MISSION_HUNT_INFO  // 48 bytes, in packet 0xaff
{
	__int64 huntIdent;
	unsigned int flag;
	unsigned long mobGID;
	unsigned short minLevel;
	unsigned short maxLevel;
	short huntCount;
	short maxCount;
	char mobName[24];
};

struct PACKET_QUEST_ID  // ZC_DEL_QUEST
{
	short id;
	unsigned long questID;
};

struct PACKET_QUEST_ACTIVE  // ZC_ACTIVE_QUEST
{
	short id;
	unsigned long questID;
	unsigned char active;
};

struct PACKET_QUEST_HUNT_PROGRESS  // one entry of ZC_HUNTING_QUEST_INFO and ZC_UPDATE_MISSION_HUNT
{
	unsigned long questID;
	unsigned long mobGID;
	unsigned short maxCount;
	short count;
};

struct PACKET_QUEST_HUNT_PROGRESS_EX  // one entry of packet 0xafe
{
	unsigned long questID;
	__int64 huntIdent;
	unsigned short maxCount;
	short count;
};

struct PACKET_UPDATE_MISSION_HUNT_HEAD  // ZC_UPDATE_MISSION_HUNT header, followed by PACKET_QUEST_HUNT_PROGRESS entries
{
	short packetType;
	short packetLength;
	short count;
};

struct PACKET_ADD_QUEST_HUNT  // 0x2e bytes
{
	__int64 huntIdent;
	unsigned int flag;
	unsigned long mobGID;
	unsigned short minLevel;
	unsigned short maxLevel;
	short count;
	char mobName[24];
};

struct PACKET_ADD_QUEST  // ZC_ADD_QUEST, 0x6b bytes (ASB7's 0xb0c: 0x9b)
{
	short id;
	unsigned long questID;
	unsigned char active;
	long startTime;
	long endTime;
	short huntCount;
	PACKET_ADD_QUEST_HUNT hunt[3];
};
#pragma pack(pop)

namespace
{
class lcMyQuestData
{
public:
	lcMyQuestData() { memset(&info, 0, sizeof(info)); }
	// OFFSET: 0x006BC107
	// FUNCTION: fn_17471
	virtual ~lcMyQuestData() {}

	ALL_QUEST_LIST2_INFO info;
	std::vector<MISSION_HUNT_INFO> huntingInfo;
};

class CTask_SchedulerSendAllQuest : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x006BC14C
	// FUNCTION: fn_17472
	virtual bool operator()(CActor* in_cpActor)
	{
		if (m_AllQuestDataList.size() <= m_SendCompleteCnt)
			return true;
		// the packet is a CVarLenPacketPtr (base EH map: state 0 its destructor, state 1 the vector's, after reserve)
		CVarLenPacketPtr<PACKET_ZC_ALL_QUEST_LIST2, 0x1f0e> packet;
		packet->PacketType = 0xaff;
		int count = 0;
		for (std::vector<lcMyQuestData>::iterator it = m_AllQuestDataList.begin() + m_SendCompleteCnt;
			it != m_AllQuestDataList.end() && count <= 0x32; ++it, ++count)
		{
			const lcMyQuestData& d = *it;
			packet.add((unsigned char*)&d.info, sizeof(d.info));
			if (d.huntingInfo.size() != 0)
				packet.add((unsigned char*)&d.huntingInfo[0], (int)(d.huntingInfo.size() * sizeof(MISSION_HUNT_INFO)));
		}
		packet->QuestCount = count;
		packet->PacketLength = (short)packet.size();
		((CPC*)in_cpActor)->ForceSend(packet->PacketLength, packet);
		m_SendCompleteCnt += count;
		m_Time = timeGetTime() + 10;
		return false;
	}
	CTask_SchedulerSendAllQuest(unsigned long in_time, std::vector<lcMyQuestData>& io_list)
		: CTask(0x5f, in_time), m_SendCompleteCnt(0)
	{
		m_AllQuestDataList.swap(io_list);
		m_Time = timeGetTime();
	}
	// OFFSET: 0x006BBFD7
	// FUNCTION: fn_17467
	virtual ~CTask_SchedulerSendAllQuest() {}

	std::vector<lcMyQuestData> m_AllQuestDataList;
	size_t m_SendCompleteCnt;
};
}  // namespace

// OFFSET: 0x006BBDEB
// FUNCTION: fn_17461
TQUEST_HUNT::TQUEST_HUNT()
{
}

// OFFSET: 0x006BC069
// FUNCTION: fn_17469
TQUEST_HUNT::~TQUEST_HUNT()
{
}

// OFFSET: 0x006BBD2D
// FUNCTION: fn_17459
CPCQuestEvent::CPCQuestEvent() { Reset(); }

// OFFSET: 0x006BBF4A
// FUNCTION: fn_17466
CPCQuestEvent::~CPCQuestEvent() { Reset(); }

// OFFSET: 0x006BD160
// FUNCTION: fn_17501
void CPCQuestEvent::Reset()
{
	m_isUpdateData = false;
	for (std::map<unsigned long, CQuestEventInfo*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
		if (it->second)
			CRecycleQuestEventObjectMgr::GetObj()->FreeQuestEventInfo(it->second);
	m_map.clear();
	m_hunt_relation.Clear();
	m_huntIndex.Clear();
	m_huntMgr.Reset();
	m_huntIndexEx.Clear();
	m_owner = 0;
}

// OFFSET: 0x006BCC13
// FUNCTION: fn_17494
bool CPCQuestEvent::InIt(CPC* in_pc)
{
	Reset();
	if (!in_pc)
		return false;
	m_owner = in_pc;
	return true;
}

// OFFSET: 0x006BCC33
// FUNCTION: fn_17495
bool CPCQuestEvent::InsertQuest(unsigned int in_questID, bool in_active, bool in_complete)
{
	std::map<unsigned long, CQuestEventInfo*>::iterator it;
	it = m_map.find(in_questID);
	if (it != m_map.end())
		return false;
	if (!g_questEventMgr.IsQuest(in_questID))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 102, "Not Registered qid %d", in_questID);
		return false;
	}
	CQuestEventInfo* info = CRecycleQuestEventObjectMgr::GetObj()->AllocQuestEventInfo();
	if (!info)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 110, "Memory Alloc Fail!!(q_11) \n");
		return false;
	}
	info->Initialize();
	info->m_active = in_active;
	info->m_complete = in_complete;
	info->m_qID = in_questID;
	m_map.insert(std::make_pair((unsigned long)in_questID, info));
	return true;
}

// OFFSET: 0x006BC7B5
// FUNCTION: fn_17486
CQuestEventInfo* CPCQuestEvent::FindQuestInfo(unsigned long in_questID)
{
	if (in_questID >= 1)
	{
		std::map<unsigned long, CQuestEventInfo*>::iterator it;
		it = m_map.find(in_questID);
		if (it != m_map.end() && it->second && !it->second->m_complete)
			return it->second;
	}
	return 0;
}

// OFFSET: 0x006BC77D
// FUNCTION: fn_17485
CQuestEventInfo* CPCQuestEvent::FindCompleteQuestInfo(unsigned long in_questID)
{
	std::map<unsigned long, CQuestEventInfo*>::iterator it;
	it = m_map.find(in_questID);
	if (it != m_map.end() && it->second && it->second->m_complete == true)
		return it->second;
	return 0;
}

// OFFSET: 0x006BC769
// FUNCTION: fn_17484
bool CPCQuestEvent::FindCompleteQuest(unsigned long in_questID) { return FindCompleteQuestInfo(in_questID) ? true : false; }

// OFFSET: 0x006BCD49
// FUNCTION: fn_17497
bool CPCQuestEvent::IsQuest(unsigned long in_questID)
{
	std::map<unsigned long, CQuestEventInfo*>::iterator it;
	it = m_map.find(in_questID);
	if (it == m_map.end())
		return false;
	if (it->second->m_complete == true)
		return false;
	return true;
}

// OFFSET: 0x006BD5C2
// FUNCTION: fn_17505
bool CPCQuestEvent::SetCompleteQuest(unsigned long in_questID)
{
	CQuestEventInfo* info = FindQuestInfo(in_questID);
	if (!info)
		return false;
	info->m_complete = true;
	info->m_isUpdate = true;
	return true;
}

// OFFSET: 0x006BC3BB
// FUNCTION: fn_17478
bool CPCQuestEvent::Add_HuntingMission(unsigned long in_questID, unsigned long in_mobGID, int in_count)
{
	if (in_questID < 1 || in_mobGID < 1)
		return false;
	if (!FindQuestInfo(in_questID))
		return false;
	QUEST_HUNT_IDENT ident = g_questEventMgr.GetMissionIdent(in_questID, in_mobGID);
	if (ident < 1)
		return false;
	if (m_hunt_relation.GetFoegineKey(ident) < 1)
		return false;
	int maxCount = g_questEventMgr.GetMobMaxCount(in_questID, in_mobGID);
	CHuntInfo* h = m_huntMgr.Get(ident);
	if (!h)
		return false;
	h->SetMission(ident, in_questID, in_mobGID, maxCount, in_count);
	m_huntIndex.AddHuntList(in_questID, in_mobGID, ident);
	m_hunt_relation.InsertRelation(ident, in_questID);
	return true;
}

// a hunt that goes by flags or levels
// OFFSET: 0x006BC483
// FUNCTION: fn_17479
bool CPCQuestEvent::Add_HuntingMissionEx(unsigned long in_questID, __int64 in_huntIdent, int in_count)
{
	if (in_questID < 1 || 0 == in_huntIdent)
		return false;
	if (!FindQuestInfo(in_questID))
		return false;
	if (m_hunt_relation.GetFoegineKey(in_huntIdent) < 1)
		return false;
	CHuntInfo* h = m_huntMgr.Get(in_huntIdent);
	if (!h)
		return false;
	const int maxCount = g_questEventMgr.GetMaxCountByIdent(in_questID, in_huntIdent);
	const TDATA_HUNT* hunt = g_questEventMgr.GetHunt(in_questID, in_huntIdent);
	if (!hunt || (hunt->flag == 0 && 0 == hunt->minLevel && 0 == hunt->maxLevel))
		return false;
	h->SetMissionEx(in_huntIdent, in_questID, 0, hunt->minLevel, hunt->maxLevel, hunt->flag, maxCount, in_count);
	m_hunt_relation.InsertRelation(in_huntIdent, in_questID);
	m_huntIndexEx.Insert(in_huntIdent, in_questID);
	return true;
}

// OFFSET: 0x006BC56A
// FUNCTION: fn_17480
bool CPCQuestEvent::Add_TimeMission(unsigned long in_questID, long in_startTime)
{
	CQuestEventInfo* info = FindQuestInfo(in_questID);
	if (info)
	{
		unsigned long t;
		if (g_questEventMgr.IsFixedTime(in_questID) == true)
			t = g_questEventMgr.GetFixedPlayTime(in_questID, in_startTime);
		else
			t = g_questEventMgr.GetMissionPlayTime(in_questID);
		if (t != 0)
			info->SetPlayTime(in_startTime, t, true);
		return true;
	}
	return false;
}

// OFFSET: 0x006BC6BE
// FUNCTION: fn_17483
void CPCQuestEvent::DeleteHuntList(unsigned long in_questID)
{
	std::list<QUEST_HUNT_IDENT_U> keys;
	m_hunt_relation.SelectPrimaryKeyForgineKey(in_questID, keys);
	while (!keys.empty())
	{
		QUEST_HUNT_IDENT_U ident = keys.front();
		keys.pop_front();
		CHuntInfo* h = m_huntMgr.Get(ident);
		if (h && h->GetMobGID() != 0)
			m_huntIndex.EraseHuntIdent(h->GetMobGID(), in_questID, ident);
	}
	m_huntIndexEx.EraseQuest(in_questID);
	m_hunt_relation.DeleteFromForeginKey(in_questID);
}

// OFFSET: 0x006BCB27
// FUNCTION: fn_17493
int CPCQuestEvent::GetQuestState(unsigned long in_questID)
{
	if (in_questID < 1)
		return 0;
	std::map<unsigned long, CQuestEventInfo*>::iterator it;
	it = m_map.find(in_questID);
	if (it == m_map.end())
		return 0;
	if (it->second == NULL)
		return 0;
	bool complete = it->second->m_complete;
	if (complete)
		return 3;
	if (it->second->m_isTimeMission == true)
	{
		const long end = it->second->GetPlayEndingTime();
		const long now = (long)_time32(0);
		return now >= end ? 2 : 1;
	}
	std::list<QUEST_HUNT_IDENT_U> keys;
	m_hunt_relation.SelectPrimaryKeyForgineKey(in_questID, keys);
	if (keys.empty())
		return 1;
	if (complete == 1)
		return 3;
	while (!keys.empty())
	{
		QUEST_HUNT_IDENT_U ident = keys.front();
		keys.pop_front();
		CHuntInfo* h = m_huntMgr.Get(ident);
		if (h && !h->GetCompleteHunting())
			return 1;
	}
	return 2;
}

// OFFSET: 0x006BCD03
// FUNCTION: fn_17496
int CPCQuestEvent::IsBeginQuest(unsigned long in_questID)
{
	if (in_questID < 1)
		return 0;
	int state = 0;
	std::map<unsigned long, CQuestEventInfo*>::iterator it;
	it = m_map.find(in_questID);
	if (it != m_map.end())
	{
		CQuestEventInfo* info = it->second;
		if (info == NULL)
			return 0;
		state = info->m_complete + 1;
	}
	return state;
}

// OFFSET: 0x006BC5C5
// FUNCTION: fn_17481
int CPCQuestEvent::CheckQuest_Hunting(unsigned long in_questID)
{
	if (FindCompleteQuest(in_questID) == true)
		return 3;
	if (!FindQuestInfo(in_questID))
		return 0;
	std::list<QUEST_HUNT_IDENT_U> keys;
	m_hunt_relation.SelectPrimaryKeyForgineKey(in_questID, keys);
	while (!keys.empty())
	{
		QUEST_HUNT_IDENT_U ident = keys.front();
		keys.pop_front();
		CHuntInfo* h = m_huntMgr.Get(ident);
		if (h && !h->GetCompleteHunting())
			return 1;
	}
	return 2;
}

// OFFSET: 0x006BC66B
// FUNCTION: fn_17482
int CPCQuestEvent::CheckQuest_PlayTime(unsigned long in_questID)
{
	if (FindCompleteQuest(in_questID) == true)
		return 3;
	CQuestEventInfo* info = FindQuestInfo(in_questID);
	if (!info || info->m_isTimeMission != true)
		return 0;
	long now = (long)_time32(0);
	long end = info->GetPlayEndingTime();
	return (now >= end) + 1;
}

// OFFSET: 0x006BCDD0
// FUNCTION: fn_17499
int CPCQuestEvent::OnMessage(int in_msg, int in_a, int in_b)
{
	m_isUpdateData = true;
	int result = -1;
	switch (in_msg)
	{
	case 5: result = FuncCompleteQuest(in_a); break;
	case 6: result = FuncEraseQuest(in_a); break;
	case 7: result = FuncSetQuest(in_a); break;
	case 8: result = FuncChangQuest(in_a, in_b); break;
	case 9: result = FuncCompleteQuest_Between(in_a, in_b); break;
	case 10: result = FuncRecall_ComplereQuest(in_a); break;
	}
	if (m_owner->GetMapRes() != NULL)
		m_owner->GetMapRes()->Insert_QuestArlimiCheck(m_owner->GetAccountID());
	return result;
}

// OFFSET: 0x006BCAE5
// FUNCTION: fn_17492
int CPCQuestEvent::FuncSetQuest(unsigned long in_questID)
{
	if (in_questID < 1)
		return 0;
	if (FindCompleteQuest(in_questID) == true)
		return 3;
	if (!g_questEventMgr.IsQuest(in_questID))
		return 0;
	return AddQuest(in_questID);
}

// OFFSET: 0x006BC307
// FUNCTION: fn_17477
int CPCQuestEvent::AddQuest(unsigned long in_questID)
{
	if (in_questID < 1)
		return 0;
	if (IsQuest(in_questID) == true)
		return 2;
	CQuestEventInfo* info = CRecycleQuestEventObjectMgr::GetObj()->AllocQuestEventInfo();
	if (info != NULL)
	{
		m_map.insert(std::make_pair(in_questID, info));
		if (!SetQuestDefalultInfo(in_questID, info))
		{
		CRecycleQuestEventObjectMgr::GetObj()->FreeQuestEventInfo(info);
		m_map.erase(in_questID);
			return -1;
		}
		Insert_Quest_DB(in_questID);
		info->m_isUpdate = true;
		SendQuest(in_questID, info);
		SendHuntingQuest(false, in_questID);
		return 1;
	}
	return -1;
}

// OFFSET: 0x006BD5E3
// FUNCTION: fn_17506
bool CPCQuestEvent::SetQuestDefalultInfo(unsigned int in_questID, CQuestEventInfo* in_info)
{
	if (!in_info)
		return false;
	TQUEST_MISSION m;
	if (!g_questEventMgr.GetQuest(in_questID, &m))
		return false;
	in_info->m_qID = in_questID;
	in_info->m_active = true;
	in_info->m_complete = false;
	long start = (long)_time32(0);
	unsigned long playTime = m.time;
	if (m.fixedTime.kind > 0)
		playTime = g_questEventMgr.GetFixedPlayTime(in_questID, start);
	if (playTime > 0)
		in_info->SetPlayTime(start, playTime, true);
	else
		in_info->SetPlayTime(0, 0, false);
	for (int i = 0; i < m.hunt_count; ++i)
	{
		if (m.hunt[i].mobIdent != 0)
		{
			if (!Add_HuntingMission(m.questID, m.hunt[i].mobIdent, 0))
				return false;
		}
		else if (m.hunt[i].flag != 0 || m.hunt[i].minLevel != 0 || m.hunt[i].maxLevel != 0)
		{
			if (!Add_HuntingMissionEx(m.questID, m.hunt[i].huntIdent, 0))
				return false;
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 722,
				"[QuestEx]fail at SetQuestDefalultInfo when QID: %d # %d huntlist", in_questID, i);
			return false;
		}
	}
	return true;
}

// OFFSET: 0x006BC845
// FUNCTION: fn_17488
bool CPCQuestEvent::FuncCompleteQuest(unsigned long in_questID)
{
	SetCompleteQuest(in_questID);
	PACKET_QUEST_ID pkt = {0};
	pkt.id = 0x2b4;
	pkt.questID = in_questID;
	if (m_owner)
		m_owner->Send(sizeof(pkt), (const char*)&pkt);
	return true;
}

// OFFSET: 0x006BC8E2
// FUNCTION: fn_17490
bool CPCQuestEvent::FuncEraseQuest(unsigned long in_questID)
{
	PACKET_QUEST_ID pkt = {0};
	CQuestEventInfo* info = FindQuestInfo(in_questID);
	if (info)
	{
		DeleteHuntList(in_questID);
		info->ClearQuest();
		TQUEST_MISSION m;
		if (!g_questEventMgr.GetQuest(in_questID, &m))
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 836,
				"[QuestEx] fail at FuncEraseQuest No quest info in g_questEventMgr QID: %d", in_questID);
			return false;
		}
		bool isEx = false;
		for (int i = 0; i < m.hunt_count; ++i)
		{
			if (m.hunt[i].mobIdent != 0)
				continue;
			if (m.hunt[i].flag != 0 || m.hunt[i].minLevel != 0 || m.hunt[i].maxLevel != 0)
				isEx = true;
			else
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 915,
					"[QuestEx] unexpected data with QID: %d # %d huntlist", in_questID, i);
		}
		if (isEx)
			Erase_QuestEx_DB(in_questID);
		else
		Erase_Quest_DB(in_questID);
		pkt.id = 0x2b4;
		pkt.questID = in_questID;
		if (m_owner)
			m_owner->Send(sizeof(pkt), (const char*)&pkt);
		CRecycleQuestEventObjectMgr::GetObj()->FreeQuestEventInfo(info);
		m_map.erase(in_questID);
	}
	return true;
}

// OFFSET: 0x006BC7F4
// FUNCTION: fn_17487
bool CPCQuestEvent::FuncChangQuest(unsigned long in_oldQuest, unsigned long in_newQuest)
{
	if (IsQuest(in_oldQuest) == true && FindCompleteQuest(in_newQuest) != true && g_questEventMgr.IsQuest(in_newQuest))
	{
		FuncEraseQuest(in_oldQuest);
		AddQuest(in_newQuest);
		return true;
	}
	return false;
}

// OFFSET: 0x006BC87D
// FUNCTION: fn_17489
bool CPCQuestEvent::FuncCompleteQuest_Between(unsigned long in_from, unsigned long in_to)
{
	// base: false only when from is 0 and below to (the || reads as && there); from > to returns true
	if (in_from < 1 && in_from < in_to)
		return false;
	for (unsigned long q = in_from; q < in_to + 1; ++q)
	{
		if (IsQuest(q) == true)
			FuncCompleteQuest(q);
		else if (!FindCompleteQuest(q) && g_questEventMgr.IsQuest(q) == true)
			SetCompleteQuest(q);
	}
	return true;
}

// OFFSET: 0x006BCA98
// FUNCTION: fn_17491
bool CPCQuestEvent::FuncRecall_ComplereQuest(unsigned long in_questID)
{
	CQuestEventInfo* info = FindCompleteQuestInfo(in_questID);
	if (info && info->m_complete == true)
	{
		SetQuestDefalultInfo(in_questID, info);
		info->m_complete = false;
		info->m_isUpdate = true;
		SendQuest(in_questID, info);
		SendHuntingQuest(false, in_questID);
	}
	return true;
}

// OFFSET: 0x006BD1DD
// FUNCTION: fn_17503
void CPCQuestEvent::SendHuntingQuest(bool in_isAll, unsigned long in_questID)
{
	CVarLenPacketPtr<PACKET_ZC_HUNTING_QUEST_INFO, 0x4b0> packet;
	packet->PacketType = HEADER_ZC_HUNTING_QUEST_INFO;  // HEADER_ZC_HUNTING_QUEST_INFO
	if (in_isAll == true)  // as in ASB7. Both callers pass false here, so the exe keeps nothing of it but its unwind state
	{
		for (std::map<unsigned long, CQuestEventInfo*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
		{
			const unsigned long questID = it->first;
			CQuestEventInfo* info = it->second;
			if (info == NULL || info->IsComplete() == true)
				continue;
			std::list<QUEST_HUNT_IDENT_U> keys;
			m_hunt_relation.SelectPrimaryKeyForgineKey(questID, keys);
			for (std::list<QUEST_HUNT_IDENT_U>::iterator k = keys.begin(); k != keys.end(); ++k)
			{
				CHuntInfo* h = m_huntMgr.Get(*k);
				if (h == NULL)
					continue;
				PACKET_QUEST_HUNT_PROGRESS e = {0};
				e.questID = h->GetQuestID();
				e.mobGID = h->GetMobGID();
				e.maxCount = (unsigned short)h->GetMaxCount();
				e.count = (short)h->GetCount();
				packet.add((unsigned char*)&e, sizeof(e));
			}
		}
	}
	else
	{
		std::map<unsigned long, CQuestEventInfo*>::iterator it;
		it = m_map.find(in_questID);
		if (it == m_map.end())
			return;
		CQuestEventInfo* info = it->second;
		if (info == NULL || info->IsComplete() == true)
			return;
		std::list<QUEST_HUNT_IDENT_U> keys;
		m_hunt_relation.SelectPrimaryKeyForgineKey(in_questID, keys);
		for (std::list<QUEST_HUNT_IDENT_U>::iterator k = keys.begin(); k != keys.end(); ++k)
		{
			CHuntInfo* h = m_huntMgr.Get(*k);
			if (h == NULL)
				continue;
			PACKET_QUEST_HUNT_PROGRESS e = {0};
			e.questID = h->GetQuestID();
			e.mobGID = h->GetMobGID();
			e.maxCount = (unsigned short)h->GetMaxCount();
			e.count = (short)h->GetCount();
			packet.add((unsigned char*)&e, sizeof(e));
		}
	}
	const unsigned int length = packet.GetVector().size();
	if (length > 4)
	{
		packet->PacketLength = (short)length;
		m_owner->ForceSend(packet->PacketLength, packet);
	}
}

// OFFSET: 0x006BD3DE
// FUNCTION: fn_17504
bool CPCQuestEvent::SendQuest(unsigned int in_questID, CQuestEventInfo* in_info)
{
	if (in_questID >= 1 && IsQuest(in_questID))
	{
		if (in_info == NULL || in_info->m_qID != in_questID)
			in_info = FindQuestInfo(in_questID);
		if (in_info != NULL)
	{
		PACKET_ADD_QUEST pkt;
			memset(&pkt.startTime, 0, sizeof(pkt) - offsetof(PACKET_ADD_QUEST, startTime));
			pkt.id = 0xb0c;
		pkt.questID = in_questID;
		pkt.active = in_info->m_active;
		TQUEST_MISSION m;
			if (!g_questEventMgr.GetQuest(in_questID, &m))
				return false;
			if (in_info->IsTimeMission() == true)
			{
				pkt.startTime = (long)_time32(0);
				pkt.endTime = in_info->GetPlayEndingTime();
			}
			else
			{
				pkt.startTime = 0;
				pkt.endTime = 0;
			}
			int i = 0;
			for (; i < m.hunt_count; ++i)
			{
				pkt.hunt[i].huntIdent = m.hunt[i].huntIdent;
				pkt.hunt[i].mobGID = m.hunt[i].mobIdent;
				pkt.hunt[i].flag = m.hunt[i].flag;
				pkt.hunt[i].minLevel = m.hunt[i].minLevel;
				pkt.hunt[i].maxLevel = m.hunt[i].maxLevel;
				pkt.hunt[i].count = 0;
				_snprintf_s(pkt.hunt[i].mobName, sizeof(pkt.hunt[i].mobName), _TRUNCATE, "%s", m.hunt[i].mobName.c_str());
			}
			pkt.huntCount = (short)i;
			if (m_owner)
			{
				m_owner->Send(sizeof(pkt), (const char*)&pkt);
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x006BE941
// FUNCTION: fn_17539
__int64 MakeQuestHuntIdent(unsigned long questID, int index)
{
	return ((unsigned __int64)((index + 1) & 0xff) << 32) | questID;
}

// OFFSET: 0x006BD1CC
// FUNCTION: fn_17502
bool CPCQuestEvent::SendAllQuest()
{
	if (!m_owner)
		return false;
	OnScheduler_SendAllQuest();
	return true;
}

// OFFSET: 0x006BCE66
// FUNCTION: fn_17500
void CPCQuestEvent::OnScheduler_SendAllQuest()
{
	std::vector<lcMyQuestData> list;
	for (std::map<unsigned long, CQuestEventInfo*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		CQuestEventInfo* info = it->second;
		if (!info || info->m_complete == true)
			continue;
		lcMyQuestData d;
		d.info.questID = info->m_qID;
		d.info.active = info->m_active;
		if (info->m_isTimeMission == true)
		{
			d.info.startTime = (long)_time32(0);
			d.info.endTime = info->GetPlayEndingTime();
		}
		std::vector<QUEST_HUNT_IDENT_U> keys = m_hunt_relation.SelectPrimaryKeyForgineKey(info->m_qID);
		for (std::vector<QUEST_HUNT_IDENT_U>::iterator kit = keys.begin(); kit != keys.end(); ++kit)
		{
			CHuntInfo* h = m_huntMgr.Get(*kit);
			if (!h)
				continue;
			MISSION_HUNT_INFO mi = {0};
			mi.huntIdent = h->GetHuntIdent();
			mi.flag = h->GetFlag();
			mi.mobGID = h->GetMobGID();
			mi.minLevel = h->GetMinLevel();
			mi.maxLevel = h->GetMaxLevel();
			mi.huntCount = (short)h->GetCount();
			mi.maxCount = (short)h->GetMaxCount();
			std::string name = g_questEventMgr.GetMobName(h->GetQuestID(), h->GetMobGID());
			strncpy_s(mi.mobName, 24, name.c_str(), _TRUNCATE);
			d.huntingInfo.push_back(mi);
			if (d.huntingInfo.size() >= 3)
				break;
		}
		d.info.huntCount = (short)d.huntingInfo.size();
		list.push_back(d);
	}
	if (!list.empty())
	{
		CTask_SchedulerSendAllQuest* task = new (std::nothrow) CTask_SchedulerSendAllQuest(timeGetTime(), list);
		m_owner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(task));
	}
}

// OFFSET: 0x006BCD81
// FUNCTION: fn_17498
void CPCQuestEvent::OnActiveQuest(unsigned long in_questID, bool in_active)
{
	PACKET_QUEST_ACTIVE pkt = {0};
	CQuestEventInfo* info = FindQuestInfo(in_questID);
	if (info)
	{
		info->m_active = in_active;
		pkt.id = 0x2b7;
		pkt.questID = in_questID;
		pkt.active = in_active;
		if (m_owner)
			m_owner->Send(7, (const char*)&pkt);
		info->m_isUpdate = true;
	}
	m_isUpdateData = true;
}

// OFFSET: 0x006BD775
// FUNCTION: fn_17507
void CPCQuestEvent::UpdateMission_Hunt(unsigned long in_mobGID)
{
	std::map<QUEST_HUNT_IDENT, unsigned int> huntMap;
	if (m_huntIndex.GetHuntAllInfo(in_mobGID, huntMap) < 1 && m_huntIndexEx.GetCount() < 1)
		return;
	int count = 0;
	char buf[12000] = {0};
	int offset = 0;
	for (std::map<QUEST_HUNT_IDENT, unsigned int>::iterator it = huntMap.begin(); it != huntMap.end(); ++it)
	{
		const QUEST_HUNT_IDENT ident = it->first;
		const unsigned int questID = it->second;
		CQuestEventInfo* info = FindQuestInfo(questID);
		if (!info)
			continue;
		info->m_isUpdate = true;
		CHuntInfo* h = m_huntMgr.Get(ident);
		if (!h)
			continue;
		h->PlusOneCount();
		if (h->GetCompleteHunting() == true)
			m_huntIndex.EraseHuntIdent(in_mobGID, questID, ident);
		PACKET_QUEST_HUNT_PROGRESS_EX e = {0};
		e.questID = h->GetQuestID();
		e.huntIdent = ident;
		e.count = (short)h->GetCount();
		e.maxCount = (unsigned short)h->GetMaxCount();
		memcpy_s(buf + offset, sizeof(buf) - offset, &e, sizeof(e));
		offset += sizeof(e);
		++count;
	}
	// the hunts that go by flags and levels
	std::map<__int64, unsigned int> exMap;
	m_huntIndexEx.GetAll(exMap);
	for (std::map<__int64, unsigned int>::iterator it = exMap.begin(); it != exMap.end(); ++it)
	{
		const __int64 ident = it->first;
		CQuestEventInfo* info = FindQuestInfo(it->second);
		if (!info)
			continue;
		info->m_isUpdate = true;
		CHuntInfo* h = m_huntMgr.Get(ident);
		if (!h)
			continue;
		bool isLevelOK = false;
		const unsigned int monsterFlag = CMonParameterFlagger::GetObj()->GetMonsterFlag(in_mobGID);
		const unsigned int flag = h->GetFlag();
		bool isFlagOK;
		if (flag != 0 && (flag & monsterFlag) == flag)
			isFlagOK = true;
		else
			isFlagOK = false;
		const unsigned int minLevel = h->GetMinLevel();
		const unsigned int maxLevel = h->GetMaxLevel();
		if (minLevel != 0 || maxLevel != 0)
		{
			const MONPARAMETER* parameter = g_monParameter.GetMonParameter(in_mobGID);
			if (minLevel != 0)
			{
				if (maxLevel != 0)
				{
					if (parameter->LV >= minLevel && parameter->LV <= maxLevel)
						isLevelOK = true;
					else
						isLevelOK = false;
				}
				else
					isLevelOK = parameter->LV >= minLevel;
			}
			else if (maxLevel != 0)
				isLevelOK = maxLevel >= parameter->LV;
		}
		if (flag != 0 && (minLevel != 0 || maxLevel != 0))
		{
			if (isFlagOK == false || isLevelOK == false)
				continue;
		}
		else
		{
			if (flag == 0)
			{
				if (minLevel != 0 || maxLevel != 0)
				{
					if (isLevelOK == false)
						continue;
					isFlagOK = true;
				}
				else
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcquestevent.cpp", 1937,
						"[QuestEx]fail at UpdateMission_Hunt when GID: %d", in_mobGID);
					continue;
				}
			}
			if (isFlagOK != true)
				continue;
		}
		h->PlusOneCount();
		if (h->GetCompleteHunting() == true)
			m_huntIndexEx.Erase(ident);
		PACKET_QUEST_HUNT_PROGRESS_EX e = { h->GetQuestID(), ident };
		e.count = (short)h->GetCount();
		e.maxCount = (unsigned short)h->GetMaxCount();
		memcpy_s(buf + offset, sizeof(buf) - offset, &e, sizeof(e));
		offset += sizeof(e);
		++count;
	}
	int len = count * sizeof(PACKET_QUEST_HUNT_PROGRESS_EX);
	PACKET_UPDATE_MISSION_HUNT_HEAD hdr;
	hdr.packetType = 0xafe;
	hdr.count = (short)count;
	hdr.packetLength = (short)(len + 6);
	m_isUpdateData = true;
	if (m_owner)
	{
		m_owner->Send(6, (const char*)&hdr);
		if (len > 0)
			m_owner->Send(len, buf);
		if (m_owner->GetMapRes() != NULL)
			m_owner->GetMapRes()->Insert_QuestArlimiCheck(m_owner->GetAccountID());
	}
}
