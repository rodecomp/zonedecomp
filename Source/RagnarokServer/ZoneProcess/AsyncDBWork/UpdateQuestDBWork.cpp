// CUpdateQuestDBWork: made by CPC's quest code (no source) through CObjectRecycleMgr. The play time goes to the
// database as a timestamp.
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "UpdateQuestDBWork.h"
#include "CDateTime.h"
#include "AegisChanges.h"

// OFFSET: 0x006E0A85
// FUNCTION: fn_18551
CUpdateQuestDBWork::CUpdateQuestDBWork()
	: NAsyncDBWork(TYPE_UPDATE_QUEST), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E0AFD
// FUNCTION: fn_18553
CUpdateQuestDBWork::~CUpdateQuestDBWork()
{
}

// OFFSET: 0x006E0CA4
// FUNCTION: fn_18559
void CUpdateQuestDBWork::Init(const unsigned long in_AID, const int in_GID, const int in_QID, const bool in_Complete,
	const bool in_Active, const int in_Mob_1_Id, const short in_Mob_1_Count, const int in_Mob_2_Id,
	const short in_Mob_2_Count, const int in_Mob_3_Id, const short in_Mob_3_Count, const long in_PlayTime)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_QID = in_QID;
	m_Complete = in_Complete;
	m_Active = in_Active;
	m_Mob_1_Id = in_Mob_1_Id;
	m_Mob_2_Id = in_Mob_2_Id;
	m_Mob_3_Id = in_Mob_3_Id;
	m_Mob_1_Count = in_Mob_1_Count;
	m_Mob_2_Count = in_Mob_2_Count;
	m_Mob_3_Count = in_Mob_3_Count;
	m_PlayTime = in_PlayTime;
	m_Result = RESULT_ERROR_UNKNOWN;
}

// OFFSET: 0x006E0D7A
// FUNCTION: fn_18561
NAsyncDBWork::enumRETURN CUpdateQuestDBWork::UpdateQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID,
	const bool in_Complete, const bool in_Active, const int in_Mob_1_Id, const short in_Mob_1_Count,
	const int in_Mob_2_Id, const short in_Mob_2_Count, const int in_Mob_3_Id, const short in_Mob_3_Count,
	const long in_PlayTime)
{
	NODBCHandler Handler(in_ODBCCtrl);
	TIMESTAMP_STRUCT PlayTime = CDateTime(in_PlayTime);
	SQLINTEGER cbTime = sizeof(TIMESTAMP_STRUCT);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_QID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, (SQLPOINTER)&in_Complete, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, (SQLPOINTER)&in_Active, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_1_Id, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_1_Count, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_2_Id, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_2_Count, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_3_Id, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_3_Count, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, (SQLPOINTER)&PlayTime,
		sizeof(TIMESTAMP_STRUCT), &cbTime);

	SQLRETURN ret = Handler.ExecDirect("{call usp_update_quest(?, ?, ? ,?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\updatequestdbwork.cpp", 86, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E0BC5
// FUNCTION: fn_18557
bool CUpdateQuestDBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->UpdateQuest(in_ODBCCtrl, m_GID, m_QID, m_Complete, m_Active, m_Mob_1_Id, m_Mob_1_Count, m_Mob_2_Id,
		m_Mob_2_Count, m_Mob_3_Id, m_Mob_3_Count, m_PlayTime))
	{
	case RETURN_SUCCESS:
		m_Result = RESULT_SUCCESS;
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_QUESTEVENT;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_QUESTEVENT;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}

// Init 0x6e0d06, the query 0x6e0f4e
// OFFSET: 0x006E0AC1
// FUNCTION: fn_18552
CUpdateQuestDBWorkEX::CUpdateQuestDBWorkEX()
	: NAsyncDBWork(TYPE_UPDATE_QUEST_EX), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E0B3F
// FUNCTION: fn_18554
CUpdateQuestDBWorkEX::~CUpdateQuestDBWorkEX()
{
}

// OFFSET: 0x006E0D06
// FUNCTION: fn_18560
void CUpdateQuestDBWorkEX::Init(const unsigned long in_AID, const int in_GID, const int in_QID, const bool in_Complete,
	const bool in_Active, const __int64 in_Hunt_1_Ident, const short in_Hunt_1_Count, const __int64 in_Hunt_2_Ident,
	const short in_Hunt_2_Count, const __int64 in_Hunt_3_Ident, const short in_Hunt_3_Count, const long in_PlayTime)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_QID = in_QID;
	m_Complete = in_Complete;
	m_Active = in_Active;
	m_Hunt_1_Ident = in_Hunt_1_Ident;
	m_Hunt_2_Ident = in_Hunt_2_Ident;
	m_Hunt_3_Ident = in_Hunt_3_Ident;
	m_Hunt_1_Count = in_Hunt_1_Count;
	m_Hunt_2_Count = in_Hunt_2_Count;
	m_Hunt_3_Count = in_Hunt_3_Count;
	m_PlayTime = in_PlayTime;
	m_Result = RESULT_ERROR_UNKNOWN;
}

// OFFSET: 0x006E0F4E
// FUNCTION: fn_18562
NAsyncDBWork::enumRETURN CUpdateQuestDBWorkEX::UpdateQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID,
	const short in_Complete, const short in_Active, const __int64 in_Hunt_1_Ident, const short in_Hunt_1_Count,
	const __int64 in_Hunt_2_Ident, const short in_Hunt_2_Count, const __int64 in_Hunt_3_Ident, const short in_Hunt_3_Count,
	const long in_PlayTime)
{
	NODBCHandler Handler(in_ODBCCtrl);
	TIMESTAMP_STRUCT PlayTime = CDateTime(in_PlayTime);
	SQLINTEGER cbTime = sizeof(TIMESTAMP_STRUCT);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_QID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Complete, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Active, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, (SQLPOINTER)&in_Hunt_1_Ident, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Hunt_1_Count, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, (SQLPOINTER)&in_Hunt_2_Ident, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Hunt_2_Count, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, (SQLPOINTER)&in_Hunt_3_Ident, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Hunt_3_Count, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, (SQLPOINTER)&PlayTime,
		sizeof(TIMESTAMP_STRUCT), &cbTime);

	SQLRETURN ret = Handler.ExecDirect("{call usp_update_quest_ex2(?, ?, ? ,?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\updatequestdbwork.cpp", 201, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E0C30
// FUNCTION: fn_18558
bool CUpdateQuestDBWorkEX::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->UpdateQuest(in_ODBCCtrl, m_GID, m_QID, m_Complete, m_Active, m_Hunt_1_Ident, m_Hunt_1_Count, m_Hunt_2_Ident,
		m_Hunt_2_Count, m_Hunt_3_Ident, m_Hunt_3_Count, m_PlayTime))
	{
	case RETURN_SUCCESS:
		m_Result = RESULT_SUCCESS;
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_QUESTEVENT;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_QUESTEVENT;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}
