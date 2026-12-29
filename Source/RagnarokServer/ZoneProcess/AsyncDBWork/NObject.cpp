// LTCG passes the constructor's `this` in ebx.
#include "NObject.h"
#include "NIDAllocator.h"

// OFFSET: 0x006D5BEF
// FUNCTION: fn_18263
NObject::NObject(const std::string in_strOBJname)
	: m_strOBJname(in_strOBJname), m_MyID(NIDAllocator::GetObj()->Alloc(in_strOBJname))
{
}

// OFFSET: 0x006D5C68
// FUNCTION: fn_18264
NObject::~NObject()
{
	NIDAllocator::GetObj()->Free(m_strOBJname, m_MyID);
}
