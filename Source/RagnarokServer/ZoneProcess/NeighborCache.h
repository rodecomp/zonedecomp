// CNeighborCache (NeighborCache.cpp, base build PDB): the players a character has told about itself, with what it
// told them last (the move request time), so that an update is sent only when something changed. Kept in a memory
// pool of ClientCache entries.
#pragma once
#include "AegisBuilds.h"
#include <vector>
#include "../NetLib/MemoryMgr.h"

class CCharacter;
class CPC;

struct ClientCache
{
	int AID;
	unsigned long MoveLastTime;
	unsigned long ConnectedTime;
};

class CNeighborCache
{
public:
	CNeighborCache();
	virtual ~CNeighborCache();
	void Reset();
	void Delete(unsigned long AID);
	std::vector<ClientCache*>& GetListPoint();
	int GetListCount() const;  // 0x47a885, name ours
	int GetUpdateInfo(CCharacter* ch, CPC* pc);
	void OnMultiCast(CCharacter* ch, int len, char* buf, int type);
	CPC* FindPC(unsigned long AID);
	void Init();
	void InitThePCCacheInfo(unsigned long AID);
	int GetNum() const;

private:
	ClientCache* Search(unsigned long AID, unsigned long connectedTime);
	ClientCache* Insert(CPC* pc);
	int CheckUpdateInfo(ClientCache* cache, CCharacter* ch, CPC* pc);

	std::vector<ClientCache*> m_List;
	CMemoryMgr<ClientCache> m_cacheMPool;
};
