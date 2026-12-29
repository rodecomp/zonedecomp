// CZoneSkillGroupUniqueIDGenerator: skill group IDs, a singleton (ZoneSkillGroupUniqueIDGenerator.cpp, base build
// PDB). Its Alloc draws from CZoneUniqueIDGenerator's counter.
#pragma once

class CZoneSkillGroupUniqueIDGenerator
{
	bool m_bOK;
	static CZoneSkillGroupUniqueIDGenerator* m_cpSelf;
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CZoneSkillGroupUniqueIDGenerator* GetObj() { return m_cpSelf; }
	unsigned int Alloc();
private:
	CZoneSkillGroupUniqueIDGenerator();
};
