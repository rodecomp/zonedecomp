// LTCG passes `this` in eax to the constructor, in edi to Init and in ecx to Connect, and drops OutputErrorString's
// unused `this` and message: its one caller (N3ODBCHandler::OutputErrorString, from CMapInfoMgr) folds in the handle
// type, SQL_HANDLE_STMT, and the source file's name.
#include "N3ODBCCtrl.h"
#include "NCriticalErrorLog.h"

// OFFSET: 0x007556A8
// FUNCTION: fn_21858
N3ODBCCtrl::N3ODBCCtrl()
	: m_bConnect(false)
{
	m_bOK = false;
	if (this->Init())
		m_bOK = true;
}

// OFFSET: 0x007556CA
// FUNCTION: fn_21859
N3ODBCCtrl::~N3ODBCCtrl()
{
	if (m_hDbc != SQL_NULL_HDBC)
	{
		SQLDisconnect(m_hDbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
	}
	if (m_hEnv != SQL_NULL_HENV)
	{
		SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
		m_hEnv = SQL_NULL_HENV;
	}
}

// OFFSET: 0x007559F9
// FUNCTION: fn_21864
bool N3ODBCCtrl::Init()
{
	m_hEnv = SQL_NULL_HENV;
	m_hDbc = SQL_NULL_HDBC;

	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	m_bConnect = false;
	return true;
}

// OFFSET: 0x00755755
// FUNCTION: fn_21861
bool N3ODBCCtrl::Connect(std::string in_ConnectStr)
{
	if (m_bConnect == true)
		return false;

	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	SQLCHAR OutConnectStr[1024] = { 0 };
	ret = SQLDriverConnect(m_hDbc, NULL, (SQLCHAR*)in_ConnectStr.c_str(), SQL_NTS, OutConnectStr,
		sizeof(OutConnectStr), NULL, SQL_DRIVER_NOPROMPT);
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		SQLCHAR SqlState[64] = { 0 };
		SQLCHAR Msg[1024] = { 0 };
		SQLINTEGER NativeError = 0;
		for (int i = 1; i < 10; ++i)
		{
			SQLRETURN diag = SQLGetDiagRec(SQL_HANDLE_DBC, m_hDbc, i, SqlState, &NativeError, Msg, sizeof(Msg), NULL);
			if (SQL_SUCCESS != diag && SQL_SUCCESS_WITH_INFO != diag)
				break;
			Sleep(0);
		}
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
		return false;
	}

	m_bConnect = true;
	return true;
}

// OFFSET: 0x0075587D
// FUNCTION: fn_21862
void N3ODBCCtrl::Disconnect()
{
	if (m_hDbc != SQL_NULL_HDBC)
	{
		SQLDisconnect(m_hDbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
	}
	m_bConnect = false;
}

// OFFSET: 0x00755A4E
// FUNCTION: fn_21865
void N3ODBCCtrl::OutputErrorString(const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle,
	const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage)
{
	if (in_Handle == NULL)
		return;

	SQLCHAR SqlState[64] = { 0 };
	SQLCHAR Msg[1024] = { 0 };
	SQLINTEGER NativeError = 0;
	const SQLSMALLINT MsgLen = sizeof(Msg);
	for (int i = 1; i < 10; ++i)
	{
		SQLRETURN ret = SQLGetDiagRec(in_HandleType, in_Handle, i, SqlState, &NativeError, Msg, MsgLen, NULL);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
		NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s, %d, %s, %d", SqlState, NativeError,
			Msg, MsgLen);
	}
}

// The texts of the handle's errors, one after the other
// OFFSET: 0x007558A2
// FUNCTION: fn_21863
std::string N3ODBCCtrl::GetErrorString(SQLSMALLINT in_HandleType, SQLHANDLE in_Handle)
{
	if (in_Handle == SQL_NULL_HANDLE)
		return "unknown";
	SQLCHAR state[64] = { 0 };
	SQLCHAR message[1024] = { 0 };
	SQLINTEGER nativeError = 0;
	std::string error;
	for (int i = 1; i < 10; ++i)
	{
		const SQLRETURN ret = SQLGetDiagRec(in_HandleType, in_Handle, i, state, &nativeError, message, sizeof(message), NULL);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
		error += std::string((const char*)message);
	}
	return error;
}
