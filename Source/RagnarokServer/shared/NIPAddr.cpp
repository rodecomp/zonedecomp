// NIPAddr: decompiled. NIPAddapter keeps one text buffer per thread, keyed by GetCurrentThread's handle.
#include "stdafx.h"
#include "NIPAddr.h"
#include <map>

// OFFSET: 0x0075551E
// FUNCTION: fn_21850
NIPAddr::NIPAddr()
: m_IPAddr(0)
{
}

// OFFSET: 0x007554B5
// FUNCTION: fn_21848
NIPAddr::NIPAddr(const unsigned long in_IPAddr)
: m_IPAddr(in_IPAddr)
{
}

// OFFSET: 0x007554CA
// FUNCTION: fn_21849
NIPAddr::NIPAddr(std::string in_IPAddr)
{
	this->Set(in_IPAddr);
}

// OFFSET: 0x00755532
// FUNCTION: fn_21852
void NIPAddr::Set(std::string in_IPAddr)
{
	m_IPAddr = inet_addr(in_IPAddr.c_str());
}

// OFFSET: 0x0075552B
// FUNCTION: fn_21851
NIPAddr::~NIPAddr()
{
}

