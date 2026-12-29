// CPCQuestRelationShip: a character's quest relations (a hunting mission's ident to its quest, and back, many to one);
// CPCQuestEvent's member. Members as the base build's PDB declares them.
#pragma once
#include <list>
#include <map>
#include <vector>
#include "QuestHuntIdent.h"

class CPCQuestRelationShip
{
public:
	CPCQuestRelationShip();
	virtual ~CPCQuestRelationShip();

public:
	bool InsertRelation(QUEST_HUNT_IDENT primaryKey, int foreginKey);
	unsigned int GetFoegineKey(QUEST_HUNT_IDENT primaryKey);
	int SelectPrimaryKeyForgineKey(int foreginKey, std::list<QUEST_HUNT_IDENT_U>& out);
	std::vector<QUEST_HUNT_IDENT_U> SelectPrimaryKeyForgineKey(int foreginKey) const;
	void Clear();
	void DeleteFromForeginKey(unsigned int foreginKey);

private:
	std::map<QUEST_HUNT_IDENT_U, unsigned int> m_relationship;
	std::multimap<unsigned int, QUEST_HUNT_IDENT_U> m_foreginKey;
};
