// The mobile event's queries of ASB6, included by MEventDB.cpp: they run through NODBCSessionHandler, on a pooled
// "global" session. The base build's stand in MEventDB.cpp.

// OFFSET: 0x0043430B
// FUNCTION: fn_01621
bool CMEventDB::LoadV2(int in_aid, std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList,
	std::vector<_MEventItemInfo>& io_couponList)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_aid, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetMobileEvent(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 72, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	_MEventItemInfo info = { 0 };
	Handler.BindCol(1, SQL_C_SLONG, &info.MNum, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.AID, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.money, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.ItemID, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &info.ItemCount, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.couponNum, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &info.remark, 0, &cbInt);

	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			return true;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 99, NULL);
			Handler.Disconnect();
			return false;
		}

		if (info.money != 0)
			io_zenyList.push_back(info);
		else if (info.ItemID != 0)
			io_itemList.push_back(info);
		else if (info.couponNum != 0)
			io_couponList.push_back(info);
	}
}

// OFFSET: 0x004344D5
// FUNCTION: fn_01622
bool CMEventDB::LoadV2_Type3(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
	std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList,
	std::vector<_MEventItemInfo>& io_couponList)
{
	NODBCSessionHandler Handler(DBNAME::global);
	if (in_aid < 1 && in_gid < 1)
		return false;

	int zsid = g_serverInfo.GetLocalServerID();
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_aid, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_gid, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 25, 0, (SQLPOINTER)in_mapName, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call GetMobileEvent_Type3(?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 143, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	_MEventItemInfo info = { 0 };
	TIMESTAMP_STRUCT DateTime;
	Handler.BindCol(1, SQL_C_SLONG, &info.MNum, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.AID, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.money, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.ItemID, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &info.ItemCount, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.couponNum, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &info.remark, 0, &cbInt);
	Handler.BindCol(8, SQL_C_TYPE_TIMESTAMP, &DateTime, 8, &cbChar);
	Handler.BindCol(9, SQL_C_SLONG, &info.hireTime, 0, &cbInt);

	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			return true;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 173, NULL);
			Handler.Disconnect();
			return false;
		}

		info.expireTime.wYear = DateTime.year;
		info.expireTime.wMonth = DateTime.month;
		info.expireTime.wDay = DateTime.day;
		info.expireTime.wHour = DateTime.hour;
		info.expireTime.wMinute = DateTime.minute;
		info.expireTime.wSecond = DateTime.second;

		if (info.money != 0)
			io_zenyList.push_back(info);
		else if (info.ItemID != 0)
			io_itemList.push_back(info);
		else if (info.couponNum != 0)
			io_couponList.push_back(info);
	}
}

// OFFSET: 0x0043479D
// FUNCTION: fn_01623
bool CMEventDB::LoadV2_Type4(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
	std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList)
{
	NODBCSessionHandler Handler(DBNAME::global);
	if (in_aid < 1 && in_gid < 1)
		return false;

	int zsid = g_serverInfo.GetLocalServerID();
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_aid, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_gid, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 25, 0, (SQLPOINTER)in_mapName, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call GetMobileEvent_Type4(?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 224, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	_MEventItemInfo info = { 0 };
	TIMESTAMP_STRUCT DateTime;
	Handler.BindCol(1, SQL_C_SLONG, &info.MNum, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.AID, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.money, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.ItemID, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &info.ItemCount, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.remark, 0, &cbInt);
	Handler.BindCol(7, SQL_C_TYPE_TIMESTAMP, &DateTime, 8, &cbChar);
	Handler.BindCol(8, SQL_C_SLONG, &info.hireTime, 0, &cbInt);

	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			return true;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 253, NULL);
			Handler.Disconnect();
			return false;
		}

		info.expireTime.wYear = DateTime.year;
		info.expireTime.wMonth = DateTime.month;
		info.expireTime.wDay = DateTime.day;
		info.expireTime.wHour = DateTime.hour;
		info.expireTime.wMinute = DateTime.minute;
		info.expireTime.wSecond = DateTime.second;

		if (info.money != 0)
			io_zenyList.push_back(info);
		else if (info.ItemID != 0)
			io_itemList.push_back(info);
	}
}

// OFFSET: 0x00434A3B
// FUNCTION: fn_01624
bool CMEventDB::LoadV2_Type5(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
	std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList, int svrType)
{
	NODBCSessionHandler Handler(DBNAME::global);
	if (in_aid < 1 && in_gid < 1)
		return false;

	int zsid = g_serverInfo.GetLocalServerID();
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_aid, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_gid, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &svrType, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 25, 0, (SQLPOINTER)in_mapName, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call GetMobileEvent_Type5(?,?,?,?,?,?)} ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 303, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	_MEventItemInfo info = { 0 };
	TIMESTAMP_STRUCT DateTime;
	Handler.BindCol(1, SQL_C_SLONG, &info.MNum, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.AID, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.money, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.ItemID, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &info.ItemCount, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.remark, 0, &cbInt);
	Handler.BindCol(7, SQL_C_TYPE_TIMESTAMP, &DateTime, 8, &cbChar);
	Handler.BindCol(8, SQL_C_SLONG, &info.hireTime, 0, &cbInt);

	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			return true;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 332, NULL);
			Handler.Disconnect();
			return false;
		}

		info.expireTime.wYear = DateTime.year;
		info.expireTime.wMonth = DateTime.month;
		info.expireTime.wDay = DateTime.day;
		info.expireTime.wHour = DateTime.hour;
		info.expireTime.wMinute = DateTime.minute;
		info.expireTime.wSecond = DateTime.second;

		if (info.money != 0)
			io_zenyList.push_back(info);
		else if (info.ItemID != 0)
			io_itemList.push_back(info);
	}
}

// OFFSET: 0x00433F11
// FUNCTION: fn_01619
bool CMEventDB::DeleteV2(int in_MNum, int in_GID, int in_mapID, const char* in_mapName, int delType)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	std::string szQuery;
	int zsid = g_serverInfo.GetLocalServerID();
	int nRet = 0;

	switch (g_isMobileEventOn)
	{
	case 1:
		szQuery = "{ ? = call usp_deletemobileevent( ? ) }";
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_MNum, 0, &cbInt);
		break;
	case 2:
		szQuery = "{ ? = call usp_deletemobileevent2( ?, ?, ? ) }";
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_MNum, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
		Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbInt);
		break;
	case 3:
		szQuery = "{ ? = call usp_deletemobileevent_type3( ?, ?, ?, ?, ?, ? ) }";
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_MNum, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
		Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbInt);
		Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
		Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)in_mapName, 0, &cbChar);
		Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &delType, 0, &cbChar);
		break;
	case 4:
		szQuery = "{ ? = call usp_deletemobileevent_type4( ?, ?, ?, ?, ?, ? ) }";
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_MNum, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
		Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbInt);
		Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
		Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)in_mapName, 0, &cbChar);
		Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &delType, 0, &cbChar);
		break;
	case 5:
		szQuery = "{ ? = call usp_deletemobileevent_type5( ?, ?, ?, ?, ?, ?, ? ) }";
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_MNum, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &zsid, 0, &cbInt);
		Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbInt);
		Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_mapID, 0, &cbInt);
		Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)in_mapName, 0, &cbChar);
		Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &delType, 0, &cbChar);
		Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &g_freeServer, 0, &cbInt);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 412, "RO.inf [ETC] MOBILE_EVENT invalid value");
		return false;
	}

	SQLRETURN ret = Handler.ExecDirect(szQuery);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 421, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	if (nRet == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cmeventdb.cpp", 430,
			"[ETC] MOBILE_EVENT DB Error >> ZSID(%d), GID(%d) (Already Delete Data)", zsid, in_GID);
		return false;
	}

	return true;
}
