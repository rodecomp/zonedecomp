// CODBCV2Handler: the lobby server's copy (errors to the zone's critical error log).
#pragma once

//2006.9.20 Kim Jin Gyu



#include "NODBCSession.h"  // AEGIS_DB_SESSION

class CODBCV2;

class CODBCV2Handler
{
		SQLHSTMT m_hStmt;	
		CODBCV2* m_vcpODBCV2;
		bool     m_bError;	
		const bool m_bReqAutoAsyncConnectWhenError;
		NODBCSessionScope* m_cpSession;  // the pooled session it runs on; NULL: m_vcpODBCV2
public:
		SQLRETURN BindParameter(    
			SQLUSMALLINT       ipar,
			SQLSMALLINT        fParamType,
			SQLSMALLINT        fCType,
			SQLSMALLINT        fSqlType,
			SQLUINTEGER        cbColDef,
			SQLSMALLINT        ibScale,
			SQLPOINTER         rgbValue,
			SQLINTEGER         cbValueMax,
			SQLINTEGER 		  *pcbValue);
		SQLRETURN  ExecDirect(SQLCHAR *StatementText, SQLINTEGER TextLength);
		SQLRETURN  BindCol(
			SQLUSMALLINT ColumnNumber, 
			SQLSMALLINT  TargetType, 
		    SQLPOINTER   TargetValue, 
			SQLINTEGER   BufferLength, 
	   	    SQLINTEGER*  StrLen_or_Ind);
		SQLRETURN  Fetch(void);
		operator SQLHSTMT() { return m_hStmt; }	
		CODBCV2Handler(CODBCV2* in_cpODBCV2,const bool in_bReqAutoAsyncConnectWhenError);
		explicit CODBCV2Handler(NODBCSessionScope& in_Session);
		virtual ~CODBCV2Handler(void);
};

// a statement handler on a pooled session (ASB6), or on the class's own connection
