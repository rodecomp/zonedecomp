// From the lobby server's shared/ExtendedODBC.cpp, as the zone build has it: Query logs a failure to
// NCriticalErrorLog and shows it in a message box, copies the query with strncpy and formats with _snprintf;
// FreeStmt has no try block. LTCG folds FreeStmt's SQL_DROP in and drops the `this` FreeStmt and IsError don't use.
#include "AegisChanges.h"
#include	"StdAfx.h"
#include	"ExtendedODBC.h"
#include	"NCriticalErrorLog.h"

using namespace		std;


// OFFSET: 0x0076E55C
// FUNCTION: fn_22475
CExtendedODBC :: CExtendedODBC()
{
}

// OFFSET: 0x0076E588
// FUNCTION: fn_22476
CExtendedODBC :: ~CExtendedODBC()
{
}

// OFFSET: 0x0076E61D
// FUNCTION: fn_22480
void CExtendedODBC :: FreeStmt(HSTMT *phStmt, int nOption)
{
	SQLFreeStmt(*phStmt, (SQLUSMALLINT)nOption);
	*phStmt = SQL_NULL_HSTMT;
}

#define		PARAM_TYPE_DECIMAL	'd'
#define		PARAM_TYPE_STRING	's'

BOOL CExtendedODBC :: Query(HSTMT hStmt, LPCSTR lpszQuery, ...)
{

	if (hStmt == SQL_NULL_HSTMT)
		return	FALSE;

	int		nParam = 0;
	int i ;
    for (i=0; i<(int)strlen(lpszQuery); i++) {
		if (lpszQuery[i] == '%')
			nParam++;
	}

	SQLRETURN	sqlResult;

	if (nParam == 0) {
		sqlResult = SQLExecDirect(hStmt, (SQLCHAR *)lpszQuery, SQL_NTS);
		if (!SQL_SUCCEEDED(sqlResult)) {
			char		szSQLError[MAX_BUFFER_LENGTH] = {0};
			GetErrorString(hStmt, szSQLError);
			NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 40, "%s %s", __FUNCTION__, szSQLError);
			NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 41, "%s", lpszQuery);
			char		szError[MAX_BUFFER_LENGTH] = {0};
			_snprintf(szError, MAX_BUFFER_LENGTH, "CDatabase::Query() - SQLExecDirect() Fail!(%s)", szSQLError);
			MessageBox(NULL, szError, "", MB_OK);
			return	FALSE;
		}
		return	TRUE;
	}

	sqlResult = SQL_ERROR;
	va_list vaParam;
	va_start(vaParam, lpszQuery);

	BYTE	byParam = 0;
	int		nPosition = 0;

	SODBCPARAM	odbcParam[MAX_ODBC_PARAM] = { {0} };

	for (i=0; i<nParam; i++) {
		nPosition = strchr(lpszQuery+nPosition, '%') - lpszQuery;
		byParam = lpszQuery[++nPosition];

		switch (byParam) {
		case	PARAM_TYPE_DECIMAL:
			sqlResult = SQLBindParameter(hStmt, i+1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &odbcParam[i].m_nParam, 0, NULL);
			odbcParam[i].m_nParam = va_arg(vaParam, int);
			break;

		case	PARAM_TYPE_STRING:
			odbcParam[i].m_cdValue = SQL_NTS;
			sqlResult = SQLBindParameter(hStmt, i+1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, MAX_BUFFER_LENGTH, 0, odbcParam[i].m_szParam, 0, &odbcParam[i].m_cdValue);
			strcpy(odbcParam[i].m_szParam, va_arg(vaParam, char *));
			break;
		}

		if (!SQL_SUCCEEDED(sqlResult)) {
			char		szSQLError[MAX_BUFFER_LENGTH] = {0};
			GetErrorString(hStmt, szSQLError);
			NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 78, "%s %s", __FUNCTION__, szSQLError);
			NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 79, "%s", lpszQuery);
			va_end(vaParam);
			FreeStmt(&hStmt);
			char		szError[MAX_BUFFER_LENGTH] = {0};
			_snprintf(szError, MAX_BUFFER_LENGTH, "CDatabase::Query() - SQLBindParameter() Fail!(%s)", szSQLError);
			MessageBox(NULL, szError, "", MB_OK);
			return	FALSE;
		}
	}

	va_end(vaParam);

	char	szQuery[MAX_BUFFER_LENGTH] = {0};
	strncpy(szQuery, lpszQuery, MAX_BUFFER_LENGTH);

	int		nIndex = (int)strlen(szQuery);
	while (nIndex--) {
		if (szQuery[nIndex] == '%') {
			szQuery[nIndex] = ' ';
			szQuery[nIndex+1] = '?';
		}
	}

	sqlResult = SQLExecDirect(hStmt, (SQLCHAR *)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(sqlResult)) {
		char		szSQLError[MAX_BUFFER_LENGTH] = {0};
		GetErrorString(hStmt, szSQLError);
		NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 107, "%s %s", __FUNCTION__, szSQLError);
		NCriticalErrorLog::GetObj()->WriteFmt("ExtendedODBC.cpp", 108, "%s", szQuery);
		FreeStmt(&hStmt);
		char		szError[MAX_BUFFER_LENGTH] = {0};
		_snprintf(szError, MAX_BUFFER_LENGTH, "CDatabase::Query() - SQLExecDirect() Fail!(%s)", szSQLError);
		MessageBox(NULL, szError, "", MB_OK);
		return	FALSE;
	}

	return	TRUE;
}

// OFFSET: 0x0076E5EC
// FUNCTION: fn_22478
BOOL CExtendedODBC :: AllocStmt(HSTMT *phStmt)
{
	return	!IsError(SQLAllocHandle(SQL_HANDLE_STMT, m_hdbc, phStmt));
}

void CExtendedODBC :: GetErrorString(HSTMT hStmt, LPSTR lpszError)
{
	char szState[MAX_BUFFER_LENGTH] = {0};
	SQLError(m_henv, m_hdbc, hStmt, (SQLCHAR *)szState, NULL, (SQLCHAR *)lpszError, MAX_BUFFER_LENGTH, NULL);
}

// OFFSET: 0x0076E636
// FUNCTION: fn_22481
BOOL CExtendedODBC :: IsError(SQLRETURN sqlResult)
{
	if (sqlResult == SQL_SUCCESS || sqlResult == SQL_SUCCESS_WITH_INFO)
		return	FALSE;
	else
		return	TRUE;
}

// OFFSET: 0x0076E614
// FUNCTION: fn_22479
BOOL CExtendedODBC :: Connect(LPCSTR lpszDSN, LPCSTR lpszPassword)
{
	return	Init(lpszDSN, lpszPassword);
}

