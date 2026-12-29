// LTCG passes `this` in esi to the constructor, in eax to Init, BindCol, Fetch and OutputErrorString. The base
// build's linker folded (ICF) Init and BindCol with the zone's NODBCHandler's (own/NODBCHandler.obj keeps them under
// these names), and NODBCHandler's ExecDirect and Fetch into these.
#include "N3ODBCHandler.h"

// OFFSET: 0x00755C89
// FUNCTION: fn_21873
N3ODBCHandler::N3ODBCHandler(N3ODBCCtrl& in_ODBCCtrl)
	: m_vcODBCCtrl(&in_ODBCCtrl), m_hStmt(SQL_NULL_HSTMT)
{
	m_bOK = false;
	if (this->Init())
		m_bOK = true;
}

// OFFSET: 0x00755CB7
// FUNCTION: fn_21874
N3ODBCHandler::~N3ODBCHandler()
{
	if (m_hStmt != SQL_NULL_HSTMT)
	{
		SQLCloseCursor(m_hStmt);
		SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
		m_hStmt = SQL_NULL_HSTMT;
	}
}

// OFFSET: 0x00424925
// FUNCTION: fn_01124
bool N3ODBCHandler::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D5002
// FUNCTION: fn_18220
bool N3ODBCHandler::Init()
{
	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, (SQLHDBC)*m_vcODBCCtrl, &m_hStmt);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;
	return true;
}

// FOLDED: fn_18217
SQLRETURN N3ODBCHandler::ExecDirect(std::string in_Query)
{
	return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

SQLRETURN N3ODBCHandler::BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue,
	SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind)
{
	return SQLBindCol(m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// FOLDED: fn_18216
SQLRETURN N3ODBCHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType,
	SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize, SQLSMALLINT in_DecimalDigits,
	SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind)
{
	return SQLBindParameter(m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize,
		in_DecimalDigits, in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

SQLRETURN N3ODBCHandler::Fetch()
{
	return SQLFetch(m_hStmt);
}

// OFFSET: 0x00755D64
// FUNCTION: fn_21877
void N3ODBCHandler::OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum,
	const char* in_pMessage)
{
	m_vcODBCCtrl->OutputErrorString(SQL_HANDLE_STMT, m_hStmt, in_pSourceFileName, in_SourceLineNum, in_pMessage);
}

// OFFSET: 0x00755D2E
// FUNCTION: fn_21876
std::string N3ODBCHandler::GetErrorString()
{
	return m_vcODBCCtrl->GetErrorString(SQL_HANDLE_STMT, m_hStmt);
}
