// The characters' lists' queries of ASB6, included by CharInfoDB.cpp: they run through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in CharInfoDB.cpp.

// OFFSET: 0x0041F1E3
// FUNCTION: fn_00941
int CCharInfoDB::LoadMPInfo(unsigned long GID, std::list<MannerPointData>* info, int& point)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call GetMannerPoint( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 115, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return 0;
	}

	MannerPointData data;
	int mp = 0;
	Handler.BindCol(1, SQL_C_SLONG, &data.otherGID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &data.type, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &mp, 0, &cbInt);

	for (int i = 1; i <= 40; ++i)
	{
		SQLRETURN fetchRet = Handler.Fetch();
		if (SQL_NO_DATA == fetchRet)
			break;

		// (sic) the query's result again, not the fetch's
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 138, NULL);
			Handler.Disconnect();
			return 0;
		}

		info->push_back(data);
		point = mp;
	}

	return info->size() > 0;
}

int CCharInfoDB::GetCharacterID(char* name, unsigned long& AID, unsigned long& GID)
{
	if (strcmp("MailManager", name) == 0 || strcmp("AuctionManager", name) == 0)
	{
		AID = 0;
		GID = 0;
		return 0;
	}

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, name, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{ call GetCharacterID( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CCharInfoDB.cpp", 211, NULL);
			Handler.Disconnect();
		}
		return 0;
	}

	SQLINTEGER cbInt = 0;
	unsigned long aid = 0;
	unsigned long gid = 0;
	Handler.BindCol(1, SQL_C_SLONG, &aid, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &gid, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return 0;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("CCharInfoDB.cpp", 229, NULL);
		Handler.Disconnect();
		return 0;
	}

	AID = aid;
	GID = gid;
	return 1;
}

// OFFSET: 0x0041F05B
// FUNCTION: fn_00939
int CCharInfoDB::InsertHuntingList(int GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER gid = GID;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &gid, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertHuntingList( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 301, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x0041F389
// FUNCTION: fn_00942
int CCharInfoDB::SelectHuntingList(unsigned long GID, unsigned char* buf)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER gid = GID;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &gid, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call SelectHuntingList( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 345, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	SQLINTEGER cbBin = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, buf, 512, &cbBin);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		InsertHuntingList(GID);
		return 0;
	}
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 361, NULL);
		Handler.Disconnect();
		return -1;
	}

	return cbBin != SQL_NULL_DATA ? cbBin : 0;
}

// OFFSET: 0x0041F5F7
// FUNCTION: fn_00944
int CCharInfoDB::UpdateHuntingList(unsigned long GID, unsigned char* buf, int length)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	if (length > 0)
	{
		SQLINTEGER cbInt = 0;
		SQLINTEGER cbBin = length;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, length, 0, buf, 0, &cbBin);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
		SQLRETURN ret = Handler.ExecDirect("{ call UpdateHuntingList( ?, ? ) }");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 389, NULL);
				Handler.Disconnect();
			}
			return -1;
		}
	}
	else
	{
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
		SQLRETURN ret = Handler.ExecDirect("{ call UpdateHuntingList( NULL, ? ) }");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 405, NULL);
				Handler.Disconnect();
			}
			return -1;
		}
	}

	return 1;
}

// OFFSET: 0x0041F11F
// FUNCTION: fn_00940
int CCharInfoDB::InsertTimeList(int GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER gid = GID;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &gid, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertTimeList( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 322, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x0041F4C0
// FUNCTION: fn_00943
int CCharInfoDB::SelectTimeList(unsigned long GID, unsigned char* buf)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER gid = GID;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &gid, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call SelectTimeList( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 430, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	SQLINTEGER cbBin = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, buf, 512, &cbBin);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		InsertTimeList(GID);
		return 0;
	}
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 446, NULL);
		Handler.Disconnect();
		return -1;
	}

	return cbBin != SQL_NULL_DATA ? cbBin : 0;
}

// OFFSET: 0x0041F74E
// FUNCTION: fn_00945
int CCharInfoDB::UpdateTimeList(unsigned long GID, unsigned char* buf, int length)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	if (length > 0)
	{
		SQLINTEGER cbInt = 0;
		SQLINTEGER cbBin = length;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, length, 0, buf, 0, &cbBin);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
		SQLRETURN ret = Handler.ExecDirect("{ call UpdateTimeList( ?, ? ) }");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 474, NULL);
				Handler.Disconnect();
			}
			return -1;
		}
	}
	else
	{
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
		SQLRETURN ret = Handler.ExecDirect("{ call UpdateTimeList( NULL, ? ) }");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ccharinfodb.cpp", 489, NULL);
				Handler.Disconnect();
			}
			return -1;
		}
	}

	return 1;
}

// ours: ASB6 reads and writes the shortcut keys in its asynchronous works; CPC's own path still names these.
int CCharInfoDB::GetShortCutKey(unsigned long GID, unsigned char* buf)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetShortCutKey(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CCharInfoDB.cpp", 760, NULL);
			Handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("CCharInfoDB.cpp", 761, "GID(%d) : GetShortCutKey DB error", GID);
		return -1;
	}

	memset(buf, 0, 266);
	SQLINTEGER cbBin = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, buf, 266, &cbBin);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return 0;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("CCharInfoDB.cpp", 760, NULL);
		Handler.Disconnect();
		NCriticalErrorLog::GetObj()->WriteFmt("CCharInfoDB.cpp", 761, "GID(%d) : GetShortCutKey DB error", GID);
		return -1;
	}

	return (cbBin == SQL_NULL_DATA) ? 0 : cbBin;
}

int CCharInfoDB::UpdateShortCutKey(unsigned long GID, unsigned char* buf)
{
	if (buf == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBin = 266;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, 266, 0, buf, 0, &cbBin);

	SQLRETURN ret = Handler.ExecDirect("{call UpdateShortCutKey(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CCharInfoDB.cpp", 793, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}
