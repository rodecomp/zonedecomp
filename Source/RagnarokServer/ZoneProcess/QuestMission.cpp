// CQuestMission: ReplaceMonsterName turns each hunted monster's sprite name into its monster name
// (g_monParameter), and fails with a message box on a fourth monster or an unknown name.
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime)
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "QuestMission.h"
#include "ThreadText.h"
#include <string.h>
#include <time.h>
#include "CDateTime.h"

// OFFSET: 0x00710CB6
// FUNCTION: fn_19749
TDATA_HUNT& TQUEST_HUNT::operator[](const int in_Index)
{
	if (in_Index < 0 || in_Index >= _countof(m_Hunts))
	{
		// GLOBAL: gl_01994
		static TDATA_HUNT s_Empty;
		return s_Empty;
	}
	return m_Hunts[in_Index];
}

// OFFSET: 0x007106C3
// FUNCTION: fn_19735
CQuestMission::CQuestMission()
{
	m_questID = 0;
	m_playTime = 0;
	m_huntCount = 0;
}

// OFFSET: 0x00710724
// FUNCTION: fn_19736
CQuestMission::~CQuestMission()
{
	m_questID = 0;
	m_playTime = 0;
	m_huntCount = 0;
}

// OFFSET: 0x00710C50
// FUNCTION: fn_19748
int CQuestMission::SetQuest(unsigned long questID, TQUEST_MISSION* mission)
{
	if (questID < 1 || mission == NULL)
		return -1;

	if ((unsigned int)mission->hunt_count > 3)
		return -1;
	m_questID = questID;
	m_questName = mission->questName;
	m_playTime = mission->time;
	m_hunt = mission->hunt;
	m_huntCount = mission->hunt_count;
	m_fixedTime = mission->fixedTime;
	return 1;
}

// OFFSET: 0x00710ADC
// FUNCTION: fn_19746
bool CQuestMission::GetQuest(TQUEST_MISSION* mission)
{
	if (m_questID < 1)
		return false;

	mission->questID = m_questID;
	mission->questName = m_questName;
	mission->time = m_playTime;
	for (int i = 0; i < m_huntCount; ++i)
		mission->hunt[i] = m_hunt[i];
	mission->hunt_count = m_huntCount;
	mission->fixedTime = m_fixedTime;
	return true;
}

// seconds from the start to the next fixed time
// OFFSET: 0x00710830
// FUNCTION: fn_19740
int CQuestMission::GetFixedPlayTime(long in_startTime) const
{
	const struct tm now = *localtime(&in_startTime);
	unsigned short year = (unsigned short)(now.tm_year + 1900);
	unsigned short month = (unsigned short)(now.tm_mon + 1);
	const int today = now.tm_mday;
	unsigned short day = (unsigned short)today;
	int addTime = 0;
	switch (m_fixedTime.kind)
	{
	case 1:
		if (now.tm_wday != m_fixedTime.date.wday || now.tm_hour >= m_fixedTime.date.hour)
		{
			const int addDays = m_fixedTime.date.wday - now.tm_wday;
			if (addDays > 0)
				addTime = addDays * 86400;
			else
				addTime = (addDays + 7) * 86400;
		}
		break;
	case 2:
		if (now.tm_hour < m_fixedTime.date.hour)
			addTime = (m_fixedTime.date.month - 1) * 86400;
		else
			addTime = m_fixedTime.date.month * 86400;
		break;
	case 3:
		{
			const int nowTime = today * 100 + now.tm_hour;
			day = m_fixedTime.date.day;
			if (nowTime >= m_fixedTime.date.day * 100 + m_fixedTime.date.hour)
			{
				if (now.tm_mon + 1 == 12)
				{
					++year;
					month = 1;
				}
				else
					++month;
			}
		}
		break;
	case 4:
		if (now.tm_hour >= m_fixedTime.date.hour)
			addTime = 86400;
		break;
	default:
		return 0;
	}
	CDateTime end;
	end.SetTime(year, month, day, m_fixedTime.date.hour);
	const long endTime = (long)end.GetTime_t() + addTime;
	return endTime > in_startTime ? endTime - in_startTime : 0;
}

// OFFSET: 0x00710981
// FUNCTION: fn_19741
const TDATA_HUNT* CQuestMission::GetHunt(__int64 huntIdent)
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		const TDATA_HUNT& hunt = m_hunt[i];
		if (hunt.huntIdent == huntIdent)
			return &hunt;
	}
	return NULL;
}

// OFFSET: 0x007109B9
// FUNCTION: fn_19742
int CQuestMission::GetMaxCountByIdent(__int64 huntIdent)
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		const TDATA_HUNT& hunt = m_hunt[i];
		if (hunt.huntIdent == huntIdent)
			return hunt.max_huntCount;
	}
	return 0;
}

// 0x710b5a: a hunt with an option has no monster name, and the hunts after it stay as they are
// OFFSET: 0x00710B5A
// FUNCTION: fn_19747
bool CQuestMission::ReplaceMonsterName()
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		TDATA_HUNT& hunt = m_hunt[i];
		const int spriteID = g_monParameter.GetJobID(hunt.mobName);
		if (spriteID == -1 && (hunt.flag != 0 || hunt.minLevel != 0 || hunt.maxLevel != 0))
			return true;

		const std::string monsterName = g_monParameter.GetMonsterNameString(spriteID);
		if (monsterName.empty())
		{
			MessageBoxA(NULL, ThreadText("Hunting Monster Name Is NULL, questID = %d, SpriteName = %s, SptiteID = %d \n",
				m_questID, hunt.mobName.c_str(), spriteID), "ERROR", MB_OK);
			return false;
		}
		hunt.mobName = monsterName;
	}
	return true;
}

// OFFSET: 0x00710A30
// FUNCTION: fn_19744
int CQuestMission::GetMobMaxCount(unsigned long mobIdent)
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		TDATA_HUNT& hunt = m_hunt[i];
		if (hunt.mobIdent == mobIdent)
			return hunt.max_huntCount;
	}
	return 0;
}

// OFFSET: 0x007109F6
// FUNCTION: fn_19743
QUEST_HUNT_IDENT CQuestMission::GetMissionIdent(unsigned long mobIdent)
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		const TDATA_HUNT& hunt = m_hunt[i];
		if (hunt.mobIdent == mobIdent)
			return hunt.huntIdent;
	}
	return 0;
}

// OFFSET: 0x00710A64
// FUNCTION: fn_19745
std::string CQuestMission::GetMobName(unsigned long mobIdent)
{
	for (int i = 0; i < m_huntCount; ++i)
	{
		const TDATA_HUNT& hunt = m_hunt[i];
		if (hunt.mobIdent == mobIdent)
			return hunt.mobName;
	}
	return "";
}
