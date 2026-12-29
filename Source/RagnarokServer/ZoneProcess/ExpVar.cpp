// The experience variables' operators (ASB7). The target calls them, so they stand in a file of their own; both classes'
// are the same code (0x42dbbd, 0x42dbe6).
#include "PC.h"  // first: winsock2.h before windows.h
#include "ExpVar.h"

// OFFSET: 0x0042DBA5
// FUNCTION: fn_01456
CExpVar::CExpVar() : m_value(0)
{
}

// OFFSET: 0x0042F78F
// FUNCTION: fn_01513
CJobExpVar::CJobExpVar() : m_value(0)
{
}

// OFFSET: 0x0042DC64
// FUNCTION: fn_01461
void CExpVar::Init()
{
	m_value = 0;
}

// FOLDED: fn_01461
void CJobExpVar::Init()
{
	m_value = 0;
}

// OFFSET: 0x0042DBBD
// FUNCTION: fn_01458
CExpVar& CExpVar::operator=(const PARAMVALUE in_Value)
{
	if (in_Value < 0)
	{
		m_value = 0;
		return *this;
	}
	m_value = in_Value;
	return *this;
}

// OFFSET: 0x0042DBE6
// FUNCTION: fn_01459
CExpVar& CExpVar::operator+=(const PARAMVALUE in_Amount)
{
	if (MAX_EXPVAR - m_value < in_Amount)
	{
		m_value = MAX_EXPVAR;
		return *this;
	}
	PARAMVALUE value = m_value + in_Amount;
	if (value < 0)
		value = 0;
	m_value = value;
	return *this;
}

// FOLDED: fn_01458
CJobExpVar& CJobExpVar::operator=(const PARAMVALUE in_Value)
{
	if (in_Value < 0)
	{
		m_value = 0;
		return *this;
	}
	m_value = in_Value;
	return *this;
}

// FOLDED: fn_01459
CJobExpVar& CJobExpVar::operator+=(const PARAMVALUE in_Amount)
{
	if (MAX_EXPVAR - m_value < in_Amount)
	{
		m_value = MAX_EXPVAR;
		return *this;
	}
	PARAMVALUE value = m_value + in_Amount;
	if (value < 0)
		value = 0;
	m_value = value;
	return *this;
}
