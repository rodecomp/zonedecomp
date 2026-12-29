// N3ODBCHandler: a statement on an N3ODBCCtrl's connection (shared/N3ODBCHandler.cpp, base build PDB), the shared
// library's twin of the zone's NODBCHandler. The lobby server has no copy.
#pragma once
#include "N3ODBCCtrl.h"

class N3ODBCHandler
{
private:
	bool m_bOK;
	N3ODBCCtrl* m_vcODBCCtrl;
	SQLHSTMT m_hStmt;

private:
	bool Init();

public:
	bool isOK() const;
	SQLRETURN ExecDirect(std::string in_Query);
	SQLRETURN BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue,
		SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind);
	SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType,
		SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue,
		SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind);  // 0x6d4da9
	// ours, for the records that ASB6 has as well: its form of the call
	__forceinline SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType,
		SQLUINTEGER in_ColumnSize, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind)
	{
		return this->BindParameter(in_ParameterNumber, SQL_PARAM_INPUT, in_ValueType, in_ParameterType,
			in_ColumnSize, 0, in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
	}
	SQLRETURN Fetch();
	operator SQLHSTMT() { return m_hStmt; }
	std::string GetErrorString();  // 0x755d2e; name ours
	void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);

public:
	N3ODBCHandler(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~N3ODBCHandler();
};
