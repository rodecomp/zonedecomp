// CSmeltingSystem: what a smith's weapon needs and how hard it is, from mkWeapon.lua. ASB7 only. The names of the class
// and the Lua functions are Gravity's (strings); the others are ours.
// Callers: CPC::OnAddItem (0x491430, the finished weapon; GetRankTableName), CPCSkill::IsMakableItemByItem (0x7099f5),
// IsMakableItemBySkill (0x709b65) and ManufactureItem (0x70aca2).
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <vector>

class CSmeltingSystem  // 0x34 bytes, no vtable
{
public:
	struct lcMaterial
	{
		int ITID;
		short Count;
	};

	static bool CreateInstance();  // 0x426c2b
	static void DestroyInstance();  // 0x426c80
	static CSmeltingSystem* GetObj() { return m_cpSelf; }

	const std::vector<lcMaterial>& GetMaterials(int in_ITID) const;  // 0x426db8: an empty list if the item isn't known
	int GetLevel(int in_ITID) const;  // 0x426d20: 0 if the item isn't known
	int GetSkill(int in_ITID) const;  // 0x426d51: the skill that makes the weapon's type, 0 if none does
	std::string GetRankTableName(int in_Value) const;  // 0x426ca5: the last table with a range that holds the value, or ""

	// OFFSET: 0x00426E6C
	// FUNCTION: fn_01238
	void InsertRankTable(std::string in_Name, const std::vector<int>& in_Ranges) { m_RankTables[in_Name] = in_Ranges; }  // 0x426e6c
	void Insert(int in_ITID, short in_Level, const std::vector<lcMaterial>& in_Materials);  // 0x426eba

private:
	// OFFSET: 0x00426A36
	// FUNCTION: fn_01226
	CSmeltingSystem() : m_bOK(false), m_FileName("mkWeapon.lua") { m_bOK = true; }  // 0x426a36
	// OFFSET: 0x00426BAB
	// FUNCTION: fn_01231
	~CSmeltingSystem() {}
	bool LoadLuaFile();  // 0x426f0c

private:
	static CSmeltingSystem* m_cpSelf;  // 0x97681c

	bool m_bOK;  // +0x0
	std::string m_FileName;  // +0x4
	std::map<int, std::vector<lcMaterial> > m_Materials;  // +0x1c
	std::map<std::string, std::vector<int> > m_RankTables;  // +0x24: from, to, from, to...
	std::map<int, short> m_Levels;  // +0x2c
};
