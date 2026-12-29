// LTCG passes `this` in eax to every function here but the virtual destructor and GetPlayEndingTime.
#include "QuestEventInfo.h"

// OFFSET: 0x006BE842
// FUNCTION: fn_17527
CQuestEventInfo::CQuestEventInfo()
{
	ClearQuest();
}

// OFFSET: 0x006BE854
// FUNCTION: fn_17528
CQuestEventInfo::~CQuestEventInfo()
{
	ClearQuest();
}

// OFFSET: 0x006BE8A4
// FUNCTION: fn_17532
void CQuestEventInfo::Initialize()
{
	ClearQuest();
	m_active = true;
	m_isUpdate = false;
	m_startTime = 0;
	m_misTime = 0;
	m_complete = false;
}

// OFFSET: 0x006BE881
// FUNCTION: fn_17530
void CQuestEventInfo::ClearQuest()
{
	m_qID = 0;
	m_active = true;
	m_isTimeMission = false;
	m_startTime = 0;
	m_complete = false;
}

// OFFSET: 0x006BE894
// FUNCTION: fn_17531
long CQuestEventInfo::GetPlayEndingTime()
{
	if (m_isTimeMission == true)
		return m_misTime + m_startTime;

	return 0;
}

// OFFSET: 0x006BE8BF
// FUNCTION: fn_17533
void CQuestEventInfo::SetPlayTime(long in_startTime, long in_misTime, bool in_isTimeMission)
{
	m_startTime = in_startTime;
	m_misTime = in_misTime;
	m_isTimeMission = in_isTimeMission;
}

long CQuestEventInfo::GetPlayStartTime()
{
	return m_startTime;
}
