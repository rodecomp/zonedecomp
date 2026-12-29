// CCriticalSection, the zone build's: a Win32 critical section (base build PDB: Init, Delete, Enter, Leave). Its
// functions are inline; only Enter and Leave are seen so far (DatabaseLog.h).
#pragma once
#include "stdafx.h"

class CCriticalSection
{
public:
	CCriticalSection() { Init(); }
	// OFFSET: 0x006BF7F5
	// FUNCTION: fn_17592
	~CCriticalSection() { Delete(); }
	void Init() { InitializeCriticalSection(&m_CriticalSection); }
	void Delete() { DeleteCriticalSection(&m_CriticalSection); }
	void Enter() { EnterCriticalSection(&m_CriticalSection); }
	void Leave() { LeaveCriticalSection(&m_CriticalSection); }

private:
	RTL_CRITICAL_SECTION m_CriticalSection;
};
