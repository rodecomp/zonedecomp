// LTCG passes `this` on the stack to the constructor and InsertRelation (the keys in ecx and eax), in esi to
// GetFoegineKey (the key in eax) and Clear, in ecx to SelectPrimaryKeyForgineKey (the key in eax, the list in ebx)
// and DeleteFromForeginKey.
#include "PCQuestRelationship.h"

// OFFSET: 0x006BF3A6
// FUNCTION: fn_17577
CPCQuestRelationShip::CPCQuestRelationShip()
{
	this->Clear();
}

// OFFSET: 0x006BF3E8
// FUNCTION: fn_17578
CPCQuestRelationShip::~CPCQuestRelationShip()
{
	this->Clear();
}

// OFFSET: 0x006BF535
// FUNCTION: fn_17583
bool CPCQuestRelationShip::InsertRelation(QUEST_HUNT_IDENT primaryKey, int foreginKey)
{
	m_relationship.insert(std::map<QUEST_HUNT_IDENT_U, unsigned int>::value_type(primaryKey, foreginKey));
	m_foreginKey.insert(std::multimap<unsigned int, QUEST_HUNT_IDENT_U>::value_type(foreginKey, primaryKey));
	return true;
}

// OFFSET: 0x006BF50B
// FUNCTION: fn_17582
unsigned int CPCQuestRelationShip::GetFoegineKey(QUEST_HUNT_IDENT primaryKey)
{
	std::map<QUEST_HUNT_IDENT_U, unsigned int>::const_iterator iter = m_relationship.find(primaryKey);
	if (iter != m_relationship.end())
		return iter->second;
	return -1;
}

// OFFSET: 0x006BF5AA
// FUNCTION: fn_17584
int CPCQuestRelationShip::SelectPrimaryKeyForgineKey(int foreginKey, std::list<QUEST_HUNT_IDENT_U>& out)
{
	typedef std::multimap<unsigned int, QUEST_HUNT_IDENT_U>::const_iterator Iterator;
	std::pair<Iterator, Iterator> range = m_foreginKey.equal_range(foreginKey);
	for (Iterator iter = range.first; iter != range.second; ++iter)
		out.push_back(iter->second);
	return out.size();
}

// OFFSET: 0x006BF5F6
// FUNCTION: fn_17585
std::vector<QUEST_HUNT_IDENT_U> CPCQuestRelationShip::SelectPrimaryKeyForgineKey(int foreginKey) const
{
	std::vector<QUEST_HUNT_IDENT_U> out;
	typedef std::multimap<unsigned int, QUEST_HUNT_IDENT_U>::const_iterator Iterator;
	std::pair<Iterator, Iterator> range = m_foreginKey.equal_range(foreginKey);
	for (Iterator iter = range.first; iter != range.second; ++iter)
		out.push_back(iter->second);
	return out;
}

// OFFSET: 0x006BF47A
// FUNCTION: fn_17580
void CPCQuestRelationShip::Clear()
{
	m_relationship.clear();
	m_foreginKey.clear();
}

// OFFSET: 0x006BF48E
// FUNCTION: fn_17581
void CPCQuestRelationShip::DeleteFromForeginKey(unsigned int foreginKey)
{
	std::list<QUEST_HUNT_IDENT_U> primaryKeys;
	this->SelectPrimaryKeyForgineKey(foreginKey, primaryKeys);
	while (primaryKeys.size() != 0)
	{
		QUEST_HUNT_IDENT_U primaryKey = primaryKeys.front();
		primaryKeys.pop_front();
		m_relationship.erase(primaryKey);
	}
	m_foreginKey.erase(foreginKey);
}

