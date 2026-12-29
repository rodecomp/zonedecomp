#include	"tokeninfo.h"

// OFFSET: 0x00751800
// FUNCTION: fn_21711
void	TokenInfo :: Set(char t, long n, char *s) 
{
	type = t;
	num = n;
	str = s;
}

// OFFSET: 0x0075179E
// FUNCTION: fn_21709
char *	TokenInfo :: GetStr() 
{
	return	(char *)str.c_str();
}

#include "windows.h"

// OFFSET: 0x007517AA
// FUNCTION: fn_21710
void	CTokenMap :: Set(const char *name, int type, int num, char *str) 
{
    //char szbuf[128] ;
    //sprintf( szbuf , "define type %d name :%s num:%d str:%s" ,type , name , num ,str ) ;
    //::OutputDebugString( szbuf ) ;
	TokenInfo *		tokeInfo = &m_tokenMap[name];
	tokeInfo->Set(type, num, str);
}

void	CTokenMap :: Set(const char *name, TokenInfo &info) 
{
	m_tokenMap[name] = info;
}

// OFFSET: 0x00751748
// FUNCTION: fn_21708
bool	CTokenMap :: Get(const char *name, TokenInfoPointer &pInfo) 
{
	map<string, TokenInfo>::iterator	mapi = m_tokenMap.find(name);
	if (mapi == m_tokenMap.end()) return	false;
	pInfo = &mapi->second;
	return	true;
}

// OFFSET: 0x007515F5
// FUNCTION: fn_21703
CTokenMap :: CTokenMap() 
{
}

// OFFSET: 0x00751705
// FUNCTION: fn_21707
CTokenMap :: ~CTokenMap() 
{
}

