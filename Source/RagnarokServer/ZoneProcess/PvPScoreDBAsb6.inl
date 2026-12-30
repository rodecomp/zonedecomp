// The PvP scores' queries of ASB6, included by PvPScoreDB.cpp: they run through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in PvPScoreDB.cpp.

// OFFSET: 0x00439530
// FUNCTION: fn_01794
int CPvPScoreDB::Insert(PVPSCORE_INFO* info)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->WinTime, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(info->MapName), 0, info->MapName, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertPvPScore( ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpvpscoredb.cpp", 84, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x00439646
// FUNCTION: fn_01795
int CPvPScoreDB::Update(PVPSCORE_INFO* info)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->WinTime, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(info->MapName), 0, info->MapName, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{ call UpdatePvPScore( ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpvpscoredb.cpp", 106, NULL);
			Handler.Disconnect();
		}
		return Insert(info);
	}

	return 1;
}
