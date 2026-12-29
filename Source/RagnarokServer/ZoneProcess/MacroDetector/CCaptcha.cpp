// CCaptcha: the bytes of a macro detector's picture (ASB7). The target calls all of these, so they stand in a file of
// their own.
#include "PC.h"  // first: winsock2.h before windows.h
#include "CMacroDetectorMgr.h"

// OFFSET: 0x006FC054
// FUNCTION: fn_19131
CCaptcha::CCaptcha()
{
}

// OFFSET: 0x006FC080
// FUNCTION: fn_19132
CCaptcha::~CCaptcha()
{
}

// OFFSET: 0x006FC0E7
// FUNCTION: fn_19134
const char* CCaptcha::GetData() const
{
	return m_Data.size() == 0 ? NULL : &m_Data[0];
}

// OFFSET: 0x006FC0F5
// FUNCTION: fn_19135
const char* CCaptcha::GetData(int in_Offset) const
{
	if (in_Offset >= m_Data.size())
		return NULL;
	return &m_Data[in_Offset];
}

// OFFSET: 0x006FC112
// FUNCTION: fn_19136
void CCaptcha::Clear()
{
	m_Data.clear();
}

// OFFSET: 0x006FC119
// FUNCTION: fn_19137
void CCaptcha::Append(const char* in_pData, int in_Size)
{
	m_Data.insert(m_Data.end(), in_pData, in_pData + in_Size);
}

// OFFSET: 0x006FC138
// FUNCTION: fn_19138
void CCaptcha::Set(const char* in_pData, int in_Size)
{
	this->Clear();
	m_Data.insert(m_Data.end(), in_pData, in_pData + in_Size);
}

// FOLDED: fn_00591
void DebugMessage(CPC*, const char*)
{
}
