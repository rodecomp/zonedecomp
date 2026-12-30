// Partial: Init (whose scale, 40, IMWTWork_LoadMap passes as MapResMgr does; LTCG passes `this` in esi), and
// GetNeighborhoodSections for CPCFriendClass::CheckNPCAround, RemoveCharacter for CCharacterMgr (charmgr16).
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "AegisBuilds.h"
#include "SectionMgr.h"
#include "MapRes.h"
#include "AegisChanges.h"
#include "NCriticalErrorLog.h"
#include "Character.h"
#include "StackDumpLog.h"
#include "CharacterMgr.h"
#include "CMyPoint.h"
#include "CBigMonster.h"
#include "PC.h"
#include "NPC.h"
#include "ZoneEnums.h"
#include <stdlib.h>
#include <algorithm>
#include <vector>
#include <utility>

extern int g_sectionCounter;


#define GetSectionListPtr(in_x, in_y, in_range, in_index) GetSectionListPtr(in_index)

// OFFSET: 0x00425958
// FUNCTION: fn_01185
CSectionMgr::CSectionMgr() : m_w(0), m_h(0), m_scale(0), m_mapRes(NULL)
{
}

// OFFSET: 0x00425AA0
// FUNCTION: fn_01191
CSectionMgr::~CSectionMgr()
{
}

// OFFSET: 0x00425B81
// FUNCTION: fn_01195
void CSectionMgr::ForEach(std::function<void(CCharacter*)> in_Func)
{
	std::for_each(m_sectionList.begin(), m_sectionList.end(), [in_Func](std::vector<CCharacter*>& in_Section)
	{
		std::for_each(in_Section.begin(), in_Section.end(), in_Func);
	});
}

// OFFSET: 0x00425BEA
// FUNCTION: fn_01196
void CSectionMgr::FindIf(std::function<bool(CCharacter*)> in_Func)
{
	for (std::vector<std::vector<CCharacter*> >::iterator section = m_sectionList.begin(); section != m_sectionList.end(); ++section)
	{
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			if (in_Func(*it) == true)
				return;
		}
	}
}

// OFFSET: 0x00425F8D
// FUNCTION: fn_01202
int CSectionMgr::GetTotalSectionSize()
{
	int total = 0;
	std::for_each(m_sectionList.begin(), m_sectionList.end(), [&total](const std::vector<CCharacter*>& in_Section)
	{
		total += (int)in_Section.size();
	});
	return total;
}

// OFFSET: 0x00425F1B
// FUNCTION: fn_01200
std::vector<CCharacter*>* CSectionMgr::GetSectionByCellPos(int x, int y)
{
	if (m_mapRes == NULL)
		return NULL;

	if (!m_mapRes->IsInMap(x, y))
		return NULL;

	int index = y / m_scale * m_w + x / m_scale;
	if (index < 0 || (unsigned int)index >= m_sectionList.size())
		return NULL;

	return &m_sectionList[index];
}

// OFFSET: 0x00425B34
// FUNCTION: fn_01194
int CSectionMgr::AddCharacter(int x, int y, CCharacter* character)
{
	if (character == NULL)
		return 0;

	std::vector<CCharacter*>* section = GetSectionByCellPos(x, y);
	if (section != NULL && character->GetSectionList() == NULL)
	{
		++g_sectionCounter;
		section->push_back(character);
		character->SetSectionList(section);
		return 1;
	}
	return 0;
}

// OFFSET: 0x00426214
// FUNCTION: fn_01206
int CSectionMgr::MoveCharacter(std::vector<CCharacter*>* from, std::vector<CCharacter*>* to, CCharacter* character)
{
	if (from != NULL && to != NULL && character != NULL)
	{
		std::vector<CCharacter*>* current = character->GetSectionList();
		if (current != NULL && current == from && from != to)
		{
			const std::vector<CCharacter*>::iterator last = from->end();
			std::vector<CCharacter*>::iterator it = from->begin();
			while (it != last && character != *it)
				++it;
			if (it != from->end())
			{
				from->erase(it);
				to->push_back(character);
				character->SetSectionList(to);
				return 1;
			}
		}
	}
	return 0;
}

// OFFSET: 0x0042603C
// FUNCTION: fn_01204
int CSectionMgr::IsEmptyPos(unsigned long in_AID, int in_X, int in_Y)
{
	if (!m_mapRes->IsMovableCell(in_X, in_Y))
		return 0;

	std::vector<CCharacter*>* section = GetSectionByCellPos(in_X, in_Y);
	if (section == NULL)
		return 0;

	int ownType = 4;
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_AID, 4);
	if (owner != NULL)
		ownType = owner->GetType();

	for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
	{
		CCharacter* character = *it;
		if (character == NULL)  // ASB6 0x61225a
			continue;
		if (in_AID == character->GetAccountID())
			continue;

		int type = character->GetType();
		if (type == PC_TYPE)
		{
			CPC* pc = static_cast<CPC*>(character);
			int state = pc->m_pathInfo.m_moveInfo.state;
			if ((state == CHARACTER_STATE_STAND || state == CHARACTER_STATE_ENTER || state == CHARACTER_STATE_SIT)
				&& pc->m_pathInfo.m_moveInfo.xPos == in_X && pc->m_pathInfo.m_moveInfo.yPos == in_Y)
				return 0;
		}
		else if (type == NPC_TYPE || type == NPC_EVT_TYPE || type == NPC_MOB_TYPE || type == NPC_PET_TYPE)
		{
			CNPC* npc = static_cast<CNPC*>(character);
			if (npc->m_characterInfo.job != JT_WARPNPC /* JT_WARPNPC */ && npc->m_characterInfo.job != JT_EFFECTLAUNCHER /* JT_EFFECTLAUNCHER */)
			{
				int state = npc->m_pathInfo.m_moveInfo.state;
				if (state == CHARACTER_STATE_STAND || state == CHARACTER_STATE_ENTER)
				{
					// an NPC blocks only players, a called one only the player who called it
					if (npc->m_pathInfo.m_moveInfo.xPos == in_X && npc->m_pathInfo.m_moveInfo.yPos == in_Y
						&& ownType == PC_TYPE
						&& (!npc->m_isDynamic || static_cast<CPC*>(owner)->m_dynamicNpc.IsMine(npc->GetAccountID()) == true))
						return 0;
					if (ownType == PC_TYPE)
					{
						int radius = InstanceCBigMonster()->GetRadius(npc);
						if (radius != 0 && abs(npc->m_pathInfo.m_moveInfo.xPos - in_X) <= radius
							&& abs(npc->m_pathInfo.m_moveInfo.yPos - in_Y) <= radius)
							return 0;
					}
				}
			}
		}
	}
	return 1;
}

// 0x425c37, name ours
// OFFSET: 0x00425C37
// FUNCTION: fn_01197
static std::vector<CMyPoint> GetDirections()
{
	std::vector<CMyPoint> directions;
	directions.push_back(CMyPoint(1, 0));
	directions.push_back(CMyPoint(0, 1));
	directions.push_back(CMyPoint(-1, 0));
	directions.push_back(CMyPoint(0, -1));
	directions.push_back(CMyPoint(1, 1));
	directions.push_back(CMyPoint(-1, 1));
	directions.push_back(CMyPoint(-1, -1));
	directions.push_back(CMyPoint(1, -1));
	return directions;
}

// OFFSET: 0x00425CF3
// FUNCTION: fn_01198
int CSectionMgr::GetEmptyPosition(unsigned long in_AID, int& x, int& y)
{
	// GLOBAL: gl_03468
	static const std::vector<CMyPoint> directions = GetDirections();
	if (IsEmptyPos(in_AID, x, y) == 1)
		return 1;

	for (int range = 1; range <= 10; ++range)
	{
		for (std::vector<CMyPoint>::const_iterator it = directions.begin(); it != directions.end(); ++it)
		{
			const int xOffset = it->x() * range;
			const int yOffset = it->y() * range;
			if (IsEmptyPos(in_AID, x + xOffset, y + yOffset) == 1)
			{
				x += xOffset;
				y += yOffset;
				return 0;
			}
		}
	}
	return 1;
}

// OFFSET: 0x00425FB3
// FUNCTION: fn_01203
void CSectionMgr::Init(std::string mapName, int xSize, int ySize, int scale, const CMapRes* mapRes)
{
	m_scale = scale;
	m_w = (xSize + scale - 1) / scale;
	m_h = (ySize + scale - 1) / scale;
	m_mapRes = const_cast<CMapRes*>(mapRes);
	m_mapName = mapName;
	const int& width = m_w;
	const int& height = m_h;
	m_MaxSectionList = width * height;
	std::vector<std::vector<CCharacter*> > sectionList(m_MaxSectionList);
	m_sectionList.swap(sectionList);
}

int CSectionMgr::GetSectionSize()
{
	return m_w * m_h;
}

// OFFSET: 0x00425F70
// FUNCTION: fn_01201
std::vector<CCharacter*>* (CSectionMgr::GetSectionListPtr)(const int in_index)
{
	if (in_index >= 0 && in_index < m_MaxSectionList)
		return &m_sectionList[in_index];
	return NULL;
}

// OFFSET: 0x00425DED
// FUNCTION: fn_01199
void CSectionMgr::GetNeighborhoodSections(int in_x, int in_y, int in_range, NEIGHBORHOOD_SECTION* out_pResult)
{
	if (out_pResult == NULL)
		return;

	out_pResult->section[0] = NULL;
	out_pResult->section[1] = NULL;
	out_pResult->section[2] = NULL;
	out_pResult->section[3] = NULL;
	if (in_range < 1 || in_range > 25)
		return;

	RECT rangeRect = { in_x - in_range, in_y - in_range, in_x + in_range, in_y + in_range };
	RECT mapRect = { 0, 0, m_mapRes->m_width - 1, m_mapRes->m_height - 1 };
	RECT intersect;
	if (!IntersectRect(&intersect, &rangeRect, &mapRect))
		return;

	int leftTop = intersect.top / m_scale * m_w + intersect.left / m_scale;
	int rightBottom = intersect.bottom / m_scale * m_w + intersect.right / m_scale;
	int diff = rightBottom - leftTop;
	out_pResult->section[0] = this->GetSectionListPtr(in_x, in_y, in_range, leftTop);
	if (diff == m_w + 1)
	{
		out_pResult->section[1] = this->GetSectionListPtr(in_x, in_y, in_range, leftTop + 1);
		out_pResult->section[2] = this->GetSectionListPtr(in_x, in_y, in_range, leftTop + m_w);
		out_pResult->section[3] = this->GetSectionListPtr(in_x, in_y, in_range, leftTop + m_w + 1);
	}
	else if (diff != 0)
	{
		out_pResult->section[1] = this->GetSectionListPtr(in_x, in_y, in_range, rightBottom);
	}
}

static inline std::vector<CCharacter*>::iterator FindInSection(std::vector<CCharacter*>::iterator first,
	std::vector<CCharacter*>::iterator last, CCharacter* character)
{
	for (; first != last; ++first)
	{
		if (character == *first)
			break;
	}
	return first;
}

// OFFSET: 0x00426284
// FUNCTION: fn_01207
void CSectionMgr::RemoveCharacter(CCharacter* character)
{
	if (character == NULL)
		return;

	std::vector<CCharacter*>* sectionList = character->GetSectionList();
	if (sectionList == NULL)
		return;

	std::vector<CCharacter*>::iterator iter = FindInSection(sectionList->begin(), sectionList->end(), character);
	if (iter != sectionList->end())
	{
		sectionList->erase(iter);
		--g_sectionCounter;
	}
	else
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\csectionmgr.cpp", 227, "not find from section list");
	}

	character->SetSectionList(NULL);
}

