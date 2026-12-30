// The players' kills' queries of ASB6, included by PKInfoMgr.cpp: they run through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in PKInfoMgr.cpp.

// OFFSET: 0x00439158
// FUNCTION: fn_01787
int CPKInfoMgr::GetPKInfo(unsigned long GID, PKInfo& info)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetPKInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpkinfomgr.cpp", 52, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	SQLINTEGER cbChar = SQL_NTS;
	unsigned long dbGID = 0;
	Handler.BindCol(1, SQL_C_SLONG, &dbGID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.WinPoint, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.LosePoint, 0, &cbInt);
	Handler.BindCol(4, SQL_C_CHAR, info.KillName, sizeof(info.KillName), &cbChar);
	Handler.BindCol(5, SQL_C_CHAR, info.KilledName, sizeof(info.KilledName), &cbChar);
	Handler.BindCol(6, SQL_C_BINARY, &info.KilledTime, sizeof(info.KilledTime), &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &info.noPointTime, 0, &cbInt);

	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		memset(&info, 0, sizeof(info));
	}
	else if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpkinfomgr.cpp", 75, NULL);
		Handler.Disconnect();
		return -1;
	}

	return 1;
}

// OFFSET: 0x004392E9
// FUNCTION: fn_01788
int CPKInfoMgr::UpdatePKInfo(unsigned long GID, PKInfo info)
{
	PKInfo pkInfo = info;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBinary = sizeof(pkInfo.KilledTime);
	if (pkInfo.noPointTime != 0)
		pkInfo.noPointTime -= timeGetTime();

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pkInfo.WinPoint, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pkInfo.LosePoint, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(pkInfo.KillName), 0, pkInfo.KillName, 0, &cbChar);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(pkInfo.KilledName), 0, pkInfo.KilledName, 0, &cbChar);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, sizeof(pkInfo.KilledTime), 0, &pkInfo.KilledTime, 0, &cbBinary);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pkInfo.noPointTime, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call UpdatePKInfo(?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpkinfomgr.cpp", 110, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}
