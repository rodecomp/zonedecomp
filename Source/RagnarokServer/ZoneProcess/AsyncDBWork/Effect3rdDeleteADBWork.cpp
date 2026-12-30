// CEffect3rdDeleteADBWork: made by Effect3rd::Delete (no source).
#include "Effect3rdDeleteADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D6620
// FUNCTION: fn_18284
CEffect3rdDeleteADBWork::CEffect3rdDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const int in_EffectID)
	: NAsyncDBWork(TYPE_EFFECT3RD_DELETE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID), m_EffectID(in_EffectID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6671
// FUNCTION: fn_18285
CEffect3rdDeleteADBWork::~CEffect3rdDeleteADBWork()
{
}

// OFFSET: 0x006D66D5
// FUNCTION: fn_18287
NAsyncDBWork::enumRETURN CEffect3rdDeleteADBWork::Effect3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID,
	const int in_EffectID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_EffectID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_effect_Rebuild_delete(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\effect3rddeleteadbwork.cpp", 91, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D6786
// FUNCTION: fn_18288
bool CEffect3rdDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->Effect3rd_Delete(in_ODBCCtrl, m_GID, m_EffectID))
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
