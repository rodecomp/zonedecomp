// N3IPAddr: an IPv4 address (network byte order), and N3IPAddapter, its dotted text in a buffer of the calling thread.
// Decompiled (no lobby copy); names and layout from the base build's PDB.
#pragma once

class N3IPAddr
{
public:
	unsigned long m_IPAddr;

public:
	N3IPAddr(const unsigned long in_IPAddr);
	virtual ~N3IPAddr();
};

const char* N3IPAddapter(N3IPAddr in_IPAddr);
