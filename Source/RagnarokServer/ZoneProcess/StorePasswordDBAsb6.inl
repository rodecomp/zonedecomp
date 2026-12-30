// The storage and cash shop passwords' queries of ASB6, included by StorePasswordDB.cpp: they run
// through NODBCSessionHandler, on a pooled "global" session. The base build's stand in StorePasswordDB.cpp.

// ASB7 writes the error with GetErrorString in the callers that came later (0x43c3a8)
#include "NCriticalErrorLog.h"
// OFFSET: 0x0043BEA0
// FUNCTION: fn_01873
int CStorePasswordDB::GetStorePassword(int aid, _STORE_PASSWORD_INFO& info)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbAID = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbAID);

	SQLRETURN ret = Handler.ExecDirect("{ call GetStorePassword( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 86, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	Handler.BindCol(1, SQL_C_SLONG, &info.Password, 0, &cbAID);
	Handler.BindCol(2, SQL_C_SLONG, &info.ErrorCount, 0, &cbAID);
	Handler.BindCol(3, SQL_C_SLONG, &info.PanaltyTime, 0, &cbAID);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		InsertStorePassword(aid);
		memset(&info, 0, sizeof(info));
		info.Password = -1;
		info.PanaltyTime = 0;
		info.ErrorCount = 0;
		return 0;
	}
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 108, NULL);
		Handler.Disconnect();
		return -1;
	}

	return 0;
}

// OFFSET: 0x0043C0D6
// FUNCTION: fn_01875
int CStorePasswordDB::InsertStorePassword(int aid)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbAID = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbAID);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertStorePassword( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 128, NULL);
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x0043C2D2
// FUNCTION: fn_01877
int CStorePasswordDB::UpdateStorePassword(int aid, _STORE_PASSWORD_INFO& info)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.Password, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.ErrorCount, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.PanaltyTime, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call UpdateStorePassword( ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 158, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return -1;
	}

	return 0;
}

// OFFSET: 0x0043BD04
// FUNCTION: fn_01872
int CStorePasswordDB::GetCashPassword(int aid, _CASHSHOP_PASSWORD_INFO& info)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbAID = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbAID);

	SQLRETURN ret = Handler.ExecDirect("{ call GetCashPassword( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 184, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return -1;
	}

	Handler.BindCol(1, SQL_C_SLONG, &info.Password, 0, &cbAID);
	Handler.BindCol(2, SQL_C_SLONG, &info.ErrorCount, 0, &cbAID);
	Handler.BindCol(3, SQL_C_SLONG, &info.PanaltyTime, 0, &cbAID);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		InsertCashPassword(aid);
		memset(&info, 0, sizeof(info));
		info.Password = -1;
		info.ErrorCount = 0;
		info.PanaltyTime = 0;
		return 0;
	}
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 207, "%s", Handler.GetErrorString().c_str());
		Handler.Disconnect();
		return -1;
	}

	return 0;
}

// OFFSET: 0x0043BFEA
// FUNCTION: fn_01874
int CStorePasswordDB::InsertCashPassword(int aid)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbAID = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbAID);

	SQLRETURN ret = Handler.ExecDirect("{ call InsertCashPassword( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 226, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return -1;
	}

	return 1;
}

// OFFSET: 0x0043C194
// FUNCTION: fn_01876
int CStorePasswordDB::UpdateCashPassword(int aid, _CASHSHOP_PASSWORD_INFO& info)
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &aid, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.Password, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.ErrorCount, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.PanaltyTime, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call UpdateCashPassword( ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstorepassworddb.cpp", 249, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return -1;
	}

	return 0;
}
