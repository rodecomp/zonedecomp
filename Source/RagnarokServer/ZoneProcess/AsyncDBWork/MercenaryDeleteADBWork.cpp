// CMercenaryDeleteADBWork: made by CPC's mercenary code (no source). Delete checks the procedure's count column.
#include "MercenaryDeleteADBWork.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"

// OFFSET: 0x006DCEF1
// FUNCTION: fn_18430
CMercenaryDeleteADBWork::CMercenaryDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const int in_reason)
	: NAsyncDBWork(TYPE_MERCENARY_DELETE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID),
	  m_reason(in_reason)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DCF42
// FUNCTION: fn_18431
CMercenaryDeleteADBWork::~CMercenaryDeleteADBWork()
{
}

// OFFSET: 0x006DD08A
// FUNCTION: fn_18434
bool CMercenaryDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	bool ret = false;
	switch (this->Delete(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_ERROR_ODBC:
		break;
	default:
		ret = true;
		break;
	}
	m_Result = RESULT_ERROR_MERCENARY_DELETE;
	return ret;
}

// OFFSET: 0x006DCFA6
// FUNCTION: fn_18433
NAsyncDBWork::enumRETURN CMercenaryDeleteADBWork::Delete(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, sizeof(m_GID), &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_delete(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\mercenarydeleteadbwork.cpp", 63, NULL);
		return RETURN_ERROR_ODBC;
	}

	int count = 0;
	Handler.BindCol(1, SQL_C_SLONG, &count, sizeof(count), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		if (count <= 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\mercenarydeleteadbwork.cpp", 74,
				"\xbf\xeb\xba\xb4\xbb\xe8\xc1\xa6\xbf\xa1\xb7\xaf charID=%d", m_GID);
			break;
		}
		return RETURN_SUCCESS;
	}
	return RETURN_ERROR;
}
