#include "stdafx.h"


#include "N3SyncObject.h"

// OFFSET: 0x0076EB4A
// FUNCTION: fn_22500
N3SyncObject::N3SyncObject(CRITICAL_SECTION& in_CS):m_CS(in_CS)
{
	::EnterCriticalSection(&m_CS);
}

// OFFSET: 0x0076EB6A
// FUNCTION: fn_22501
N3SyncObject::~N3SyncObject(void)
{
	::LeaveCriticalSection(&m_CS);

}
