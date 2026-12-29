// CPacketLengthExMgr: the packets' lengths (fixed, or variable with a minimum) and replay factors. Decompiled: the
// lobby server's PacketLengthExMgr.cpp and .h are empty files. The tables are the base build's, in its order.
#include "PacketLengthExMgr.h"
#include "packet.h"

// OFFSET: 0x0075DF17
// FUNCTION: fn_22257
CPacketLengthExMgr::CPacketLengthExMgr()
{
	InitPacketLen();
	InitPacketLenWithClient();
}

// OFFSET: 0x0075DF4B
// FUNCTION: fn_22258
CPacketLengthExMgr::~CPacketLengthExMgr()
{
}

// OFFSET: 0x007671D4
// FUNCTION: fn_22263
std::pair<CPacketLengthExMgr::enumFixedPacketRet, int> CPacketLengthExMgr::IsFixedPacket(const int in_Header) const
{
	LENGTHMAP::const_iterator iter = m_LengthMap.find(in_Header);
	if( iter == m_LengthMap.end() )
		return std::pair<enumFixedPacketRet, int>(UNKNOWN, 4);
	if( iter->second.m_Len == -1 )
		return std::pair<enumFixedPacketRet, int>(VARIABLE, iter->second.m_Min);
	if( iter->second.m_Len < 0 )
		return std::pair<enumFixedPacketRet, int>(UNKNOWN, 4);
	return std::pair<enumFixedPacketRet, int>(FIXED, iter->second.m_Len);
}

// OFFSET: 0x0075DF8E
// FUNCTION: fn_22259
void CPacketLengthExMgr::Add(const int in_Header, const int in_Len, const int in_Min, const int in_ReplayFactor)
{
	m_LengthMap.insert(std::pair<int, CData>(in_Header, CData(in_Len, in_Min, in_ReplayFactor)));
}

#include "PacketLengthsAsb7.inl"

