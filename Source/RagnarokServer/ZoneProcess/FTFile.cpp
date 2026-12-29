// CFTFile (base build: FTFile.obj).
#include <stdio.h>
#include <new>
#include <sys/types.h>
#include <sys/stat.h>
#include "FTFile.h"

// OFFSET: 0x006A1D22
// FUNCTION: fn_16999
CFTFile::CFTFile(std::string in_strFileName)
	: m_strFileName(in_strFileName)
{
	m_bOK = false;
	m_pBuffer = NULL;
	m_TotalBytes = 0;
	m_ReadPositionIdx = -1;
	m_Line = 1;
	m_Col = 1;
	if (Load())
		m_bOK = true;
}

// OFFSET: 0x006A1D91
// FUNCTION: fn_17000
CFTFile::~CFTFile()
{
	if (m_pBuffer != NULL)
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
}

// OFFSET: 0x006A1E5B
// FUNCTION: fn_17005
bool CFTFile::Load()
{
	if (m_pBuffer != NULL)
		return false;

	m_TotalBytes = GetLength();
	if (m_TotalBytes <= 0)
		return false;

	m_pBuffer = new (std::nothrow) char[m_TotalBytes];
	if (m_pBuffer != NULL)
	{
		FILE* fp = fopen(m_strFileName.c_str(), "rb");
		if (fp != NULL)
		{
			if (fread(m_pBuffer, m_TotalBytes, 1, fp) == 1)
			{
				fclose(fp);
				m_ReadPositionIdx = 0;
				return true;
			}
			fclose(fp);
		}
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
	m_TotalBytes = 0;
	return false;
}

// OFFSET: 0x006A1F3F
// FUNCTION: fn_17008
bool CFTFile::ViewByte(char& out_ch)
{
	if (m_ReadPositionIdx < 0)
		return false;
	if (m_TotalBytes <= m_ReadPositionIdx)
		return false;
	out_ch = m_pBuffer[m_ReadPositionIdx];
	return true;
}

// FOLDED: fn_17003
int CFTFile::GetCurLine()
{
	return m_Line;
}

// FOLDED: fn_17002
int CFTFile::GetCurCol()
{
	return m_Col;
}

// OFFSET: 0x006A1F63
// FUNCTION: fn_17009
bool CFTFile::isEOF()
{
	if (m_TotalBytes <= m_ReadPositionIdx)
		return true;
	return false;
}

// OFFSET: 0x006A1EE1
// FUNCTION: fn_17006
bool CFTFile::ReadByte(char& out_ch)
{
	if (m_ReadPositionIdx < 0)
		return false;
	if (m_TotalBytes <= m_ReadPositionIdx)
		return false;
	out_ch = m_pBuffer[m_ReadPositionIdx++];
	switch (out_ch)
	{
	case '\t':
		m_Col += 4;
		break;
	case '\n':
		m_Line++;
		break;
	case '\r':
		m_Col = 1;
		break;
	default:
		m_Col++;
		break;
	}
	return true;
}

// OFFSET: 0x006A1F33
// FUNCTION: fn_17007
void CFTFile::UndoByte()
{
	if (m_ReadPositionIdx > 0)
		m_ReadPositionIdx--;
}

// OFFSET: 0x006A1F6D
// FUNCTION: fn_17010
bool CFTFile::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006A1E1B
// FUNCTION: fn_17004
long CFTFile::GetLength() const
{
	struct _stat buf;
	if (_stat(m_strFileName.c_str(), &buf) != 0)
		return -1;
	return buf.st_size;
}
