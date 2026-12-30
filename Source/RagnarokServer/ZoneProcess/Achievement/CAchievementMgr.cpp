// CAchievementMgr, CAchievement (ASB7, see the header).
#include "PC.h"
#include "CAchievementMgr.h"

#include "CPCAchievementMgr.h"
#include "CScriptEnumMgr.h"
#include "ITPMgr.h"
#include "MonParameterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "ThreadText.h"
#include "NLuaMonsterAIMgr.h"
#include <algorithm>
#include <new>
#include <string.h>

extern CITPMgr g_itpMgr;

CAchievementMgr* CAchievementMgr::m_cpSelf = NULL;

//---------------------------------------------------------------------------------------------------------------------
// OFFSET: 0x004107E8
// FUNCTION: fn_00619
CAchievement::CAchievement(const int in_ID, const int in_Score, const int in_ParentID)
	: m_ID(in_ID), m_Score(in_Score), m_ParentID(in_ParentID)
{
	m_RewardList.clear();
}

// OFFSET: 0x00410865
// FUNCTION: fn_00621
CAchievement::~CAchievement()
{
}

// OFFSET: 0x0041091B
// FUNCTION: fn_00624
void CAchievement::Complete(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, CPCAchievement* in_pAchievement,
	const int in_Score, const int in_ID)
{
	if (in_pAchievement == NULL)
		return;
	in_pAchievement->Complete();
	in_List.AddScore(in_Score);
	out_Completed.push_back(in_ID);
	in_List.Push(ACHEVENT_COMPLETE_ACHIEVEMENT, in_ID);
}

// OFFSET: 0x00410950
// FUNCTION: fn_00625
void CAchievement::Complete(CPCAchievementMgr& in_List, CPCAchievement* in_pAchievement, const int in_Score, const int in_ID)
{
	if (in_pAchievement == NULL)
		return;
	in_pAchievement->Complete();
	in_List.AddScore(in_Score);
	in_List.Push(ACHEVENT_COMPLETE_ACHIEVEMENT, in_ID);
}

// OFFSET: 0x00410CFA
// FUNCTION: fn_00633
void CAchievement::GetRewardList(std::vector<REWARD>& out_List) const
{
	for (std::vector<REWARD>::const_iterator iter = m_RewardList.begin(); iter != m_RewardList.end(); ++iter)
		out_List.push_back(*iter);
}

// The achievement before this one must be done, and not just by this same event
// OFFSET: 0x00410D1D
// FUNCTION: fn_00634
bool CAchievement::IsParentDone(CPCAchievementMgr& in_List, const std::vector<int>& in_Completed) const
{
	if (m_ParentID > 0)
	{
		const CPCAchievement* const parent = in_List.Find(m_ParentID);
		if (parent == NULL || !parent->IsCompleted())
			return false;
		if (std::find(in_Completed.begin(), in_Completed.end(), parent->GetID()) != in_Completed.end())
			return false;
	}
	return true;
}

// OFFSET: 0x00410D61
// FUNCTION: fn_00635
bool CAchievement::InsertReward(const int in_Type, const int in_Value1, const int in_Value2)
{
	if (m_RewardList.size() >= MAX_REWARD)
		return false;
	const REWARD reward = { in_Type, in_Value1, in_Value2 };
	m_RewardList.push_back(reward);
	return true;
}

//---------------------------------------------------------------------------------------------------------------------
// the conditions

// the event itself counts (vtable 0x810d24)
class CACH_MissionOneCondition : public CAchievement  // 0x20 bytes
{
public:
	// OFFSET: 0x00412382
	// FUNCTION: fn_00686
	CACH_MissionOneCondition(const int in_ID, const int in_Score, const int in_ParentID, const int in_Target)
		: CAchievement(in_ID, in_Score, in_ParentID), m_Target(in_Target) {}
	// OFFSET: 0x00410F1E
	// FUNCTION: fn_00638
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count) const
	{
		if (!IsParentDone(in_List, out_Completed))
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->AddCount(0, in_Count, m_Target) == true)
			Complete(in_List, out_Completed, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}
	// OFFSET: 0x00410A85
	// FUNCTION: fn_00628
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
	{
		if (in_Index != 0)
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->SetCount(0, in_Value, m_Target) == true)
			Complete(in_List, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}

private:
	const int m_Target;  // +0x1c
};

// the event's value is this one, or at least this one (0x810d3c)
class CACH_MissionTwoCondition : public CAchievement  // 0x28 bytes
{
public:
	// OFFSET: 0x0041240E
	// FUNCTION: fn_00688
	CACH_MissionTwoCondition(const int in_ID, const int in_Score, const int in_ParentID, const int in_Value, const int in_Target,
		const bool in_isExact)
		: CAchievement(in_ID, in_Score, in_ParentID), m_Value(in_Value), m_Target(in_Target), m_isExact(in_isExact) {}
	// OFFSET: 0x00411065
	// FUNCTION: fn_00640
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1) const
	{
		if (m_isExact)
		{
			if (in_Value1 != m_Value)
				return;
		}
		else if (in_Value1 < m_Value)
			return;
		if (!IsParentDone(in_List, out_Completed))
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->AddCount(0, in_Count, m_Target) == true)
			Complete(in_List, out_Completed, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}
	// OFFSET: 0x00410B91
	// FUNCTION: fn_00630
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
	{
		if (in_Index != 0)
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->SetCount(0, in_Value, m_Target) == true)
			Complete(in_List, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}

private:
	const int m_Value;  // +0x1c
	const int m_Target;  // +0x20
	const bool m_isExact;  // +0x24
};

// the first value is this one, and the second is this one or at least this one (0x810d54)
class CACH_MissionThreeCondition : public CAchievement  // 0x2c bytes
{
public:
	// OFFSET: 0x004123BF
	// FUNCTION: fn_00687
	CACH_MissionThreeCondition(const int in_ID, const int in_Score, const int in_ParentID, const int in_Type, const int in_Value,
		const int in_Target, const bool in_isExact)
		: CAchievement(in_ID, in_Score, in_ParentID), m_Type(in_Type), m_Value(in_Value), m_Target(in_Target), m_isExact(in_isExact) {}
	// OFFSET: 0x00410FB2
	// FUNCTION: fn_00639
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1,
		const int in_Value2) const
	{
		if (in_Value1 != m_Type)
			return;
		if (m_isExact)
		{
			if (in_Value2 != m_Value)
				return;
		}
		else if (in_Value2 < m_Value)
			return;
		if (!IsParentDone(in_List, out_Completed))
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->AddCount(0, in_Count, m_Target) == true)
			Complete(in_List, out_Completed, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}
	// OFFSET: 0x00410B0B
	// FUNCTION: fn_00629
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
	{
		if (in_Index != 0)
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->SetCount(0, in_Value, m_Target) == true)
			Complete(in_List, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}

private:
	const int m_Type;  // +0x1c
	const int m_Value;  // +0x20
	const int m_Target;  // +0x24
	const bool m_isExact;  // +0x28
};

// the value is in the list (0x810d6c)
class CACH_MissionCheckComparingList : public CAchievement  // 0x2c bytes
{
public:
	// OFFSET: 0x004122DE
	// FUNCTION: fn_00684
	CACH_MissionCheckComparingList(const int in_ID, const int in_Score, const int in_ParentID, const std::vector<int>& in_List,
		const int in_Target)
		: CAchievement(in_ID, in_Score, in_ParentID), m_List(in_List), m_Target(in_Target) {}
	// OFFSET: 0x00410DA1
	// FUNCTION: fn_00636
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1) const
	{
		std::vector<int>::const_iterator iter = m_List.begin();
		for (; iter != m_List.end(); ++iter)
		{
			if (*iter == in_Value1)
				break;
		}
		if (iter == m_List.end())
			return;
		if (!IsParentDone(in_List, out_Completed))
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->AddCount(0, in_Count, m_Target) == true)
			Complete(in_List, out_Completed, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}
	// OFFSET: 0x00410979
	// FUNCTION: fn_00626
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
	{
		if (in_Index != 0)
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->SetCount(0, in_Value, m_Target) == true)
			Complete(in_List, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}

private:
	const std::vector<int> m_List;  // +0x1c
	const int m_Target;  // +0x28
};

// the first value is in the list, and the second is this one or at least this one (0x810d84)
class CACH_MissionCheckComparingListOneCondition : public CAchievement  // 0x34 bytes
{
public:
	// OFFSET: 0x0041277F
	// FUNCTION: fn_00700
	virtual ~CACH_MissionCheckComparingListOneCondition() = default;
	// OFFSET: 0x0041232A
	// FUNCTION: fn_00685
	CACH_MissionCheckComparingListOneCondition(const int in_ID, const int in_Score, const int in_ParentID, const std::vector<int>& in_List,
		const int in_Value, const int in_Target, const bool in_isExact)
		: CAchievement(in_ID, in_Score, in_ParentID), m_List(in_List), m_Value(in_Value), m_Target(in_Target), m_isExact(in_isExact) {}
	// OFFSET: 0x00410E53
	// FUNCTION: fn_00637
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1,
		const int in_Value2) const
	{
		std::vector<int>::const_iterator iter = m_List.begin();
		for (; iter != m_List.end(); ++iter)
		{
			if (*iter == in_Value1)
				break;
		}
		if (iter == m_List.end())
			return;
		if (m_isExact)
		{
			if (in_Value2 != m_Value)
				return;
		}
		else if (in_Value2 < m_Value)
			return;
		if (!IsParentDone(in_List, out_Completed))
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->AddCount(0, in_Count, m_Target) == true)
			Complete(in_List, out_Completed, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}
	// OFFSET: 0x004109FF
	// FUNCTION: fn_00627
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
	{
		if (in_Index != 0)
			return;
		CPCAchievement* const own = in_List.Get(m_ID);
		if (own == NULL || own->IsCompleted() == true)
			return;
		if (own->SetCount(0, in_Value, m_Target) == true)
			Complete(in_List, own, m_Score, m_ID);
		in_List.Save(own->GetData());
		CPCAchievementMgr::Notify(in_List.GetOwner(), own);
	}

private:
	const std::vector<int> m_List;  // +0x1c
	const int m_Value;  // +0x28
	const int m_Target;  // +0x2c
	const bool m_isExact;  // +0x30
};

// up to ten values, each with a count of its own; all must be reached (0x810d9c)
class CACH_MultiMissionTwoCondition : public CAchievement  // 0x28 bytes
{
public:
	typedef std::vector<ACHIEVEMENT_ENTRY> TABLE;

	// OFFSET: 0x00412457
	// FUNCTION: fn_00689
	CACH_MultiMissionTwoCondition(const int in_ID, const int in_Score, const int in_ParentID, const TABLE& in_Table)
		: CAchievement(in_ID, in_Score, in_ParentID), m_Table(in_Table) {}

	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1) const;
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const;
	void CheckCompleted(CPCAchievementMgr& in_List) const;

private:
	const TABLE m_Table;  // +0x1c
};

// OFFSET: 0x00411110
// FUNCTION: fn_00641
void CACH_MultiMissionTwoCondition::Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1) const
{
	const TABLE::const_iterator iter = std::find_if(m_Table.begin(), m_Table.end(),
		[in_Value1](const ACHIEVEMENT_ENTRY& in_Entry) { return in_Entry.value == in_Value1; });
	if (iter == m_Table.end())
		return;
	if (!IsParentDone(in_List, out_Completed))
		return;
	CPCAchievement* const own = in_List.Get(GetID());
	if (own == NULL || own->IsCompleted() == true)
		return;
	if (own->AddCount(iter->index, in_Count, iter->target) == true)
	{
		const TABLE::const_iterator failed = std::find_if(m_Table.begin(), m_Table.end(),
			[own](const ACHIEVEMENT_ENTRY& in_Entry) { return !own->IsReached(in_Entry.index, in_Entry.target); });
		if (failed == m_Table.end())
			Complete(in_List, out_Completed, own, GetScore(), GetID());
	}
	in_List.Save(own->GetData());
	CPCAchievementMgr::Notify(in_List.GetOwner(), own);
}

// OFFSET: 0x00410C17
// FUNCTION: fn_00631
void CACH_MultiMissionTwoCondition::Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const
{
	const TABLE::const_iterator iter = std::find_if(m_Table.begin(), m_Table.end(),
		[in_Index](const ACHIEVEMENT_ENTRY& in_Entry) { return in_Entry.index == in_Index; });
	if (iter == m_Table.end())
		return;
	CPCAchievement* const own = in_List.Get(GetID());
	if (own == NULL || own->IsCompleted() == true)
		return;
	if (own->SetCount(iter->index, in_Value, iter->target) == true)
	{
		const TABLE::const_iterator failed = std::find_if(m_Table.begin(), m_Table.end(),
			[own](const ACHIEVEMENT_ENTRY& in_Entry) { return !own->IsReached(in_Entry.index, in_Entry.target); });
		if (failed == m_Table.end())
			Complete(in_List, own, GetScore(), GetID());
	}
	in_List.Save(own->GetData());
	CPCAchievementMgr::Notify(in_List.GetOwner(), own);
}

// 0x4108cc: a list of achievements that isn't complete looks at those that are, from its first up to one that can't be
// made
// OFFSET: 0x004108CC
// FUNCTION: fn_00623
void CACH_MultiMissionTwoCondition::CheckCompleted(CPCAchievementMgr& in_List) const
{
	const CPCAchievement* const own = in_List.Get(m_ID);
	if (own == NULL || own->IsCompleted() == true)
		return;
	for (TABLE::const_iterator iter = m_Table.begin(); iter != m_Table.end(); ++iter)
	{
		const CPCAchievement* const achievement = in_List.Get(iter->value);
		if (achievement == NULL)
			break;
		if (achievement->IsCompleted() == true)
			in_List.Push(ACHEVENT_COMPLETE_ACHIEVEMENT, iter->value);
	}
}

//---------------------------------------------------------------------------------------------------------------------
// The Lua functions. All of the achievements' take the id, the score and the achievement that comes first, then what the
// condition needs. A macro, not a function: the text is made after the first push.
#define PUSH_RESULT(L, in_bOK, in_Msg) (lua_pushboolean(L, in_bOK), lua_pushstring(L, in_Msg), 2)

// OFFSET: 0x004163E7
// FUNCTION: fn_00770
static int LuaGlueFunc_InsertAchGradeTbl(lua_State* L)  // 0x4163e7
{
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertAchGradeTbl] argument 1st is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertAchGradeTbl] argument 2nd is must number");
	const short grade = (short)(int)lua_tonumber(L, -2);
	const int score = (int)lua_tonumber(L, -1);
	const std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertGrade(grade, score);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x004164AA
// FUNCTION: fn_00771
static int LuaGlueFunc_InsertAchievementRodexMsg(lua_State* L)  // 0x4164aa
{
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertAchievementRodexMsg] argument 1st is must number");
	if (!lua_isstring(L, -1))
		return PUSH_RESULT(L, false, "[InsertAchievementRodexMsg] argument 2nd is must string");
	const int ID = (int)lua_tonumber(L, -2);
	std::string msg = lua_tostring(L, -1);
	const std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertMsg(ID, msg);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00416D9C
// FUNCTION: fn_00777
static int LuaGlueFunc_InsertCheckJobList(lua_State* L)  // 0x416d9c
{
	if (!lua_isstring(L, -3))
		return PUSH_RESULT(L, false, "[InsertCheckJobList] argument 1st is must string");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCheckJobList] argument 2nd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertCheckJobList] argument 3rd is must table");
	std::string jobName = lua_tostring(L, -3);
	const int karma = (int)lua_tonumber(L, -2);
	const int job = g_monParameter.GetJobID(jobName);
	if (job < 0)
		return PUSH_RESULT(L, false, "[InsertCheckJobList] wrong JobName");
	std::vector<int> jobs;
	for (int i = 1; lua_pushinteger(L, i), lua_gettable(L, -2), lua_type(L, -1) != LUA_TNIL; ++i)
	{
		if (!lua_isstring(L, -1))
			return PUSH_RESULT(L, false, "[InsertCheckJobList] JobTable argument is must string");
		std::string checkJobName = lua_tostring(L, -1);
		const int checkJob = g_monParameter.GetJobID(checkJobName);
		if (checkJob < 0)
			return PUSH_RESULT(L, false, "[InsertCheckJobList] wrong CheckJobName");
		jobs.push_back(checkJob);
		lua_pop(L, 1);
	}
	lua_pop(L, 1);
	const std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCheckJobList(job, karma, jobs);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041628A
// FUNCTION: fn_00769
static int LuaGlueFunc_InsertACHGradeACH(lua_State* L)  // 0x41628a
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertACHGradeACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertACHGradeACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertACHGradeACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertACHGradeACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int grade = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, grade, 1, false);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_ACH_GRADE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00416599
// FUNCTION: fn_00772
static int LuaGlueFunc_InsertAddFriendACH(lua_State* L)  // 0x416599
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertAddFriendACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertAddFriendACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertAddFriendACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertAddFriendACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int friendCnt = (int)lua_tonumber(L, -1);
	if (friendCnt > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, friendCnt, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_ADD_FRIEND);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong FriendCnt [%d] ACHID [%d]", friendCnt, ID));
}

// OFFSET: 0x0041671A
// FUNCTION: fn_00773
static int LuaGlueFunc_InsertAdoptACH(lua_State* L)  // 0x41671a
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertAdoptACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertAdoptACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertAdoptACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_ADOPT);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00416848
// FUNCTION: fn_00774
static int LuaGlueFunc_InsertCaptureMonsterACH(lua_State* L)  // 0x416848
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertCaptureMonsterACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCaptureMonsterACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCaptureMonsterACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertCaptureMonsterACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int monster = (int)lua_tonumber(L, -1);
	if (g_monParameter.GetMonsterName(monster) == NULL)
		return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d] is not found, nACHID[%d]", monster, ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, monster, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CAPTURE_MONSTER);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x004169D4
// FUNCTION: fn_00775
static int LuaGlueFunc_InsertCardInStoreACH(lua_State* L)  // 0x4169d4
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertCardInStoreACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCardInStoreACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCardInStoreACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertCardInStoreACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int cardCnt = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, cardCnt, 1, false);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CARD_IN_STORE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00416B31
// FUNCTION: fn_00776
static int LuaGlueFunc_InsertChangeJobACH(lua_State* L)  // 0x416b31
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertChangeJobACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertChangeJobACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertChangeJobACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertChangeJobACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<int> jobs;
	for (int i = 1; lua_pushinteger(L, i), lua_gettable(L, -2), lua_type(L, -1) != LUA_TNIL; ++i)
	{
		if (!lua_isstring(L, -1))
			return PUSH_RESULT(L, false, "jobtable argument is must string");
		std::string jobName = lua_tostring(L, -1);
		const int job = g_monParameter.GetJobID(jobName);
		if (job < 0)
			return PUSH_RESULT(L, false, "unknown jobname");
		jobs.push_back(job);
		lua_pop(L, 1);
	}
	lua_pop(L, 1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertList(ID, score, parentID, jobs, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CHANGE_JOB);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00416FE1
// FUNCTION: fn_00778
static int LuaGlueFunc_InsertCompleteAchievementACH(lua_State* L)  // 0x416fe1
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertCompleteAchievementACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCompleteAchievementACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCompleteAchievementACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertCompleteAchievementACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, "ACH table is must number");
		const ACHIEVEMENT_ENTRY entry = { (int)lua_tonumber(L, -1), 1, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_COMPLETE_ACHIEVEMENT);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x004171DB
// FUNCTION: fn_00779
static int LuaGlueFunc_InsertCreateChatroomACH(lua_State* L)  // 0x4171db
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CREATE_CHATROOM);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417309
// FUNCTION: fn_00780
static int LuaGlueFunc_InsertCreateChatroomDeadACH(lua_State* L)  // 0x417309
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomDeadACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomDeadACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertCreateChatroomDeadACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CREATE_CHATROOM_DEAD);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417437
// FUNCTION: fn_00781
static int LuaGlueFunc_InsertCreatorACH(lua_State* L)  // 0x417437
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertCreatorACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertCreatorACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertCreatorACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_CREATOR);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417565
// FUNCTION: fn_00782
static int LuaGlueFunc_InsertDeadInMDungeonACH(lua_State* L)  // 0x417565
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertDeadInMDungeonACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertDeadInMDungeonACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertDeadInMDungeonACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertDeadInMDungeonACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_DEAD_IN_MDUNGEON);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong DeadCnt[%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x004176E4
// FUNCTION: fn_00783
static int LuaGlueFunc_InsertFailRefiningACH(lua_State* L)  // 0x4176e4
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertFailRefinigACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertFailRefinigACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertFailRefinigACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_FAIL_REFINING);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417812
// FUNCTION: fn_00784
static int LuaGlueFunc_InsertFirstLoginACH(lua_State* L)  // 0x417812
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertFirstLoginACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertFirstLoginACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertFirstLoginACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_FIRST_LOGIN);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417940
// FUNCTION: fn_00785
static int LuaGlueFunc_InsertFullChatroomACH(lua_State* L)  // 0x417940
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertFullChatroomACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertFullChatroomACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertFullChatroomACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_FULL_CHATROOM);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00417A6E
// FUNCTION: fn_00786
static int LuaGlueFunc_InsertGetHandicapStateACH(lua_State* L)  // 0x417a6e
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertGetHandicapStateACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertGetHandicapStateACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertGetHandicapStateACH] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertGetHandicapStateACH] argument 4st is must string");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertGetHandicapStateACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string stateName = lua_tostring(L, -2);
	const int state = CScriptEnumMgr::GetObj()->Get(stateName.c_str());
	const int count = (int)lua_tonumber(L, -1);
	if (state < 0)
		return PUSH_RESULT(L, false, ThreadText("Wrong nHandicapID[%d] ACHID [%d]", state, ID));
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, state, count, true);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_GET_HANDICAP_STATE);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nCompleteCnt[%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x00417C69
// FUNCTION: fn_00787
static int LuaGlueFunc_InsertGetMVPACH(lua_State* L)  // 0x417c69
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertGetMVPACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertGetMVPACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertGetMVPACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertGetMVPACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_GET_MVP);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CompleteMVPCnt [%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x00417DE8
// FUNCTION: fn_00788
static int LuaGlueFunc_InsertGetMVPItemACH(lua_State* L)  // 0x417de8
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertGetMVPItemACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertGetMVPItemACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertGetMVPItemACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertGetMVPItemACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
			return PUSH_RESULT(L, false, ThreadText("item table is must table, ACHID[%d]", ID));
		lua_pushstring(L, "id");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("item table argument 1st is must string, ACHID[%d]", ID));
		const int item = (int)lua_tonumber(L, -1);
		if (item <= 0 || g_itpMgr.GetITP(item) == NULL)
			return PUSH_RESULT(L, false, ThreadText("InsertGetMVPItemlACH::Invalid item id -> [%d], ACHID[%d]", item, ID));
		lua_pop(L, 1);
		lua_pushstring(L, "cnt");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("Item table argument 2nd is must number, ACHID[%d]", ID));
		const int count = (int)lua_tonumber(L, -1);
		if (count <= 0)
			return PUSH_RESULT(L, false, ThreadText("InsertGetMVPItemlACH::Wrong Get Count [%d]", count));
		const ACHIEVEMENT_ENTRY entry = { item, count, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_GET_MVP_ITEM);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x004180DF
// FUNCTION: fn_00789
static int LuaGlueFunc_InsertGetParentsACH(lua_State* L)  // 0x4180df
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertGetParentsACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertGetParentsACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertGetParentsACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_GET_PARENTS);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041820D
// FUNCTION: fn_00790
static int LuaGlueFunc_InsertHaveMoneyACH(lua_State* L)  // 0x41820d
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertHaveMoneyACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertHaveMoneyACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertHaveMoneyACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertHaveMoneyACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int money = (int)lua_tonumber(L, -1);
	if (money > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, money, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_HAVE_MONEY);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong ComparingMoney [%d] ACHID [%d]", money, ID));
}

// OFFSET: 0x0041838E
// FUNCTION: fn_00791
static int LuaGlueFunc_InsertHuntACH(lua_State* L)  // 0x41838e
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertHuntACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertHuntACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertHuntACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertHuntACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
			return PUSH_RESULT(L, false, ThreadText("hunt table is must table, ACHID[%d].", ID));
		lua_pushstring(L, "id");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("hunt table argument 1st is must number, ACHID[%d]", ID));
		const int monster = (int)lua_tonumber(L, -1);
		if (g_monParameter.GetMonsterName(monster) == NULL)
			return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d], ACHID[%d].", monster, ID));
		lua_pop(L, 1);
		lua_pushstring(L, "cnt");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("hunt table argument 2nd is must number, ACHID[%d]", ID));
		const int count = (int)lua_tonumber(L, -1);
		if (count <= 0)
			return PUSH_RESULT(L, false, ThreadText("Wrong Hunt Count [%d], ACHID[%d]", count, ID));
		const ACHIEVEMENT_ENTRY entry = { monster, count, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_HUNT);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00418680
// FUNCTION: fn_00792
static int LuaGlueFunc_InsertHuntACH2(lua_State* L)  // 0x418680
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertHuntACH2] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertHuntACH2] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertHuntACH2] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertHuntACH2] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
			return PUSH_RESULT(L, false, ThreadText("hunt table is must table. ACHID[%d]", ID));
		lua_pushstring(L, "id");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("hunt table argument 1st is must string. ACHID[%d]", ID));
		const int monster = (int)lua_tonumber(L, -1);
		if (g_monParameter.GetMonsterName(monster) == NULL)
			return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d], ACHID[%d].", monster, ID));
		lua_pop(L, 1);
		lua_pushstring(L, "cnt");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("hunt table argument 2nd is must number, ACHID[%d]", ID));
		const int count = (int)lua_tonumber(L, -1);
		if (count <= 0)
			return PUSH_RESULT(L, false, ThreadText("Wrong Hunt Count [%d], ACHID[%d]", count, ID));
		const ACHIEVEMENT_ENTRY entry = { monster, count, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_HUNT2);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00418972
// FUNCTION: fn_00793
static int LuaGlueFunc_InsertIndiviualItemPriceInMarketACH(lua_State* L)  // 0x418972
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertIndiviualItemPriceInMarketACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertIndiviualItemPriceInMarketACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertIndiviualItemPriceInMarketACH] argument 3rd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertIndiviualItemPriceInMarketACH] argument 4st is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertIndiviualItemPriceInMarketACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	const int item = (int)lua_tonumber(L, -2);
	const int zeny = (int)lua_tonumber(L, -1);
	if (zeny > 0)
	{
		if (g_itpMgr.GetITP(item) == NULL)
			return PUSH_RESULT(L, false, ThreadText("Wrong ItemID [%d] ACHID [%d]", item, ID));
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, item, zeny, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_INDIVIUAL_ITEM_PRICE);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CompleteZeny [%d] ACHID [%d]", zeny, ID));
}

// OFFSET: 0x00418B4B
// FUNCTION: fn_00794
static int LuaGlueFunc_InsertItemInStoreACH(lua_State* L)  // 0x418b4b
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertItemInStoreACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertItemInStoreACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertItemInStoreACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertItemInStoreACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int itemCnt = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, itemCnt, 1, false);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_ITEM_IN_STORE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00418CA8
// FUNCTION: fn_00795
static int LuaGlueFunc_InsertJobAndLevelCheckACH(lua_State* L)  // 0x418ca8
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertJobAndLevelCheckACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertJobAndLevelCheckACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertJobAndLevelCheckACH] argument 3rd is must number");
	if (lua_type(L, -2) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertJobAndLevelCheckACH] argument 4st is must table");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertJobAndLevelCheckACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::vector<int> jobs;
	for (int i = 1; lua_pushinteger(L, i), lua_gettable(L, -3), lua_type(L, -1) != LUA_TNIL; ++i)
	{
		if (!lua_isstring(L, -1))
			return PUSH_RESULT(L, false, "jobtable argument is must string");
		std::string jobName = lua_tostring(L, -1);
		const int job = g_monParameter.GetJobID(jobName);
		if (job < 0)
			return PUSH_RESULT(L, false, "unknown jobname");
		jobs.push_back(job);
		lua_pop(L, 1);
	}
	lua_pop(L, 1);
	const int level = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertListValue(ID, score, parentID, jobs, level, 1, false);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_JOB_AND_LEVEL_CHECK);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00418F47
// FUNCTION: fn_00796
static int LuaGlueFunc_InsertJobLevelUpACH(lua_State* L)  // 0x418f47
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertJobLevelUpACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertJobLevelUpACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertJobLevelUpACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertJobLevelUpACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int jobLevel = (int)lua_tonumber(L, -1);
	if (jobLevel > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, jobLevel, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_JOB_LEVEL_UP);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nCompleteJobLevel [%d] ACHID [%d]", jobLevel, ID));
}

// OFFSET: 0x004190C8
// FUNCTION: fn_00797
static int LuaGlueFunc_InsertJoinClanACH(lua_State* L)  // 0x4190c8
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertJoinClanACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertJoinClanACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertJoinClanACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_JOIN_CLAN);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x004191F6
// FUNCTION: fn_00798
static int LuaGlueFunc_InsertKillBySkillACH(lua_State* L)  // 0x4191f6
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH] argument 4st is must string");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string skillName = lua_tostring(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(skillName.c_str());
		if (0 == SKID)
			return PUSH_RESULT(L, false, ThreadText("Wrong SkillName [%s] ACHID [%d]", skillName.c_str(), ID));
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, SKID, count, true);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_KILL_BY_SKILL);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CompleteKillCnt [%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x004193F7
// FUNCTION: fn_00799
static int LuaGlueFunc_InsertKillBySkillACH2(lua_State* L)  // 0x4193f7
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH2] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH2] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH2] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH2] argument 4st is must string");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertKillBySkillACH2] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string skillName = lua_tostring(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(skillName.c_str());
		if (0 == SKID)
			return PUSH_RESULT(L, false, ThreadText("Wrong SkillName [%s] ACHID [%d]", skillName.c_str(), ID));
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, SKID, count, true);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_KILL_BY_SKILL2);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CompleteDeadCnt [%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x004195F8
// FUNCTION: fn_00800
static int LuaGlueFunc_InsertKillBySkillMonsterAtOnceACH(lua_State* L)  // 0x4195f8
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertKillBySkillMonsterAtOnceACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertKillBySkillMonsterAtOnceACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertKillBySkillMonsterAtOnceACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertKillBySkillMonsterAtOnceACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int monster = (int)lua_tonumber(L, -1);
	if (g_monParameter.GetMonsterName(monster) == NULL)
		return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d] is not found, nACHID[%d]", monster, ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, monster, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_KILL_BY_SKILL_MONSTER_AT_ONCE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00419784
// FUNCTION: fn_00801
static int LuaGlueFunc_InsertKillbySkillAtOnceACH(lua_State* L)  // 0x419784
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_KILL_BY_SKILL_AT_ONCE);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nDeathCnt[%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x00419903
// FUNCTION: fn_00802
static int LuaGlueFunc_InsertKillbySkillAtOnceACH2(lua_State* L)  // 0x419903
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH2] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH2] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH2] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertKillbySkillAtOnceACH2] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_KILL_BY_SKILL_AT_ONCE2);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nDeathCnt[%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x00419A82
// FUNCTION: fn_00803
static int LuaGlueFunc_InsertLevelUpACH(lua_State* L)  // 0x419a82
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertLevelUpACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertLevelUpACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertLevelUpACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertLevelUpACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int level = (int)lua_tonumber(L, -1);
	if (level > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, level, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_LEVEL_UP);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nCompleteLevel [%d] ACHID [%d]", level, ID));
}

// OFFSET: 0x00419C03
// FUNCTION: fn_00804
static int LuaGlueFunc_InsertLimitItemInStoreACH(lua_State* L)  // 0x419c03
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertLimitItemInStoreACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertLimitItemInStoreACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertLimitItemInStoreACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertLimitItemInStoreACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int item = (int)lua_tonumber(L, -1);
	if (g_itpMgr.GetITP(item) == NULL)
		return PUSH_RESULT(L, false, ThreadText("Wrong itemID[%d], ACHID[%d]", item, ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, item, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_LIMIT_ITEM_IN_STORE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00419D8F
// FUNCTION: fn_00805
static int LuaGlueFunc_InsertMakePartyACH(lua_State* L)  // 0x419d8f
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertMakePartyACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertMakePartyACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertMakePartyACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_MAKE_PARTY);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00419EBD
// FUNCTION: fn_00806
static int LuaGlueFunc_InsertMarryACH(lua_State* L)  // 0x419ebd
{
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertMarryACH] argument 1st is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertMarryACH] argument 2nd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertMarryACH] argument 3rd is must number");
	const int ID = (int)lua_tonumber(L, -3);
	const int score = (int)lua_tonumber(L, -2);
	const int parentID = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, 1);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_MARRY);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x00419FEB
// FUNCTION: fn_00807
static int LuaGlueFunc_InsertMercenaryCallACH(lua_State* L)  // 0x419feb
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertMercenaryCallACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertMercenaryCallACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertMercenaryCallACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertMercenaryCallACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_MERCENARY_CALL);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CallCnt[%d], ACHID[%d]", count, ID));
}

// OFFSET: 0x0041A16A
// FUNCTION: fn_00808
static int LuaGlueFunc_InsertMontransformACH(lua_State* L)  // 0x41a16a
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertMontransformACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertMontransformACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertMontransformACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertMontransformACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_MONTRANSFORM);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong TransformCnt[%d], ACHID[%d]", count, ID));
}

// OFFSET: 0x0041A2E9
// FUNCTION: fn_00809
static int LuaGlueFunc_InsertPVPKillACH(lua_State* L)  // 0x41a2e9
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPVPKillACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPVPKillACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPVPKillACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPVPKillACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PVP_KILL);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong Kill Count [%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x0041A468
// FUNCTION: fn_00810
static int LuaGlueFunc_InsertPetEvolutionACH(lua_State* L)  // 0x41a468
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPetEvolutionACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPetEvolutionACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPetEvolutionACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPetEvolutionACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int monster = (int)lua_tonumber(L, -1);
	if (g_monParameter.GetMonsterName(monster) == NULL)
		return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d] is not found, nACHID[%d]", monster, ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, monster, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PET_EVOLUTION);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041A5F4
// FUNCTION: fn_00811
static int LuaGlueFunc_InsertPetFamiliarACH(lua_State* L)  // 0x41a5f4
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPetFamiliarACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPetFamiliarACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPetFamiliarACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPetFamiliarACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int monster = (int)lua_tonumber(L, -1);
	if (g_monParameter.GetMonsterName(monster) == NULL)
		return PUSH_RESULT(L, false, ThreadText("Invalid monster id -> [%d] is not found, nACHID[%d]", monster, ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, monster, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PET_FAMILIAR);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041A780
// FUNCTION: fn_00812
static int LuaGlueFunc_InsertPickItemPriceACH(lua_State* L)  // 0x41a780
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPickItemPriceACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPickItemPriceACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPickItemPriceACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPickItemPriceACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int price = (int)lua_tonumber(L, -1);
	if (price > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, price, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PICK_ITEM_PRICE);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nItemPrice[%d] ACHID [%d]", price, ID));
}

// OFFSET: 0x0041A901
// FUNCTION: fn_00813
static int LuaGlueFunc_InsertPickupBossCardACH(lua_State* L)  // 0x41a901
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPickupBossCardACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPickupBossCardACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPickupBossCardACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPickupBossCardACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PICKUP_BOSS_CARD);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041AA5A
// FUNCTION: fn_00814
static int LuaGlueFunc_InsertPriceForMarketACH(lua_State* L)  // 0x41aa5a
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int zeny = (int)lua_tonumber(L, -1);
	if (zeny > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, zeny);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PRICE_FOR_MARKET);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong Complete Zeny[%d] ACHID [%d]", zeny, ID));
}

// OFFSET: 0x0041ABD9
// FUNCTION: fn_00815
static int LuaGlueFunc_InsertPriceForMarketACH2(lua_State* L)  // 0x41abd9
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH2] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH2] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH2] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertPriceForMarketACH2] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int zeny = (int)lua_tonumber(L, -1);
	if (zeny > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, zeny);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_PRICE_FOR_MARKET2);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong CompleteZeny[%d] ACHID[%d]", zeny, ID));
}

// OFFSET: 0x0041AD58
// FUNCTION: fn_00816
static int LuaGlueFunc_InsertRefiningArmorACH(lua_State* L)  // 0x41ad58
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertRefiningArmorACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertRefiningArmorACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertRefiningArmorACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertRefiningArmorACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int refiningLevel = (int)lua_tonumber(L, -1);
	if (refiningLevel > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, refiningLevel, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_REFINING_ARMOR);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong refiningLevel[%d], ACHID[%d]", refiningLevel, ID));
}

// OFFSET: 0x0041AED9
// FUNCTION: fn_00817
static int LuaGlueFunc_InsertRefiningWeaponACH(lua_State* L)  // 0x41aed9
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertRefiningWeaponACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertRefiningWeaponACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertRefiningWeaponACH] argument 3rd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertRefiningWeaponACH] argument 4st is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertRefiningWeaponACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	const int weaponLevel = (int)lua_tonumber(L, -2);
	const int refiningLevel = (int)lua_tonumber(L, -1);
	if (weaponLevel > 0)
	{
		if (refiningLevel > 0)
		{
			std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTypeValue(ID, score, parentID, weaponLevel, refiningLevel, 1, false);
			if (!ret.first)
				return PUSH_RESULT(L, false, ret.second.c_str());
			ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_REFINING_WEAPON);
			return PUSH_RESULT(L, ret.first, ret.second.c_str());
		}
		else
			return PUSH_RESULT(L, false, ThreadText("Wrong refiningLevel[%d], ACHID[%d]", refiningLevel, ID));
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong weaponLevel[%d], ACHID[%d]", weaponLevel, ID));
}

// OFFSET: 0x0041B0A3
// FUNCTION: fn_00818
static int LuaGlueFunc_InsertResurrectionACH(lua_State* L)  // 0x41b0a3
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertResurrectionACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertResurrectionACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertResurrectionACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertResurrectionACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (count > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_RESURRECTION);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nCompleteCnt[%d] ACHID [%d]", count, ID));
}

// OFFSET: 0x0041B222
// FUNCTION: fn_00819
static int LuaGlueFunc_InsertResurrectionGuildACH(lua_State* L)  // 0x41b222
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertResurrectionGuildACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertResurrectionGuildACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertResurrectionGuildACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertResurrectionGuildACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_RESURRECTION_GUILD);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041B37B
// FUNCTION: fn_00820
static int LuaGlueFunc_InsertResurrectionIrrelevantACH(lua_State* L)  // 0x41b37b
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertResurrectionIrrelevantACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertResurrectionIrrelevantACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertResurrectionIrrelevantACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertResurrectionIrrelevantACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_RESURRECTION_IRRELEVANT);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041B4D4
// FUNCTION: fn_00821
static int LuaGlueFunc_InsertResurrectionPartyACH(lua_State* L)  // 0x41b4d4
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertResurrectionPartyACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertResurrectionPartyACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertResurrectionPartyACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertResurrectionPartyACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, count);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_RESURRECTION_PARTY);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041B62D
// FUNCTION: fn_00822
static int LuaGlueFunc_InsertReward(lua_State* L)  // 0x41b62d
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertReward] argument 1st is must number");
	if (!lua_isstring(L, -3))
		return PUSH_RESULT(L, false, "[InsertReward] argument 2nd is must string");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertReward] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertReward] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	std::string type = lua_tostring(L, -3);
	const int value1 = (int)lua_tonumber(L, -2);
	const int value2 = (int)lua_tonumber(L, -1);
	if (strcmp(type.c_str(), "ITEM") == 0)
	{
		if (g_itpMgr.GetITP(value1) == NULL)
			return PUSH_RESULT(L, false, ThreadText("[InsertReward] Invalid item ID -> [%d] is not found", value1));
		const std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertReward(ID, ACHREWARD_ITEM, value1, 0);
		if (!ret.first)
			return PUSH_RESULT(L, false, ThreadText("InsertReward : %s", ret.second.c_str()));
	}
	else if (strcmp(type.c_str(), "EFST") == 0)
	{
		if (value1 < 0)
			return PUSH_RESULT(L, false, ThreadText("[InsertReward] Invalid efst id -> [%d], ACHID [%d]", value1, ID));
		const std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertReward(ID, ACHREWARD_EFST, value1, value2);
		if (!ret.first)
			return PUSH_RESULT(L, false, ThreadText("InsertReward : %s", ret.second.c_str()));
	}
	else if (strcmp(type.c_str(), "TITLE") == 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTitle(value1, ID);
		if (!ret.first)
			return PUSH_RESULT(L, false, ThreadText("InsertReward : %s", ret.second.c_str()));
		ret = CAchievementMgr::GetObj()->InsertReward(ID, ACHREWARD_TITLE, value1, 0);
		if (!ret.first)
			return PUSH_RESULT(L, false, ThreadText("InsertReward : %s", ret.second.c_str()));
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong Reward Type [%s]", type.c_str()));
	return PUSH_RESULT(L, true, "good");
}

// OFFSET: 0x0041B932
// FUNCTION: fn_00823
static int LuaGlueFunc_InsertScriptDropMoneyACH(lua_State* L)  // 0x41b932
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertScriptDropMoney] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertScriptDropMoney] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertScriptDropMoney] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertScriptDropMoney] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int zeny = (int)lua_tonumber(L, -1);
	if (zeny > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertCount(ID, score, parentID, zeny);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_SCRIPT_DROP_MONEY);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong Zeny [%d] ACHID [%d]", zeny, ID));
}

// OFFSET: 0x0041BAB1
// FUNCTION: fn_00824
static int LuaGlueFunc_InsertScriptEventACH(lua_State* L)  // 0x41bab1
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertScriptEventACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertScriptEventACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertScriptEventACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertScriptEventACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, "countTable argument is must number");
		const int count = (int)lua_tonumber(L, -1);
		if (count == 0)
			break;
		const ACHIEVEMENT_ENTRY entry = { i - 1, count, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_SCRIPT_EVENT);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041BCAB
// FUNCTION: fn_00825
static int LuaGlueFunc_InsertSellMarketItemZenyACH(lua_State* L)  // 0x41bcab
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertSellMarketItemZenyACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertSellMarketItemZenyACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertSellMarketItemZenyACH] argument 3rd is must number");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertSellMarketItemZenyACH] argument 4st is must number");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	const int zeny = (int)lua_tonumber(L, -1);
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertValue(ID, score, parentID, zeny, 1, false);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_SELL_MARKET_ITEM_ZENY);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041BE08
// FUNCTION: fn_00826
static int LuaGlueFunc_InsertSkillAttackCheckStateACH(lua_State* L)  // 0x41be08
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertSkillAttackCheckStateACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertSkillAttackCheckStateACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertSkillAttackCheckStateACH] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertSkillAttackCheckStateACH] argument 4st is must string");
	if (!lua_isstring(L, -1))
		return PUSH_RESULT(L, false, "[InsertSkillAttackCheckStateACH] argument 5st is must string");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string stateName = lua_tostring(L, -2);
	std::string skillName = lua_tostring(L, -1);
	const int state = CScriptEnumMgr::GetObj()->Get(stateName.c_str());
	if (state < 0)
		return PUSH_RESULT(L, false, ThreadText("Wrong StateName[%s], ACHID[%d]", stateName.c_str(), ID));
	const int SKID = g_skillTypeInfoMgr.GetSKID(skillName.c_str());
	if (SKID == 0)
		return PUSH_RESULT(L, false, ThreadText("Wrong SkillName[%s], ACHID[%d]", skillName.c_str(), ID));
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTypeValue(ID, score, parentID, state, SKID, 1, true);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_SKILL_ATTACK_CHECK_STATE);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

// OFFSET: 0x0041C041
// FUNCTION: fn_00827
static int LuaGlueFunc_InsertSkillLevelUpACH(lua_State* L)  // 0x41c041
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertSkillLevelUpACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertSkillLevelUpACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertSkillLevelUpACH] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertSkillLevelUpACH] argument 4st is must string");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertSkillLevelUpACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string skillName = lua_tostring(L, -2);
	const int level = (int)lua_tonumber(L, -1);
	if (level > 0)
	{
		const unsigned short SKID = g_skillTypeInfoMgr.GetSKID(skillName.c_str());
		if (0 == SKID)
			return PUSH_RESULT(L, false, ThreadText("Wrong SkillName [%s] ACHID [%d]", skillName.c_str(), ID));
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTypeValue(ID, score, parentID, SKID, level, 1, true);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_SKILL_LEVEL_UP);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nLevel [%d] ACHID [%d]", level, ID));
}

// OFFSET: 0x0041C244
// FUNCTION: fn_00828
static int LuaGlueFunc_InsertStatusACH(lua_State* L)  // 0x41c244
{
	if (!lua_isnumber(L, -5))
		return PUSH_RESULT(L, false, "[InsertStatusACH] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertStatusACH] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertStatusACH] argument 3rd is must number");
	if (!lua_isstring(L, -2))
		return PUSH_RESULT(L, false, "[InsertStatusACH] argument 4st is must string");
	if (!lua_isnumber(L, -1))
		return PUSH_RESULT(L, false, "[InsertStatusACH] argument 5st is must number");
	const int ID = (int)lua_tonumber(L, -5);
	const int score = (int)lua_tonumber(L, -4);
	const int parentID = (int)lua_tonumber(L, -3);
	std::string statusName = lua_tostring(L, -2);
	const int status = CScriptEnumMgr::GetObj()->Get(statusName.c_str());
	const int value = (int)lua_tonumber(L, -1);
	if (status < 0)
		return PUSH_RESULT(L, false, ThreadText("Wrong nStatusID[%d] ACHID [%d]", status, ID));
	if (value > 0)
	{
		std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTypeValue(ID, score, parentID, status, value, 1, false);
		if (!ret.first)
			return PUSH_RESULT(L, false, ret.second.c_str());
		ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_STATUS);
		return PUSH_RESULT(L, ret.first, ret.second.c_str());
	}
	else
		return PUSH_RESULT(L, false, ThreadText("Wrong nStatusValue[%d] ACHID [%d]", value, ID));
}

// OFFSET: 0x0041C43D
// FUNCTION: fn_00829
static int LuaGlueFunc_InsertUseItemACH(lua_State* L)  // 0x41c43d
{
	if (!lua_isnumber(L, -4))
		return PUSH_RESULT(L, false, "[InsertUseItemACH] argument 1st is must number");
	if (!lua_isnumber(L, -3))
		return PUSH_RESULT(L, false, "[InsertUseItemACH] argument 2nd is must number");
	if (!lua_isnumber(L, -2))
		return PUSH_RESULT(L, false, "[InsertUseItemACH] argument 3rd is must number");
	if (lua_type(L, -1) != LUA_TTABLE)
		return PUSH_RESULT(L, false, "[InsertUseItemACH] argument 4st is must table");
	const int ID = (int)lua_tonumber(L, -4);
	const int score = (int)lua_tonumber(L, -3);
	const int parentID = (int)lua_tonumber(L, -2);
	std::vector<ACHIEVEMENT_ENTRY> table;
	for (int i = 1; i <= CPCAchievement::MAX_COUNT; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
		{
			lua_pop(L, 1);
			break;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
			return PUSH_RESULT(L, false, ThreadText("item table is must table. ACHID[%d]", ID));
		lua_pushstring(L, "id");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("item table argument 1st is must number, ACHID[%d]", ID));
		const int item = (int)lua_tonumber(L, -1);
		if (item <= 0 || g_itpMgr.GetITP(item) == NULL)
			return PUSH_RESULT(L, false, ThreadText("InsertUseItemACH::Invalid item id -> [%d] is not found", item));
		lua_pop(L, 1);
		lua_pushstring(L, "cnt");
		lua_gettable(L, -2);
		if (!lua_isnumber(L, -1))
			return PUSH_RESULT(L, false, ThreadText("Item table argument 2nd is must number, ACHID[%d]", ID));
		const int count = (int)lua_tonumber(L, -1);
		if (count <= 0)
			return PUSH_RESULT(L, false, ThreadText("InsertUseItemACH::Wrong Use Count [%d]", count));
		const ACHIEVEMENT_ENTRY entry = { item, count, i - 1 };
		table.push_back(entry);
		lua_pop(L, 1);
		lua_pop(L, 1);
	}
	std::pair<bool, std::string> ret = CAchievementMgr::GetObj()->InsertTable(ID, score, parentID, table);
	if (!ret.first)
		return PUSH_RESULT(L, false, ret.second.c_str());
	ret = CAchievementMgr::GetObj()->InsertEvent(ID, ACHEVENT_USE_ITEM);
	return PUSH_RESULT(L, ret.first, ret.second.c_str());
}

//---------------------------------------------------------------------------------------------------------------------
// OFFSET: 0x0041281B
// FUNCTION: fn_00702
CAchievementMgr::~CAchievementMgr()
{
	for (std::map<int, CAchievement*>::const_iterator iter = m_List.begin(); iter != m_List.end(); iter = m_List.erase(iter))
		delete iter->second;
	m_EventList.clear();
}

// OFFSET: 0x0041448D
// FUNCTION: fn_00716
bool CAchievementMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAchievementMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0041450C
// FUNCTION: fn_00717
void CAchievementMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00414738
// FUNCTION: fn_00725
bool CAchievementMgr::Init()
{
	if (!InitEventList())
		return false;
	if (!LoadAchievement())
		return false;
	if (!LoadCheckJobList())
		return false;
	if (!LoadGradeTable())
		return false;
	if (!LoadMsg())
		return false;
	return true;
}

// every event an achievement can have
// OFFSET: 0x00412C7A
// FUNCTION: fn_00715
bool CAchievementMgr::InitEventList()
{
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_KILL_BY_SKILL, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_KILL_BY_SKILL2, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_ADD_FRIEND, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_JOIN_CLAN, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_HAVE_MONEY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_GET_MVP, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_MARRY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CHANGE_JOB, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_LEVEL_UP, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_HUNT, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_HUNT2, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_USE_ITEM, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_GET_MVP_ITEM, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_ADOPT, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_GET_PARENTS, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PICK_ITEM_PRICE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_REFINING_WEAPON, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_REFINING_ARMOR, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_MERCENARY_CALL, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_MONTRANSFORM, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_MAKE_PARTY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_KILL_BY_SKILL_AT_ONCE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_KILL_BY_SKILL_AT_ONCE2, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_STATUS, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_RESURRECTION, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_GET_HANDICAP_STATE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PRICE_FOR_MARKET, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_DEAD_IN_MDUNGEON, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CREATOR, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PRICE_FOR_MARKET2, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_INDIVIUAL_ITEM_PRICE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_FAIL_REFINING, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_SCRIPT_DROP_MONEY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CARD_IN_STORE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_ITEM_IN_STORE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_SKILL_ATTACK_CHECK_STATE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_LIMIT_ITEM_IN_STORE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PICKUP_BOSS_CARD, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_FIRST_LOGIN, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_RESURRECTION_GUILD, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_RESURRECTION_PARTY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_RESURRECTION_IRRELEVANT, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_COMPLETE_ACHIEVEMENT, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_JOB_LEVEL_UP, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_JOB_AND_LEVEL_CHECK, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CREATE_CHATROOM, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CREATE_CHATROOM_DEAD, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_FULL_CHATROOM, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_SELL_MARKET_ITEM_ZENY, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_CAPTURE_MONSTER, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PET_FAMILIAR, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PET_EVOLUTION, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_SKILL_LEVEL_UP, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_KILL_BY_SKILL_MONSTER_AT_ONCE, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_SCRIPT_EVENT, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_PVP_KILL, LIST()));
	m_EventList.insert(std::map<int, LIST>::value_type(ACHEVENT_ACH_GRADE, LIST()));
	return true;
}

// runs a file and its main(), which returns whether all went well and a text
// OFFSET: 0x00415007
// FUNCTION: fn_00738
bool CAchievementMgr::LoadAchievement()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertKillBySkillACH", LuaGlueFunc_InsertKillBySkillACH);
	lua_register(L, "InsertKillBySkillACH2", LuaGlueFunc_InsertKillBySkillACH2);
	lua_register(L, "InsertAddFriendACH", LuaGlueFunc_InsertAddFriendACH);
	lua_register(L, "InsertJoinClanACH", LuaGlueFunc_InsertJoinClanACH);
	lua_register(L, "InsertHaveMoneyACH", LuaGlueFunc_InsertHaveMoneyACH);
	lua_register(L, "InsertGetMVPACH", LuaGlueFunc_InsertGetMVPACH);
	lua_register(L, "InsertMarryACH", LuaGlueFunc_InsertMarryACH);
	lua_register(L, "InsertChangeJobACH", LuaGlueFunc_InsertChangeJobACH);
	lua_register(L, "InsertLevelUpACH", LuaGlueFunc_InsertLevelUpACH);
	lua_register(L, "InsertHuntACH", LuaGlueFunc_InsertHuntACH);
	lua_register(L, "InsertHuntACH2", LuaGlueFunc_InsertHuntACH2);
	lua_register(L, "InsertUseItemACH", LuaGlueFunc_InsertUseItemACH);
	lua_register(L, "InsertGetMVPItemACH", LuaGlueFunc_InsertGetMVPItemACH);
	lua_register(L, "InsertAdoptACH", LuaGlueFunc_InsertAdoptACH);
	lua_register(L, "InsertGetParentsACH", LuaGlueFunc_InsertGetParentsACH);
	lua_register(L, "InsertPickItemPriceACH", LuaGlueFunc_InsertPickItemPriceACH);
	lua_register(L, "InsertRefiningWeaponACH", LuaGlueFunc_InsertRefiningWeaponACH);
	lua_register(L, "InsertRefiningArmorACH", LuaGlueFunc_InsertRefiningArmorACH);
	lua_register(L, "InsertMercenaryCallACH", LuaGlueFunc_InsertMercenaryCallACH);
	lua_register(L, "InsertMontransformACH", LuaGlueFunc_InsertMontransformACH);
	lua_register(L, "InsertMakePartyACH", LuaGlueFunc_InsertMakePartyACH);
	lua_register(L, "InsertKillbySkillAtOnceACH", LuaGlueFunc_InsertKillbySkillAtOnceACH);
	lua_register(L, "InsertKillbySkillAtOnceACH2", LuaGlueFunc_InsertKillbySkillAtOnceACH2);
	lua_register(L, "InsertStatusACH", LuaGlueFunc_InsertStatusACH);
	lua_register(L, "InsertResurrectionACH", LuaGlueFunc_InsertResurrectionACH);
	lua_register(L, "InsertGetHandicapStateACH", LuaGlueFunc_InsertGetHandicapStateACH);
	lua_register(L, "InsertPriceForMarketACH", LuaGlueFunc_InsertPriceForMarketACH);
	lua_register(L, "InsertDeadInMDungeonACH", LuaGlueFunc_InsertDeadInMDungeonACH);
	lua_register(L, "InsertCreatorACH", LuaGlueFunc_InsertCreatorACH);
	lua_register(L, "InsertPriceForMarketACH2", LuaGlueFunc_InsertPriceForMarketACH2);
	lua_register(L, "InsertIndiviualItemPriceInMarketACH", LuaGlueFunc_InsertIndiviualItemPriceInMarketACH);
	lua_register(L, "InsertFailRefiningACH", LuaGlueFunc_InsertFailRefiningACH);
	lua_register(L, "InsertScriptDropMoneyACH", LuaGlueFunc_InsertScriptDropMoneyACH);
	lua_register(L, "InsertCardInStoreACH", LuaGlueFunc_InsertCardInStoreACH);
	lua_register(L, "InsertItemInStoreACH", LuaGlueFunc_InsertItemInStoreACH);
	lua_register(L, "InsertSkillAttackCheckStateACH", LuaGlueFunc_InsertSkillAttackCheckStateACH);
	lua_register(L, "InsertLimitItemInStoreACH", LuaGlueFunc_InsertLimitItemInStoreACH);
	lua_register(L, "InsertPickupBossCardACH", LuaGlueFunc_InsertPickupBossCardACH);
	lua_register(L, "InsertFirstLoginACH", LuaGlueFunc_InsertFirstLoginACH);
	lua_register(L, "InsertResurrectionGuildACH", LuaGlueFunc_InsertResurrectionGuildACH);
	lua_register(L, "InsertResurrectionPartyACH", LuaGlueFunc_InsertResurrectionPartyACH);
	lua_register(L, "InsertResurrectionIrrelevantACH", LuaGlueFunc_InsertResurrectionIrrelevantACH);
	lua_register(L, "InsertCompleteAchievementACH", LuaGlueFunc_InsertCompleteAchievementACH);
	lua_register(L, "InsertJobLevelUpACH", LuaGlueFunc_InsertJobLevelUpACH);
	lua_register(L, "InsertJobAndLevelCheckACH", LuaGlueFunc_InsertJobAndLevelCheckACH);
	lua_register(L, "InsertCreateChatroomACH", LuaGlueFunc_InsertCreateChatroomACH);
	lua_register(L, "InsertCreateChatroomDeadACH", LuaGlueFunc_InsertCreateChatroomDeadACH);
	lua_register(L, "InsertFullChatroomACH", LuaGlueFunc_InsertFullChatroomACH);
	lua_register(L, "InsertSellMarketItemZenyACH", LuaGlueFunc_InsertSellMarketItemZenyACH);
	lua_register(L, "InsertCaptureMonsterACH", LuaGlueFunc_InsertCaptureMonsterACH);
	lua_register(L, "InsertPetFamiliarACH", LuaGlueFunc_InsertPetFamiliarACH);
	lua_register(L, "InsertPetEvolutionACH", LuaGlueFunc_InsertPetEvolutionACH);
	lua_register(L, "InsertSkillLevelUpACH", LuaGlueFunc_InsertSkillLevelUpACH);
	lua_register(L, "InsertKillBySkillMonsterAtOnceACH", LuaGlueFunc_InsertKillBySkillMonsterAtOnceACH);
	lua_register(L, "InsertScriptEventACH", LuaGlueFunc_InsertScriptEventACH);
	lua_register(L, "InsertPVPKillACH", LuaGlueFunc_InsertPVPKillACH);
	lua_register(L, "InsertACHGradeACH", LuaGlueFunc_InsertACHGradeACH);
	lua_register(L, "InsertReward", LuaGlueFunc_InsertReward);

	if (luaL_loadfile(L, "Achievement.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CAchievementMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CAchievementMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x004159B5
// FUNCTION: fn_00741
bool CAchievementMgr::LoadCheckJobList()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertCheckJobList", LuaGlueFunc_InsertCheckJobList);

	if (luaL_loadfile(L, "Achievement_CheckJobList.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_CheckJobList_LuaFile", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_CheckJobList_LuaFile", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_CheckJobList_LuaFile", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CAchievementMgr::Load_CheckJobList_LuaFile", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CAchievementMgr::Load_CheckJobList_LuaFile", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x004158A2
// FUNCTION: fn_00740
bool CAchievementMgr::LoadGradeTable()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertAchGradeTbl", LuaGlueFunc_InsertAchGradeTbl);

	if (luaL_loadfile(L, "Achievement_GradeTbl.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHPointTbl_LuaFile", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHPointTbl_LuaFile", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHPointTbl_LuaFile", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CAchievementMgr::Load_ACHPointTbl_LuaFile", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CAchievementMgr::Load_ACHPointTbl_LuaFile", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0041578F
// FUNCTION: fn_00739
bool CAchievementMgr::LoadMsg()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertAchievementRodexMsg", LuaGlueFunc_InsertAchievementRodexMsg);

	if (luaL_loadfile(L, "AchievementRodexMsg.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHMsg_LuaFile", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHMsg_LuaFile", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CAchievementMgr::Load_ACHMsg_LuaFile", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CAchievementMgr::Load_ACHMsg_LuaFile", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CAchievementMgr::Load_ACHMsg_LuaFile", MB_OK);
		return false;
	}
	return true;
}
// OFFSET: 0x004148FA
// FUNCTION: fn_00728
std::pair<bool, std::string> CAchievementMgr::InsertCount(const int in_ID, const int in_Score, const int in_ParentID, const int in_Target)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MissionOneCondition(in_ID, in_Score, in_ParentID, in_Target)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414A79
// FUNCTION: fn_00730
std::pair<bool, std::string> CAchievementMgr::InsertValue(const int in_ID, const int in_Score, const int in_ParentID, const int in_Value,
	const int in_Target, const bool in_isExact)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MissionTwoCondition(in_ID, in_Score, in_ParentID, in_Value, in_Target, in_isExact)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x004149B5
// FUNCTION: fn_00729
std::pair<bool, std::string> CAchievementMgr::InsertTypeValue(const int in_ID, const int in_Score, const int in_ParentID, const int in_Type,
	const int in_Value, const int in_Target, const bool in_isExact)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MissionThreeCondition(in_ID, in_Score, in_ParentID, in_Type, in_Value, in_Target, in_isExact)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414778
// FUNCTION: fn_00726
std::pair<bool, std::string> CAchievementMgr::InsertList(const int in_ID, const int in_Score, const int in_ParentID,
	const std::vector<int>& in_List, const int in_Target)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MissionCheckComparingList(in_ID, in_Score, in_ParentID, in_List, in_Target)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414836
// FUNCTION: fn_00727
std::pair<bool, std::string> CAchievementMgr::InsertListValue(const int in_ID, const int in_Score, const int in_ParentID,
	const std::vector<int>& in_List, const int in_Value, const int in_Target, const bool in_isExact)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MissionCheckComparingListOneCondition(in_ID, in_Score, in_ParentID, in_List, in_Value, in_Target, in_isExact)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414B3A
// FUNCTION: fn_00731
std::pair<bool, std::string> CAchievementMgr::InsertTable(const int in_ID, const int in_Score, const int in_ParentID,
	const std::vector<ACHIEVEMENT_ENTRY>& in_Table)
{
	if (Get(in_ID) != NULL)
		return std::make_pair(false, ThreadText("duplicate ACH ID [%d]", in_ID));
	m_List.insert(std::map<int, CAchievement*>::value_type(in_ID, new (std::nothrow) CACH_MultiMissionTwoCondition(in_ID, in_Score, in_ParentID, in_Table)));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414CB9
// FUNCTION: fn_00733
std::pair<bool, std::string> CAchievementMgr::InsertEvent(const int in_ID, const int in_Event)
{
	CAchievement* const achievement = Get(in_ID);
	if (achievement == NULL)
		return std::make_pair(false, ThreadText("InsertEventACH::can't found Achievement ID [%d]", in_ID));
	const std::map<int, LIST>::iterator found = m_EventList.find(in_Event);
	if (found == m_EventList.end())
		return std::make_pair(false, "InsertEventACH::Event ACHList find fail.");
	LIST& list = found->second;
	const LIST::const_iterator iter = std::find_if(list.begin(), list.end(),
		[in_ID](const CAchievement* in_pAchievement) { return in_pAchievement->GetID() == in_ID; });
	if (iter != list.end())
		return std::make_pair(false, "InsertEventACH::duplicate Achievement ID, EventACHList");
	list.push_back(achievement);
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414EE3
// FUNCTION: fn_00736
std::pair<bool, std::string> CAchievementMgr::InsertReward(const int in_ID, const int in_Type, const int in_Value1, const int in_Value2)
{
	CAchievement* const achievement = Get(in_ID);
	if (achievement == NULL)
		return std::make_pair(false, "InsertReward::can't found CAchievement");
	if (!achievement->InsertReward(in_Type, in_Value1, in_Value2))
		return std::make_pair(false, "InsertReward::failed SetRewardInfo()");
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414F64
// FUNCTION: fn_00737
std::pair<bool, std::string> CAchievementMgr::InsertTitle(const int in_TitleID, const int in_ID)
{
	const std::map<int, int>::iterator iter = m_TitleList.find(in_TitleID);
	if (iter != m_TitleList.end())
		return std::make_pair(false, ThreadText("duplicate titleID %d", in_TitleID));
	m_TitleList.insert(std::make_pair(in_TitleID, in_ID));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414D88
// FUNCTION: fn_00734
std::pair<bool, std::string> CAchievementMgr::InsertCheckJobList(const int in_Job, const int in_Karma, const std::vector<int>& in_List)
{
	const std::map<std::pair<int, int>, std::vector<int> >::iterator iter = m_CheckJobList.find(std::make_pair(in_Job, in_Karma));
	if (iter != m_CheckJobList.end())
		return std::make_pair(false, ThreadText("[InsertFirstLoginCheckJobList] duplicate JobID[%d], Karma [%d]", in_Job, in_Karma));
	m_CheckJobList.insert(std::map<std::pair<int, int>, std::vector<int> >::value_type(std::make_pair(in_Job, in_Karma), in_List));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414E47
// FUNCTION: fn_00735
std::pair<bool, std::string> CAchievementMgr::InsertGrade(const short in_Grade, const int in_Score)
{
	const std::map<short, int>::iterator iter = m_GradeTable.find(in_Grade);
	if (iter != m_GradeTable.end())
		return std::make_pair(false, ThreadText("[Achievement_gradeTbl.lua] duplicate grade %d", in_Grade));
	m_GradeTable.insert(std::map<short, int>::value_type(in_Grade, in_Score));
	return std::make_pair(true, "good");
}

// OFFSET: 0x00414BF5
// FUNCTION: fn_00732
std::pair<bool, std::string> CAchievementMgr::InsertMsg(const int in_ID, const std::string in_Msg)
{
	if (m_MsgTable.find(in_ID) != m_MsgTable.end())
		return std::make_pair(false, ThreadText("CAchievementMgr::InsertAchievementRodexMsg, duplicate MSG ID [%d]", in_ID));
	m_MsgTable.insert(std::make_pair(in_ID, in_Msg));
	return std::make_pair(true, "good");
}

// FOLDED: fn_00742
CAchievement* CAchievementMgr::Get(const int in_ID) const
{
	const std::map<int, CAchievement*>::const_iterator iter = m_List.find(in_ID);
	if (iter != m_List.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x004145BE
// FUNCTION: fn_00720
int CAchievementMgr::GetFirstLoginAchievementID() const
{
	const std::map<int, LIST>::const_iterator iter = m_EventList.find(ACHEVENT_FIRST_LOGIN);
	if (iter == m_EventList.end())
		return -1;
	return iter->second.empty() ? -1 : iter->second.front()->GetID();
}

// OFFSET: 0x004145FD
// FUNCTION: fn_00721
short CAchievementMgr::GetGrade(const int in_Score, const short in_Grade)
{
	const std::map<short, int>::const_iterator next = m_GradeTable.find((short)(in_Grade + 1));
	if (next != m_GradeTable.end() && in_Score >= next->second)
	{
		for (std::map<short, int>::const_reverse_iterator iter = m_GradeTable.rbegin(); iter != m_GradeTable.rend(); ++iter)
		{
			if (iter->second <= in_Score)
				return iter->first;
		}
	}
	return in_Grade;
}

// OFFSET: 0x00414594
// FUNCTION: fn_00719
int CAchievementMgr::GetGradeScore(const short in_Grade) const
{
	const std::map<short, int>::const_iterator iter = m_GradeTable.find(in_Grade);
	if (iter == m_GradeTable.end())
		return 0;
	return iter->second;
}

// OFFSET: 0x004146E7
// FUNCTION: fn_00724
int CAchievementMgr::GetGradeRange(const short in_Grade) const
{
	std::map<short, int>::const_iterator iter = m_GradeTable.find((short)(in_Grade + 1));
	if (iter == m_GradeTable.end())
		return 0;
	const int next = iter->second;
	iter = m_GradeTable.find(in_Grade);
	if (iter == m_GradeTable.end())
		return 0;
	return next - iter->second;
}

// OFFSET: 0x00414679
// FUNCTION: fn_00722
const char* CAchievementMgr::GetMsg(const int in_ID) const
{
	std::map<int, std::string>::const_iterator iter = m_MsgTable.find(in_ID);
	return iter != m_MsgTable.end() ? iter->second.c_str() : "";
}

// OFFSET: 0x004146B4
// FUNCTION: fn_00723
int CAchievementMgr::GetTitleAchievementID(const int in_TitleID) const
{
	const std::map<int, int>::const_iterator iter = m_TitleList.find(in_TitleID);
	if (iter == m_TitleList.end())
		return -1;
	return iter->second;
}

// OFFSET: 0x00415AFA
// FUNCTION: fn_00743
int CAchievementMgr::Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count) const
{
	if (!in_List.IsLoaded())
		return 0;
	const std::map<int, LIST>::const_iterator found = m_EventList.find(in_Event);
	if (found == m_EventList.end())
		return 0;
	const LIST& list = found->second;
	if (list.empty())
		return 0;
	std::vector<int> completed;
	for (const CAchievement* const achievement : list)
		achievement->Update(in_List, completed, in_Count);
	return (int)completed.size();
}

// OFFSET: 0x00415BA1
// FUNCTION: fn_00744
int CAchievementMgr::Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count, const int in_Value1) const
{
	if (!in_List.IsLoaded())
		return 0;
	const std::map<int, LIST>::const_iterator found = m_EventList.find(in_Event);
	if (found == m_EventList.end())
		return 0;
	const LIST& list = found->second;
	if (list.empty())
		return 0;
	std::vector<int> completed;
	for (const CAchievement* const achievement : list)
		achievement->Update(in_List, completed, in_Count, in_Value1);
	return (int)completed.size();
}

// OFFSET: 0x00415C4B
// FUNCTION: fn_00745
int CAchievementMgr::Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count, const int in_Value1, const int in_Value2) const
{
	if (!in_List.IsLoaded())
		return 0;
	const std::map<int, LIST>::const_iterator found = m_EventList.find(in_Event);
	if (found == m_EventList.end())
		return 0;
	const LIST& list = found->second;
	if (list.empty())
		return 0;
	std::vector<int> completed;
	for (const CAchievement* const achievement : list)
		achievement->Update(in_List, completed, in_Count, in_Value1, in_Value2);
	return (int)completed.size();
}

// OFFSET: 0x00412BDE
// FUNCTION: fn_00714
int CAchievementMgr::UpdateJob(CPCAchievementMgr& in_List, const int in_Job, const int in_Karma)
{
	int count = 0;
	const std::map<std::pair<int, int>, std::vector<int> >::const_iterator iter = m_CheckJobList.find(std::make_pair(in_Job, in_Karma));
	if (iter == m_CheckJobList.end())
		return 0;
	const std::vector<int> jobs = iter->second;
	for (std::vector<int>::const_iterator job = jobs.begin(); job != jobs.end(); ++job)
		count += Update(in_List, ACHEVENT_CHANGE_JOB, 1, *job);
	return count;
}

// whether the player's list is loaded isn't asked here, unlike the events above
// OFFSET: 0x00414524
// FUNCTION: fn_00718
void CAchievementMgr::Edit(CPCAchievementMgr& in_List, const int in_ID, const int in_Index, const int in_Value) const
{
	const std::map<int, LIST>::const_iterator iter = m_EventList.find(ACHEVENT_SCRIPT_EVENT);
	if (iter == m_EventList.end())
		return;
	for (const CAchievement* const achievement : iter->second)
	{
		if (in_ID == achievement->GetID())
			achievement->Edit(in_List, in_Index, in_Value);
	}
}

// OFFSET: 0x00412B7F
// FUNCTION: fn_00713
void CAchievementMgr::CheckCompleted(CPCAchievementMgr& in_List) const
{
	const std::map<int, LIST>::const_iterator iter = m_EventList.find(ACHEVENT_COMPLETE_ACHIEVEMENT);
	if (iter == m_EventList.end())
		return;
	for (const CAchievement* const achievement : iter->second)
		static_cast<const CACH_MultiMissionTwoCondition*>(achievement)->CheckCompleted(in_List);
}
