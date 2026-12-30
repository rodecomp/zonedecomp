// The crafters' ranking's queries of ASB6, included by MakerRankDB.cpp: they run through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in MakerRankDB.cpp.
// Gravity had them in Ranking\CRankingMgr.cpp by then.

// OFFSET: 0x0074C4D8
// FUNCTION: fn_21498
bool CMakerRankMgr::UpdateMakerRank(unsigned long GID, char* charName, int type, int point)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, charName, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &type, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &point, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call UpdateMakerRank(?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ranking\\crankingmgr.cpp", 297, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

// One row per ranking, type and points (21 rows at most).
// OFFSET: 0x0074BF68
// FUNCTION: fn_21494
void CMakerRankMgr::GetMakerRank(unsigned long GID, std::map<int, int>& out_points)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call usp_get_ranking(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ranking\\crankingmgr.cpp", 348, NULL);
			Handler.Disconnect();
		}
		return;
	}

	int type = 0;
	int point = 0;
	Handler.BindCol(1, SQL_C_SLONG, &type, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &point, 0, &cbInt);
	for (int i = 0; i < 21; ++i)
	{
		switch (Handler.Fetch())
		{
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
			out_points[type] = point;
			break;
		case SQL_NO_DATA:
			return;
		default:
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ranking\\crankingmgr.cpp", 372, NULL);
			Handler.Disconnect();
			return;
		}
	}
}

// ours: ASB6 asks for all rankings at once (GetRankings); CMakerRankMgr's single one still names this and nothing calls it.
int CMakerRankDB::GetMakerRank(unsigned long GID, int& rank, int type)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &type, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call GetMakerRank(?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("Ranking\\CRankingMgr.cpp", 273, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	Handler.BindCol(1, SQL_C_SLONG, &rank, 0, &cbInt);
	if (Handler.Fetch() == SQL_NO_DATA)
		rank = 0;
	return 1;
}
