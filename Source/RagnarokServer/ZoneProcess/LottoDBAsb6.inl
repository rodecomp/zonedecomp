// The lotto's queries of ASB6, included by LottoDB.cpp: they run through
// NODBCSessionHandler, on a pooled "global" session. The base build's stand in LottoDB.cpp.

// OFFSET: 0x0042F869
// FUNCTION: fn_01520
int CLottoDB::GetLotto(int lottoID, _LOTTO_NUMBERS& numbers)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &lottoID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call GetLotto( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\clottodb.cpp", 73, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	Handler.BindCol(1, SQL_C_SLONG, &numbers.Number[0], 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &numbers.Number[1], 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &numbers.Number[2], 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &numbers.Number[3], 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &numbers.Number[4], 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &numbers.Number[5], 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\clottodb.cpp", 88, NULL);
		Handler.Disconnect();
		return -1;
	}

	return 0;
}

// OFFSET: 0x0042F9CF
// FUNCTION: fn_01521
int CLottoDB::InsertLotto(int lottoID, _LOTTO_NUMBERS& numbers)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &lottoID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[0], 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[1], 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[2], 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[3], 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[4], 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &numbers.Number[5], 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertLotto( ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\clottodb.cpp", 113, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 0;
}
