// CPCAchievementMgr, CPCAchievement (ASB7, see the header).
#include "PC.h"
#include "CPCAchievementMgr.h"

#include "CAchievementMgr.h"
#include "CUpdateAchievementADBWork.h"
#include "ActorScheduler.h"
#include "AsyncDBWork/NAsyncWork.h"
#include "CInstantVar.h"
#include "CVarLenPacketPtr.h"
#include "Rodex/CRodexMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <algorithm>
#include <new>
#include <stdio.h>

#pragma pack(push, 1)
struct PACKET_ZC_ACHIEVEMENT_ENTRY  // 50 bytes, name ours
{
	int ID;
	bool isCompleted;
	int count[10];
	int completeTime;
	bool isRewarded;
};
struct PACKET_ZC_ACHIEVEMENT_LIST  // 0xa23, name ours; then the entries
{
	short PacketType;
	short PacketLength;
	int count;
	int score;
	short grade;
	int gradeScore;  // the score since the grade began
	int gradeRange;  // the score from this grade to the next one
};
struct PACKET_ZC_ACHIEVEMENT_UPDATE  // 0xa24, name ours
{
	short PacketType;
	int score;
	short grade;
	int gradeScore;
	int gradeRange;
	PACKET_ZC_ACHIEVEMENT_ENTRY entry;
};
struct PACKET_ZC_ACHIEVEMENT_REWARD  // 0xa26, name ours
{
	short PacketType;
	unsigned char result;  // 0 done
	int ID;
};
#pragma pack(pop)
static_assert(sizeof(PACKET_ZC_ACHIEVEMENT_ENTRY) == 50 && sizeof(PACKET_ZC_ACHIEVEMENT_LIST) == 22
	&& sizeof(PACKET_ZC_ACHIEVEMENT_UPDATE) == 66, "the packets of the achievements");

namespace
{
// 0x43574f (vtable 0x816624): the whole list, 50 achievements a turn
class CTask_SendAllAchievement : public ActorScheduler::CTask  // 0x1c bytes
{
public:
	virtual ~CTask_SendAllAchievement();
	explicit CTask_SendAllAchievement(const std::vector<ACHIEVEMENT_DATA>& in_List)
		: ActorScheduler::CTask(0x77, timeGetTime()), m_Next(0), m_List(in_List) {}

	// OFFSET: 0x0043574F
	// FUNCTION: fn_01650
	virtual bool operator()(CActor* in_cpActor)
	{
		CPC* const pc = static_cast<CPC*>(in_cpActor);
		if (!pc->IsValid())
			return false;
		if (m_List.size() <= m_Next)
			return true;

		enum { MAX_ENTRY = 50 };
		const int score = pc->m_achievementMgr.GetScore();
		const short grade = pc->m_achievementMgr.GetGrade();
		CVarLenPacketPtr<PACKET_ZC_ACHIEVEMENT_LIST, MAX_ENTRY * sizeof(PACKET_ZC_ACHIEVEMENT_ENTRY)> packet;
		int count = 0;
		packet->PacketType = 0xa23;
		for (std::vector<ACHIEVEMENT_DATA>::const_iterator iter = m_List.begin() + m_Next; iter != m_List.end(); ++iter, ++count)
		{
			if (count >= MAX_ENTRY)
				break;
			PACKET_ZC_ACHIEVEMENT_ENTRY entry;
			entry.ID = iter->ID;
			entry.isCompleted = iter->bComplete;
			entry.isRewarded = iter->bReward;
			entry.completeTime = iter->CompleteTime;
			memcpy_s(entry.count, sizeof(entry.count), iter->Count, sizeof(iter->Count));
			packet.add((unsigned char*)&entry, sizeof(entry));
		}
		packet->score = score;
		packet->count = count;
		packet->grade = grade;
		packet->gradeScore = score - CAchievementMgr::GetObj()->GetGradeScore(grade);
		packet->gradeRange = CAchievementMgr::GetObj()->GetGradeRange(grade);
		packet->PacketLength = (short)packet.size();
		pc->ForceSend(packet->PacketLength, packet);
		m_Next += count;
		m_Time = timeGetTime() + 10;
		return false;
	}

private:
	size_t m_Next;  // +0xc
	std::vector<ACHIEVEMENT_DATA> m_List;  // +0x10
};

// OFFSET: 0x004353CE
// FUNCTION: fn_01646
CTask_SendAllAchievement::~CTask_SendAllAchievement()
{
}

// 0x43548c (vtable 0x816618): a character that has achievements for the first time gets those it has already earned.
// Each turn goes on until it finds one; the last turn, which finds none, completes the first log-in itself.
class CTask_CheckAchievementFirstLogin : public ActorScheduler::CTask  // 0xc bytes
{
public:
	virtual ~CTask_CheckAchievementFirstLogin() {}
	CTask_CheckAchievementFirstLogin() : ActorScheduler::CTask(0x78, timeGetTime()) {}

	// OFFSET: 0x0043548C
	// FUNCTION: fn_01649
	virtual bool operator()(CActor* in_cpActor)
	{
		CPC* const pc = static_cast<CPC*>(in_cpActor);
		if (!pc->m_isValid)
			return false;
		enum { EVENT_END = 0x48 };
		const int karma = pc->GetItemCount(0xc2b);
		int count = 0;
		for (int event = 0; event <= EVENT_END && count < 1; ++event)
		{
			switch (event)
			{
			case ACHEVENT_ADD_FRIEND:
				count += UpdateAchievement(pc, ACHEVENT_ADD_FRIEND, 1, pc->m_InstantVar((CInstantVar::enumVAR)0x6c));
				break;
			case ACHEVENT_JOIN_CLAN:
				if (pc->GetEffective(EFST_CLAN_INFO, 0) != 0)
					count += UpdateAchievement(pc, ACHEVENT_JOIN_CLAN, 1);
				break;
			case ACHEVENT_HAVE_MONEY:
				count += UpdateAchievement(pc, ACHEVENT_HAVE_MONEY, 1, pc->m_characterInfo.money);
				break;
			case ACHEVENT_MARRY:
				if (pc->m_marriageInfo.bMarried != 0)
					count += UpdateAchievement(pc, ACHEVENT_MARRY, 1);
				break;
			case ACHEVENT_CHANGE_JOB:
				count += CAchievementMgr::GetObj()->UpdateJob(pc->m_achievementMgr, pc->m_characterInfo.job, karma);
				break;
			case ACHEVENT_LEVEL_UP:
				count += UpdateAchievement(pc, ACHEVENT_LEVEL_UP, 1, pc->m_characterInfo.clevel);
				break;
			case ACHEVENT_ADOPT:
				if (pc->m_familyInfo.familyIndex != 0 && !pc->IsBaby())
					count += UpdateAchievement(pc, ACHEVENT_ADOPT, 1);
				break;
			case ACHEVENT_GET_PARENTS:
				if (pc->m_familyInfo.familyIndex != 0 && pc->IsBaby())
					count += UpdateAchievement(pc, ACHEVENT_GET_PARENTS, 1);
				break;
			case ACHEVENT_STATUS:
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 13, (unsigned char)pc->m_characterInfo.Str);
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 14, (unsigned char)pc->m_characterInfo.Agi);
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 15, (unsigned char)pc->m_characterInfo.Vit);
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 16, (unsigned char)pc->m_characterInfo.Int);
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 17, (unsigned char)pc->m_characterInfo.Dex);
				count += UpdateAchievement(pc, ACHEVENT_STATUS, 1, 18, (unsigned char)pc->m_characterInfo.Luk);
				break;
			case ACHEVENT_JOB_LEVEL_UP:
				count += UpdateAchievement(pc, ACHEVENT_JOB_LEVEL_UP, 1, pc->m_characterInfo.joblevel);
				break;
			case ACHEVENT_JOB_AND_LEVEL_CHECK:
				count += UpdateAchievement(pc, ACHEVENT_JOB_AND_LEVEL_CHECK, 1, pc->m_characterInfo.job, pc->m_characterInfo.clevel);
				break;
			case EVENT_END:
				if (count == 0)
				{
					UpdateAchievement(pc, ACHEVENT_FIRST_LOGIN, 1);
					return true;
				}
				break;
			}
		}
		m_Time = timeGetTime() + 100;
		return false;
	}
};
}

//---------------------------------------------------------------------------------------------------------------------
// OFFSET: 0x00436558
// FUNCTION: fn_01682
CPCAchievement::CPCAchievement(const int in_ID) : m_ID(in_ID), m_isCompleted(false), m_isRewarded(false)
{
	SecureZeroMemory(&m_CompleteTime, sizeof(m_CompleteTime));
	SecureZeroMemory(m_Count, sizeof(m_Count));
}

// OFFSET: 0x00436649
// FUNCTION: fn_01688
void CPCAchievement::SetData(const ACHIEVEMENT_DATA& in_Data)
{
	memcpy_s(m_Count, sizeof(m_Count), in_Data.Count, sizeof(in_Data.Count));
	m_isCompleted = in_Data.bComplete;
	m_isRewarded = in_Data.bReward;
	m_CompleteTime = in_Data.CompleteTime;
}

// OFFSET: 0x0043667F
// FUNCTION: fn_01689
bool CPCAchievement::AddCount(const int in_Index, const int in_Count, const int in_Target)
{
	if (in_Index >= 0 && in_Index < MAX_COUNT)
	{
		m_Count[in_Index] += in_Count;
		if (in_Target < m_Count[in_Index])
			m_Count[in_Index] = in_Target;
		if (in_Target == m_Count[in_Index])
			return true;
	}
	return false;
}

// OFFSET: 0x00436591
// FUNCTION: fn_01683
bool CPCAchievement::SetCount(const int in_Index, const int in_Count, const int in_Target)
{
	if (in_Index >= 0 && in_Index < MAX_COUNT)
	{
		m_Count[in_Index] = in_Count;
		if (in_Target < m_Count[in_Index])
			m_Count[in_Index] = in_Target;
		if (in_Target == m_Count[in_Index])
			return true;
	}
	return false;
}

// OFFSET: 0x0043661A
// FUNCTION: fn_01686
bool CPCAchievement::IsReached(const int in_Index, const int in_Target) const
{
	if (in_Index >= 0 && in_Index < MAX_COUNT && in_Target <= m_Count[in_Index])
		return true;
	return false;
}

// OFFSET: 0x00436603
// FUNCTION: fn_01685
int CPCAchievement::GetCount(const int in_Index) const
{
	if (in_Index >= 0 && in_Index < MAX_COUNT)
		return m_Count[in_Index];
	return 0;
}

// OFFSET: 0x00436638
// FUNCTION: fn_01687
void CPCAchievement::Complete()
{
	m_isCompleted = true;
	m_CompleteTime = GetServerTime();
}

// OFFSET: 0x004365BC
// FUNCTION: fn_01684
ACHIEVEMENT_DATA CPCAchievement::GetData() const
{
	ACHIEVEMENT_DATA data;
	memset(&data, 0, sizeof(data));
	data.ID = m_ID;
	data.bComplete = m_isCompleted;
	data.bReward = m_isRewarded;
	data.CompleteTime = m_CompleteTime;
	memcpy_s(data.Count, sizeof(data.Count), m_Count, sizeof(m_Count));
	return data;
}

//---------------------------------------------------------------------------------------------------------------------
// OFFSET: 0x004351E8
// FUNCTION: fn_01638
CPCAchievementMgr::CPCAchievementMgr()
{
	m_pOwner = NULL;
}

// The waiting updates aren't cleared (0x435f0f)
// OFFSET: 0x00435F0F
// FUNCTION: fn_01661
bool CPCAchievementMgr::Init(CPC* in_pOwner)
{
	if (in_pOwner == NULL)
		return false;
	m_pOwner = in_pOwner;
	m_List.clear();
	m_Score = 0;
	m_Grade = 0;
	m_isLoaded = false;
	return true;
}

// OFFSET: 0x00435A75
// FUNCTION: fn_01658
bool CPCAchievementMgr::Load(const std::vector<ACHIEVEMENT_DATA>& in_List)
{
	if (m_pOwner == NULL)
		return false;
	int score = 0;
	for (std::vector<ACHIEVEMENT_DATA>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		CPCAchievement own(iter->ID);
		own.SetData(*iter);
		if (iter->bComplete)
		{
			const CAchievement* const achievement = CAchievementMgr::GetObj()->Get(iter->ID);
			if (achievement == NULL)
				return false;
			score += achievement->GetScore();
		}
		if (!m_List.insert(std::map<int, CPCAchievement>::value_type(iter->ID, own)).second)
			return false;
	}
	m_isLoaded = true;
	AddScore(score);

	if (m_pOwner->IsWorldEntrance() == true)
	{
		const int firstLoginID = CAchievementMgr::GetObj()->GetFirstLoginAchievementID();
		const std::map<int, CPCAchievement>::const_iterator iter = m_List.find(firstLoginID);
		if (iter == m_List.end() || !iter->second.IsCompleted())
			m_pOwner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_CheckAchievementFirstLogin()));
		m_pOwner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SendAllAchievement(in_List)));
	}
	return true;
}

// OFFSET: 0x00436012
// FUNCTION: fn_01665
void CPCAchievementMgr::Process()
{
	if (m_Queue.empty())
		return;
	const std::pair<int, int>& update = m_Queue.front();
	if (update.first == ACHEVENT_ACH_GRADE || update.first == ACHEVENT_COMPLETE_ACHIEVEMENT)
		UpdateAchievement(m_pOwner, update.first, 1, update.second);
	m_Queue.pop_front();
}

// OFFSET: 0x00436062
// FUNCTION: fn_01666
CPCAchievement* CPCAchievementMgr::Find(const int in_ID)
{
	std::map<int, CPCAchievement>::iterator iter = m_List.find(in_ID);
	if (iter != m_List.end())
		return &iter->second;
	return NULL;
}

// OFFSET: 0x00435F60
// FUNCTION: fn_01663
CPCAchievement* CPCAchievementMgr::Get(const int in_ID)
{
	CPCAchievement* const own = Find(in_ID);
	if (own != NULL)
		return own;
	const std::pair<std::map<int, CPCAchievement>::iterator, bool> ret = m_List.insert(std::map<int, CPCAchievement>::value_type(in_ID, CPCAchievement(in_ID)));
	if (ret.second == true)
		return &ret.first->second;
	return NULL;
}

// OFFSET: 0x00435FED
// FUNCTION: fn_01664
bool CPCAchievementMgr::IsRewarded(const int in_ID)
{
	const CPCAchievement* const achievement = Find(in_ID);
	return achievement != NULL && achievement->IsCompleted() && achievement->IsRewarded();
}

// OFFSET: 0x00435CC2
// FUNCTION: fn_01659
int CPCAchievementMgr::GetCount(const int in_ID, const int in_Index)
{
	const CPCAchievement* const achievement = Find(in_ID);
	if (achievement == NULL || in_Index < 0 || in_Index >= CPCAchievement::MAX_COUNT)
		return 0;
	return achievement->GetCount(in_Index);
}

// OFFSET: 0x004359AB
// FUNCTION: fn_01656
void CPCAchievementMgr::AddScore(const int in_Score)
{
	m_Score += in_Score;
	const short grade = CAchievementMgr::GetObj()->GetGrade(m_Score, m_Grade);
	if (m_Grade < grade)
	{
		m_Grade = grade;
		Push(ACHEVENT_ACH_GRADE, m_Grade);
	}
}

// OFFSET: 0x00435F3F
// FUNCTION: fn_01662
void CPCAchievementMgr::Push(const int in_Event, const int in_Value)
{
	m_Queue.push_back(std::make_pair(in_Event, in_Value));
}

// OFFSET: 0x004359E7
// FUNCTION: fn_01657
void CPCAchievementMgr::Save(const ACHIEVEMENT_DATA& in_Data)
{
	if (m_pOwner == NULL)
		return;
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UpdateAchievement);
	CUpdateAchievementADBWork* const update = static_cast<CUpdateAchievementADBWork*>(work.Get());
	if (update != NULL)
	{
		update->Init(m_pOwner->GetAccountID(), m_pOwner->GetCharacterID(), in_Data);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x00436092
// FUNCTION: fn_01667
void CPCAchievementMgr::Notify(CPC* in_pPC, const CPCAchievement* in_pAchievement)
{
	if (in_pPC == NULL || in_pAchievement == NULL)
		return;
	const int score = in_pPC->m_achievementMgr.GetScore();
	const short grade = in_pPC->m_achievementMgr.GetGrade();
	PACKET_ZC_ACHIEVEMENT_UPDATE packet;
	memset(&packet, 0, sizeof(packet));
	packet.PacketType = 0xa24;
	packet.score = score;
	packet.entry.ID = in_pAchievement->GetID();
	packet.grade = grade;
	packet.gradeScore = score - CAchievementMgr::GetObj()->GetGradeScore(grade);
	packet.gradeRange = CAchievementMgr::GetObj()->GetGradeRange(grade);
	packet.entry.isCompleted = in_pAchievement->IsCompleted();
	packet.entry.completeTime = in_pAchievement->GetCompleteTime();
	packet.entry.isRewarded = in_pAchievement->IsRewarded();
	memcpy_s(packet.entry.count, sizeof(packet.entry.count), in_pAchievement->GetCountList(), sizeof(packet.entry.count));
	in_pPC->ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00435CE9
// FUNCTION: fn_01660
void CPCAchievementMgr::ReqReward(const int in_ID)
{
	if (m_pOwner == NULL)
		return;
	PACKET_ZC_ACHIEVEMENT_REWARD packet;
	packet.PacketType = 0xa26;
	packet.result = 0;
	packet.ID = in_ID;
	CPCAchievement* const own = Find(in_ID);
	if (own == NULL || !own->IsCompleted() || own->IsRewarded() == true)
	{
		packet.result = 1;
		m_pOwner->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const CAchievement* const achievement = CAchievementMgr::GetObj()->Get(in_ID);
	if (achievement == NULL)
	{
		packet.result = 1;
		m_pOwner->Send(sizeof(packet), (char*)&packet);
		return;
	}
	std::vector<CAchievement::REWARD> rewards;
	achievement->GetRewardList(rewards);
	for (std::vector<CAchievement::REWARD>::const_iterator iter = rewards.begin(); iter != rewards.end(); ++iter)
	{
		const CAchievement::REWARD reward = *iter;
		switch (reward.type)
		{
		case ACHREWARD_ITEM:
			{
				char body[0x3e9];
				memset(body, 0, sizeof(body));
				const CAchievementMgr* const mgr = CAchievementMgr::GetObj();
				_snprintf_s(body, sizeof(body), _TRUNCATE, "%s%s ", mgr->GetMsg(in_ID), mgr->GetMsg(3));
				// one, whatever number of items the Lua file says
				RODEX_SYSTEM::CRoDexMgr::GetObj()->SendSystemMail(m_pOwner, CAchievementMgr::GetObj()->GetMsg(2),
					CAchievementMgr::GetObj()->GetMsg(1), body, reward.value1, 1);
			}
			break;
		case ACHREWARD_EFST:
			m_pOwner->SetEffective(reward.value1, reward.value2, 1, 0, 0, 0);
			break;
		}
	}
	own->SetRewarded();
	Save(own->GetData());
	Notify(m_pOwner, own);
	m_pOwner->Send(sizeof(packet), (char*)&packet);
}
