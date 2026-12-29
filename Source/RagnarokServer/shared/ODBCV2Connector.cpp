//2006.9.20 Kim Jin Gyu
// The lobby server's copy as the base build has it: the file DSN connection (FILEDSN=.\<file>;PWD=<password>), errors
// to the critical error log.

#include "stdafx.h"

#include <process.h>
#include "ODBCV2Connector.h"
#include "ODBCV2.h"
#include "ODBCV2Util.h"
#include "NCriticalErrorLog.h"
#include "../ZoneProcess/AegisBuilds.h"

CODBCV2Connector::CODBCV2Connector(
			const SQLHENV in_hENV,
			const SQLHDBC in_hDBC,
			string in_strFileDSN,
			string in_strPassword,
			enum enumConncetType in_ConnectType) :
m_ConnectType(in_ConnectType),
m_State(CState::STATE_DISCONNECT)
{
	m_copyhENV    = in_hENV;
	m_copyhDBC    = in_hDBC;
	m_hThread     = NULL;
	m_strPassword = in_strPassword;
	m_strFileDSN  = in_strFileDSN;
}


CODBCV2Connector::~CODBCV2Connector(void)
{
	if(NULL != m_hThread){
		WaitForSingleObject(m_hThread,INFINITE);
		CloseHandle(m_hThread);
		m_hThread=NULL;
	}
	Disconnect();

}



bool CODBCV2Connector::isConnect(void)
{
	if(m_State == CState::STATE_CONNECT) return true;
	return false;
}



void CODBCV2Connector::SyncConnect(void)
{
	if(m_State != CState::STATE_DISCONNECT) return;

	m_State = CState::STATE_CONNECT_TRY;
	if(true == Connect()) m_State = CState::STATE_CONNECT;
	else m_State = CState::STATE_DISCONNECT;
}


void CODBCV2Connector::Disconnect(void)
{
	if(m_State != CState::STATE_CONNECT) return;
	SQLRETURN ret = SQLDisconnect(m_copyhDBC);
	if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){
		m_State = CState::STATE_DISCONNECT;
	}
}

void CODBCV2Connector::AsyncConnect(void)
{
	if(m_State != CState::STATE_DISCONNECT) return;


	if(NULL != m_hThread){ CloseHandle(m_hThread); m_hThread=NULL; }
	DWORD dwThreadID;
	m_hThread = (HANDLE)_beginthreadex(NULL,0,ThreadFunctionCaller,(void*)this,CREATE_SUSPENDED,(unsigned*)&dwThreadID);
	if(NULL == m_hThread) return;

	SetThreadPriority(m_hThread,THREAD_PRIORITY_BELOW_NORMAL);

	m_State = CState::STATE_CONNECT_TRY;
	ResumeThread(m_hThread);
	return;
}


unsigned int WINAPI CODBCV2Connector::ThreadFunctionCaller(void* in_pParam)
{
	CODBCV2Connector* cpConnector = (CODBCV2Connector*)in_pParam;

	if(true == cpConnector->Connect()){
		cpConnector->m_State = CState::STATE_CONNECT;
	}else{
		cpConnector->m_State = CState::STATE_DISCONNECT;
	}

	return 1;
}

bool CODBCV2Connector::Connect(void)
{
	switch(m_ConnectType){
		case FILE_DSN_CONNECT_TYPE:
			{
				const int MaxLen_ConnectString = 255;
				string strConnect = string("FILEDSN=.\\") + m_strFileDSN + ";PWD=" + string(m_strPassword);

				SQLCHAR			ConnStrOut[MaxLen_ConnectString];
				SQLSMALLINT		cbConnStrOut = 0;

				SQLRETURN ret = SQLDriverConnect(m_copyhDBC, NULL, (SQLCHAR*)strConnect.c_str(), SQL_NTS, ConnStrOut, MaxLen_ConnectString, &cbConnStrOut, SQL_DRIVER_NOPROMPT);
				if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){
					return true;
				}
				string strError = CODBCV2Util::GetObj()->GetErrorString(SQL_HANDLE_DBC,m_copyhDBC);
				NCriticalErrorLog::GetObj()->WriteFmt("ODBCV2Connector.cpp", 151, "%s", strError.c_str());
				return false;
			}
			break;

		case DSN_CONNECT_TYPE:
			{
				SQLRETURN ret = SQLConnect(m_copyhDBC, (UCHAR *)m_strDSN.c_str(), SQL_NTS, (UCHAR *)m_strID.c_str(), SQL_NTS, (UCHAR *)m_strPassword.c_str(), SQL_NTS);
				if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){
					return true;
				}

				string strError = CODBCV2Util::GetObj()->GetErrorString(SQL_HANDLE_DBC,m_copyhDBC);
				NCriticalErrorLog::GetObj()->WriteFmt("ODBCV2Connector.cpp", 167, "%s", strError.c_str());
				return false;
			}
			break;

		case DRIVER_CONNECT_TYPE:
			{
				const int MaxLen_ConnectString = 255;
				SQLCHAR			ConnStrIn[MaxLen_ConnectString];
				sprintf_s((char *)ConnStrIn, MaxLen_ConnectString, "DRIVER={SQL Server}; SERVER=%s; UID=%s; PWD=%s; DATABASE=%s; ", m_strDSN.c_str(),m_strID.c_str(),m_strPassword.c_str(),m_strDB.c_str());

				SQLCHAR			ConnStrOut[MaxLen_ConnectString];
				SQLSMALLINT		cbConnStrOut = 0;

				SQLRETURN ret = SQLDriverConnect(m_copyhDBC, NULL, ConnStrIn, SQL_NTS, ConnStrOut, MaxLen_ConnectString, &cbConnStrOut, SQL_DRIVER_NOPROMPT);
				if((SQL_SUCCESS == ret) || (SQL_SUCCESS_WITH_INFO == ret)){
					return true;
				}
				string strError = CODBCV2Util::GetObj()->GetErrorString(SQL_HANDLE_DBC,m_copyhDBC);
				NCriticalErrorLog::GetObj()->WriteFmt("ODBCV2Connector.cpp", 187, "%s", strError.c_str());
				return false;
			}
			break;
	}

	return false;
}


CODBCV2Connector::CState::CState(const enum enumState in_State):
m_State(in_State)
{
	InitializeCriticalSection(&m_CS);
}

CODBCV2Connector::CState::~CState(void)
{
	DeleteCriticalSection(&m_CS);
}

void CODBCV2Connector::CState::operator = (const enum enumState in_rhs)
{
	EnterCriticalSection(&m_CS);
	m_State = in_rhs;
	LeaveCriticalSection(&m_CS);
}

bool CODBCV2Connector::CState::operator == (const enum enumState& in_Rhs)
{
	EnterCriticalSection(&m_CS);
	bool ret = false;
	if(in_Rhs == m_State) ret = true;
	LeaveCriticalSection(&m_CS);
	return ret;
}

bool CODBCV2Connector::CState::operator != (const enum enumState& in_Rhs)
{
	EnterCriticalSection(&m_CS);
	bool ret = false;
	if(in_Rhs != m_State) ret = true;
	LeaveCriticalSection(&m_CS);
	return ret;

}
