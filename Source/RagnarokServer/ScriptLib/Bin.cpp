#include	"bin.h"
#include	<string.h>

// OFFSET: 0x00751D84
// FUNCTION: fn_21741
void	CBin :: Seek(int pos) 
{
	fseek(m_fp, pos, SEEK_SET);
}

// OFFSET: 0x00751D9A
// FUNCTION: fn_21742
bool	CBin :: Set(char *fName) 
{
	if (m_fp) fclose(m_fp);
	m_fp = fopen(fName, "wb");
	if (!m_fp) return	false;
	return	true;
}

// OFFSET: 0x00751D73
// FUNCTION: fn_21740
int		CBin :: GetPos() 
{
	if (!m_fp) return	0;

	return	ftell(m_fp);
}

// OFFSET: 0x00751DEC
// FUNCTION: fn_21744
void	CBin :: WriteNum(SCRIPTNUM n) 
{
	if (!m_fp) return;

	fwrite(&n, sizeof(n), 1, m_fp);
}

// OFFSET: 0x00751E0A
// FUNCTION: fn_21745
void	CBin :: WriteStr(char *str) 
{
	if (!m_fp) return;

	int		len = strlen(str) + 1;
	WriteWord(len);
	fwrite(str, len, 1, m_fp);
}

// OFFSET: 0x00751DC8
// FUNCTION: fn_21743
void	CBin :: WriteByte(int n) 
{
	if (!m_fp) return;

	unsigned char	b = n;
	fwrite(&b, 1, 1, m_fp);
}

// OFFSET: 0x00751E40
// FUNCTION: fn_21746
void	CBin :: WriteWord(int n) 
{
	if (!m_fp) return;

	unsigned short	w = n;
	fwrite(&w, 2, 1, m_fp);
}

void	CBin :: WriteDword(int n) 
{
	if (!m_fp) return;

	unsigned long d = n;
	fwrite(&d, 4, 1, m_fp);
}

// FOLDED: fn_21738
void	CBin :: Release()
{
	if (m_fp) fclose(m_fp);
}

// FOLDED: fn_08345
CBin :: CBin() 
{
	m_fp = NULL;
}

CBin :: ~CBin() 
{
	Release();
}
