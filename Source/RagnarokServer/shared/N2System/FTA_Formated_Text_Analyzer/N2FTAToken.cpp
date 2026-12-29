

#include "../../stdafx.h"
#include "N2FTAToken.h"



N2FTAToken::N2FTAToken() :
// OFFSET: 0x0076C877
// FUNCTION: fn_22442
m_Type(TYPE_NONE)
{

}

// OFFSET: 0x0076C8B7
// FUNCTION: fn_22443
N2FTAToken::~N2FTAToken()
{

}

N2FTAToken::N2FTAToken(
	const enum enumTYPE in_Type,
	N2FTAVar			in_Value,
	const string	in_SourceFileName,
	const int		in_SourceFileLine,
	const int		in_SourceFileCol) :
// OFFSET: 0x0076C7FE
// FUNCTION: fn_22441
m_Type(in_Type),
m_Value(in_Value),
m_SourceFileName(in_SourceFileName),
m_SourceFileLine(in_SourceFileLine),
m_SourceFileCol(in_SourceFileCol)
{




}