// LTCG passes `this` on the stack to the constructor, GetEvent and DestroyEvent, and in ecx to CreateEvent (windows.h
// makes it CreateEventA, as in the base build).
#include "AegisChanges.h"
#include <windows.h>
#include "specialitem.h"
#include "StlWipe.h"

// OFFSET: 0x00724A2C
// FUNCTION: fn_20288
CSpecialItem::CSpecialItem()
{
}

// OFFSET: 0x00724A57
// FUNCTION: fn_20289
CSpecialItem::~CSpecialItem()
{
	stlwipe_second(m_eventMap);
}

// OFFSET: 0x00724BE4
// FUNCTION: fn_20294
bool CSpecialItem::GetEvent(int id, SpecialItemEvent*& event)
{
	std::map<int, SpecialItemEvent*>::iterator iter = m_eventMap.find(id);
	if (iter == m_eventMap.end())
		return false;

	event = iter->second;
	return true;
}

// OFFSET: 0x00724B97
// FUNCTION: fn_20293
bool CSpecialItem::DestroyEvent(int id)
{
	std::map<int, SpecialItemEvent*>::iterator iter = m_eventMap.find(id);
	if (iter == m_eventMap.end())
		return false;

	delete iter->second;
	m_eventMap.erase(iter);
	return true;
}

// OFFSET: 0x00724B28
// FUNCTION: fn_20292
SpecialItemEvent* CSpecialItem::CreateEvent(int id, int beginPos)
{
	this->DestroyEvent(id);

	SpecialItemEvent* event = new SpecialItemEvent;
	event->beginPos = beginPos;
	event->varList.clear();
	m_eventMap[id] = event;
	return event;
}
