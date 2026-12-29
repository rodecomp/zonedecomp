// CNpcMgr (NpcMgr.cpp, base build PDB): the NPC server's script NPCs (CNpc) by NPC id.
#pragma once
#include <map>

class CNpc;

class CNpcMgr
{
public:
	void Clear();
	CNpc* Add(int npcID);
	CNpc* Get(int npcID);
	CNpc* GetFromName(const char* name);
	void Delete(int npcID);
	CNpcMgr();
	virtual ~CNpcMgr();
private:
	std::map<int, CNpc*> m_map;
};
