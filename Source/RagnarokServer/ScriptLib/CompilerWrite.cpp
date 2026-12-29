// The zone's copy of the lobby's CompilerWrite.cpp: WriteOp's message is Korean (CP949, "is not a usable
// operator") and it also calls OutputDebugString.
#include	"compiler.h"
#include	<windows.h>

// OFFSET: 0x007532C7
// FUNCTION: fn_21777
void	CCompiler :: WriteFunc(int func) 
{
	m_asm.Putf("[%d %xh] ", func, func);
	m_bin.WriteWord(func);
}

// OFFSET: 0x0075356A
// FUNCTION: fn_21781
void	CCompiler :: WriteType(char type) 
{
	switch (type) {
		case	's':	m_asm.Put("str:"); break;
		case	'n':	m_asm.Put("num:"); break;
		case	'f':	m_asm.Put("float:"); break;
		case	';':	m_asm.Put("end"); break;
	}
	m_bin.WriteByte(type);
}

// OFFSET: 0x007531D3
// FUNCTION: fn_21776
void	CCompiler :: WriteCode(int code) 
{
	m_asm.Line(m_bin.GetPos());

	switch (code) {
		case	CODE_END:	m_asm.Put("end "); break;
		case	CODE_MOV:	m_asm.Put("mov "); break;
		case	CODE_ADD:	m_asm.Put("add "); break;
		case	CODE_SUB:	m_asm.Put("sub "); break;
		case	CODE_MUL:	m_asm.Put("mul "); break;
		case	CODE_DIV:	m_asm.Put("div "); break;
		case	CODE_INC:	m_asm.Put("inc "); break;
		case	CODE_DEC:	m_asm.Put("dec "); break;
		case	CODE_FUNC:	m_asm.Put("func "); break;
		case	CODE_CMP:	m_asm.Put("cmp "); break;
		case	CODE_GOTO:	m_asm.Put("goto "); break;
		case	CODE_PUSH:	m_asm.Put("push "); break;
		case	CODE_POP:	m_asm.Put("pop "); break;
		case	CODE_CASE:	m_asm.Put("case "); break;
		default:			m_asm.Put("Error"); break;
	}
	m_bin.WriteByte('c');
	m_bin.WriteByte(code);
}

// OFFSET: 0x007535C2
// FUNCTION: fn_21782
void	CCompiler :: WriteVar(char *var) 
{
	m_asm.Putf("v[%s] ", var);
	m_bin.WriteByte('v');
	m_bin.WriteStr(var);
}

// OFFSET: 0x007532FA
// FUNCTION: fn_21778
void	CCompiler :: WriteNum(SCRIPTNUM n) 
{
	m_asm.Putf("[%I64d %xh]", n);
	m_bin.WriteByte('n');
	m_bin.WriteNum(n);
}

// OFFSET: 0x0075352D
// FUNCTION: fn_21780
void	CCompiler :: WriteStr(char *str) 
{
	m_asm.Putf("\"%s\" ", str);
	m_bin.WriteByte('s');
	m_bin.WriteStr(str);
}

// OFFSET: 0x007531A4
// FUNCTION: fn_21775
void	CCompiler :: WriteCall(char *func) 
{
	m_asm.Putf("call %s", func);
	m_bin.WriteByte('f');
}

// OFFSET: 0x0075333D
// FUNCTION: fn_21779
bool	CCompiler :: WriteOp(char *op) 
{
	int		code = 0;
	if (!strcmp(op, ";"))								code = OP_END;
	else if (!strcmp(op, "=="))							code = OP_EQUAL;
	else if (!strcmp(op, "!="))							code = OP_NOTEQUAL;
	else if (!strcmp(op, "<>"))							code = OP_NOTEQUAL;
	else if (!strcmp(op, ">=") || !strcmp(op, "=>"))	code = OP_LARGE_OR_EQUAL;
	else if (!strcmp(op, "=<") || !strcmp(op, "<="))	code = OP_SMALL_OR_EQUAL;
	else if (!strcmp(op, ">"))							code = OP_LARGE;
	else if (!strcmp(op, "<"))							code = OP_SMALL;
	else if (!strcmp(op, "&&") || !strcmp(op, "&"))		code = OP_AND;
	else if (!strcmp(op, "||") || !strcmp(op, "|"))		code = OP_OR;
	else if (!strcmp(op, "+"))							code = OP_ADD;
	else if (!strcmp(op, "-"))							code = OP_SUB;
	else if (!strcmp(op, "*"))							code = OP_MUL;
	else if (!strcmp(op, "/"))							code = OP_DIV;
	else if (!strcmp(op, "%"))							code = OP_MOD;
	else {
		Error("WriteOp: [%s] \xb4\xc2 \xbb\xe7\xbf\xeb\xc7\xd2 \xbc\xf6 \xbe\xf8\xb4\xc2 \xbf\xac\xbb\xea\xc0\xda\xc0\xd4\xb4\xcf\xb4\xd9", op);
		OutputDebugString(op);
		return	false;
	}
	m_asm.Put(op);
	m_bin.WriteByte(code);
	return	true;
}
