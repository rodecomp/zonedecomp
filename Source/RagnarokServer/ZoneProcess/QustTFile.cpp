// CQuestTFile (base build: QustTFile.obj): QuestMission.txt read whole, its comments cut, its quest blocks handed to
// CQuestTFSector.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "QuestTFile.h"
#include "QuestTFSector.h"
#include "QFile.h"
#include <malloc.h>
#include <new>

using namespace std;

// OFFSET: 0x00712276
// FUNCTION: fn_19769
CQuestTFile::CQuestTFile()
{
	m_buff = new char[0x400];
	m_size = 0;
	m_pos = 0;
	m_note = false;
}

// OFFSET: 0x0071236C
// FUNCTION: fn_19772
CQuestTFile::~CQuestTFile()
{
	Clear();
}

// OFFSET: 0x00712573
// FUNCTION: fn_19775
void CQuestTFile::Clear()
{
	if (m_buff != NULL)
	{
		delete[] m_buff;
		m_buff = NULL;
	}
	m_size = 0;
	m_pos = 0;
	m_note = false;
	while (!m_lsSector.empty())
	{
		CQuestTFSector* sector = m_lsSector.front();
		m_lsSector.pop_front();
		if (sector != NULL)
			delete sector;
	}
}

// OFFSET: 0x007126C3
// FUNCTION: fn_19778
bool CQuestTFile::Load(const char* fileName)
{
	CQFile file;
	pair<bool, int> ret = file.Open(fileName);
	if (!ret.first)
		return false;

	int size = ret.second;
	char* buf = (char*)_malloca(size + 1);
	if (size != file.Read(buf, size))
	{
		if (buf != NULL)
			_freea(buf);
		return false;
	}
	buf[size] = 0;
	m_var = buf;
	if (buf != NULL)
		_freea(buf);
	return true;
}

// OFFSET: 0x007125C8
// FUNCTION: fn_19776
bool CQuestTFile::CuttingNote()
{
	m_var.Trim_Left();
	m_var.Trim_Left();
	int start = m_var.FindToken("/*");
	while (true)
	{
		int end = m_var.FindToken("*/");
		if (start < 0)
			break;
		if (start > end)
			return false;
		m_var.Delete(start, end - start + 2);
		m_var.Trim_Left();
		start = m_var.FindToken("/*");
	}

	m_var.Trim_Left();
	int pos;
	while ((pos = m_var.FindToken("//")) != -1)
	{
		int end = m_var.FindToken(pos, "\n");
		if (end == -1)
			end = m_var.length();
		m_var.Delete(pos, end - pos + 1);
	}
	m_var.Trim_Right();
	return true;
}

// OFFSET: 0x007123FB
// FUNCTION: fn_19774
bool CQuestTFile::BlockCutting()
{
	if (!CuttingNote())
		return false;

	while (m_var.length() > 1 && m_var.FindToken("quest") != -1)
	{
		int open = m_var.FindToken("{");
		int close = m_var.FindToken("}");
		if (open == -1 && close == -1)
			return false;
		if (open > close)
		{
			MessageBoxA(NULL, "QuestMission.txt File have to get { or } Block", "ERROR", MB_OK);
			return false;
		}

		CQVar block(m_var.SubStr(open + 1, close - open - 1));
		m_var.Delete(close + 1);
		CQuestTFSector* sector = new(nothrow) CQuestTFSector;
		if (sector == NULL)
		{
			MessageBoxA(NULL, "Memory Alloc Fail!!(q_2)", "ERROR", MB_OK);
			return false;
		}
		sector->SetData(block.o_str(), block.length());
		m_lsSector.push_back(sector);
	}
	m_var.Delete(0, m_var.length());
	return true;
}

// OFFSET: 0x00712667
// FUNCTION: fn_19777
bool CQuestTFile::GeneratorSector()
{
	while (!m_lsSector.empty())
	{
		CQuestTFSector* sector = m_lsSector.front();
		m_lsSector.pop_front();
		if (sector == NULL)
			continue;
		if (!sector->Parse())
		{
			MessageBoxA(NULL, "Sector Parsing Error!!", "ERROR", MB_OK);
			return false;
		}
		delete sector;
	}
	return true;
}
