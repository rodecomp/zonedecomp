// NObject: a named object with an ID from its name's NIDAllocator group (AsyncDBWork/NObject.cpp, base build PDB):
// the lobby server's N2Object as the zone has it.
#pragma once
#include <string>

class NObject
{
private:
	const std::string m_strOBJname;
	const unsigned int m_MyID;

public:
	const unsigned int GetMyID() const { return m_MyID; }

public:
	NObject(const std::string in_strOBJname);
	virtual ~NObject();
};
