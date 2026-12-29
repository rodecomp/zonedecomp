// NODBCHandler: a statement on an NODBCCtrl's connection (AsyncDBWork/NODBCHandler.cpp, base build PDB), what the
// asynchronous DB works query through. The PDB also names UnBind, GetData, CloseCursor, PutData and ParamData,
// which the base build has nowhere: left out until a caller shows them.
#pragma once
#include "NODBCCtrl.h"

class NODBCHandler
{
private:
	bool m_bOK;
	NODBCCtrl* m_vcODBCCtrl;
	SQLHSTMT m_hStmt;

private:
	bool Init();

public:
	bool isOK() const { return m_bOK; }
	SQLRETURN ExecDirect(std::string in_Query);
	SQLRETURN BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue,
		SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind);
	SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType,
		SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
		SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength,
		SQLINTEGER* in_StrLen_or_Ind);
	SQLRETURN Fetch();
	SQLRETURN MoreResults();  // 0x6d502c
	std::string GetErrorString();  // 0x6d4e1c; name ours
	operator SQLHSTMT() { return m_hStmt; }
	void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);

public:
	NODBCHandler(NODBCCtrl& in_ODBCCtrl);
	virtual ~NODBCHandler();
};
