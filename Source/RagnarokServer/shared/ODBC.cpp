// From the lobby server's shared/ODBC.cpp, as the zone build has it: DBTrace logs to NCriticalErrorLog with its
// caller's file and line, and Init connects with a file DSN (FILEDSN=.\<name>;PWD=<password>).
// LTCG passes the constructor's and ~CDBStatement's `this` in eax, Reset's in esi, GetErrorString's in esi with
// hStmt in edi, and folds DBTrace's type (SQL_HANDLE_STMT, from every caller) in.
#include	"AegisChanges.h"
#include	"stdafx.h"
#include	"ODBC.h"
#include	<stdio.h>
#include	"NCriticalErrorLog.h"

void DBTrace(const char* in_pSourceFileName, int in_SourceLineNum, SQLSMALLINT type, SQLHANDLE handle)
{
	if(NULL == handle){
		return;
	}

	int i = 1;
	SQLCHAR state[64]={0};
	SQLCHAR msg[1024]={0};
	SQLINTEGER NativeError=0;

	while (SQL_NO_DATA != SQLGetDiagRec(type, handle, i,
                                        state, &NativeError,
		                                msg, sizeof(msg), NULL))
    {
		NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s, %d, %s", state, NativeError, msg);
        i++;
	}
}

// OFFSET: 0x0077ECFF
// FUNCTION: fn_23014
CODBC :: CODBC()
{
	m_henv = SQL_NULL_HENV;
	m_hdbc = SQL_NULL_HDBC;
	m_hstmt = SQL_NULL_HSTMT;
}

// OFFSET: 0x0077ED13
// FUNCTION: fn_23015
CODBC :: ~CODBC()
{
	Reset();
}

// OFFSET: 0x0077ED6F
// FUNCTION: fn_23017
BOOL	CODBC :: Init(const char *FileDSN, const char *PWD)
{
	Reset();

	std::string strConnectInfo = std::string("FILEDSN=.\\") + std::string(FileDSN) + std::string(";PWD=") + std::string(PWD);

	SQLCHAR			ConnStrOut[MAXBUFLEN] = {0};
	SQLSMALLINT		cbConnStrOut = 0;

	m_retcode = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_henv);
	if (m_retcode==SQL_SUCCESS || m_retcode==SQL_SUCCESS_WITH_INFO) {
	    m_retcode = SQLSetEnvAttr(m_henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
		if (m_retcode==SQL_SUCCESS || m_retcode==SQL_SUCCESS_WITH_INFO) {
			m_retcode = SQLAllocHandle(SQL_HANDLE_DBC, m_henv, &m_hdbc);
			if (m_retcode==SQL_SUCCESS || m_retcode==SQL_SUCCESS_WITH_INFO) {
				m_retcode = SQLDriverConnect(m_hdbc, NULL, (SQLCHAR *)strConnectInfo.c_str(), SQL_NTS, ConnStrOut, MAXBUFLEN, &cbConnStrOut, SQL_DRIVER_NOPROMPT);

                if (m_retcode==SQL_SUCCESS || m_retcode==SQL_SUCCESS_WITH_INFO) {
					return	TRUE;
				} else {
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\odbc.cpp", 76, "strConnectInfo : %s", strConnectInfo.c_str());
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\odbc.cpp", 77, "FileDSN : %s", FileDSN);

					char szError[1024] = {0};
					char szState[1024] = {0};
					SQLError(m_henv, m_hdbc, NULL, (SQLCHAR *)szState, NULL, (SQLCHAR *)szError, 1024, NULL);
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\odbc.cpp", 83, "Error:%s State:%s", szError, szState);
					MessageBox(NULL, szError, NULL, MB_OK);

                    char	temp[1024];
					sprintf_s(temp, sizeof(temp), "DBServer connect error DSNFILE :%s", FileDSN);
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\odbc.cpp", 89, "%s", temp);
					MessageBox(NULL, temp, "db connect error", MB_OK);
				}
			}
			else
				return	FALSE;
		}
	}

	char temp[1024];
	sprintf_s(temp, sizeof(temp), "DBServer Init Error DSNFILE:%s", FileDSN);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\odbc.cpp", 99, "%s", temp);
	MessageBox(NULL, temp, "alloc handle error", MB_OK);
	return	FALSE;
}

// OFFSET: 0x0077F110
// FUNCTION: fn_23018
void	CODBC :: Reset()
{
	if (m_hdbc != SQL_NULL_HDBC) {
		SQLDisconnect(m_hdbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hdbc);
		m_hdbc = SQL_NULL_HDBC;
	}
	if (m_henv != SQL_NULL_HENV) {
		SQLFreeHandle(SQL_HANDLE_ENV, m_henv);
		m_henv = SQL_NULL_HENV;
	}
}

void	CODBC :: GetErrorString(HSTMT hStmt, LPSTR lpszError)
{
	char	szState[1024] = {0};
	SQLError(m_henv, m_hdbc, hStmt, (SQLCHAR *)szState, NULL, (SQLCHAR *)lpszError, 1024, NULL);
}

/////////////////////////////////////////////////////////////////////////////////////
// CDBStatement
/////////////////////////////////////////////////////////////////////////////////////

CDBStatement :: ~CDBStatement()
{
    if (m_hStmt != SQL_NULL_HSTMT)
        SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
}

bool    CDBStatement :: Init(SQLHANDLE hDBC)
{
	SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_STMT, hDBC, &m_hStmt);
	return (rc==SQL_SUCCESS || rc==SQL_SUCCESS_WITH_INFO);
}

#include "NODBCSessionAsb6.inl"

