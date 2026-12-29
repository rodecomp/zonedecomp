// CRefiningPercentage: the refining's success percents (ASB7, Refining\CRefiningPercentage.cpp), from
// RefiningPercentage.lua, or the free server's or the event's file. ASB7 only; earlier builds have the tables in the code
// (ZoneProcessStuff.cpp). The names of the class and the Lua functions are Gravity's (strings, RTTI); the others are ours.
#pragma once
#include "../AegisBuilds.h"

#include <map>
#include <string>
#include <vector>
#include "../../shared/FuncResult.h"

class CRefiningPercentage  // 0x30 bytes
{
public:
	static bool CreateInstance();  // 0x712eb1
	static void DestroyInstance();
	static CRefiningPercentage* GetObj() { return m_cpSelf; }

	int GetPercent(int in_ItemLevel, int in_RefineLevel, bool in_Advanced) const;
	FUNC_RESULT Set(int in_ItemLevel, std::vector<int> in_Table);  // 0x7132bd
	FUNC_RESULT SetAdvanced(int in_ItemLevel, std::vector<int> in_Table);  // 0x7133fb

private:
	typedef std::map<int, std::vector<int> > PercentTable;  // by the item's level, 0 for armour

	explicit CRefiningPercentage(const char* in_File);  // 0x712d05
	// OFFSET: 0x00712D55
	// FUNCTION: fn_19802
	virtual ~CRefiningPercentage() {}
	bool LoadLuaFile();  // 0x712fe1
	void WriteLog() const;  // 0x713189
	static void DeleteInstance();
	int GetPercentage(int in_ItemLevel, int in_RefineLevel, bool in_Advanced) const;

private:
	static CRefiningPercentage* m_cpSelf;  // 0x97f8dc

	bool m_bOK;  // +0x4
	std::string m_File;  // +0x8
	PercentTable m_Normal;  // +0x20
	PercentTable m_Advanced;  // +0x28: enriched and cash ores
};
