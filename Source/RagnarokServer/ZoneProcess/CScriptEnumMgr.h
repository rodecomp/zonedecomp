// CScriptEnumMgr: the names and numbers of enum.sc, kept after the script compiler is gone; the achievements' Lua
// functions ask it (0x417b5c, 0x41bf12, 0x41c332). ASB7 only. The class name is Gravity's (RTTI), the members' are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>

class CScriptEnumMgr  // 0x10 bytes
{
public:
	static bool CreateInstance();  // 0x43ba11
	static void DestroyInstance();  // 0x43ba7b
	static CScriptEnumMgr* GetObj() { return m_cpSelf; }

	void Set(const std::map<std::string, int>& in_List) { m_List = in_List; }  // in CScriptCompiler::Init
	int Get(const char* in_Name) const;  // 0x43ba93: -1 if there is no such name

private:
	CScriptEnumMgr() { m_bOK = true; }  // 0x43b8db
	virtual ~CScriptEnumMgr() {}

private:
	static CScriptEnumMgr* m_cpSelf;  // 0x976868

	bool m_bOK;  // +0x4
	std::map<std::string, int> m_List;  // +0x8
};
