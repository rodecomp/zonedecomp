// CAsyncStreamRecycleMgr: the pool of the clients' streams (ASB7 0x41d44a-0x41d87a). ASB7 only; before it
// CZSAcceptHandler had them in a CMemoryMgr. The class name is Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <winsock2.h>  // before windows.h
#include <windows.h>
#include <deque>
#include <map>
#include "CRemainderProcess.h"

class CAsyncStream;

class CAsyncStreamRecycleMgr : public CRemainderProcess  // 0x40 bytes, virtual table 0x815188
{
public:
	static bool CreateInstance(const int in_MaxCount);  // 0x41d6d3
	static void DestroyInstance();  // 0x41d741
	static CAsyncStreamRecycleMgr* GetObj() { return m_cpSelf; }

	virtual void Process();  // 0x41d7f3: one more stream while fewer than MIN_FREE_COUNT are free
	virtual std::string GetName() const;  // 0x41d7c0

	CAsyncStream* Alloc();  // 0x41d75a, NULL: none is free
	void Free(CAsyncStream* in_pStream);  // 0x41d806

private:
	enum { MIN_FREE_COUNT = 100 };
	enum { STATE_FREE = 0, STATE_USED = 1 };

	CAsyncStreamRecycleMgr(const int in_MaxCount);  // 0x41d44a
	virtual ~CAsyncStreamRecycleMgr();
	bool Add();  // 0x41d64f

private:
	static CAsyncStreamRecycleMgr* m_cpSelf;  // 0x97677c

	bool m_bOK;  // +0x4
	std::map<CAsyncStream*, __int64> m_All;  // +0x8: every object made, with its state
	std::deque<CAsyncStream*> m_Free;  // +0x10
	const unsigned int m_MaxCount;  // +0x24
	CRITICAL_SECTION m_cs;  // +0x28
};
