// CPCAchievementMgr: a player's achievements (ASB7, Achievement\CPCAchievementMgr.cpp; in CPC at +0x1b6c). The list
// comes with the log-on (usp_get_achievement); each change is saved by CUpdateAchievementADBWork and sent to the client.
// The class names are Gravity's (RTTI), the members' are ours. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include <map>
#include <deque>
#include <vector>

class CPC;

struct ACHIEVEMENT_DATA  // 0x38 bytes: a row of the database, name ours
{
	int ID;
	int Count[10];
	bool bComplete;  // +0x2c
	long CompleteTime;  // +0x30
	bool bReward;  // +0x34
};

class CPCAchievement  // 0x38 bytes
{
public:
	enum { MAX_COUNT = 10 };

	CPCAchievement(const int in_ID);  // 0x436558
	// OFFSET: 0x0043536B
	// FUNCTION: fn_01644
	virtual ~CPCAchievement() {}

	bool AddCount(const int in_Index, const int in_Count, const int in_Target);  // 0x43667f: true when it is full
	bool SetCount(const int in_Index, const int in_Count, const int in_Target);  // 0x436591
	bool IsReached(const int in_Index, const int in_Target) const;  // 0x43661a
	int GetCount(const int in_Index) const;  // 0x436603
	void Complete();  // 0x436638
	ACHIEVEMENT_DATA GetData() const;  // 0x4365bc
	void SetData(const ACHIEVEMENT_DATA& in_Data);  // 0x436649: all but the id

	int GetID() const { return m_ID; }
	const int* GetCountList() const { return m_Count; }
	bool IsCompleted() const { return m_isCompleted; }
	bool IsRewarded() const { return m_isRewarded; }
	void SetRewarded() { m_isRewarded = true; }
	long GetCompleteTime() const { return m_CompleteTime; }

private:
	int m_ID;  // +0x4
	int m_Count[MAX_COUNT];  // +0x8
	bool m_isCompleted;  // +0x30
	bool m_isRewarded;  // +0x31
	long m_CompleteTime;  // +0x34
};

class CPCAchievementMgr  // 0x2c bytes
{
public:
	CPCAchievementMgr();
	// OFFSET: 0x00435372
	// FUNCTION: fn_01645
	virtual ~CPCAchievementMgr() {}

	bool Init(CPC* in_pOwner);  // 0x435f0f
	CPC* GetOwner() const { return m_pOwner; }
	bool IsLoaded() const { return m_isLoaded; }

	bool Load(const std::vector<ACHIEVEMENT_DATA>& in_List);  // 0x435a75: false if the list can't be right
	void Process();  // 0x436012: one of the waiting updates

	CPCAchievement* Find(const int in_ID);  // 0x436062
	CPCAchievement* Get(const int in_ID);  // 0x435f60: made if it is not there
	bool IsRewarded(const int in_ID);  // 0x435fed: completed, and the reward taken
	int GetCount(const int in_ID, const int in_Index);  // 0x435cc2: 0 without it

	void AddScore(const int in_Score);  // 0x4359ab
	void Push(const int in_Event, const int in_Value);  // 0x435f3f: updates the next Process calls make
	void Save(const ACHIEVEMENT_DATA& in_Data);  // 0x4359e7
	static void Notify(CPC* in_pPC, const CPCAchievement* in_pAchievement);  // 0x436092
	void ReqReward(const int in_ID);  // 0x435ce9

	int GetScore() const { return m_Score; }
	short GetGrade() const { return m_Grade; }

private:
	std::map<int, CPCAchievement> m_List;  // +0x4: by the id
	CPC* m_pOwner;  // +0xc
	int m_Score;  // +0x10
	short m_Grade;  // +0x14
	bool m_isLoaded;  // +0x16
	std::deque<std::pair<int, int> > m_Queue;  // +0x18: event, value
};
