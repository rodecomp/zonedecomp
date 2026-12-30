// CPartyBookingDeleteADBWork: made by the party booking code (no source). A query with no rows (SQL_NO_DATA) is
// a success.
#include "PartyBookingDeleteADBWork.h"

// OFFSET: 0x006DD0BC
// FUNCTION: fn_18435
CPartyBookingDeleteADBWork::CPartyBookingDeleteADBWork()
	: NAsyncDBWork(TYPE_PARTY_BOOKING_DELETE), m_AID(0), m_GID(0), m_Index(0), m_Result(false)
{
}

// OFFSET: 0x006DD1F6
// FUNCTION: fn_18438
void CPartyBookingDeleteADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const unsigned long in_Index)
{
	m_Result = false;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Index = in_Index;
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DD14E
// FUNCTION: fn_18437
bool CPartyBookingDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call DeletePartyBooking(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\partybookingdeleteadbwork.cpp", 32, NULL);
		return false;
	}

	m_Result = true;
	return true;
}
