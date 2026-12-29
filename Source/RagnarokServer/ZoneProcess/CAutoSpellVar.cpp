// CAutoSpellVar (base build: CAutoSpellVar.obj).
#include <algorithm>
#include "CAutoSpellVar.h"

// OFFSET: 0x0047AEA8
// FUNCTION: fn_03601
CAutoSpellVar::CAutoSpellVar() : m_PlayRefCnt(1)
{
}

// OFFSET: 0x0047AF3D
// FUNCTION: fn_03604
CAutoSpellVar::~CAutoSpellVar()
{
}

// OFFSET: 0x0047B0C1
// FUNCTION: fn_03612
void CAutoSpellVar::Set(unsigned int identity, unsigned int level, unsigned int permill)
{
	m_History.push_back(lcData(identity, level, permill));
	m_Data = *std::max_element(m_History.begin(), m_History.end());
}

// OFFSET: 0x0047B005
// FUNCTION: fn_03610
void CAutoSpellVar::Reset(unsigned int identity)
{
	std::vector<lcData>::iterator iter = std::find(m_History.begin(), m_History.end(), lcData(identity, 0, 0));
	if (iter == m_History.end())
		return;

	m_History.erase(iter);
	if (m_History.empty())
		m_Data = lcData();
	else
		m_Data = *std::max_element(m_History.begin(), m_History.end());
}

// OFFSET: 0x0047AFFF
// FUNCTION: fn_03609
void CAutoSpellVar::Pause(unsigned int identity)
{
	--m_PlayRefCnt;
}

// OFFSET: 0x0047B0BB
// FUNCTION: fn_03611
void CAutoSpellVar::Resume(unsigned int identity)
{
	++m_PlayRefCnt;
}
