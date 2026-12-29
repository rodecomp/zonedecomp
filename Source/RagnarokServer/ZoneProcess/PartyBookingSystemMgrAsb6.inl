// The party booking ads' loader of ASB6, included by PartyBookingSystemMgr.cpp: it reads through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in PartyBookingSystemMgr.cpp.

// OFFSET: 0x006C0A78
// FUNCTION: fn_17639
bool CPartyBookingSystemMgr::GetAllPartyBooking()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLRETURN ret = Handler.ExecDirect("{ call GetAllPartyBooking }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\partybookingsystemmgr.cpp", 596, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	PARTY_BOOKING_SERVER_INFO Info;
	TIMESTAMP_STRUCT DateTime;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindCol(1, SQL_C_SLONG, &Info.Index, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &Info.GID, 0, &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, Info.CharName, sizeof(Info.CharName), &cbInt);
	Handler.BindCol(4, SQL_C_SSHORT, &Info.Detail.MapID, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &Info.Detail.Level, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SSHORT, &Info.Detail.Job[0], 0, &cbInt);
	Handler.BindCol(7, SQL_C_SSHORT, &Info.Detail.Job[1], 0, &cbInt);
	Handler.BindCol(8, SQL_C_SSHORT, &Info.Detail.Job[2], 0, &cbInt);
	Handler.BindCol(9, SQL_C_SSHORT, &Info.Detail.Job[3], 0, &cbInt);
	Handler.BindCol(10, SQL_C_SSHORT, &Info.Detail.Job[4], 0, &cbInt);
	Handler.BindCol(11, SQL_C_SSHORT, &Info.Detail.Job[5], 0, &cbInt);
	Handler.BindCol(12, SQL_C_TYPE_TIMESTAMP, &DateTime, 8, &cbChar);
	memset(&Info, 0, sizeof(Info));
	memset(&DateTime, 0, sizeof(DateTime));

	ret = Handler.Fetch();
	while (SQL_NO_DATA != ret)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\partybookingsystemmgr.cpp", 631, NULL);
			Handler.Disconnect();
			return false;
		}

		{
			CDateTime ExpireTime(DateTime.year, DateTime.month, DateTime.day, DateTime.hour, DateTime.minute, DateTime.second, 0);
			Info.ExpireTime = ExpireTime;
			if (!InsertPartyInfoToContainer(Info.GID, Info))
				return false;
		}

		memset(&Info, 0, sizeof(Info));
		memset(&DateTime, 0, sizeof(DateTime));
		ret = Handler.Fetch();
	}

	return true;
}
