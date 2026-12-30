#include "stdafx.h"
#include "CTWSSCashDB.h"

#include "ODBCV2.h"
#include "ODBCV2Handler.h"
#include <new>
#include <string.h>

CTWSSCashDB* CTWSSCashDB::m_cpSelf = NULL;

// OFFSET: 0x0043C4E5
// FUNCTION: fn_01881
CTWSSCashDB::CTWSSCashDB() : m_bOK(true)
{
}

// OFFSET: 0x0043C4F2
// FUNCTION: fn_01882
CTWSSCashDB::~CTWSSCashDB()
{
}

// OFFSET: 0x0043C51B
// FUNCTION: fn_01884
bool CTWSSCashDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CTWSSCashDB;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0043C585
// FUNCTION: fn_01885
void CTWSSCashDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0043C59D
// FUNCTION: fn_01886
CTWSSCashDB::lcCash CTWSSCashDB::Get(const int in_AID, const char* in_AccountName)
{
	NODBCSessionHandler Handler(DBNAME::cash);
	char name[24] = { 0 };
	_snprintf_s(name, sizeof(name), _TRUNCATE, "%s", in_AccountName);
	SQLINTEGER cbName = strlen(name);
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, sizeof(name), &cbName);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_tw_ss_cash_get( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ctwsscashdb.cpp", 61, NULL);
			Handler.Disconnect();
		}
		return lcCash(0, 0);
	}
	SQLINTEGER cbInt = 0;
	int cash = 0;
	int point = 0;
	Handler.BindCol(1, SQL_C_SLONG, &cash, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &point, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ctwsscashdb.cpp", 78, NULL);
			Handler.Disconnect();
		}
		return lcCash(0, 0);
	}
	return lcCash(cash, point);
}

// OFFSET: 0x0043C6FA
// FUNCTION: fn_01887
CTWSSCashDB::lcMinusResult CTWSSCashDB::Minus(const int in_AID, const char* in_AccountName, int in_Cash, int in_Point)
{
	char name[24] = { 0 };
	_snprintf_s(name, sizeof(name), _TRUNCATE, "%s", in_AccountName);

	NODBCSessionHandler Handler(DBNAME::cash);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbName = strlen(name);
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, sizeof(name), &cbName);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Cash, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Point, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_tw_ss_cash_minus( ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ctwsscashdb.cpp", 130, NULL);
			Handler.Disconnect();
		}
		return lcMinusResult(MINUS_RESULT_ERROR, std::pair<int, int>(0, 0), std::pair<int, int>(0, 0));
	}
	int result = MINUS_RESULT_ERROR;
	int beforeCash = 0;
	int afterCash = 0;
	int beforePoint = 0;
	int afterPoint = 0;
	Handler.BindCol(1, SQL_C_SLONG, &result, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &beforeCash, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &afterCash, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &beforePoint, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &afterPoint, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\ctwsscashdb.cpp", 151, NULL);
			Handler.Disconnect();
		}
		return lcMinusResult(MINUS_RESULT_ERROR, std::pair<int, int>(0, 0), std::pair<int, int>(0, 0));
	}
	return lcMinusResult(result, std::pair<int, int>(beforeCash, afterCash), std::pair<int, int>(beforePoint, afterPoint));
}
