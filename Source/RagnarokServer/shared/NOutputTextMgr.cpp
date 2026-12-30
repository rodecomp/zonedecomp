// NOutputTextMgr: decompiled.
#include "NOutputTextMgr.h"
#include "NSystemAsb6.h"
#include <stdio.h>
#include <stdarg.h>
#include <new>

NOutputTextMgr* NOutputTextMgr::m_cpSelf;

// OFFSET: 0x00754994
// FUNCTION: fn_21814
NOutputTextMgr::NOutputTextMgr()
: m_LineCnt(0)
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x00754AAD
// FUNCTION: fn_21818
NOutputTextMgr::~NOutputTextMgr()
{
	std::map<unsigned int, std::vector<char> >& note = m_Note;
	for (std::map<unsigned int, std::vector<char> >::iterator iter = note.begin(); iter != note.end(); ++iter)
	{
		std::vector<char>& text = iter->second;
		text.clear();
	}
	note.clear();
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00754BAD
// FUNCTION: fn_21821
bool NOutputTextMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) NOutputTextMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00754C17
// FUNCTION: fn_21822
void NOutputTextMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00754CE4
// FUNCTION: fn_21825
void NOutputTextMgr::Insert(std::string in_Text)
{
	if (this == NULL)
		return;

	NSYSTEM::NSyncObject sync(m_CS);

	SYSTEMTIME st;
	GetLocalTime(&st);
	char buffer[2048] = "00:00:00:0000";
	sprintf_s(buffer, sizeof(buffer), "[%02d:%02d:%02d:%04d] %s", st.wHour, st.wMinute, st.wSecond,
		st.wMilliseconds, in_Text.c_str());

	++m_LineCnt;
	m_Note.insert(std::make_pair(m_LineCnt, std::vector<char>(buffer, buffer + strlen(buffer))));
	if (m_Note.size() > 50)
		m_Note.erase(m_Note.begin());
}

// OFFSET: 0x00754E59
// FUNCTION: fn_21826
void NOutputTextMgr::InsertFmt(const char* in_pFmt, ...)
{
	if (this == NULL)
		return;

	char buffer[2048 + 1] = {0};
	va_list va;
	va_start(va, in_pFmt);
	_vsnprintf(buffer, 2048, in_pFmt, va);
	va_end(va);

	this->Insert(buffer);
}

// OFFSET: 0x00754C2F
// FUNCTION: fn_21823
unsigned int NOutputTextMgr::GetMaxLineCnt()
{
	NSYSTEM::NSyncObject sync(m_CS);
	return m_LineCnt;
}

// OFFSET: 0x00754C64
// FUNCTION: fn_21824
std::string NOutputTextMgr::GetText(const unsigned int in_LineNum)
{
	NSYSTEM::NSyncObject sync(m_CS);

	std::map<unsigned int, std::vector<char> >::iterator iter = m_Note.find(in_LineNum);
	if (iter == m_Note.end())
		return std::string("");

	const std::vector<char>& text = iter->second;
	return std::string(text.begin(), text.end());
}
