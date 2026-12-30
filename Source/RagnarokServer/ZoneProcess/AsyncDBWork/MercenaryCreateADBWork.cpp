// CMercenaryCreateADBWork: made by CPC's mercenary code (no source). Create checks the procedure's result column.
#include "MercenaryCreateADBWork.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"

// OFFSET: 0x006DCCE6
// FUNCTION: fn_18425
CMercenaryCreateADBWork::CMercenaryCreateADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const int in_Job, const int in_RemainLifeSECOND)
	: NAsyncDBWork(TYPE_MERCENARY_CREATE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID), m_Job(in_Job),
	  m_RemainLifeSECOND(in_RemainLifeSECOND)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DCD3D
// FUNCTION: fn_18426
CMercenaryCreateADBWork::~CMercenaryCreateADBWork()
{
}

// OFFSET: 0x006DCEBF
// FUNCTION: fn_18429
bool CMercenaryCreateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	switch (this->Create(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_MERCENARY_CREATE;
		return false;
	default:
		m_Result = RESULT_ERROR_MERCENARY_CREATE;
		return true;
	}

	return true;
}

// OFFSET: 0x006DCDA1
// FUNCTION: fn_18428
NAsyncDBWork::enumRETURN CMercenaryCreateADBWork::Create(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, sizeof(m_GID), &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_RemainLifeSECOND,
		sizeof(m_RemainLifeSECOND), &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job, sizeof(m_Job), &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_createV2(?, ?, ?)}");
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\mercenarycreateadbwork.cpp", 74, NULL);
		return RETURN_ERROR_ODBC;
	}

	int result = 0;
	Handler.BindCol(1, SQL_C_SLONG, &result, sizeof(result), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		if (result == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\mercenarycreateadbwork.cpp", 84,
				"\xbf\xeb\xba\xb4\xbb\xfd\xbc\xba\xbf\xa1\xb7\xaf charID=%d", m_GID);
			break;
		}
		return RETURN_SUCCESS;
	}
	return RETURN_ERROR;
}
