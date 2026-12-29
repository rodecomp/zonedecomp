// CLevelPenaltyMgr: experience and item drop percentages by the level difference to a monster, from
// LevelPenalty.lua. Members as the base build's PDB declares them.
#pragma once

class CCharacter;

class CLevelPenaltyMgr
{
public:
	float GetExpRatio(int in_Level, CCharacter* in_cpTarget) const;
	int GetItemDropPercent(int in_Level, CCharacter* in_cpTarget) const;
	bool isOK() const { return m_bOK; }

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CLevelPenaltyMgr* GetObj() { return m_cpSelf; }

private:
	enum { MIN_LEVEL_DIFF = -40, MAX_LEVEL_DIFF = 40, TBL_SIZE = MAX_LEVEL_DIFF - MIN_LEVEL_DIFF + 1 };

	bool LoadTbl(const char* in_TblName, int* out_Tbl);
	// Inlined at every use in the base build; the test image (/OPT:NOREF) keeps it out of line unless forced, as
	// with the STL members of ScriptLib and zone7 (#24). __forceinline is ours, not Gravity's.
	static __forceinline int GetTblIdx(int in_LevelDiff)
	{
		if (in_LevelDiff < MIN_LEVEL_DIFF)
			in_LevelDiff = MIN_LEVEL_DIFF;
		if (in_LevelDiff > MAX_LEVEL_DIFF)
			in_LevelDiff = MAX_LEVEL_DIFF;
		return in_LevelDiff - MIN_LEVEL_DIFF;
	}
	bool Create();

private:
	CLevelPenaltyMgr();
	virtual ~CLevelPenaltyMgr();

private:
	static CLevelPenaltyMgr* m_cpSelf;
	bool m_bOK;
	int m_ExpTbl[TBL_SIZE];
	int m_ItemDropTbl[TBL_SIZE];
	int m_MvpExpTbl[TBL_SIZE];
	int m_MvpItemDropTbl[TBL_SIZE];

private:
	CLevelPenaltyMgr& operator=(const CLevelPenaltyMgr&);
};
