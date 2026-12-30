// CLoadCharNameADBWork: made by CPC (no source).
#include "LoadCharNameADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D75A0
// FUNCTION: fn_18323
CLoadCharNameADBWork::CLoadCharNameADBWork(const unsigned int in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_LOAD_CHARNAME), m_GID(in_GID), m_Result(RESULT_ERROR_UNKNOWN)
{
	this->NAsyncDBWork::Init(in_AID);
	SecureZeroMemory(m_CharacterName, sizeof(m_CharacterName));
}

// OFFSET: 0x006D75F6
// FUNCTION: fn_18324
CLoadCharNameADBWork::~CLoadCharNameADBWork()
{
}

// OFFSET: 0x006D765A
// FUNCTION: fn_18326
bool CLoadCharNameADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetCharName(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcharnameadbwork.cpp", 33, NULL);
		return false;
	}

	SQLINTEGER cbName = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, m_CharacterName, 24, &cbName);

	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		m_Result = RESULT_SUCCESS;
		m_CharacterName[24] = '\0';
		break;
	case SQL_NO_DATA:
		m_Result = RESULT_ERROR_NOT_EXIST;
		break;
	default:
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcharnameadbwork.cpp", 52, NULL);
		return false;
	}
	return true;
}
