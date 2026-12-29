// LTCG passes the constructor's `this` in esi and its critical section in eax.
#include "NSyncObject.h"

// OFFSET: 0x006C15CD
// FUNCTION: fn_17663
NSyncObject::NSyncObject(RTL_CRITICAL_SECTION& in_CS)
	: m_CS(in_CS)
{
	EnterCriticalSection(&m_CS);
}

// OFFSET: 0x006C15ED
// FUNCTION: fn_17664
NSyncObject::~NSyncObject()
{
	LeaveCriticalSection(&m_CS);
}
