// CReadBufferAddapter (base build: CReadBufferAddapter.obj).
#include <new>
#include <string.h>
#include "CReadBufferAddapter.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

// OFFSET: 0x0072428B
// FUNCTION: fn_20268
CReadBufferAddapter::CReadBufferAddapter(const unsigned char* in_pData, unsigned int in_DataBytes)
	: m_pData(in_pData), m_DataBytes(in_DataBytes), m_ReadBytes(0)
{
}

// OFFSET: 0x007242AA
// FUNCTION: fn_20269
CReadBufferAddapter::~CReadBufferAddapter()
{
}

// OFFSET: 0x00724344
// FUNCTION: fn_20272
const unsigned char* CReadBufferAddapter::View(int in_Bytes)
{
	if (m_ReadBytes + in_Bytes > m_DataBytes)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\inventory\\creadbufferaddapter.cpp", 33,
			"Item Parse Buffer Overflow(%d)", in_Bytes);
		return ReadPastEnd();
	}
	return &m_pData[m_ReadBytes];
}

// OFFSET: 0x007242D3
// FUNCTION: fn_20271
const unsigned char* CReadBufferAddapter::Get(int in_Bytes)
{
	if (m_ReadBytes + in_Bytes > m_DataBytes)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\inventory\\creadbufferaddapter.cpp", 53,
			"Item Parse Buffer Overflow(%d)", in_Bytes);
		return ReadPastEnd();
	}
	const unsigned char* ret = &m_pData[m_ReadBytes];
	m_ReadBytes += in_Bytes;
	return ret;
}
