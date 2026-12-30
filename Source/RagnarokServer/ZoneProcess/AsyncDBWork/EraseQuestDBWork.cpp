// CEraseQuestDBWork: made by CPC's quest code (no source) through CObjectRecycleMgr.
#include "EraseQuestDBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006DFFF5
// FUNCTION: fn_18528
CEraseQuestDBWork::CEraseQuestDBWork()
	: NAsyncDBWork(TYPE_ERASE_QUEST), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E006D
// FUNCTION: fn_18530
CEraseQuestDBWork::~CEraseQuestDBWork()
{
}

// OFFSET: 0x006E0323
// FUNCTION: fn_18538
void CEraseQuestDBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_QID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_QID = in_QID;
	m_Result = RESULT_ERROR_UNKNOWN;
}

// OFFSET: 0x006E0135
// FUNCTION: fn_18534
NAsyncDBWork::enumRETURN CEraseQuestDBWork::EraseQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_QID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_erase_quest(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\erasequestdbwork.cpp", 55, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E0297
// FUNCTION: fn_18536
bool CEraseQuestDBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->EraseQuest(in_ODBCCtrl, m_GID, m_QID))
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

// Init 0x6e0323, the query 0x6e01e6
// OFFSET: 0x006E0031
// FUNCTION: fn_18529
CEraseQuestDBWorkEX::CEraseQuestDBWorkEX()
	: NAsyncDBWork(TYPE_ERASE_QUEST_EX), m_GID(0), m_QID(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006E00AF
// FUNCTION: fn_18531
CEraseQuestDBWorkEX::~CEraseQuestDBWorkEX()
{
}

// FOLDED: fn_18538
void CEraseQuestDBWorkEX::Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_QID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_QID = in_QID;
	m_Result = RESULT_ERROR_UNKNOWN;
}

// OFFSET: 0x006E01E6
// FUNCTION: fn_18535
NAsyncDBWork::enumRETURN CEraseQuestDBWorkEX::EraseQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_QID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_erase_quest_ex(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\erasequestdbwork.cpp", 126, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006E02DD
// FUNCTION: fn_18537
bool CEraseQuestDBWorkEX::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->EraseQuest(in_ODBCCtrl, m_GID, m_QID))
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
