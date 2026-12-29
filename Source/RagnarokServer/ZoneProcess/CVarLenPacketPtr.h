// CVarLenPacketPtr<T, N>: a variable length packet of type T built in a byte vector, with room reserved for N bytes
// after T's fixed part. Members from the base build's PDB (only the constructor and destructor are out of line).
#pragma once
#include <vector>
#include "AegisChanges.h"

template <class T, int N>
class CVarLenPacketPtr
{
private:
	std::vector<unsigned char> m_Vector;

public:
	T* operator->() { return reinterpret_cast<T*>(&m_Vector[0]); }
	operator unsigned char*() { return &m_Vector[0]; }
	operator char*() { return reinterpret_cast<char*>(&m_Vector[0]); }
	void add(unsigned char* in_pData, const int in_Length)
	{
		m_Vector.insert(m_Vector.end(), in_pData, in_pData + in_Length);
	}
	int size() { return (int)m_Vector.size(); }
	std::vector<unsigned char>& GetVector() { return m_Vector; }

public:
	// OFFSET: 0x00435082
	// FUNCTION: fn_01633
	// OFFSET: 0x0047CBE8
	// FUNCTION: fn_03689
	// OFFSET: 0x0047CC66
	// FUNCTION: fn_03691
	// OFFSET: 0x0047CCA5
	// FUNCTION: fn_03692
	// OFFSET: 0x0047CCE7
	// FUNCTION: fn_03693
	// OFFSET: 0x0047CD29
	// FUNCTION: fn_03694
	// OFFSET: 0x004A42EC
	// FUNCTION: fn_04457
	// OFFSET: 0x004BF99D
	// FUNCTION: fn_04655
	// OFFSET: 0x004C54D5
	// FUNCTION: fn_04734
	// OFFSET: 0x004C5514
	// FUNCTION: fn_04735
	// OFFSET: 0x004F173E
	// FUNCTION: fn_05502
	// OFFSET: 0x005284B1
	// FUNCTION: fn_06273
	// OFFSET: 0x0067E39D
	// FUNCTION: fn_15965
	// OFFSET: 0x006BBC3F
	// FUNCTION: fn_17456
	// OFFSET: 0x006BBC81
	// FUNCTION: fn_17457
	// OFFSET: 0x006BFAD8
	// FUNCTION: fn_17600
	// OFFSET: 0x006FC1CD
	// FUNCTION: fn_19140
	// OFFSET: 0x00705D8D
	// FUNCTION: fn_19491
	// OFFSET: 0x00725C74
	// FUNCTION: fn_20334
	// OFFSET: 0x00725CB3
	// FUNCTION: fn_20335
	CVarLenPacketPtr() : m_Vector(sizeof(T))
	{
		m_Vector.reserve(sizeof(T) + N);
	}
	~CVarLenPacketPtr()
	{
	}
};

#pragma pack(push, 1)
// the item's name or box and the player's name follow, each with its length in front
struct PACKET_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN
{
	short PacketType;
	short PacketLength;
	unsigned char type;
	ITEMID ITID;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_ZC_EQUIPMENT_EFFECT  // 0xa3b, field names ours; the effects follow, two bytes each
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	bool isOn;
};
#pragma pack(pop)
