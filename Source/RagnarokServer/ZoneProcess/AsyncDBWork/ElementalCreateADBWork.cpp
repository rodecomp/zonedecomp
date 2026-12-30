// CElementalCreateADBWork: made by CPC's elemental summoning (no source). The procedure returns 1 on success.
#include "ElementalCreateADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D68EF
// FUNCTION: fn_18293
CElementalCreateADBWork::CElementalCreateADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale,
	const ElementalStuff::ESummaryData& in_SummaryData, const int in_LifeTM, const int in_ReduceSPAmount)
	: NAsyncDBWork(TYPE_ELEMENTAL_CREATE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_Kind(in_Kind),
	  m_Scale(in_Scale), m_SummaryData(in_SummaryData), m_LifeTM(in_LifeTM), m_ReduceSPAmount(in_ReduceSPAmount)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6959
// FUNCTION: fn_18294
CElementalCreateADBWork::~CElementalCreateADBWork()
{
}

// OFFSET: 0x006D6BEC
// FUNCTION: fn_18297
bool CElementalCreateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	switch (this->Create(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_ELEMENTAL_CREATE;
		return false;
	default:
		m_Result = RESULT_ERROR_ELEMENTAL_CREATE;
		return true;
	}

	return true;
}

// OFFSET: 0x006D69BD
// FUNCTION: fn_18296
NAsyncDBWork::enumRETURN CElementalCreateADBWork::Create(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	int ret = 0;

	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&ret, sizeof(int), &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, sizeof(int), &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Kind, sizeof(int), &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Scale, sizeof(int), &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_hp,
		sizeof(int), &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_maxhp,
		sizeof(int), &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_sp,
		sizeof(int), &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_maxsp,
		sizeof(int), &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_atk,
		sizeof(int), &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_matk,
		sizeof(int), &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_attackMT,
		sizeof(int), &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_def,
		sizeof(int), &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_mdef,
		sizeof(int), &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_flee,
		sizeof(int), &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_SummaryData.m_hit,
		sizeof(int), &cbInt);

	SQLRETURN sqlRet = Handler.ExecDirect("{?=call usp_elemental_create(?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (sqlRet != SQL_SUCCESS && sqlRet != SQL_SUCCESS_WITH_INFO)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\elementalcreateadbwork.cpp", 85, NULL);
		return RETURN_ERROR_ODBC;
	}

	if (ret == 1)
		return RETURN_SUCCESS;
	return RETURN_ERROR;
}
