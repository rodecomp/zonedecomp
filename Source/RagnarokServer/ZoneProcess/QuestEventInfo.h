// CQuestEventInfo: one quest of a player's quest log (QuestEventInfo.cpp, base build PDB). Parameter names are ours.
#pragma once

class CQuestEventInfo
{
public:
	CQuestEventInfo();
	virtual ~CQuestEventInfo();
	void Initialize();
	void SetPlayTime(long in_startTime, long in_misTime, bool in_isTimeMission);
	long GetPlayStartTime();
	long GetPlayEndingTime();
	void ClearQuest();
	bool IsTimeMission() const { return m_isTimeMission; }  // names ours
	bool IsComplete() const { return m_complete; }
	unsigned long m_qID;
	bool m_active;
	bool m_isUpdate;
	bool m_isTimeMission;
	long m_startTime;
	long m_misTime;
	bool m_complete;
};
