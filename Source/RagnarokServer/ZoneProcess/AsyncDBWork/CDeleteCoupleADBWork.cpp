// CDeleteCoupleADBWork: binds the GID with no length indicator.
#include "CDeleteCoupleADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D5D07
// FUNCTION: fn_18266
CDeleteCoupleADBWork::CDeleteCoupleADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_DELETE_COUPLE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D5DA5
// FUNCTION: fn_18268
bool CDeleteCoupleADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, NULL);

	SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteCouple(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cdeletecoupleadbwork.cpp", 25, NULL);
		return false;
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
