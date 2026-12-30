// CInsertCoupleADBWork: made by CPC's wedding code (no source). The wedding time goes to the database as a FILETIME.
#include "CInsertCoupleADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D5F87
// FUNCTION: fn_18273
CInsertCoupleADBWork::CInsertCoupleADBWork(const unsigned long in_AID, const unsigned long in_MaleGID,
	const unsigned long in_FemaleGID)
	: NAsyncDBWork(TYPE_INSERT_COUPLE), m_Result(RESULT_ERROR_UNKNOWN), m_AID(in_AID), m_MaleGID(in_MaleGID),
	  m_FemaleGID(in_FemaleGID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D602F
// FUNCTION: fn_18275
bool CInsertCoupleADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbTime = sizeof(FILETIME);
	SYSTEMTIME WeddingTime = {0};
	FILETIME Time;
	GetLocalTime(&WeddingTime);
	SystemTimeToFileTime(&WeddingTime, &Time);

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_MaleGID, 0, NULL);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_FemaleGID, 0, NULL);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, sizeof(FILETIME), 0, (SQLPOINTER)&Time, 0,
		&cbTime);

	SQLRETURN ret = Handler.ExecDirect("{call InsertCouple2(?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinsertcoupleadbwork.cpp", 38, NULL);
		return false;
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
