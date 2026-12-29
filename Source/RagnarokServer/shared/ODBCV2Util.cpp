//2006.9.20 Kim Jin Gyu
// ODBCV2Util.cpp: implementation of the CODBCV2Util class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ODBCV2Util.h"


CODBCV2Util* CODBCV2Util::m_cpSelf = NULL;

CODBCV2Util::CODBCV2Util()
{

}

CODBCV2Util::~CODBCV2Util()
{

}


CODBCV2Util* CODBCV2Util::GetObj(void)
{
	if(NULL == m_cpSelf){
		m_cpSelf = new CODBCV2Util();
	}		
	return m_cpSelf;
}




//--------------------------------------------------------------------------------------//
/*
SQLSTATE
01000 일반적인에러
01004 문자열의 오른쪽이 잘렸다. 바인딩된 버퍼의 길이가 짧을때 발생한다.
01S02 옵션값이 변경되었다.
22003 숫자값이 범위를 넘었다.
42000 문법에러 혹은 엑세스 위반
42S02 테이블 또는 뷰가 존재하지 않는다.
HY000 일반적인에러
HYC00 옵션으로 제공되는 기능이 구현되어 있지 않다.
HYT00 제한시간초과
01002 Disconnect error 
08S01 Communication link failure 
08002 Connection in use 
08003 Connection not open 
08007 Connection failure during transaction 
*/
//--------------------------------------------------------------------------------------//
string CODBCV2Util::GetErrorString(const SQLSMALLINT in_HandleType,const SQLHANDLE in_Handle)
{
	SQLRETURN ret = SQL_SUCCESS;
	int iDiag = 0;
	SQLINTEGER NativeError = 0;
	SQLCHAR SqlState[6]={0},Msg[255]={0};
	SQLSMALLINT MsgLen = 0;
	string strError= "";



	SQLGetDiagField(in_HandleType,in_Handle,0,SQL_DIAG_NUMBER,&iDiag,0,&MsgLen);


	for(iDiag = 1; iDiag < 10;iDiag++){
		ret = SQLGetDiagRec(in_HandleType,in_Handle,iDiag,SqlState,&NativeError,Msg,sizeof(Msg),&MsgLen);
		if((SQL_SUCCESS != ret) && (SQL_SUCCESS_WITH_INFO != ret)) break;		
		
		strError += string("[") + string((const char*)SqlState) + string("]") + string((const char*)Msg);	
	}
	return strError;
}