#include	"asm.h"
#include	"standef.h"

#include	<stdarg.h>

#pragma warning ( disable : 4996 )

// OFFSET: 0x00751CB5
// FUNCTION: fn_21735
void	CAsm :: Line(int addr) 
{
	Putf("\n%.8x: ", addr);
}

// OFFSET: 0x00751CCD
// FUNCTION: fn_21736
void	CAsm :: Put(char *str) 
{
	fprintf(m_fp, "%s", str);
}

// OFFSET: 0x00751CE6
// FUNCTION: fn_21737
void	CAsm :: Putf(char *str, ...) 
{
	if (!m_fp) return;

	char		buf[STR_MAXLEN];
	va_list		args;

	va_start(args, str);
	vsprintf(buf, str, args);
	va_end(args);

	Put(buf);
}

// OFFSET: 0x00751C96
// FUNCTION: fn_21734
void	CAsm :: Error(char *str) 
{
	Put("\n// Error: ");
	Put(str);
}

void	CAsm :: Errorf(char *str, ...) 
{
	if (!m_fp) return;

	char		buf[STR_MAXLEN];
	va_list		args;

	va_start(args, str);
	vsprintf(buf, str, args);
	va_end(args);

	Error(buf);
}

// OFFSET: 0x00751C26
// FUNCTION: fn_21732
void	CAsm :: Comment(char *str) 
{
	Put("\n// ");
	Put(str);
}

// OFFSET: 0x00751C45
// FUNCTION: fn_21733
void	CAsm :: Commentf(char *str, ...) 
{
	if (!m_fp) return;

	char		buf[STR_MAXLEN];
	va_list		args;

	va_start(args, str);
	vsprintf(buf, str, args);
	va_end(args);

	Comment(buf);
}

// OFFSET: 0x00751D45
// FUNCTION: fn_21739
bool CAsm :: Set(char *fName) 
{
	if (m_fp) fclose(m_fp);
	m_fp = fopen(fName, "w");
	if (!m_fp) return	false;
	return	true;
}

// OFFSET: 0x00751D37
// FUNCTION: fn_21738
void CAsm :: Release()
{
	if (m_fp) fclose(m_fp);
}

// OFFSET: 0x0058AAC3
// FUNCTION: fn_08345
CAsm :: CAsm() 
{
	m_fp = NULL;
}

// OFFSET: 0x00751BF2
// FUNCTION: fn_21731
CAsm :: ~CAsm() try
{
	Release();
} catch (...) {}
