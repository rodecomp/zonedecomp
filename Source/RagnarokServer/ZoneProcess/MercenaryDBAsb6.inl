// The homunculi's queries of ASB6, included by MercenaryDB.cpp: they run through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in MercenaryDB.cpp.
// The class is CHomunculusDB in ASB6.
#define HOMUN_C_HP SQL_C_SLONG  // 0x6ccd4c: HP and maximum HP have 4 bytes

int CMerceDB::InsertHomunInfo(int GID, HOMUN_DBINFO* info)
{
	if (!IsHomunJob(info->job))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("CHomunculusDB.cpp", 255, "%s GID(%d) Job(%d)", "CHomunculusDB::InsertHomunInfo", GID, info->job);
		return 0;
	}

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(info->name), 0, info->name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->clevel, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->job, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->exp, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->SKPoint, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, HOMUN_C_HP, SQL_INTEGER, 0, 0, &info->hp, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, HOMUN_C_HP, SQL_INTEGER, 0, 0, &info->maxhp, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->sp, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->maxsp, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->accessory, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Str, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Agi, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Vit, 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Int, 0, &cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Dex, 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Luk, 0, &cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->bodystate, 0, &cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->healthstate, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->effectstate, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->property, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->fullness, 0, &cbInt);
	int tmp = (int)info->relation;
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &tmp, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_insert_info_2(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CHomunculusDB.cpp", 320, NULL);
			Handler.Disconnect();
		}
		return 0;
	}

	return 1;
}

int CMerceDB::SaveHomunInfo(int GID, HOMUN_DBINFO* info)
{
	if (!IsHomunJob(info->job))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("CHomunculusDB.cpp", 335, "%s GID(%d) Job(%d)", "CHomunculusDB::SaveHomunInfo", GID, info->job);
		return 1;
	}

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(info->name), 0, info->name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->clevel, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->job, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->exp, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->SKPoint, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, HOMUN_C_HP, SQL_INTEGER, 0, 0, &info->hp, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, HOMUN_C_HP, SQL_INTEGER, 0, 0, &info->maxhp, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->sp, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->maxsp, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->accessory, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Str, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Agi, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Vit, 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Int, 0, &cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Dex, 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &info->Luk, 0, &cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->bodystate, 0, &cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->healthstate, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->effectstate, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &info->property, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info->fullness, 0, &cbInt);
	int tmp = (int)(info->relation * 100.0);
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &tmp, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_update_info_2(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CHomunculusDB.cpp", 399, NULL);
			Handler.Disconnect();
		}
		return 0;
	}

	return 1;
}

void CMerceDB::DeleteHomunInfo(int GID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_delete_info(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("CHomunculusDB.cpp", 419, NULL);
		Handler.Disconnect();
	}
}
