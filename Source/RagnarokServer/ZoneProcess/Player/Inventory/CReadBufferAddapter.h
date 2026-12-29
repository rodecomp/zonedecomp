// CReadBufferAddapter: reads an item buffer piece by piece (Player\Inventory\CReadBufferAddapter.cpp, base build PDB);
// a read past its end logs the overflow and returns a dummy block it owns. Parameter names are ours.
#pragma once
#include <vector>
#include <winsock2.h>
#include <windows.h>
#include "AegisBuilds.h"

class CReadBufferAddapter
{
public:
	const unsigned char* View(int in_Bytes);
	const unsigned char* Get(int in_Bytes);
	// inline reads of the members the item parser's loop tests (ParseV4); no PDB function: ours
	unsigned int GetReadBytes() const { return m_ReadBytes; }
	unsigned int GetDataBytes() const { return m_DataBytes; }
	CReadBufferAddapter(const unsigned char* in_pData, unsigned int in_DataBytes);
	virtual ~CReadBufferAddapter();
private:
	const unsigned char* m_pData;
	unsigned int m_DataBytes;
	unsigned int m_ReadBytes;
	unsigned char m_Dummy[100];  // +0x10, name ours
	__forceinline const unsigned char* ReadPastEnd()  // name ours: what is left, then zeros (written out in both functions)
	{
		const unsigned int left = m_DataBytes - m_ReadBytes;
		SecureZeroMemory(m_Dummy, sizeof(m_Dummy));
		memcpy_s(m_Dummy, sizeof(m_Dummy), m_pData + m_ReadBytes, left);
		m_ReadBytes += left;
		return m_Dummy;
	}
};
