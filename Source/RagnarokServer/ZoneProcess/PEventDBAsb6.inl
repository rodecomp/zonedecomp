// The event points' queries of ASB6, included by PEventDB.cpp: they run through
// NODBCSessionHandler, on a pooled "global" session. The base build's stand in PEventDB.cpp.

// OFFSET: 0x00438FA5
// FUNCTION: fn_01781
int CPEventDB::GetPointEvent(unsigned long AID, int& Point)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &AID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetEventPoint(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpeventdb.cpp", 64, NULL);
			Handler.Disconnect();
		}
		return 0;
	}

	SQLINTEGER cbPoint = 0;
	Handler.BindCol(1, SQL_C_SLONG, &Point, 0, &cbPoint);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return -1;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpeventdb.cpp", 79, NULL);
		Handler.Disconnect();
		return 0;
	}

	return 1;
}

// OFFSET: 0x00438CC5
// FUNCTION: fn_01777
bool CPEventDB::AddPointEvent(unsigned long AID, int addPoint)
{
	if (addPoint > 0)
	{
		NODBCSessionHandler Handler(DBNAME::global);
		bool result = false;
		int nRet = 0;
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &AID, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &addPoint, 0, &cbInt);

		SQLRETURN ret = Handler.ExecDirect("{call AddEventPoint(?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpeventdb.cpp", 105, NULL);
			Handler.Disconnect();
		}
		else
		{
			do
				ret = Handler.MoreResults();
			while (ret != SQL_NO_DATA && ret != SQL_ERROR);

			result = nRet == 1;
		}

		return result;
	}

	return false;
}

// OFFSET: 0x00438E5C
// FUNCTION: fn_01779
bool CPEventDB::DelPointEvent(unsigned long AID, int delPoint)
{
	if (delPoint > 0)
	{
		NODBCSessionHandler Handler(DBNAME::global);
		bool result = false;
		int nRet = 0;
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &AID, 0, &cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &delPoint, 0, &cbInt);

		SQLRETURN ret = Handler.ExecDirect("{call DelEventPoint(?,?,?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpeventdb.cpp", 138, NULL);
			Handler.Disconnect();
		}
		else
		{
			do
				ret = Handler.MoreResults();
			while (ret != SQL_NO_DATA && ret != SQL_ERROR);

			result = nRet == 1;
		}

		return result;
	}

	return false;
}
