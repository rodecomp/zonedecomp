// CListPacket<HEADER> (ASB7 0x428b8e, 0x428bcd, 0x4f16ff; names ours): a packet with a list behind its header, built in a byte vector.
// The header stands at the front, room for the first LIST_SIZE bytes of the list is taken at once.
#pragma once
#include <vector>

template <typename HEADER, int LIST_SIZE = sizeof(HEADER)> class CListPacket : public std::vector<char>
{
public:
	CListPacket();
	HEADER* GetHeader() { return reinterpret_cast<HEADER*>(&*begin()); }
	void Add(const char* in_pData, const int in_Length) { insert(end(), in_pData, in_pData + in_Length); }
};

// OFFSET: 0x004F16FF
// FUNCTION: fn_05501
// OFFSET: 0x00504A9E
// FUNCTION: fn_05726
// OFFSET: 0x00715026
// FUNCTION: fn_19850
template <typename HEADER, int LIST_SIZE> CListPacket<HEADER, LIST_SIZE>::CListPacket() : std::vector<char>(sizeof(HEADER))
{
	reserve(sizeof(HEADER) + LIST_SIZE);
}
