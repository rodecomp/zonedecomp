// CItemDBFmtBuffer: a byte buffer in the item DB format (player/inventory/citemdbfmtbuffer.h, base build PDB). All
// inline: the base build keeps its constructor and destructor in PCPacketHandler.obj.
#pragma once
#include "../../AegisBuilds.h"
#include <vector>

class CItemDBFmtBuffer
{
private:
	std::vector<unsigned char> m_data;

public:
	const unsigned char* GetDataPtr() const
	{
		if (m_data.empty())
			return NULL;
		return &m_data[0];
	}
	int GetCapacity() const { return m_data.capacity(); }
	int GetSize() const { return m_data.size(); }
	void Init() { m_data.clear(); }
	// appends a value's bytes (the items' IBData_Get; its name is ours: the PDB lists no template members)
	// OFFSET: 0x00722D69
	// FUNCTION: fn_20185
	// OFFSET: 0x00722D86
	// FUNCTION: fn_20186
	// OFFSET: 0x00722FA6
	// FUNCTION: fn_20195
	// OFFSET: 0x00722FC4
	// FUNCTION: fn_20196
	// OFFSET: 0x007236DE
	// FUNCTION: fn_20216
	// OFFSET: 0x007236FB
	// FUNCTION: fn_20217
	// OFFSET: 0x00723718
	// FUNCTION: fn_20218
	// OFFSET: 0x0072375E
	// FUNCTION: fn_20219
	// OFFSET: 0x00723AB0
	// FUNCTION: fn_20238
	// OFFSET: 0x00723ACD
	// FUNCTION: fn_20239
	// OFFSET: 0x00723AEA
	// FUNCTION: fn_20240
	// OFFSET: 0x00723EB5
	// FUNCTION: fn_20252
	// OFFSET: 0x00723ED3
	// FUNCTION: fn_20253
	// OFFSET: 0x00724132
	// FUNCTION: fn_20259
	template <typename T> void Add(T in_Data)
	{
		unsigned char* first = reinterpret_cast<unsigned char*>(&in_Data);
		m_data.insert(m_data.end(), first, first + sizeof(T));
	}

public:
	// OFFSET: 0x006C786E
	// FUNCTION: fn_17866
	CItemDBFmtBuffer(const int in_Capacity)
	{
		m_data.reserve(in_Capacity);
	}
	virtual ~CItemDBFmtBuffer()
	{
	}
};
