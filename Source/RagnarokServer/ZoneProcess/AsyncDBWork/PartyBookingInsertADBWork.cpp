// CPartyBookingInsertADBWork: made by the party booking code (no source). The procedure returns the ad's index and
// expiry time.
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PartyBookingInsertADBWork.h"
#include "CDateTime.h"

// OFFSET: 0x006DD219
// FUNCTION: fn_18439
CPartyBookingInsertADBWork::CPartyBookingInsertADBWork()
	: NAsyncDBWork(TYPE_PARTY_BOOKING_INSERT), m_AID(0), m_GID(0), m_Result(false)
{
	memset(&m_PartyBookingInfo, 0, sizeof(m_PartyBookingInfo));
}

// OFFSET: 0x006DD4C9
// FUNCTION: fn_18442
void CPartyBookingInsertADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const char* in_CharName,
	const PARTY_BOOKING_DETAIL& in_Detail)
{
	m_GID = in_GID;
	m_Result = false;
	m_AID = in_AID;
	memcpy_s(m_PartyBookingInfo.CharName, sizeof(m_PartyBookingInfo.CharName), in_CharName,
		sizeof(m_PartyBookingInfo.CharName));
	m_PartyBookingInfo.Detail.Level = in_Detail.Level;
	m_PartyBookingInfo.Detail.MapID = in_Detail.MapID;
	memcpy_s(m_PartyBookingInfo.Detail.Job, sizeof(m_PartyBookingInfo.Detail.Job), in_Detail.Job,
		sizeof(m_PartyBookingInfo.Detail.Job));
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DD2B7
// FUNCTION: fn_18441
bool CPartyBookingInsertADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbTime = SQL_NTS;
	TIMESTAMP_STRUCT ExpireTime;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.MapID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[0], 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[1], 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[2], 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[3], 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[4], 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0,
		(SQLPOINTER)&m_PartyBookingInfo.Detail.Job[5], 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call InsertPartyBooking(?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\partybookinginsertadbwork.cpp", 44, NULL);
		return false;
	}
	else
	{
		memset(&ExpireTime, 0, sizeof(ExpireTime));
		Handler.BindCol(1, SQL_C_SLONG, &m_PartyBookingInfo.Index, 0, &cbInt);
		Handler.BindCol(2, SQL_C_TYPE_TIMESTAMP, &ExpireTime, 8, &cbTime);

		switch (Handler.Fetch())
		{
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
			break;
		case SQL_NO_DATA:
			return false;
		default:
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\partybookinginsertadbwork.cpp", 70, NULL);
			return false;
		}

		CDateTime Time(ExpireTime.year, ExpireTime.month, ExpireTime.day, ExpireTime.hour, ExpireTime.minute,
			ExpireTime.second, 0);
		m_PartyBookingInfo.ExpireTime = Time;
		m_Result = true;
		return true;
	}
}
