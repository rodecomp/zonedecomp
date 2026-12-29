#include	"interpreter.h"
#include	"binbuf.h"
#include	"standef.h"
#include	<stdlib.h>
#include	<stdarg.h>

// FOLDED: fn_03625
void	CInterpretHandler :: SetVarMap(VarMap *varMap) 
{
	m_varMap = varMap;
}

// OFFSET: 0x0074E0EA
// FUNCTION: fn_21591
CInterpretHandler :: CInterpretHandler() 
{
}

// OFFSET: 0x0074E28B
// FUNCTION: fn_21598
CInterpretHandler :: ~CInterpretHandler() 
{
}

///////////////////////////////////////////////////////////////////////
void	CInterpreter :: SetVar(const char *var, int value) 
{
	TokenData	data; 
	data.Set(value);
	m_varMap.Set(var, data);
}

// OFFSET: 0x0074E45B
// FUNCTION: fn_21605
bool	CInterpreter :: Proc() 
{
	TokenData	temp;

	if (m_bin == NULL) 
    {
		Error("CInterpreter::Proc \xbd\xba\xc5\xa9\xb8\xb3\xc6\xae \xbe\xf8\xc0\xbd");
		return	false;
	}
	if (m_pos == m_size) 
    {
        return	false;
    }

	if (m_pos<0 || m_pos>m_size) 
    {
		Error("CInterpreter::Proc %x \xb4\xc2 \xc1\xd6\xbc\xd2 \xb9\xfc\xc0\xa7[0~%x]\xb8\xa6 \xb9\xfe\xbe\xee\xb3\xad \xc0\xa7\xc4\xa1\xc0\xd4\xb4\xcf\xb4\xd9 %d", m_pos, m_size);
		return	false;
	}

	int		code;
	if (!ReadCode(code)) 
    {
		Error("CInterpreter::Proc \xc4\xda\xb5\xe5 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0 pos%d", m_pos);
		return	false;
	}

	switch (code) 
    {
		case	CODE_FUNC:  if (!CodeFunc(temp)) return false; break;
		case	CODE_GOTO:  if (!CodeGoto()) return false; break;
		case	CODE_MOV:	if (!CodeMov()) return false; break;
		case	CODE_CMP:	if (!CodeCmp()) return false; break;
		case	CODE_ADD:	if (!CodeAdd()) return false; break;
		case	CODE_SUB:	if (!CodeSub()) return false; break;
		case	CODE_MUL:	if (!CodeMul()) return false; break;
		case	CODE_DIV:	if (!CodeDiv()) return false; break;
		case	CODE_MOD:	if (!CodeMod()) return false; break;
		case	CODE_INC:	if (!CodeInc()) return false; break;
		case	CODE_DEC:	if (!CodeDec()) return false; break;
		case	CODE_PUSH:if (!CodePush()) return false; break;
		case	CODE_POP:	if (!CodePop()) return false; break;
		case	CODE_CASE:if (!CodeCase()) return false; break;
		case	CODE_END:	return false; break;
		default:
			Error("CInterpreter::Proc \xc0\xdf\xb8\xf8\xb5\xc8 \xc4\xda\xb5\xe5 pos%d code[%s]", m_pos, code);
			return	false;
	}
	return	true;
}

// OFFSET: 0x0074E65B
// FUNCTION: fn_21608
bool	CInterpreter :: Scan(CBinBuf *binBuf, int pos) 
{
	if (!Run(binBuf, pos)) return	false;
	m_scan = true;

	while (Proc());
	m_scan = false;
	return	true;
}

// OFFSET: 0x0074E5EF
// FUNCTION: fn_21607
bool	CInterpreter :: Run(CBinBuf *binBuf, int pos, bool gotoLock) 
{
	m_scan = false;
	m_gotoLock = gotoLock;

	if (binBuf == NULL) 
    {
		Error("CInterpreter::Run \xbd\xba\xc5\xa9\xb8\xb3\xc6\xae \xbe\xf8\xc0\xbd");
		return	false;
	}
	m_bin = binBuf->GetBase();
	m_size = binBuf->GetSize();
	m_pos = pos;
	
    if (m_pos<0 || m_pos>=m_size) 
    {
		Error("CInterpreter::Run %d\xb4\xc2 \xc1\xd6\xbc\xd2 \xb9\xfc\xc0\xa7[0~%d]\xb8\xa6 \xb9\xfe\xbe\xee\xb3\xad \xc0\xa7\xc4\xa1\xc0\xd4\xb4\xcf\xb4\xd9", pos, m_size);
		return	false;
	}

	m_varMap.Clear();

	return	true;
}

// OFFSET: 0x0074E5D7
// FUNCTION: fn_21606
void	CInterpreter :: RegisterHandler(CInterpretHandler *handler) 
{
	m_handler = handler;
	m_handler->SetVarMap(&m_varMap);
}

// OFFSET: 0x0074E3AC
// FUNCTION: fn_21603
void	CInterpreter :: Error(char *str, ...) 
{
	if (!m_handler) return;

	char		buf[STR_MAXLEN];
	va_list		args;

	va_start(args, str);
	vsprintf(buf, str, args);
	va_end(args);
	m_handler->OnError(buf);
}

// OFFSET: 0x0074E340
// FUNCTION: fn_21601
void	CInterpreter :: Clear() 
{
	m_scan = false;
	m_gotoLock = false;
	m_pos = 0;
	m_size = 0;

	m_handler = NULL;
	m_bin = NULL;

	m_varMap.Clear();
}

// OFFSET: 0x0074E0F3
// FUNCTION: fn_21592
CInterpreter :: CInterpreter() 
{
	Clear();
}

// OFFSET: 0x0074E292
// FUNCTION: fn_21599
CInterpreter :: ~CInterpreter() 
{
}
