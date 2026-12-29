// NNetworkMgr: the zone's IOCP and its pool of NNetworkWorkThreads, a singleton (NNetworkMgr.cpp, base build PDB).
// Decompiled: no lobby copy.
#pragma once
#include <windows.h>
#include <vector>

class NNetworkWorkThread;

class NNetworkMgr
{
private:
	static NNetworkMgr* m_cpSelf;
	bool m_bOK;
	HANDLE m_hIOCP;
	std::vector<NNetworkWorkThread*> m_ThreadPool;

public:
	bool isOK() const { return m_bOK; }
	unsigned int GenerateCompletionKey();
	HANDLE GetIOCPHandle() { return m_hIOCP; }
	bool Start();
	void Stop();

private:
	bool Create();
	void Destroy();

public:
	static bool CreateInstance();
	static void DestroyInstance();

private:
	NNetworkMgr();
	virtual ~NNetworkMgr();

	friend NNetworkMgr* InstanceNNetworkMgr();
};

// the instance (the base build has "InstanceNNetworkMgr" as a literal; the PDB lists no GetObj member)
inline NNetworkMgr* InstanceNNetworkMgr() { return NNetworkMgr::m_cpSelf; }
