// CFTToken (base build: FTToken.obj). GetType and GetLine are identical to other units' accessors (ICF).
#include <stdlib.h>
#include "FTToken.h"

// OFFSET: 0x006A3520
// FUNCTION: fn_17044
CFTToken::CFTToken()
{
	m_Type = NONE;
	m_Value = "";
	m_Line = 0;
	m_Col = 0;
}

// OFFSET: 0x006A34BD
// FUNCTION: fn_17043
CFTToken::CFTToken(enumType in_Type, std::string in_Value, int in_Line, int in_Col)
{
	m_Type = in_Type;
	m_Value = in_Value;
	m_Line = in_Line;
	m_Col = in_Col;
}

// OFFSET: 0x006A3576
// FUNCTION: fn_17045
CFTToken::~CFTToken()
{
}

// OFFSET: 0x006A35EA
// FUNCTION: fn_17049
CFTToken::enumType CFTToken::GetType() const
{
	return m_Type;
}

// OFFSET: 0x006A35E6
// FUNCTION: fn_17048
int CFTToken::GetLine() const
{
	return m_Line;
}

// OFFSET: 0x00560FD7
// FUNCTION: fn_07300
int CFTToken::GetCol() const
{
	return m_Col;
}

// OFFSET: 0x006A35D3
// FUNCTION: fn_17047
int CFTToken::GetINT() const
{
	return atoi(m_Value.c_str());
}

// OFFSET: 0x006A35BB
// FUNCTION: fn_17046
bool CFTToken::GetBOOL() const
{
	return atoi(m_Value.c_str()) != 0;
}

// OFFSET: 0x005FCD9E
// FUNCTION: fn_12164
std::string CFTToken::GetSTRING() const
{
	return m_Value;
}
