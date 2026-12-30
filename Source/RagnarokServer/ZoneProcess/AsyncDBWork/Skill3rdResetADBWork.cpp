// CSkill3rdResetADBWork: made by Skill3rd::Reset (PC.cpp, no source), whose only caller passes AFTER_ACTION_RESET:
// LTCG folds it into the constructor.
#include "Skill3rdResetADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006DFBC4
// FUNCTION: fn_18513
CSkill3rdResetADBWork::CSkill3rdResetADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const enumAfterAction in_AfterAction)
	: NAsyncDBWork(TYPE_SKILL3RD_RESET), m_Result(RESULT_ERROR_UNKNOWN), m_AID(in_AID), m_GID(in_GID),
	  m_AfterAction(in_AfterAction)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DFC15
// FUNCTION: fn_18514
CSkill3rdResetADBWork::~CSkill3rdResetADBWork()
{
}

// OFFSET: 0x006DFCAA
// FUNCTION: fn_18517
NAsyncDBWork::enumRETURN CSkill3rdResetADBWork::Skill3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_reset(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\skill3rdresetadbwork.cpp", 43, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DFC79
// FUNCTION: fn_18516
bool CSkill3rdResetADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->Skill3rd_Delete(in_ODBCCtrl, m_GID))
	{
	case RETURN_SUCCESS:
		m_Result = RESULT_SUCCESS;
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_UNKNOWN;
		break;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		break;
	}
	return false;
}
