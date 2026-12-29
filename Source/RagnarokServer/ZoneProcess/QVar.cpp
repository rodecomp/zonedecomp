// CQVar (base build: QVar.obj)
#include <string.h>
#include "QVar.h"

using namespace std;

// OFFSET: 0x006BB522
// FUNCTION: fn_17434
CQVar::CQVar()
{
	m_str = "";
	m_num = 0;
	m_type = 0;
	m_dword = 0;
}

// OFFSET: 0x006BB47B
// FUNCTION: fn_17432
CQVar::CQVar(int num)
{
	m_num = num;
	m_dword = 0;
}

CQVar::CQVar(char* str)
{
	m_str = str;
	m_type = 1;
}

// OFFSET: 0x006BB4B9
// FUNCTION: fn_17433
CQVar::CQVar(string str)
{
	m_str = str.c_str();
	m_type = 1;
}

// OFFSET: 0x006BB578
// FUNCTION: fn_17435
CQVar::~CQVar()
{
	m_str = "";
	m_num = 0;
	m_type = 0;
	m_dword = 0;
}

// OFFSET: 0x0042555B
// FUNCTION: fn_01172
int CQVar::o_num()
{
	return m_num;
}

// OFFSET: 0x006BBA5B
// FUNCTION: fn_17453
char* CQVar::o_str()
{
	return (char*)m_str.c_str();
}

// OFFSET: 0x006BBA4F
// FUNCTION: fn_17452
DWORD CQVar::o_dword()
{
	if (m_dword != 0)
		return m_dword;
	return o_num();
}

// OFFSET: 0x006BBA32
// FUNCTION: fn_17451
int CQVar::length()
{
	switch (m_type)
	{
	case 0:
		return 4;
	case 1:
		return (int)m_str.length();
	case 2:
		return 4;
	}
	return 0;
}

// OFFSET: 0x006BB5EA
// FUNCTION: fn_17436
const CQVar& CQVar::operator=(int num)
{
	m_dword = 0;
	m_type = 0;
	m_num = num;
	return *this;
}

// OFFSET: 0x006BB601
// FUNCTION: fn_17437
const CQVar& CQVar::operator=(const char* str)
{
	if (str != NULL)
		m_str = str;
	m_type = 1;
	return *this;
}

const CQVar& CQVar::operator=(string str)
{
	if (str.c_str() != "" && str.length() > 0)
		m_str.assign(str, 0, -1);
	m_type = 1;
	return *this;
}

// OFFSET: 0x006BB69F
// FUNCTION: fn_17441
int CQVar::FindToken(const char& token)
{
	if (m_type == 1)
		return (int)m_str.find(token);
	return -1;
}

// OFFSET: 0x006BB6E2
// FUNCTION: fn_17443
int CQVar::FindToken(const char* token)
{
	if (m_type == 1)
		return (int)m_str.find(token);
	return -1;
}

// OFFSET: 0x006BB6C2
// FUNCTION: fn_17442
int CQVar::FindToken(int pos, const char* token)
{
	if (m_type == 1)
		return (int)m_str.find(token, pos);
	return -1;
}

// OFFSET: 0x006BB652
// FUNCTION: fn_17439
int CQVar::Delete(int count)
{
	if (m_type == 1)
	{
		m_str.erase(0, count);
		return (int)m_str.length();
	}
	return -1;
}

// OFFSET: 0x006BB678
// FUNCTION: fn_17440
int CQVar::Delete(int pos, int count)
{
	if (m_type == 1)
	{
		m_str.erase(pos, count);
		return (int)m_str.length();
	}
	return -1;
}

// OFFSET: 0x006BB805
// FUNCTION: fn_17447
string CQVar::SubStr(int pos, int count)
{
	if (m_type == 1)
		return m_str.substr(pos, count);
	return string("");
}

// OFFSET: 0x006BB7BD
// FUNCTION: fn_17446
string CQVar::SubStr(int count)
{
	if (m_type == 1)
		return m_str.substr(0, count);
	return string("");
}

// OFFSET: 0x006BB701
// FUNCTION: fn_17444
int CQVar::Replace(const char* from, const char* to)
{
	if (m_type == 1)
	{
		size_t fromLength = strlen(from);
		int pos = FindToken(from);
		while (pos != -1)
		{
			m_str.insert(pos + fromLength, to, strlen(to));
			m_str.erase(pos, fromLength);
			pos = FindToken(from);
		}
	}
	return -1;
}

// OFFSET: 0x006BB76F
// FUNCTION: fn_17445
string CQVar::SpanExcluding(char* delimiters)
{
	int pos = FindToken(delimiters);
	if (pos < 1)
		return string("");
	return SubStr(0, pos);
}

// OFFSET: 0x006BB84F
// FUNCTION: fn_17448
void CQVar::Trim_Left()
{
	while (true)
	{
		string c = SubStr(0, 1);
		if (c.length() < 1)
			break;
		if (strcmp(c.c_str(), " ") == 0 || strcmp(c.c_str(), "\n") == 0 || strcmp(c.c_str(), "\t") == 0
			|| strcmp(c.c_str(), "\r") == 0)
			Delete(0, 1);
		else
			break;
	}
}

// OFFSET: 0x006BB922
// FUNCTION: fn_17449
void CQVar::Trim_Right()
{
	while (length() >= 1)
	{
		string c = SubStr(length() - 1, 1);
		if (c.length() < 1)
			break;
		if (strcmp(c.c_str(), " ") == 0 || strcmp(c.c_str(), "\n") == 0 || strcmp(c.c_str(), "\t") == 0
			|| strcmp(c.c_str(), "\r") == 0)
			Delete(length() - 1, 1);
		else
			break;
	}
}
