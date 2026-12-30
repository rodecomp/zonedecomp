// CElementalDeleteADBWork: made by CPC's elemental code (no source).
#include "ElementalDeleteADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D6C1E
// FUNCTION: fn_18298
CElementalDeleteADBWork::CElementalDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_ELEMENTAL_DELETE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6C65
// FUNCTION: fn_18299
CElementalDeleteADBWork::~CElementalDeleteADBWork()
{
}

// OFFSET: 0x006D6D60
// FUNCTION: fn_18302
bool CElementalDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	switch (this->Delete(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_ELEMENTAL_DELETE;
		return false;
	default:
		m_Result = RESULT_ERROR_ELEMENTAL_DELETE;
		return true;
	}

	return true;
}

// OFFSET: 0x006D6CC9
// FUNCTION: fn_18301
NAsyncDBWork::enumRETURN CElementalDeleteADBWork::Delete(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, sizeof(m_GID), &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_elemental_delete(?)}");
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\elementaldeleteadbwork.cpp", 56, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}
