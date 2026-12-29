// LTCG passes `this` in esi to the constructor, in eax to Init, BindCol, BindParameter, Fetch and
// OutputErrorString, and folds in BindParameter's decimal digits, 0 from every caller (the asynchronous DB works).
// OutputErrorString passes its arguments on to NODBCCtrl's as they came. The base build's linker folded (ICF) Init
// and BindCol with N3ODBCHandler's (gravity/shared) under N3ODBCHandler's names, and ExecDirect and Fetch into
// N3ODBCHandler's.
#include "NODBCHandler.h"

// OFFSET: 0x006D4CE6
// FUNCTION: fn_18212
NODBCHandler::NODBCHandler(NODBCCtrl& in_ODBCCtrl)
	: m_vcODBCCtrl(&in_ODBCCtrl)
{
	m_bOK = false;
	m_hStmt = SQL_NULL_HSTMT;
	if (this->Init())
		m_bOK = true;
}

// OFFSET: 0x006D4D14
// FUNCTION: fn_18213
NODBCHandler::~NODBCHandler()
{
	if (m_hStmt != SQL_NULL_HSTMT)
	{
		SQLCloseCursor(m_hStmt);
		SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
		m_hStmt = SQL_NULL_HSTMT;
	}
}

// FOLDED: fn_18220
bool NODBCHandler::Init()
{
	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, (SQLHDBC)*m_vcODBCCtrl, &m_hStmt);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;
	return true;
}

// FOLDED: fn_18217
SQLRETURN NODBCHandler::ExecDirect(std::string in_Query)
{
	return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// FOLDED: fn_18215
SQLRETURN NODBCHandler::BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue,
	SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind)
{
	return SQLBindCol(m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// OFFSET: 0x006D4DA9
// FUNCTION: fn_18216
SQLRETURN NODBCHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType,
	SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize, SQLSMALLINT in_DecimalDigits,
	SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind)
{
	return SQLBindParameter(m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType,
		in_ColumnSize, in_DecimalDigits, in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

// FOLDED: fn_18218
SQLRETURN NODBCHandler::Fetch()
{
	return SQLFetch(m_hStmt);
}

// FOLDED: fn_18221
SQLRETURN NODBCHandler::MoreResults()
{
	return SQLMoreResults(m_hStmt);
}

// FOLDED: fn_18219
std::string NODBCHandler::GetErrorString()
{
	if (m_hStmt == SQL_NULL_HSTMT)
		return "odbc statement handler null";

	SQLCHAR SqlState[64] = { 0 };
	SQLCHAR Msg[1024] = { 0 };
	SQLINTEGER NativeError = 0;
	const SQLSMALLINT MsgLen = sizeof(Msg);
	std::string result;
	for (int i = 1; i < 10; ++i)
	{
		SQLRETURN ret = SQLGetDiagRec(SQL_HANDLE_STMT, m_hStmt, i, SqlState, &NativeError, Msg, MsgLen, NULL);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
		result += std::string((const char*)Msg);
	}
	return result.empty() ? std::string("unknown") : result;
}

// OFFSET: 0x006D5035
// FUNCTION: fn_18222
void NODBCHandler::OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum,
	const char* in_pMessage)
{
	m_vcODBCCtrl->OutputErrorString(SQL_HANDLE_STMT, m_hStmt, in_pSourceFileName, in_SourceLineNum, in_pMessage);
}
