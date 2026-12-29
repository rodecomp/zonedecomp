// CPCHuntIndex: a character's hunting missions by monster (CNode: the missions on one monster, mission ident to
// quest ID); CPCQuestEvent's member. Members as the base build's PDB declares them.
#pragma once
#include <map>
#include "QuestHuntIdent.h"

class CNode
{
public:
	CNode();
	virtual ~CNode();

public:
	void Init(unsigned long mobGID);
	void Clear();
	void DeleteNode(unsigned int questID, QUEST_HUNT_IDENT ident);
	bool Set(unsigned long questID, QUEST_HUNT_IDENT ident);
	int GetALLList(std::map<QUEST_HUNT_IDENT, unsigned int>& out);
	int GetCount() { return m_map.size(); }

private:
	std::map<QUEST_HUNT_IDENT, unsigned int> m_map;
	unsigned long m_mobGID;
};

class CPCHuntIndex
{
public:
	CPCHuntIndex();
	virtual ~CPCHuntIndex();

public:
	void Clear();
	void EraseHuntIdent(unsigned long mobGID, unsigned int questID, QUEST_HUNT_IDENT ident);
	bool AddHuntList(unsigned int questID, unsigned long mobGID, QUEST_HUNT_IDENT ident);
	int GetHuntAllInfo(unsigned long mobGID, std::map<QUEST_HUNT_IDENT, unsigned int>& out);

private:
	std::map<unsigned long, CNode*> m_map;
};

// CPCHuntIndexEX (0x6bed70-0x6bf2c2; RTTI's name): the hunts that go by an option, asked at every dead monster
class CPCHuntIndexEX
{
public:
	// OFFSET: 0x006BED70
	// FUNCTION: fn_17551
	CPCHuntIndexEX() {}  // 0x6bed70
	// OFFSET: 0x006BEE40
	// FUNCTION: fn_17554
	virtual ~CPCHuntIndexEX() {}

	void Clear();  // 0x6bf07e
	void Erase(__int64 ident);  // 0x6bf086, names from here on ours
	void EraseQuest(unsigned int questID);  // 0x6bf099
	bool Insert(__int64 ident, unsigned int questID);  // 0x6beff4
	int GetAll(std::map<__int64, unsigned int>& out) const;  // 0x6bf1ea
	int GetCount() const;  // 0x6bf2bf

private:
	std::map<__int64, unsigned int> m_map;  // the hunt to its quest
};
