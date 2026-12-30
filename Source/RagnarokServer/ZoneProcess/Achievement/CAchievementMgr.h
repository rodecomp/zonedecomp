// CAchievementMgr: the achievements (ASB7, Achievement\CAchievementMgr.cpp; the object at 0x976774). The Lua files name
// them: Achievement.lua gives each one's id, score, the achievement it needs first, its condition and rewards,
// Achievement_CheckJobList.lua the job changes, Achievement_GradeTbl.lua the score of each grade and
// AchievementRodexMsg.lua the texts of the reward mails. ASB7 only. The class names are Gravity's (RTTI), the
// conditions' and all members' are ours. The player's list is CPCAchievementMgr.
#pragma once
#include "../AegisBuilds.h"

#include <map>
#include <string>
#include <vector>

class CPC;
class CPCAchievement;
class CPCAchievementMgr;

// What happened, the key of CAchievementMgr's lists. The names are the Lua functions' (Insert...ACH), the last words say
// what the values are: "value" is the one that must match, the count is added.
enum enumACHIEVEMENT_EVENT
{
	ACHEVENT_KILL_BY_SKILL = 3,  // the killer; value: skill
	ACHEVENT_KILL_BY_SKILL2 = 4,  // the dead player; value: skill
	ACHEVENT_ADD_FRIEND = 5,  // value: number of friends
	ACHEVENT_PVP_KILL = 6,
	ACHEVENT_JOIN_CLAN = 7,
	ACHEVENT_HAVE_MONEY = 8,  // value: zeny
	ACHEVENT_GET_MVP = 9,
	ACHEVENT_MARRY = 0xa,
	ACHEVENT_SCRIPT_EVENT = 0xb,  // only the script function EditAchievement
	ACHEVENT_CHANGE_JOB = 0xc,  // value: job
	ACHEVENT_LEVEL_UP = 0xd,  // value: level
	ACHEVENT_HUNT = 0xe,  // value: monster
	ACHEVENT_HUNT2 = 0xf,  // the player died; value: monster
	ACHEVENT_USE_ITEM = 0x10,  // value: item
	ACHEVENT_GET_MVP_ITEM = 0x15,  // value: item
	ACHEVENT_ADOPT = 0x16,
	ACHEVENT_GET_PARENTS = 0x17,
	ACHEVENT_PICK_ITEM_PRICE = 0x18,  // value: the item's price
	ACHEVENT_REFINING_WEAPON = 0x1b,  // values: weapon level, refining level
	ACHEVENT_REFINING_ARMOR = 0x1c,  // value: refining level
	ACHEVENT_MERCENARY_CALL = 0x1d,
	ACHEVENT_MONTRANSFORM = 0x1e,
	ACHEVENT_MAKE_PARTY = 0x1f,
	ACHEVENT_KILL_BY_SKILL_AT_ONCE = 0x20,  // the killer
	ACHEVENT_KILL_BY_SKILL_AT_ONCE2 = 0x21,  // the dead player
	ACHEVENT_STATUS = 0x24,  // values: status number, its value
	ACHEVENT_RESURRECTION = 0x25,
	ACHEVENT_GET_HANDICAP_STATE = 0x27,  // value: state
	ACHEVENT_PRICE_FOR_MARKET = 0x28,  // the seller; count: zeny
	ACHEVENT_DEAD_IN_MDUNGEON = 0x2b,
	ACHEVENT_CREATOR = 0x2c,
	ACHEVENT_PRICE_FOR_MARKET2 = 0x2d,  // the buyer; count: zeny
	ACHEVENT_INDIVIUAL_ITEM_PRICE = 0x2e,  // the seller; value: item, count: zeny
	ACHEVENT_FAIL_REFINING = 0x2f,
	ACHEVENT_SCRIPT_DROP_MONEY = 0x30,  // count: zeny
	ACHEVENT_CARD_IN_STORE = 0x31,  // value: number of cards
	ACHEVENT_ITEM_IN_STORE = 0x32,  // value: number of items
	ACHEVENT_SKILL_ATTACK_CHECK_STATE = 0x33,  // values: the target's state, skill
	ACHEVENT_LIMIT_ITEM_IN_STORE = 0x34,  // value: item
	ACHEVENT_PICKUP_BOSS_CARD = 0x35,
	ACHEVENT_FIRST_LOGIN = 0x36,
	ACHEVENT_RESURRECTION_GUILD = 0x37,
	ACHEVENT_RESURRECTION_PARTY = 0x38,
	ACHEVENT_RESURRECTION_IRRELEVANT = 0x39,
	ACHEVENT_COMPLETE_ACHIEVEMENT = 0x3a,  // value: achievement
	ACHEVENT_JOB_LEVEL_UP = 0x3b,  // value: job level
	ACHEVENT_JOB_AND_LEVEL_CHECK = 0x3c,  // values: job, level
	ACHEVENT_CREATE_CHATROOM = 0x3d,
	ACHEVENT_CREATE_CHATROOM_DEAD = 0x3e,
	ACHEVENT_FULL_CHATROOM = 0x3f,
	ACHEVENT_SELL_MARKET_ITEM_ZENY = 0x40,  // value: zeny
	ACHEVENT_CAPTURE_MONSTER = 0x41,  // value: monster
	ACHEVENT_PET_FAMILIAR = 0x42,  // value: monster
	ACHEVENT_PET_EVOLUTION = 0x43,  // value: monster
	ACHEVENT_SKILL_LEVEL_UP = 0x44,  // values: skill, level
	ACHEVENT_KILL_BY_SKILL_MONSTER_AT_ONCE = 0x45,  // value: monster
	ACHEVENT_ACH_GRADE = 0x46,  // value: grade
};

enum enumACHIEVEMENT_REWARD
{
	ACHREWARD_ITEM = 1,  // item
	ACHREWARD_EFST = 2,  // state, its time
	ACHREWARD_TITLE = 3,  // title
};

class CAchievement
{
public:
	struct REWARD  // 0xc bytes
	{
		int type;  // enumACHIEVEMENT_REWARD
		int value1;
		int value2;
	};

	CAchievement(const int in_ID, const int in_Score, const int in_ParentID);  // 0x4107e8
	// An event with its count and none, one or two values. A condition has the one of its number of values, the others
	// do nothing.
	// FOLDED: fn_00632
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count) const {}
	// FOLDED: fn_00642
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1) const {}
	// FOLDED: fn_00643
	virtual void Update(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, const int in_Count, const int in_Value1,
		const int in_Value2) const {}
	// FOLDED: fn_00632
	virtual void Edit(CPCAchievementMgr& in_List, const int in_Index, const int in_Value) const {}  // the script's
	virtual ~CAchievement();

	bool InsertReward(const int in_Type, const int in_Value1, const int in_Value2);  // 0x410d61: three at most
	void GetRewardList(std::vector<REWARD>& out_List) const;  // 0x410cfa

	int GetID() const { return m_ID; }
	int GetScore() const { return m_Score; }

protected:
	bool IsParentDone(CPCAchievementMgr& in_List, const std::vector<int>& in_Completed) const;  // 0x410d1d
	static void Complete(CPCAchievementMgr& in_List, std::vector<int>& out_Completed, CPCAchievement* in_pAchievement,
		const int in_Score, const int in_ID);  // 0x41091b
	static void Complete(CPCAchievementMgr& in_List, CPCAchievement* in_pAchievement, const int in_Score, const int in_ID);  // 0x410950

protected:
	enum { MAX_REWARD = 3 };

	const int m_ID;  // +0x4
	const int m_Score;  // +0x8
	const int m_ParentID;  // +0xc: the achievement that comes first; 0 none
	std::vector<REWARD> m_RewardList;  // +0x10
};

struct ACHIEVEMENT_ENTRY  // 0xc bytes: one of up to ten values, each with a count of its own
{
	int value;
	int target;
	int index;

	// INLINED
	ACHIEVEMENT_ENTRY(const int in_Value, const int in_Target, const int in_Index)
		: value(in_Value), target(in_Target), index(in_Index) {}
};

class CAchievementMgr  // 0x38 bytes
{
public:
	typedef std::vector<CAchievement*> LIST;

	static bool CreateInstance();  // 0x41448d
	static void DestroyInstance();  // 0x41450c
	static CAchievementMgr* GetObj() { return m_cpSelf; }

	// For the Lua functions: false and why it failed, or true and "good". One for each kind of condition.
	std::pair<bool, std::string> InsertCount(const int in_ID, const int in_Score, const int in_ParentID, const int in_Target);  // 0x4148fa
	std::pair<bool, std::string> InsertValue(const int in_ID, const int in_Score, const int in_ParentID, const int in_Value,
		const int in_Target, const bool in_isExact);  // 0x414a79
	std::pair<bool, std::string> InsertTypeValue(const int in_ID, const int in_Score, const int in_ParentID, const int in_Type,
		const int in_Value, const int in_Target, const bool in_isExact);  // 0x4149b5
	std::pair<bool, std::string> InsertList(const int in_ID, const int in_Score, const int in_ParentID,
		const std::vector<int>& in_List, const int in_Target);  // 0x414778
	std::pair<bool, std::string> InsertListValue(const int in_ID, const int in_Score, const int in_ParentID,
		const std::vector<int>& in_List, const int in_Value, const int in_Target, const bool in_isExact);  // 0x414836
	std::pair<bool, std::string> InsertTable(const int in_ID, const int in_Score, const int in_ParentID,
		const std::vector<ACHIEVEMENT_ENTRY>& in_Table);  // 0x414b3a
	std::pair<bool, std::string> InsertEvent(const int in_ID, const int in_Event);  // 0x414cb9
	std::pair<bool, std::string> InsertReward(const int in_ID, const int in_Type, const int in_Value1, const int in_Value2);  // 0x414ee3
	std::pair<bool, std::string> InsertTitle(const int in_TitleID, const int in_ID);  // 0x414f64
	std::pair<bool, std::string> InsertCheckJobList(const int in_Job, const int in_Karma, const std::vector<int>& in_List);  // 0x414d88
	std::pair<bool, std::string> InsertGrade(const short in_Grade, const int in_Score);  // 0x414e47
	std::pair<bool, std::string> InsertMsg(const int in_ID, const std::string in_Msg);  // 0x414bf5

	CAchievement* Get(const int in_ID) const;  // 0x415ac8
	int GetFirstLoginAchievementID() const;  // 0x4145be: -1 none
	short GetGrade(const int in_Score, const short in_Grade);  // 0x4145fd: the highest grade this score has
	int GetGradeScore(const short in_Grade) const;  // 0x414594
	int GetGradeRange(const short in_Grade) const;  // 0x4146e7: from this grade's score to the next one's; 0 for the last
	const char* GetMsg(const int in_ID) const;  // 0x414679
	int GetTitleAchievementID(const int in_TitleID) const;  // 0x4146b4: -1 none

	// How many achievements the event completes. 0x415afa, 0x415ba1, 0x415c4b: by the number of values
	int Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count) const;
	int Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count, const int in_Value1) const;
	int Update(CPCAchievementMgr& in_List, const int in_Event, const int in_Count, const int in_Value1, const int in_Value2) const;
	int UpdateJob(CPCAchievementMgr& in_List, const int in_Job, const int in_Karma);  // 0x412bde
	void Edit(CPCAchievementMgr& in_List, const int in_ID, const int in_Index, const int in_Value) const;  // 0x414524
	void CheckCompleted(CPCAchievementMgr& in_List) const;  // 0x412b7f

private:
	// OFFSET: 0x00412499
	// FUNCTION: fn_00690
	CAchievementMgr() { m_bOK = true; }  // 0x412499
	virtual ~CAchievementMgr();  // 0x41281b
	bool Init();  // 0x414738
	bool InitEventList();  // 0x412c7a
	bool LoadAchievement();  // 0x415007
	bool LoadCheckJobList();  // 0x4159b5
	bool LoadGradeTable();  // 0x4158a2
	bool LoadMsg();  // 0x41578f

private:
	static CAchievementMgr* m_cpSelf;  // 0x976774

	bool m_bOK;  // +0x4
	std::map<int, CAchievement*> m_List;  // +0x8: by the id
	std::map<int, LIST> m_EventList;  // +0x10: by the event
	std::map<std::pair<int, int>, std::vector<int> > m_CheckJobList;  // +0x18: job and karma, to jobs
	std::map<int, int> m_TitleList;  // +0x20: title to achievement
	std::map<short, int> m_GradeTable;  // +0x28: the score a grade needs
	std::map<int, std::string> m_MsgTable;  // +0x30
};

// Ours: the calls the rest of the zone makes. Nothing happens before the player's list is loaded.
#define UpdateAchievement(in_pPC, ...) CAchievementMgr::GetObj()->Update((in_pPC)->m_achievementMgr, __VA_ARGS__)
