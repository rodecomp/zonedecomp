#pragma once
#include <string>
#include <windows.h>

// CQVar (base build: QVar.obj): the quest/script variable, a number, a string or a DWORD; layout from the base
// build's PDB (m_type 0 number, 1 string, 2 DWORD)
class CQVar
{
public:
	CQVar();
	CQVar(int num);
	CQVar(char* str);
	CQVar(std::string str);
	virtual ~CQVar();
	int o_num();
	char* o_str();
	int length();
	DWORD o_dword();
	operator char*() { return o_str(); }
	operator const char*() { return o_str(); }
	operator int() { return o_num(); }
	operator unsigned long() { return o_dword(); }
	const CQVar& operator=(int num);
	const CQVar& operator=(const char* str);
	const CQVar& operator=(std::string str);
	int FindToken(const char& token);
	int FindToken(const char* token);
	int FindToken(int pos, const char* token);
	int Delete(int count);
	int Delete(int pos, int count);
	std::string SubStr(int count);
	std::string SubStr(int pos, int count);
	int Replace(const char* from, const char* to);
	std::string SpanExcluding(char* delimiters);
	void Trim_Left();
	void Trim_Right();
private:
	std::string m_str;
	int m_num;
	DWORD m_dword;
	DWORD m_type;
};
