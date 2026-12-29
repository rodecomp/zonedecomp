// CMonParameterFlagger (ASB7, 0x44afba-0x44b36c, no RTTI; the class name is from its startup text): every monster's
// size, race and property as bits, so a quest can ask for "SIZE_LARGE|GENUS_DEMON" (hunt_ex of QuestMission.txt).
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>

class CMonParameterFlagger
{
public:
	static bool CreateInstance();  // 0x44b053
	static void DestroyInstance();  // 0x44b0c7
	static CMonParameterFlagger* GetObj() { return m_cpSelf; }

	bool InitFlagTable();  // 0x44b0ec
	unsigned int GetFlag(const char* in_pName) const;  // 0x44b172, 0 for an unknown name; name ours
	unsigned int GetMonsterFlag(int in_Job) const;  // 0x44b1c3; name ours
	bool SetMonsterFlag(unsigned long in_Job, int in_Property, int in_Scale, int in_Race);  // 0x44b1f8; name ours

private:
	CMonParameterFlagger();  // 0x44afba

	bool m_isOK;
	std::map<std::string, unsigned int> m_flagTable;  // +0x4
	std::map<unsigned long, unsigned int> m_monster;  // +0xc
	static CMonParameterFlagger* m_cpSelf;  // 0x9768c0
};
