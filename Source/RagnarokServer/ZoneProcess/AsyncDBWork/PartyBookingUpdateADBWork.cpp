// CPartyBookingUpdateADBWork: made by the party booking code (no source).
#include "PartyBookingUpdateADBWork.h"

// OFFSET: 0x006DD524
// FUNCTION: fn_18443
CPartyBookingUpdateADBWork::CPartyBookingUpdateADBWork()
	: NAsyncDBWork(TYPE_PARTY_BOOKING_UPDATE), m_AID(0), m_GID(0), m_Index(0), m_Result(false)
{
	memset(m_Job, 0, sizeof(m_Job));
}

// OFFSET: 0x006DD710
// FUNCTION: fn_18446
void CPartyBookingUpdateADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const unsigned long in_Index, const short* in_Job)
{
	m_GID = in_GID;
	m_Index = in_Index;
	m_Result = false;
	m_AID = in_AID;
	memcpy_s(m_Job, sizeof(m_Job), in_Job, sizeof(m_Job));
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DD5C5
// FUNCTION: fn_18445
bool CPartyBookingUpdateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[0], 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[1], 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[2], 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[3], 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[4], 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Job[5], 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call UpdatePartyBooking(?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\partybookingupdateadbwork.cpp", 40, NULL);
		return false;
	}

	m_Result = true;
	return true;
}
