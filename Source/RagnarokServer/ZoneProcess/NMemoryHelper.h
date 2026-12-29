// NMemoryHelper (base build PDB, 0x10 bytes): hands out consecutive pieces of a buffer it does not own (the caller's
// stack or a _malloca block), so a packet with a variable tail is written in place.
#pragma once
#include "AegisBuilds.h"

class NMemoryHelper  // ASB7: the sizes have 64 bits (0x4ea80a)
{
public:
	// OFFSET: 0x004EA80A
	// FUNCTION: fn_05362
	unsigned char* Get(__int64 in_bytes)
	{
		if (m_usedbytes + in_bytes > m_maxbytes)
			return NULL;
		unsigned char* piece = m_pBuffer + m_usedbytes;
		m_usedbytes += in_bytes;
		return piece;
	}
	__int64 GetUsedBytes() const { return m_usedbytes; }
	NMemoryHelper(unsigned char* in_pBuffer, __int64 in_maxbytes)
		: m_pBuffer(in_pBuffer), m_maxbytes(in_maxbytes), m_usedbytes(0)
	{
	}
	virtual ~NMemoryHelper()
	{
	}
private:
	unsigned char* m_pBuffer;  // +0x4
	__int64 m_maxbytes;  // +0x10
	__int64 m_usedbytes;  // +0x18
};
