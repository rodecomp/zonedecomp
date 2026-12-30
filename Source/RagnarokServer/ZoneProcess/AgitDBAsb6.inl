// The castles' queries of ASB6, included by AgitDB.cpp: they run through NODBCSessionHandler, on a
// pooled "character" session. The base build's stand in AgitDB.cpp.

// OFFSET: 0x0041CCB5
// FUNCTION: fn_00843
int CAgitDB::Update(const char* mapName, AGIT_DBINFO* pInfo)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)mapName, 0, &cbChar);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->guildID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->economy, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->defense, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->triggerE, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->triggerD, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->nextTime, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->payTime, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->createTime, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleC, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[0], 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[1], 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[2], 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[3], 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[4], 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[5], 0, &cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[6], 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &pInfo->visibleG[7], 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call UpdateAgit( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cagitdb.cpp", 115, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// The castles by value: CMapResMgr::Init goes through the list.
// OFFSET: 0x0041CA1E
// FUNCTION: fn_00842
std::pair<bool, std::vector<AGIT_DBINFO> > CAgitDB::Get()
{
	std::vector<AGIT_DBINFO> list;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLRETURN ret = Handler.ExecDirect("{ call GetAgit2 }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cagitdb.cpp", 139, NULL);
			Handler.Disconnect();
		}
		return std::make_pair(false, list);
	}

	AGIT_DBINFO info;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, info.mapName, sizeof(info.mapName), &cbChar);
	Handler.BindCol(2, SQL_C_CHAR, info.agitName, sizeof(info.agitName), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &info.guildID, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.economy, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &info.defense, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.triggerE, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &info.triggerD, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &info.nextTime, 0, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, &info.payTime, 0, &cbInt);
	Handler.BindCol(10, SQL_C_SLONG, &info.createTime, 0, &cbInt);
	Handler.BindCol(11, SQL_C_UTINYINT, &info.visibleC, 0, &cbInt);
	for (int col = 12; col < 20; ++col)
		Handler.BindCol(col, SQL_C_UTINYINT, &info.visibleG[col - 12], 0, &cbInt);

	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			return std::make_pair(true, list);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cagitdb.cpp", 177, NULL);
			Handler.Disconnect();
			return std::make_pair(false, list);
		}
		list.push_back(info);
	}
}
