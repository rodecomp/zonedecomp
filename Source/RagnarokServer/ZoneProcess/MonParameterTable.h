// CMonsterParameterTable: the monster and NPC sprite names (m_spriteName) and monster names (m_mobName) to their
// job numbers, from g_mobTable/g_mobTable2 and NPCIdentitySvr.lua (MonParameterTable.cpp, base build PDB). Members
// as the PDB declares them.
#pragma once
#include <map>
#include <string>
#include <utility>

struct MOB_TABLE
{
	char* name;
	int num;
};

struct MOB_TABLE2
{
	char* name1;
	char* name2;
	int num;
};

extern MOB_TABLE g_mobTable[];
extern MOB_TABLE2 g_mobTable2[];

class CMonsterParameterTable
{
public:
	CMonsterParameterTable();
	virtual ~CMonsterParameterTable();

public:
	void SetTable();
	std::pair<bool, std::string> SetTable(const int in_Job, const std::string in_SpriteName,
		const std::string in_MobName);
	void Clear();
	void SaveToFileMobName(const char* fileName);
	void SaveToFileNpcSpr(const char* fileName);

protected:
	std::map<std::string, unsigned long> m_spriteName;
	std::map<std::string, unsigned long> m_mobName;
};
