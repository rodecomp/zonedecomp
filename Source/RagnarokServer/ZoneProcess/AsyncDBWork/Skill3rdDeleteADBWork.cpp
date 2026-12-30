// CSkill3rdDeleteADBWork: made by Skill3rd::Delete (PC.cpp, no source).
#include "Skill3rdDeleteADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006DF94C
// FUNCTION: fn_18507
CSkill3rdDeleteADBWork::CSkill3rdDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const int in_SKID, const int in_What)
	: NAsyncDBWork(TYPE_SKILL3RD_DELETE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID), m_SKID(in_SKID),
	  m_What(in_What)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DF9A3
// FUNCTION: fn_18508
CSkill3rdDeleteADBWork::~CSkill3rdDeleteADBWork()
{
}

// OFFSET: 0x006DFA62
// FUNCTION: fn_18511
NAsyncDBWork::enumRETURN CSkill3rdDeleteADBWork::Skill3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID,
	const int in_SKID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SKID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_delete(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\skill3rddeleteadbwork.cpp", 59, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DFB13
// FUNCTION: fn_18512
NAsyncDBWork::enumRETURN CSkill3rdDeleteADBWork::Skill3rd_DeleteCoolTime(NODBCCtrl& in_ODBCCtrl, const int in_GID,
	const int in_SKID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SKID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call dbo.usp_Skill_CoolTime_delete(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\skill3rddeleteadbwork.cpp", 79, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DFA07
// FUNCTION: fn_18510
bool CSkill3rdDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;

	if (m_What & WHAT_SKILL)
	{
		switch (this->Skill3rd_Delete(in_ODBCCtrl, m_GID, m_SKID))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	if (m_What & WHAT_COOLTIME)
	{
		switch (this->Skill3rd_DeleteCoolTime(in_ODBCCtrl, m_GID, m_SKID))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	return true;
}
