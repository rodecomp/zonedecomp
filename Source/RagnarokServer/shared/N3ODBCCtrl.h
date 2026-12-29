// N3ODBCCtrl: an ODBC connection (shared/N3ODBCCtrl.cpp, base build PDB), the shared library's twin of the zone's
// NODBCCtrl, which also remembers that it is connected. The lobby server has no copy.
#pragma once
#include "stdafx.h"
#include <string>

class N3ODBCCtrl
{
private:
	bool m_bOK;
	SQLHENV m_hEnv;
	SQLHDBC m_hDbc;
	bool m_bConnect;

private:
	bool Init();

public:
	bool isOK() const { return m_bOK; }
	bool Connect(std::string in_ConnectStr);
	void Disconnect();  // ASB6 0x68701c; name ours
	operator SQLHDBC() { return m_hDbc; }
	std::string GetErrorString(SQLSMALLINT in_HandleType, SQLHANDLE in_Handle);  // 0x7558a2; name ours
	void OutputErrorString(const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle, const char* in_pSourceFileName,
		const int in_SourceLineNum, const char* in_pMessage);

public:
	N3ODBCCtrl();
	virtual ~N3ODBCCtrl();
};
