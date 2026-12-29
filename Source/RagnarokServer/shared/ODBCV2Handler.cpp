// CODBCV2Handler: the lobby server's copy; the zone logs the statement error to NCriticalErrorLog.
//2006.9.20 Kim Jin Gyu



#include "stdafx.h"
/*
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
/**/

#include "ODBCV2Handler.h"
#include "ODBCV2.h"
#include "ODBCV2Util.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"




CODBCV2Handler::CODBCV2Handler(CODBCV2* in_cpODBCV2,const bool in_bReqAutoAsyncConnectWhenError) : 
m_bReqAutoAsyncConnectWhenError(in_bReqAutoAsyncConnectWhenError)
{
	m_vcpODBCV2 = in_cpODBCV2;
	m_cpSession = NULL;
	m_hStmt     = SQL_NULL_HSTMT;
	m_bError    = false;

	SQLHDBC hDBC = in_cpODBCV2->GetDBCHandle();
	if(SQL_NULL_HDBC != hDBC){
		SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT,hDBC,&m_hStmt);
		if((SQL_SUCCESS != ret) && (SQL_SUCCESS_WITH_INFO != ret)){
			m_bError=true;
			string strError = CODBCV2Util::GetObj()->GetErrorString(SQL_HANDLE_STMT,m_hStmt);
			NCriticalErrorLog::GetObj()->WriteFmt("ODBCV2Handler.cpp", 28, "%s", strError.c_str());		
		}

	}else{
		m_bError=true;
	}
}

CODBCV2Handler::CODBCV2Handler(NODBCSessionScope& in_Session) :
	m_hStmt(SQL_NULL_HSTMT), m_vcpODBCV2(NULL), m_bError(false), m_bReqAutoAsyncConnectWhenError(false),
	m_cpSession(&in_Session)
{
	SQLHDBC hDBC = in_Session.GetDBCHandle();
	SQLRETURN ret = SQL_ERROR;
	if (SQL_NULL_HDBC != hDBC)
		ret = SQLAllocHandle(SQL_HANDLE_STMT, hDBC, &m_hStmt);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_hStmt = SQL_NULL_HSTMT;
		m_bError = true;
	}
}

CODBCV2Handler::~CODBCV2Handler(void)
{	
	if(SQL_NULL_HSTMT != m_hStmt){
		SQLCloseCursor(m_hStmt);
        SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
		m_hStmt = SQL_NULL_HSTMT;
	}
	if (m_cpSession != NULL && m_bError)
		m_cpSession->SetError();
	if((true == m_bError) && (true == m_bReqAutoAsyncConnectWhenError)){
		m_vcpODBCV2->Disconnect();
		m_vcpODBCV2->AsyncConnect();
	}
}


SQLRETURN CODBCV2Handler::BindParameter(    
	SQLUSMALLINT       ipar,
	SQLSMALLINT        fParamType,
	SQLSMALLINT        fCType,
	SQLSMALLINT        fSqlType,
	SQLUINTEGER        cbColDef,
	SQLSMALLINT        ibScale,
	SQLPOINTER         rgbValue,
	SQLINTEGER         cbValueMax,
	SQLINTEGER 		  *pcbValue)
{
	if(true == m_bError) return SQL_ERROR;
	SQLRETURN ret = SQLBindParameter(m_hStmt,ipar,fParamType,fCType,fSqlType,cbColDef,ibScale,rgbValue,cbValueMax,pcbValue);
	if((SQL_SUCCESS != ret) && (SQL_SUCCESS_WITH_INFO != ret)){		
		m_bError=true;
	}
	return ret;
}


SQLRETURN  CODBCV2Handler::ExecDirect(SQLCHAR *StatementText, SQLINTEGER TextLength)
{
	if(true == m_bError) return SQL_ERROR;
	SQLRETURN ret = SQLExecDirect(m_hStmt,StatementText,TextLength);
	if (m_cpSession != NULL && SQL_NO_DATA == ret)  // no error on a pooled session
		return ret;
	if((SQL_SUCCESS != ret) && (SQL_SUCCESS_WITH_INFO != ret)){		
		m_bError=true;
	}
	return ret;
}



SQLRETURN  CODBCV2Handler::BindCol(
	SQLUSMALLINT ColumnNumber, 
	SQLSMALLINT  TargetType, 
	SQLPOINTER   TargetValue, 
	SQLINTEGER   BufferLength, 
	SQLINTEGER*  StrLen_or_Ind)
{
	if(true == m_bError) return SQL_ERROR;

	SQLRETURN ret = SQLBindCol(m_hStmt,ColumnNumber,TargetType,TargetValue,BufferLength,StrLen_or_Ind);
	if((SQL_SUCCESS != ret) && (SQL_SUCCESS_WITH_INFO != ret)){		
		m_bError=true;
	}
	return ret;
}


SQLRETURN  CODBCV2Handler::Fetch(void)
{
	if(true == m_bError) return SQL_ERROR;
	SQLRETURN ret = SQLFetch(m_hStmt);
	// what SQLFetch returns means different things to different callers: not checked here
	return ret;
}

