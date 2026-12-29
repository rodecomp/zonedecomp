// NAsyncDBRequestCircularQueue: the DB works waiting for a DB thread (AsyncDBWork/NAsyncDBRequestCircularQueue.cpp,
// base build PDB). A semaphore counts the works; a work whose ID a thread is still running waits behind it.
#pragma once

#include <windows.h>
#include <list>
#include <vector>
#include "../AegisBuilds.h"
#include "NAsyncWork.h"

class NAsyncDBWork;

class NAsyncDBRequestCircularQueue
	: public CAsyncWorkNotify
{
private:
	const int m_MaxEleNum;
	RTL_CRITICAL_SECTION m_CS;
	bool m_bOK;
	HANDLE m_hSemaphore;
	int m_DuplicateRefCnt;
	std::list<NAsyncDBWork*> m_Container;

private:
	bool Create();
	void Destory();

public:
	const bool isOK() const;
	const bool Write3(NAsyncDBWork* const in_cpAsyncDBWork);
	NAsyncDBWork* Read3();
	void Complete3(const NAsyncDBWork* in_cpAsyncDBWork);
	virtual void OnComplete();  // 0x6d1dc6
	HANDLE GetEventObj() const { return m_hSemaphore; }
	const int GetSize() { return (int)m_Container.size(); }

public:
	NAsyncDBRequestCircularQueue(const int in_MaxEleNum);
	virtual ~NAsyncDBRequestCircularQueue();
};
