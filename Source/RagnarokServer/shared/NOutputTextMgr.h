// NOutputTextMgr: the last 50 lines of text the server printed (time-stamped), numbered, for its window to show; a
// singleton. Decompiled (the lobby server's copy is an empty file); names and layout from the base build's PDB.
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <map>

class NOutputTextMgr
{
private:
	static NOutputTextMgr* m_cpSelf;
	bool m_bOK;
	unsigned int m_LineCnt;
	CRITICAL_SECTION m_CS;
	std::map<unsigned int, std::vector<char> > m_Note;

public:
	bool isOK() const { return m_bOK; }
	void Insert(std::string in_Text);
	void InsertFmt(const char* in_pFmt, ...);
	unsigned int GetMaxLineCnt();
	std::string GetText(const unsigned int in_LineNum);

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static NOutputTextMgr* GetObj() { return m_cpSelf; }

private:
	NOutputTextMgr();
	virtual ~NOutputTextMgr();
};
