// CArlimiMap2: the quest notice (arlimi) NPCs by map: for each map the NPCs that give a quest, for each NPC its
// position and quests (CArlimiMap2.cpp, base build PDB). Members as the PDB declares them.
#pragma once
#include <map>
#include <vector>
#include "../NetLib/MemoryMgr.h"

class CArlimiMap2
{
public:
	struct T_ARLIMI_DATA
	{
		unsigned long t_npcID;
		int t_xPos;
		int t_yPos;
		std::vector<unsigned long> t_questList;
	};

	struct T_MAP_IN_ARLIMI
	{
		unsigned long t_mapID;
		std::vector<unsigned long> t_npcList;
	};

	CArlimiMap2();
	virtual ~CArlimiMap2();

	bool AddArlimiMapFromNpc(int questID, unsigned long npcID, int mapID, int xPos, int yPos);  // (the base build's order: its stack slots)
	const std::vector<unsigned long>& GetArlimiIndexList(unsigned long mapID);
	T_ARLIMI_DATA* GetArlimiData(unsigned int index);

private:
	std::map<unsigned long, T_ARLIMI_DATA*> m_arlimiMap;
	std::map<unsigned long, T_MAP_IN_ARLIMI*> m_mapInArlimi;
	unsigned int m_index;
};
