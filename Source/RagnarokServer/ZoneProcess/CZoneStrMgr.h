// CZoneStrMgr: the texts that the script command SetZoneStr keeps for the whole zone (ASB7 0x43d5a4-0x43d8a5). ASB7 only.
// The class name is Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>

class CZoneStrMgr  // 0x10 bytes
{
public:
	static bool CreateInstance();  // 0x43d762
	static void DestroyInstance();  // 0x43d7c9
	static CZoneStrMgr* GetObj() { return m_cpSelf; }

	std::string Get(std::string in_Key) const;  // 0x43d7e1, "": no such text
	void Set(std::string in_Key, std::string in_Value);  // 0x43d853

private:
	CZoneStrMgr();  // 0x43d5a4
	virtual ~CZoneStrMgr();  // 0x43d6f4

private:
	static CZoneStrMgr* m_cpSelf;  // 0x976878

	bool m_bOK;  // +0x4
	std::map<std::string, std::string> m_Strings;  // +0x8
};
