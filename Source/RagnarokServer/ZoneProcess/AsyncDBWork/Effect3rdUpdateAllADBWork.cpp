// CEffect3rdUpdateAllADBWork: made by CPC's effect code (no source). An empty list saves nothing.
#include "Effect3rdUpdateAllADBWork.h"

// OFFSET: 0x006D67BA
// FUNCTION: fn_18289
CEffect3rdUpdateAllADBWork::CEffect3rdUpdateAllADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_EFFECT3RD_UPDATEALL), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6813
// FUNCTION: fn_18290
CEffect3rdUpdateAllADBWork::~CEffect3rdUpdateAllADBWork()
{
}

// OFFSET: 0x006D6889
// FUNCTION: fn_18292
bool CEffect3rdUpdateAllADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	if (!m_List.empty())
	{
		switch (this->SaveEffect3rd(in_ODBCCtrl, m_GID, m_List))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return true;
		}
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
