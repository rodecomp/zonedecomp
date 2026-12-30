// CSaveBattleFieldADBWork: made by CPC's battlefield code (no source).
#include "SaveBattleFieldADBWork.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"

// OFFSET: 0x006DF273
// FUNCTION: fn_18483
CSaveBattleFieldADBWork::CSaveBattleFieldADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const char in_campID, const short in_x, const short in_y)
	: NAsyncDBWork(TYPE_SAVE_BATTLEFIELD), m_AID(in_AID), m_GID(in_GID), m_Result(RESULT_ERROR_UNKNOWN),
	  m_campID(in_campID), m_x(in_x), m_y(in_y)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DF2D4
// FUNCTION: fn_18484
CSaveBattleFieldADBWork::~CSaveBattleFieldADBWork()
{
}

// OFFSET: 0x006DF338
// FUNCTION: fn_18486
bool CSaveBattleFieldADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	bool ret = false;
	switch (this->SaveBattleFieldInfo(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_ERROR_ODBC:
		break;
	default:
		ret = true;
		break;
	}
	m_Result = RESULT_ERROR_SAVE_BATTLEFIELD;
	return ret;
}

// OFFSET: 0x006DF36A
// FUNCTION: fn_18487
NAsyncDBWork::enumRETURN CSaveBattleFieldADBWork::SaveBattleFieldInfo(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	char campID[2] = {0};
	campID[0] = m_campID;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, 2, 0, (SQLPOINTER)campID, 0, &cbStr);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&m_x, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&m_y, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call UpdateBattleFieldInfo(?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\savebattlefieldadbwork.cpp", 54, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}
