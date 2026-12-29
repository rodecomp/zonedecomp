// CSpecialItem: the special items' events by ID (an event's start position and its variables). Members as the base
// build's PDB declares them.
#pragma once
#include <list>
#include <map>

struct SpecialItemEvent
{
	int beginPos;
	std::list<unsigned long> varList;
};

class CSpecialItem
{
public:
	CSpecialItem();
	virtual ~CSpecialItem();

public:
	SpecialItemEvent* CreateEvent(int id, int beginPos);
	bool DestroyEvent(int id);
	bool GetEvent(int id, SpecialItemEvent*& event);

private:
	std::map<int, SpecialItemEvent*> m_eventMap;
};
