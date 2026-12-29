//2006.9.20 Kim Jin Gyu
// ODBCV2.cpp: implementation of the CODBCV2 class: the lobby server's copy as the base build has it (a file DSN
// connection; the error goes to the critical error log).
//
//////////////////////////////////////////////////////////////////////
//
#include "stdafx.h"

#include "NCriticalErrorLog.h"
#include "ODBCV2Connector.h"
#include "ODBCV2.h"


CODBCV2::CODBCV2(void)
{
	m_henv  = SQL_NULL_HENV;
	m_hdbc  = SQL_NULL_HDBC;
	m_cpConnector = NULL;

}


CODBCV2::~CODBCV2(void)
{
	if(NULL != m_cpConnector){
		delete m_cpConnector;
		m_cpConnector=NULL;
	}

	if(SQL_NULL_HDBC != m_hdbc){
		SQLFreeHandle(SQL_HANDLE_DBC, m_hdbc);
		m_hdbc = SQL_NULL_HDBC;
	}

	if(SQL_NULL_HENV != m_henv){
		SQLFreeHandle(SQL_HANDLE_ENV, m_henv);
		m_henv = SQL_NULL_HENV;
	}


}




bool CODBCV2::SyncConnect(void)
{
	if(NULL == m_cpConnector) return false;
	m_cpConnector->SyncConnect();
	return m_cpConnector->isConnect();
}


void CODBCV2::AsyncConnect(void)
{
	if(NULL == m_cpConnector) return;
	m_cpConnector->AsyncConnect();
}

void CODBCV2::Disconnect(void)
{
	if(NULL == m_cpConnector) return;
	m_cpConnector->Disconnect();

}


const SQLHDBC CODBCV2::GetDBCHandle(void)
{
	if(NULL == m_cpConnector) return SQL_NULL_HDBC;

	if(true == m_cpConnector->isConnect()) return m_hdbc;
	return SQL_NULL_HDBC;
}



bool CODBCV2::Init(
		const string in_strFileDSN,
		const string in_strPassword,
		const enum CODBCV2Connector::enumConncetType in_eConnectType,
		const bool in_bConnect)
{
	if((SQL_NULL_HENV != m_henv) || (SQL_NULL_HDBC != m_hdbc)) return false;

	RETCODE ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_henv);
	if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){

	    ret = SQLSetEnvAttr(m_henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
		if ((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){

			ret = SQLAllocHandle(SQL_HANDLE_DBC, m_henv, &m_hdbc);
			if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){


				m_cpConnector =new CODBCV2Connector(m_henv,m_hdbc,in_strFileDSN,in_strPassword,in_eConnectType);
				if(NULL != m_cpConnector){
					if(true == in_bConnect){
						m_cpConnector->SyncConnect();
						if(true == m_cpConnector->isConnect()) return true;
					}else{
						return true;
					}
				}
			}
		}
	}

	const int MaxLen_NotifyMessageString = 1024;
	char szError[MaxLen_NotifyMessageString] = {0};
	char szState[MaxLen_NotifyMessageString] = {0};
	SQLError(m_henv, m_hdbc, NULL, (SQLCHAR *)szState, NULL, (SQLCHAR *)szError, MaxLen_NotifyMessageString, NULL);
	MessageBox(NULL, szError, NULL, MB_OK);

	char	temp[MaxLen_NotifyMessageString];
	sprintf_s(temp, MaxLen_NotifyMessageString, "DBServer connect error:%s, :FileDSN:%s", szError, in_strFileDSN.c_str());
	NCriticalErrorLog::GetObj()->WriteFmt("ODBCV2.cpp", 128, "%s", temp);
	MessageBox(NULL, temp, "db connect error", MB_OK);

	return	false;
}
