#include "SSIListBase.h"

CMemoryAllocator<SSIListInfo> gAllocatorSSIListInfo;


AllocSSIListInfoData::AllocSSIListInfoData() : m_pData(NULL)
{
	m_pData = gAllocatorSSIListInfo.Alloc();
	if (m_pData != NULL)
		m_pData->Clear();
}

AllocSSIListInfoData::~AllocSSIListInfoData()
{
	if (m_pData != NULL)
	{
		m_pData->Clear();
		gAllocatorSSIListInfo.Free(m_pData);
		m_pData = NULL;
	}
}
