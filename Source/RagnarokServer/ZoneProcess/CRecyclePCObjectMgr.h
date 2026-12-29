// CRecyclePCObjectMgr: the pool of the players' objects (ASB7 0x700a6e-0x700d85). ASB7 only; before it CCharacterMgr
// had them in a CMemoryMgr. The class name is Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <deque>
#include <map>
#include "CRemainderProcess.h"

class CPC;

class CRecyclePCObjectMgr : public CRemainderProcess  // 0x28 bytes, virtual table 0x875cd4
{
public:
	static bool CreateInstance(const int in_MaxCount);  // 0x700c01
	static void DestroyInstance();  // 0x700c6f
	static CRecyclePCObjectMgr* GetObj() { return m_cpSelf; }

	virtual void Process();  // 0x700d14: one more player while fewer than MIN_FREE_COUNT are free
	virtual std::string GetName() const;  // 0x700ce1

	CPC* Alloc();  // 0x700c88, NULL: none is free
	void Free(CPC* in_pPC);  // 0x700d27

private:
	enum { MIN_FREE_COUNT = 100 };
	enum { STATE_FREE = 0, STATE_USED = 1 };

	CRecyclePCObjectMgr(const int in_MaxCount);  // 0x700a6e
	virtual ~CRecyclePCObjectMgr();  // 0x700ac2
	bool Add();  // 0x700b8e

private:
	static CRecyclePCObjectMgr* m_cpSelf;  // 0x97f83c

	bool m_bOK;  // +0x4
	std::map<CPC*, __int64> m_All;  // +0x8: every object made, with its state
	std::deque<CPC*> m_Free;  // +0x10
	const unsigned int m_MaxCount;  // +0x24
};
