// CNpcMgr: the NPC server's script NPCs (base build: NpcMgr.obj). The log names the file as Gravity's build saw it.
#include "stdafx.h"
#include "NpcMgr.h"
#include "NpcObj.h"
#include "CharacterMgr.h"
#include "AegisChanges.h"
#include "NCriticalErrorLog.h"
#include "StackDumpLog.h"



// OFFSET: 0x0073649C
// FUNCTION: fn_20721
CNpcMgr::CNpcMgr()
{
}

// OFFSET: 0x007364C7
// FUNCTION: fn_20722
CNpcMgr::~CNpcMgr()
{
	Clear();
}

// OFFSET: 0x00736668
// FUNCTION: fn_20725
void CNpcMgr::Clear()
{
	for (std::map<int, CNpc*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		delete iter->second;
	}
	m_map.clear();
}

// OFFSET: 0x00736542
// FUNCTION: fn_20724
CNpc* CNpcMgr::Add(int npcID)
{
	CNpc* npc = new(std::nothrow) CNpc;
	if (npc != NULL)
	{
		std::pair<std::map<int, CNpc*>::iterator, bool> result = m_map.insert(std::make_pair(npcID, npc));
		if (!result.second)
		{
			CCharacter* character = CCharacterMgr::GetObj()->FastFindCharacter(npcID);
			if (character != NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcmgr.cpp", 44, "found Char");
			else
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcmgr.cpp", 48, "not found char");
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcmgr.cpp", 52,
				"NpcMgr.Add(%d) duplicated npcId %s mapname=%s", npcID, m_map[npcID]->GetName(),
				m_map[npcID]->GetMapName());
			delete npc;
			return NULL;
		}
	}
	return npc;
}

// OFFSET: 0x00736703
// FUNCTION: fn_20727
CNpc* CNpcMgr::Get(int npcID)
{
	std::map<int, CNpc*>::iterator iter;
	iter = m_map.find(npcID);
	if (iter == m_map.end())
		return NULL;
	return (*iter).second;
}


// OFFSET: 0x00736735
// FUNCTION: fn_20728
CNpc* CNpcMgr::GetFromName(const char* name)
{
	for (std::map<int, CNpc*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		if (strcmp(iter->second->m_name.c_str(), name) == 0)
			return iter->second;
	}
	return NULL;
}

// OFFSET: 0x007366B1
// FUNCTION: fn_20726
void CNpcMgr::Delete(int npcID)
{
	std::map<int, CNpc*>::iterator iter = m_map.find(npcID);
	if (iter == m_map.end())
		return;
	CNpc* npc = iter->second;
	m_map.erase(iter);
	if (npc != NULL)
		delete npc;
}
