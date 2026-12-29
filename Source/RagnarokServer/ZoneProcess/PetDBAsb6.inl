// The pets' queries of ASB6, included by PetDB.cpp: they run through NODBCSessionHandler, on a
// pooled "character" session. The base build's stand in PetDB.cpp.

// OFFSET: 0x004372E4
// FUNCTION: fn_01724
int CPetDB::Delete(int dbkey)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &dbkey, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call DeletePet(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 148, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x00437576
// FUNCTION: fn_01727
bool CPetDB::Insert_WithGID(PET_PROPERTY* pInfo, unsigned long GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->dbkey, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(pInfo->name), 0, pInfo->name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->spriteType, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->level, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->fullness, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->relationship, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->accessary, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{?=call usp_insert_Pet(?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 177, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	for (ret = Handler.MoreResults(); SQL_NO_DATA != ret; ret = Handler.MoreResults())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
	}

	return true;
}

// OFFSET: 0x004373BA
// FUNCTION: fn_01726
bool CPetDB::Get_WithGID(PET_PROPERTY* pInfo, unsigned long& GID)
{
	GID = 0;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->dbkey, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_get_Pet(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 205, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	int dbkey = 0;
	SQLINTEGER cbChar;
	Handler.BindCol(1, SQL_C_SLONG, &dbkey, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, pInfo->name, sizeof(pInfo->name), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &pInfo->modified, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &pInfo->spriteType, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &pInfo->level, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &pInfo->fullness, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &pInfo->relationship, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &pInfo->accessary, 0, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, &GID, 0, &cbInt);

	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 228, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

// OFFSET: 0x00437827
// FUNCTION: fn_01729
bool CPetDB::Update_WithGID(PET_PROPERTY* pInfo, unsigned long GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->dbkey, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(pInfo->name), 0, pInfo->name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->spriteType, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->level, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->fullness, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->relationship, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &pInfo->accessary, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_update_pet(?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 258, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

// OFFSET: 0x00437744
// FUNCTION: fn_01728
bool CPetDB::UpdateGID(int dbkey, unsigned long GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &dbkey, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_update_PetGID(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpetdb.cpp", 280, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}
