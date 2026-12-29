#include "stdafx.h"


#include "N3SyncObject.h"

N3SyncObject::N3SyncObject(CRITICAL_SECTION& in_CS):m_CS(in_CS)
{
	::EnterCriticalSection(&m_CS);
}

// OFFSET: 0x0075A83F
// FUNCTION: fn_22087
N3SyncObject::~N3SyncObject(void)
{
	::LeaveCriticalSection(&m_CS);

}
