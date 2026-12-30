// CInsertFamilyADBWork: made by CPC's adoption code (no source). The procedure returns the family's index; the time
// goes to the database as a FILETIME.
#include "CInsertFamilyADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D6126
// FUNCTION: fn_18276
CInsertFamilyADBWork::CInsertFamilyADBWork(const unsigned long in_AID, const unsigned long in_FatherGID,
	const unsigned long in_MotherGID, const unsigned long in_BabyGID)
	: NAsyncDBWork(TYPE_INSERT_FAMILY), m_Result(RESULT_ERROR_UNKNOWN), m_FatherGID(in_FatherGID),
	  m_MotherGID(in_MotherGID), m_BabyGID(in_BabyGID), m_Index(0)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D61D4
// FUNCTION: fn_18278
bool CInsertFamilyADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbTime = sizeof(FILETIME);
	SYSTEMTIME Now = {0};
	FILETIME Time;
	GetLocalTime(&Now);
	SystemTimeToFileTime(&Now, &Time);

	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Index, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_FatherGID, 0, NULL);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_MotherGID, 0, NULL);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_BabyGID, 0, NULL);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, sizeof(FILETIME), 0, (SQLPOINTER)&Time, 0,
		&cbTime);

	SQLRETURN ret = Handler.ExecDirect("{? = call InsertFamily(?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinsertfamilyadbwork.cpp", 41, NULL);
		return false;
	}
	while (SQL_NO_DATA != (ret = Handler.MoreResults()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinsertfamilyadbwork.cpp", 51, NULL);
			return false;
		}
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
