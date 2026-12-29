// LTCG passes `this` in esi to the constructor and Disconnect, in eax to Init and on the stack to Connect, and drops
// OutputErrorString's unused `this`: the handle comes in ecx, the file name in edx, and the handle type that every
// caller (NODBCHandler::OutputErrorString) passes, SQL_HANDLE_STMT, is folded in.
#include "NODBCCtrl.h"
#include "NCriticalErrorLog.h"

// OFFSET: 0x006D4A31
// FUNCTION: fn_18205
NODBCCtrl::NODBCCtrl()
	: m_bOK(false)
{
	if (this->Init())
		m_bOK = true;
}

// OFFSET: 0x006D4A4F
// FUNCTION: fn_18206
NODBCCtrl::~NODBCCtrl()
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

// OFFSET: 0x006D4B9A
// FUNCTION: fn_18210
bool NODBCCtrl::Init()
{
	m_hEnv = SQL_NULL_HENV;
	m_hDbc = SQL_NULL_HDBC;

	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	return true;
}

// OFFSET: 0x006D4ADA
// FUNCTION: fn_18208
bool NODBCCtrl::Connect(std::string in_ConnectStr)
{
	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	SQLCHAR OutConnectStr[1024] = { 0 };
	ret = SQLDriverConnect(m_hDbc, NULL, (SQLCHAR*)in_ConnectStr.c_str(), SQL_NTS, OutConnectStr,
		sizeof(OutConnectStr), NULL, SQL_DRIVER_NOPROMPT);
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
		return false;
	}

	return true;
}

// OFFSET: 0x006D4B79
// FUNCTION: fn_18209
void NODBCCtrl::Disconnect()
{
	if (m_hDbc != SQL_NULL_HDBC)
	{
		SQLDisconnect(m_hDbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
	}
}

// OFFSET: 0x006D4BE8
// FUNCTION: fn_18211
void NODBCCtrl::OutputErrorString(const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle,
	const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage)
{
	if (strrchr(in_pSourceFileName, '\\') != NULL)
		in_pSourceFileName = strrchr(in_pSourceFileName, '\\');

	NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s", in_pMessage);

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
