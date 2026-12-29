// ZLib.cpp: implementation of the CZLib class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ZLib.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// OFFSET: 0x0075DDDA
// FUNCTION: fn_22246
CZLib::CZLib()
{

}

// OFFSET: 0x0075DDE3
// FUNCTION: fn_22247
CZLib::~CZLib()
{

}


// OFFSET: 0x0075DE0C
// FUNCTION: fn_22249
int		CZLib :: Compress(unsigned char* dest,unsigned long *destLen,const unsigned char *source,unsigned int sourceLen,int level)
{
	return compress2(dest,destLen,source,sourceLen,level);
}


// OFFSET: 0x0075DE2A
// FUNCTION: fn_22250
int		CZLib :: Uncompress(unsigned char* dest,unsigned long *destLen,const unsigned char *source, unsigned long sourceLen)
{
	return uncompress(dest,destLen,source,sourceLen);
}
