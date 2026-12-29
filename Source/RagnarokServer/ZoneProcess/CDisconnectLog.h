// CDisconnectLog: the zone's disconnect log (logs\\Disconnect(yyyymmdd).txt), a singleton (base build PDB).
#pragma once
#include "NFileLog.h"

class CDisconnectLog : public NFileLog
{
	bool m_bOK;
	static CDisconnectLog* m_cpSelf;
public:
	bool isOK() const { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();
	static CDisconnectLog* GetObj() { return m_cpSelf; }
private:
	CDisconnectLog();
	virtual ~CDisconnectLog();
};
