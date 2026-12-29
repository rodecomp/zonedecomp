// CODBCV2Util: the lobby server's copy without AddSystemDSN, which the base build doesn't have.
// ODBCV2Util.h: interface for the CODBCV2Util class.
//
//////////////////////////////////////////////////////////////////////


#pragma once

#include "stdafx.h"
#include <string>
using namespace std;

//2006.9.20 Kim Jin Gyu

class CODBCV2Util  
{
	private:
		static CODBCV2Util* m_cpSelf;

	public:
		static CODBCV2Util* GetObj(void);

		string GetErrorString(const SQLSMALLINT in_HandleType,const SQLHANDLE in_Handle);


	private:
		CODBCV2Util();
		virtual ~CODBCV2Util();

};






