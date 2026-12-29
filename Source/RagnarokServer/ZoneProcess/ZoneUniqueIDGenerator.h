// CZoneUniqueIDGenerator: the zone's running ID counter, a singleton (ZoneUniqueIDGenerator.cpp, base build PDB).
// Alloc and GetObj are inline: the base build has no out-of-line copy (ZoneSkillGroupUniqueIDGenerator's Alloc
// inlines both).
#pragma once

class CZoneUniqueIDGenerator
{
	bool m_bOK;
	unsigned int m_ID;
	static CZoneUniqueIDGenerator* m_cpSelf;
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CZoneUniqueIDGenerator* GetObj() { return m_cpSelf; }
	unsigned int Alloc() { return ++m_ID; }
private:
	CZoneUniqueIDGenerator();
};
