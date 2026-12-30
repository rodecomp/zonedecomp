// The unique identity numbers' boot sequence of ASB6, included by UIDGeneratorV4.cpp: it is read through
// NODBCSessionHandler, on a pooled "character" session. The base build's stand in UIDGeneratorV4.cpp.

// OFFSET: 0x006A5894
// FUNCTION: fn_17097
bool CUIDGenerator::LoadBootingSequenceNum()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLRETURN ret = Handler.ExecDirect("{call usp_get_new_svr_boot_squence_num}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 91, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	SQLINTEGER cbInt = 0;
	int errorCode = 0;
	Handler.BindCol(1, SQL_C_SLONG, &errorCode, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &m_ServerBootSequeceNum, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 108, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	switch (errorCode)
	{
	case 0:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 117, "[proc :usp_get_new_svr_boot_squence_num] Read SvrBootSequnceNum=%d", m_ServerBootSequeceNum);
		return true;
	case 1:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 120, "[proc :usp_get_new_svr_boot_squence_num] overflow server booting sequence number");
		return false;
	case 2:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 124, "[proc: usp_get_new_svr_boot_squence_num] unknown error found");
		return false;
	case 3:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 128, "[proc: usp_get_new_svr_boot_squence_num] table or data record error in database");
		return false;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\uidgeneratorv4.cpp", 132, "[proc: usp_get_new_svr_boot_squence_num] unknown error code found");
		return false;
	}
}
