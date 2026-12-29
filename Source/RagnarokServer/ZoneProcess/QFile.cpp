// LTCG passes `this` in eax to the constructor and Read, in esi to Close, and Open's result's address in ebx.
#include "QFile.h"

// OFFSET: 0x006BB348
// FUNCTION: fn_17426
CQFile::CQFile()
	: m_fp(NULL)
{
}

// OFFSET: 0x006BB355
// FUNCTION: fn_17427
CQFile::~CQFile()
{
	this->Close();
}

// OFFSET: 0x006BB3B1
// FUNCTION: fn_17429
void CQFile::Close()
{
	if (m_fp != NULL)
	{
		fclose(m_fp);
		m_fp = NULL;
	}
}

// OFFSET: 0x006BB3C9
// FUNCTION: fn_17430
std::pair<bool, int> CQFile::Open(std::string fileName)
{
	if (fileName.size() == 0)
		return std::pair<bool, int>(false, 0);

	this->Close();
	m_fp = fopen(fileName.c_str(), "rb");
	if (m_fp == NULL)
		return std::pair<bool, int>(false, 0);

	fseek(m_fp, 0, SEEK_END);
	int size = ftell(m_fp);
	fseek(m_fp, 0, SEEK_SET);
	return std::pair<bool, int>(true, size);
}

// OFFSET: 0x006BB457
// FUNCTION: fn_17431
int CQFile::Read(char* buf, int size)
{
	if (m_fp == NULL)
		return 0;
	return fread(buf, 1, size, m_fp);
}
