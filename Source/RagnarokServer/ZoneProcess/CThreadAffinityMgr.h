// CThreadAffinityMgr: picks a processor pair for this zone process through named mutexes, a singleton
// (CThreadAffinityMgr.cpp, base build PDB).
#pragma once

#include <windows.h>

class CThreadAffinityMgr
{
	bool m_bOK;
	HANDLE m_hMutex;
	static CThreadAffinityMgr* m_cpSelf;
public:
	DWORD GetThreadAffinityMask();
	static bool CreateInstance();
	static void DestroyInstance();
private:
	CThreadAffinityMgr();
	virtual ~CThreadAffinityMgr();
public:
	friend CThreadAffinityMgr* InstanceCThreadAffinityMgr();
};

// the instance: the PDB lists no GetObj member, and its callers read m_cpSelf
inline CThreadAffinityMgr* InstanceCThreadAffinityMgr() { return CThreadAffinityMgr::m_cpSelf; }
