// NSyncObject (NSyncObject.cpp, base build PDB): holds a critical section for its lifetime.
#pragma once
#include <windows.h>

class NSyncObject
{
public:
	NSyncObject(RTL_CRITICAL_SECTION& in_CS);
	virtual ~NSyncObject();

private:
	RTL_CRITICAL_SECTION& m_CS;
};
