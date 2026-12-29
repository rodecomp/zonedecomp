// CNeighborCache (NeighborCache.cpp): see NeighborCache.h. Delete has no code in the base build.
#include "stdafx.h"  // first: PC.h brings winsock2.h, which must come before windows.h
#include "NeighborCache.h"
#include "AegisChanges.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "ZoneEnums.h"
#include <stdlib.h>
#include <mmsystem.h>
#include <algorithm>
#define g_characterMgr (*CCharacterMgr::GetObj())


// OFFSET: 0x0047A4B9
// FUNCTION: fn_03569
CNeighborCache::CNeighborCache()
{
	m_cacheMPool.Init(250);
}

// OFFSET: 0x0047A5B6
// FUNCTION: fn_03572
CNeighborCache::~CNeighborCache()
{
	Reset();
}

// OFFSET: 0x0047A9D0
// FUNCTION: fn_03584
void CNeighborCache::Init()
{
	Reset();
}

// OFFSET: 0x0047A9FE
// FUNCTION: fn_03586
ClientCache* CNeighborCache::Insert(CPC* pc)
{
	if (m_List.size() >= 248)
	{
		std::vector<ClientCache*>::iterator iter = m_List.begin();
		while (iter != m_List.end())
		{
			ClientCache* const cache = *iter;
			if (cache->MoveLastTime != 0 && g_characterMgr.FindCharacterByIndex(cache->AID, 0) != NULL)
			{
				++iter;
				continue;
			}

			m_cacheMPool.Free(cache);
#undef cache
			iter = m_List.erase(iter);
		}
	}

	ClientCache* cache = m_cacheMPool.Alloc();
	if (cache != NULL)
	{
		cache->AID = pc->GetAccountID();
		cache->ConnectedTime = pc->m_characterTimeInfo.connectedTime;
		cache->MoveLastTime = 0;
		m_List.push_back(cache);
	}

	return cache;
}

// OFFSET: 0x0047ABA6
// FUNCTION: fn_03590
ClientCache* CNeighborCache::Search(unsigned long AID, unsigned long connectedTime)
{
	for (std::vector<ClientCache*>::iterator iter = m_List.begin(); iter != m_List.end();)
	{
		ClientCache* const cache = *iter;
		if (cache->AID == AID)
		{
			if (cache->ConnectedTime == connectedTime)
			{
				if (CCharacterMgr::GetObj()->FindCharacterByIndex(AID, 0) == NULL)
				{
					m_cacheMPool.Free(cache);
					m_List.erase(iter);
					return NULL;
				}
				return cache;
			}
			m_cacheMPool.Free(cache);
			iter = m_List.erase(iter);
			continue;
		}
		++iter;
	}

	return NULL;
}

// OFFSET: 0x0047A88F
// FUNCTION: fn_03582
int CNeighborCache::GetUpdateInfo(CCharacter* ch, CPC* pc)
{
	ClientCache* cache = Search(pc->GetAccountID(), pc->m_characterTimeInfo.connectedTime);
	int result = -1;
	if (cache)
		result = CheckUpdateInfo(cache, ch, pc);
	else
	{
		cache = Insert(pc);
	if (cache != NULL)
		result = CheckUpdateInfo(cache, ch, pc);

	}
	return result;
}

// OFFSET: 0x0047A741
// FUNCTION: fn_03578
int CNeighborCache::CheckUpdateInfo(ClientCache* cache, CCharacter* ch, CPC* pc)
{
	int xPos;
	int yPos;
	int moveReqTime;
	int state;
	ch->GetParameterValue(VAR_CURXPOS, xPos);
	ch->GetParameterValue(VAR_CURYPOS, yPos);
	ch->GetParameterValue(VAR_MOVEREQTIME, moveReqTime);
	ch->GetParameterValue(VAR_STATE, state);

	if (abs(xPos - pc->m_pathInfo.m_moveInfo.xPos) < 15 && abs(yPos - pc->m_pathInfo.m_moveInfo.yPos) < 15)
	{
		if (cache->MoveLastTime != moveReqTime && moveReqTime <= timeGetTime())
		{
			cache->MoveLastTime = moveReqTime;
			return state;
		}

		if (pc->GetState() == CHARACTER_STATE_ENTER)
			return state;

	}
	else if (cache->MoveLastTime != 0)
	{
		cache->MoveLastTime = 0;
		return 4;
	}
		return -1;
	}


// OFFSET: 0x0047AB70
// FUNCTION: fn_03589
void CNeighborCache::Reset()
{
	std::vector<ClientCache*>::iterator iter = m_List.begin();
	while (iter != m_List.end())
	{
		m_cacheMPool.Free(*iter);
		iter = m_List.erase(iter);
	}

	m_cacheMPool.Reset();
}

// OFFSET: 0x0047AA9E
// FUNCTION: fn_03587
void CNeighborCache::OnMultiCast(CCharacter* ch, int len, char* buf, int type)
{
	if (ch == NULL)
		return;

	std::vector<ClientCache*>::iterator iter = m_List.begin();
	while (iter != m_List.end())
	{
		ClientCache* const cache = *iter;
		CPC* pc = g_characterMgr.FindCharacterByIndex(cache->AID, 0);
		if (pc != NULL && pc->m_characterTimeInfo.connectedTime == cache->ConnectedTime)
		{
			if (ch->IsMyArea(pc, type))  // 0x47aaf0
				pc->Send(len, buf);
			++iter;
		}
		else
		{
			m_cacheMPool.Free(cache);
			iter = m_List.erase(iter);
		}
	}
}

// OFFSET: 0x0047A9D5
// FUNCTION: fn_03585
void CNeighborCache::InitThePCCacheInfo(unsigned long AID)
{
	for (std::vector<ClientCache*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		if ((*iter)->AID == AID)
		{
			(*iter)->MoveLastTime = 0;
			return;
		}
	}
}

// OFFSET: 0x0047A7F4
// FUNCTION: fn_03579
CPC* CNeighborCache::FindPC(unsigned long AID)
{
	const std::vector<ClientCache*>::iterator found = std::find_if(m_List.begin(), m_List.end(),
		[AID](const ClientCache* in_pCache) { return AID == in_pCache->AID; });
	if (found == m_List.end())
		return NULL;
	return CCharacterMgr::GetObj()->FindCharacterByIndex(AID, 0);
}

// OFFSET: 0x0042C864
// FUNCTION: fn_01408
std::vector<ClientCache*>& CNeighborCache::GetListPoint()
{
	return m_List;
}

// FOLDED: fn_03581
int CNeighborCache::GetListCount() const
{
	return m_List.size();
}

// OFFSET: 0x0047A885
// FUNCTION: fn_03581
int CNeighborCache::GetNum() const
{
	return m_List.size();
}

