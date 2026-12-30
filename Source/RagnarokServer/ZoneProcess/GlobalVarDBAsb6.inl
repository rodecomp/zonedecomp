// The global variables' queries of ASB6, included by GlobalVarDB.cpp: they run through NODBCSessionHandler, on a
// pooled "character" session. The base build's stand in GlobalVarDB.cpp.

// OFFSET: 0x0042DDA0
// FUNCTION: fn_01466
int CGlobalVarDB::CreateGlobalVar(const char* name, int value)
{
	if (name == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call InsertGlobalVar(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 57, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x0042E15A
// FUNCTION: fn_01471
int CGlobalVarDB::GetGlobalVar(const char* name, int& value)
{
	if (name == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	int nRet = -1;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	value = 0;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{?=call GetGlobalVar(?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 89, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	while (SQL_NO_DATA != (ret = Handler.MoreResults()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 102, NULL);
			Handler.Disconnect();
			return -1;
		}
	}

	if (nRet == 1)
		return 1;
	if (nRet == 0)
		return 0;
	return -1;
}

// OFFSET: 0x0042E4E9
// FUNCTION: fn_01474
int CGlobalVarDB::SetGlobalVar(const char* name, int value)
{
	if (name == NULL)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	int nRet = -1;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{?=call UpdateGlobalVar(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 134, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	while (SQL_NO_DATA != (ret = Handler.MoreResults()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 146, NULL);
			Handler.Disconnect();
			return -1;
		}
	}

	if (nRet == 1)
		return 1;
	if (nRet == 0)
		return 0;
	return -1;
}

// OFFSET: 0x0042DCA3
// FUNCTION: fn_01465
bool CGlobalVarDB::CreateGlobalStr(const char* name, char* value)
{
	if (name == NULL || value == NULL)
		return false;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, value, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call InsertGlobalStr(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 172, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

// OFFSET: 0x0042E051
// FUNCTION: fn_01470
bool CGlobalVarDB::GetGlobalStr(const char* name, char* value)
{
	if (name == NULL)
		return false;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{ call GetGlobalStr( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 195, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	Handler.BindCol(1, SQL_C_CHAR, value, 24, &cbChar);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return false;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 209, NULL);
		Handler.Disconnect();
		return false;
	}

	return true;
}

// OFFSET: 0x0042E3EC
// FUNCTION: fn_01473
bool CGlobalVarDB::SetGlobalStr(const char* name, char* value)
{
	if (name == NULL || value == NULL)
		return false;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)name, 0, &cbChar);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, value, 0, &cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call UpdateGlobalStr(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 230, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

// OFFSET: 0x0042E2A6
// FUNCTION: fn_01472
int CGlobalVarDB::IncGlobalVar(const char* in_Name, int in_nValue)
{
	if (in_Name == NULL)
		return -1;
	if (in_nValue <= 0)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	int nRet = -1;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)in_Name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_nValue, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ ? = call IncGlobalVar(?, ?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 259, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	while (SQL_NO_DATA != (ret = Handler.MoreResults()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 271, NULL);
			Handler.Disconnect();
			return -1;
		}
	}

	if (nRet == 1)
		return 1;
	if (nRet == 0)
		return 0;
	return -1;
}

// OFFSET: 0x0042DEF3
// FUNCTION: fn_01468
int CGlobalVarDB::DecGlobalVar(const char* in_Name, int in_nValue)
{
	if (in_Name == NULL)
		return -1;
	if (in_nValue <= 0)
		return -1;

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	int nRet = -1;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nRet, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)in_Name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_nValue, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ ? = call DecGlobalVar(?, ?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 305, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	while (SQL_NO_DATA != (ret = Handler.MoreResults()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cglobalvardb.cpp", 317, NULL);
			Handler.Disconnect();
			return -1;
		}
	}

	if (nRet == 1)
		return 1;
	if (nRet == 0)
		return 0;
	return -1;
}
