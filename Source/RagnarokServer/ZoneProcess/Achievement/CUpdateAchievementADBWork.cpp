// CUpdateAchievementADBWork (ASB7, see the header).
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "PC.h"  // first: winsock2.h before windows.h
#include "CUpdateAchievementADBWork.h"

#include "CharacterMgr.h"
#include "ZoneProcessStuff.h"
#include "CDateTime.h"
#include "NODBCSession.h"
#include <string>
#include <time.h>

static const char* const g_File = "AsyncDBWork\\CUpdateAchievementADBWork.cpp";

// OFFSET: 0x006CD9CC
// FUNCTION: fn_18023
CUpdateAchievementADBWork::~CUpdateAchievementADBWork()
{
}

// OFFSET: 0x006CD976
// FUNCTION: fn_18022
CUpdateAchievementADBWork::CUpdateAchievementADBWork() : NAsyncWork(WORKNAME::UpdateAchievement),
	m_Result(1), m_AID(0), m_GID(0)
{
}

// OFFSET: 0x006CDA87
// FUNCTION: fn_18026
void CUpdateAchievementADBWork::Reset()
{
	m_Result = 1;
	m_AID = 0;
	m_GID = 0;
}

// OFFSET: 0x006CDA30
// FUNCTION: fn_18025
void CUpdateAchievementADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const ACHIEVEMENT_DATA& in_Data)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Data = in_Data;
	m_Result = 1;
}

// OFFSET: 0x006CDACF
// FUNCTION: fn_18028
bool CUpdateAchievementADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbTime = SQL_NTS;
	CDateTime when(m_Data.CompleteTime);
	if (m_Data.CompleteTime <= 0)
		when.GetNowTime();  // not completed yet: the time of the save
	TIMESTAMP_STRUCT completeTime = when;
	std::string query = "{call usp_update_achievement(?,?,";
	SQLUSMALLINT column = 1;
	Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Data.ID, 0, &cbInt);
	for (int i = 0; i < CPCAchievement::MAX_COUNT; ++i)
	{
		Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Data.Count[i], 0, &cbInt);
		query += "?,";
	}
	Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_BIT, 0, 0, &m_Data.bComplete, 0, &cbInt);
	Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_BIT, 0, 0, &m_Data.bReward, 0, &cbInt);
	Handler.BindParameter(column++, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &completeTime,
		sizeof(completeTime), &cbTime);
	query += "?,?,?)}";
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString(g_File, 0x4c, NULL);
		return false;
	}
	m_Result = 0;
	return false;
}

// OFFSET: 0x006CDA97
// FUNCTION: fn_18027
void CUpdateAchievementADBWork::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc != NULL && m_Result != 0)
		pc->AddErrorCnt(g_File, 0x5e, 4, timeGetTime());
}
