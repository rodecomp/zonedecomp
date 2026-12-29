#include	"interpreter.h"
#include "../shared/AegisChanges.h"
#include	<memory.h>

// OFFSET: 0x0074F420
// FUNCTION: fn_21642
bool	CInterpreter :: PeekByte(BYTE &data) 
{
	int		size = sizeof(data);
	if (m_pos+size > m_size) {
		Error("PeekByte \xb9\xfc\xc0\xa7\xc3\xca\xb0\xfa %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	char *		pc = m_bin + m_pos;
	data = *((BYTE *)pc);
	return	true;
}

// OFFSET: 0x0074F300
// FUNCTION: fn_21637
bool	CInterpreter :: GetByte(BYTE &data) 
{
	int		size = sizeof(data);
	if (m_pos+size > m_size) {
		Error("GetByte \xb9\xfc\xc0\xa7\xc3\xca\xb0\xfa %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	char *		pc = m_bin+m_pos; 
	m_pos += size;
	data = *((BYTE *)pc);
	return	true;
}

// OFFSET: 0x0074F3E4
// FUNCTION: fn_21641
bool	CInterpreter :: GetWord(WORD &data) 
{
	int		size = sizeof(data);
	if (m_pos+size > m_size) {
		Error("GetWord \xb9\xfc\xc0\xa7\xc3\xca\xb0\xfa %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	char *		pc = m_bin + m_pos; 
	m_pos += size;
	data = *((WORD *)pc);
	return	true;
}

bool	CInterpreter :: GetDword(DWORD &data) 
{
	int		size = sizeof(data);
	if (m_pos+size > m_size) {
		Error("GetDword error %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	char *		pc = m_bin + m_pos; 
	m_pos += size;
	data = *((DWORD *)pc);
	return	true;
}

// OFFSET: 0x0074F33E
// FUNCTION: fn_21639
bool	CInterpreter :: GetNum(SCRIPTNUM &data) 
{
	int		size = sizeof(data);
	if (m_pos+size > m_size) {
		Error("GetNum \xb9\xfc\xc0\xa7\xc3\xca\xb0\xfa %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	char *		pc = m_bin + m_pos; 
	m_pos += size;
	data = *((SCRIPTNUM *)pc);
	return	true;
}

// OFFSET: 0x0074F381
// FUNCTION: fn_21640
bool	CInterpreter :: GetStr(char *str, int strSize) 
{
	WORD	size;
	if (!GetWord(size)) {
		Error("GetNum \xb9\xfc\xc0\xa7\xc3\xca\xb0\xfa %d + %d/%d", m_pos, size, m_size);
		return	false;
	}
	if (m_pos+size > m_size) return	false;
	memcpy_s(str, strSize, m_bin+m_pos, size); 
	m_pos += size;
	return	true;
}

// OFFSET: 0x0074F33A
// FUNCTION: fn_21638
int		CInterpreter :: GetCurPos() 
{
	return	m_pos;
}

