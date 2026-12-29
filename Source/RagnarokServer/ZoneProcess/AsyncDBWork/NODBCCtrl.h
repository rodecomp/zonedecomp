// NODBCCtrl: the asynchronous DB threads' ODBC connection (AsyncDBWork/NODBCCtrl.cpp, base build PDB): an
// environment handle made by the constructor, a connection by Connect.
#pragma once
#include "stdafx.h"
#include <string>

class NODBCCtrl
{
private:
	bool m_bOK;
	SQLHENV m_hEnv;
	SQLHDBC m_hDbc;

private:
	bool Init();

public:
	bool isOK() const { return m_bOK; }
	bool Connect(std::string in_ConnectStr);
	void Disconnect();
	operator SQLHDBC() { return m_hDbc; }
	void OutputErrorString(const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle, const char* in_pSourceFileName,
		const int in_SourceLineNum, const char* in_pMessage);

public:
	NODBCCtrl();
	virtual ~NODBCCtrl();
};
