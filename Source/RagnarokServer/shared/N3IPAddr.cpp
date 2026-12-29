// N3IPAddr: decompiled. N3IPAddapter keeps one text buffer per thread, keyed by GetCurrentThread's handle.
#include "stdafx.h"
#include "N3IPAddr.h"
#include <map>

// OFFSET: 0x0076FF9D
// FUNCTION: fn_22550
N3IPAddr::N3IPAddr(const unsigned long in_IPAddr)
: m_IPAddr(in_IPAddr)
{
}

// OFFSET: 0x0077001A
// FUNCTION: fn_22552
N3IPAddr::~N3IPAddr()
{
}

// OFFSET: 0x00770021
// FUNCTION: fn_22553
const char* N3IPAddapter(N3IPAddr in_IPAddr)
{
	struct threadBuffer
	{
		char m_buffer[16];
	};
	static std::map<int, threadBuffer> tbl;

	threadBuffer& buffer = tbl[(int)GetCurrentThread()];
	in_addr addr;
	addr.s_addr = in_IPAddr.m_IPAddr;
	_snprintf_s(buffer.m_buffer, sizeof(buffer.m_buffer), _TRUNCATE, "%s", inet_ntoa(addr));
	return buffer.m_buffer;
}
