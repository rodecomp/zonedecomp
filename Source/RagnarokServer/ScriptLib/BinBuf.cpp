#include	"binbuf.h"
#include	<stdio.h>

// FOLDED: fn_21619
char *	CBinBuf :: GetBase() 
{
	return	m_buf;
}

// FOLDED: fn_17049
int		CBinBuf :: GetSize() 
{
	return	m_bufSize;
}

// OFFSET: 0x0074E89C
// FUNCTION: fn_21618
void	CBinBuf :: Clear() 
{
    if (m_buf) {
        delete[] m_buf;
        m_buf = NULL;        
    }

	m_bufSize=0;
}

// OFFSET: 0x0074E8B8
// FUNCTION: fn_21620
bool	CBinBuf :: Load(char *fName) 
{
	FILE *	fp = fopen(fName, "rb");
	if (!fp) return	false;

	fseek(fp, 0, SEEK_END);
	m_bufSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	m_buf = new char[m_bufSize];
	fread(m_buf, m_bufSize, 1, fp);
	fclose(fp);
	return	true;
}

// OFFSET: 0x0074E888
// FUNCTION: fn_21616
CBinBuf :: CBinBuf() 
{
	m_buf = NULL;
	Clear();
}

// OFFSET: 0x0074E897
// FUNCTION: fn_21617
CBinBuf :: ~CBinBuf() 
{
	Clear();
}
