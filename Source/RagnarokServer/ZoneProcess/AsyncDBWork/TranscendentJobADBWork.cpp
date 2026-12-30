// CTranscendentJobADBWork: made by CPC's job change (PC.cpp, no source).
#include "TranscendentJobADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006DFE80
// FUNCTION: fn_18523
CTranscendentJobADBWork::CTranscendentJobADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_JOB_TRANSCENDENT), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DFECB
// FUNCTION: fn_18524
CTranscendentJobADBWork::~CTranscendentJobADBWork()
{
}

// OFFSET: 0x006DFF60
// FUNCTION: fn_18527
NAsyncDBWork::enumRETURN CTranscendentJobADBWork::Transcendent(NODBCCtrl& in_ODBCCtrl, const int in_GID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_job_transcendent(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\transcendentjobadbwork.cpp", 41, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DFF2F
// FUNCTION: fn_18526
bool CTranscendentJobADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->Transcendent(in_ODBCCtrl, m_GID))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
