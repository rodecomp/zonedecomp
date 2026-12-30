// CInsertQuestDBWork: made by CPC's quest code (no source) through CObjectRecycleMgr. The play time goes to the
// database as a timestamp.
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "InsertQuestDBWork.h"
#include "CDateTime.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

// OFFSET: 0x006E0349
// FUNCTION: fn_18539
CInsertQuestDBWork::CInsertQuestDBWork()
	: NAsyncDBWork(TYPE_INSERT_QUEST), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E03C1
// FUNCTION: fn_18541
CInsertQuestDBWork::~CInsertQuestDBWork()
{
}

// OFFSET: 0x006E0568
// FUNCTION: fn_18547
void CInsertQuestDBWork::Init(const unsigned int in_AID, const int in_GID, const int in_QID, const short in_Complete,
	const short in_Active, const int in_Mob_1_Id, const short in_Mob_1_Count, const int in_Mob_2_Id,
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

// OFFSET: 0x006E0646
// FUNCTION: fn_18549
NAsyncDBWork::enumRETURN CInsertQuestDBWork::InsertQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID,
	const short in_Complete, const short in_Active, const int in_Mob_1_Id, const short in_Mob_1_Count,
	const int in_Mob_2_Id, const short in_Mob_2_Count, const int in_Mob_3_Id, const short in_Mob_3_Count,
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
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_1_Id, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Mob_1_Count, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_2_Id, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Mob_2_Count, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Mob_3_Id, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Mob_3_Count, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, (SQLPOINTER)&PlayTime,
		sizeof(TIMESTAMP_STRUCT), &cbTime);

	SQLRETURN ret = Handler.ExecDirect("{call usp_insert_quest(?, ?, ? ,?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\insertquestdbwork.cpp", 85, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\insertquestdbwork.cpp", 86,
			"call usp_insert_quest(%d, %d, %d, %d, %d , %d, %d, %d, %d, %d", in_GID, in_QID, in_Complete, in_Active,
			in_Mob_1_Id, in_Mob_1_Count, in_Mob_2_Id, in_Mob_2_Count, in_Mob_3_Id, in_Mob_3_Count);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E0489
// FUNCTION: fn_18545
bool CInsertQuestDBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->InsertQuest(in_ODBCCtrl, m_GID, m_QID, m_Complete, m_Active, m_Mob_1_Id, m_Mob_1_Count, m_Mob_2_Id,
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

// Init 0x6e05ce, the query 0x6e085e
// OFFSET: 0x006E0385
// FUNCTION: fn_18540
CInsertQuestDBWorkEX::CInsertQuestDBWorkEX()
	: NAsyncDBWork(TYPE_INSERT_QUEST_EX), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E0403
// FUNCTION: fn_18542
CInsertQuestDBWorkEX::~CInsertQuestDBWorkEX()
{
}

// OFFSET: 0x006E05CE
// FUNCTION: fn_18548
void CInsertQuestDBWorkEX::Init(const unsigned int in_AID, const int in_GID, const int in_QID, const short in_Complete,
	const short in_Active, const __int64 in_Hunt_1_Ident, const short in_Hunt_1_Count, const __int64 in_Hunt_2_Ident,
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

// OFFSET: 0x006E085E
// FUNCTION: fn_18550
NAsyncDBWork::enumRETURN CInsertQuestDBWorkEX::InsertQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID,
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

	SQLRETURN ret = Handler.ExecDirect("{call usp_insert_quest_ex2(?, ?, ? ,?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\insertquestdbwork.cpp", 202, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\insertquestdbwork.cpp", 203,
			"call usp_insert_quest_ex2(%d, %d, %d, %d, %I64d, %d, %I64d, %d, %I64d, %d", in_GID, in_QID, in_Complete, in_Active,
			in_Hunt_1_Ident, in_Hunt_1_Count, in_Hunt_2_Ident, in_Hunt_2_Count, in_Hunt_3_Ident, in_Hunt_3_Count);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E04F4
// FUNCTION: fn_18546
bool CInsertQuestDBWorkEX::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->InsertQuest(in_ODBCCtrl, m_GID, m_QID, m_Complete, m_Active, m_Hunt_1_Ident, m_Hunt_1_Count, m_Hunt_2_Ident,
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
