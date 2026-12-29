// NIPAddr: an IPv4 address (network byte order), and NIPAddapter, its dotted text in a buffer of the calling thread.
// Decompiled (no lobby copy); names and layout from the base build's PDB.
#pragma once
#include <string>

class NIPAddr
{
public:
	unsigned long m_IPAddr;

public:
	NIPAddr();  // 0x75551e
	NIPAddr(const unsigned long in_IPAddr);
	NIPAddr(std::string in_IPAddr);  // 0x695448
	void Set(std::string in_IPAddr);  // 0x69549f
	operator unsigned long() const { return m_IPAddr; }
	virtual ~NIPAddr();
};

const char* NIPAddapter(const NIPAddr& in_IPAddr);  // 0x75a423, ThreadTextAsb6.inc
