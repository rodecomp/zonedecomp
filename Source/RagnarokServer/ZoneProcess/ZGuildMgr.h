// CZGuildMgr (ZGuildMgr.cpp, base build PDB): the zone's guild manager, one global (g_ZGuildMgr). A CGuildMgr with a
// pool of CZGuildInfo (+0x14), the guilds that own a castle (+0x38) and the number of guilds Init made room for (+0x48).
// 0x4c bytes.
#pragma once
#include "GuildMgr.h"
#include "ZGuildInfo.h"
#include "../NetLib/MemoryMgr.h"
#include <set>
#include <deque>
#include <new>

// ASB7's pool of the guilds (its name is the target's, RTTI at vtable 0x860048; the members' names are ours), 0x24
// bytes. A free object is used again only once in_Max of them are free; until then a new one is made, so the number of
// guilds has no limit. No lock.
template <typename T> class CRecycleObjMgr
{
public:
	// OFFSET: 0x00694DB2
	// FUNCTION: fn_16565
	CRecycleObjMgr(const unsigned int in_Max) : m_Max(in_Max) {}  // 0x694db2
	virtual ~CRecycleObjMgr()  // 0x694e5b
	{
		for (typename std::set<T*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			delete *iter;
	}
	// OFFSET: 0x00695047
	// FUNCTION: fn_16574
	T* Alloc()  // 0x695047
	{
		T* object = NULL;
		if (!m_FreeList.empty() && m_FreeList.size() >= m_Max)
		{
			object = m_FreeList.front();
			m_FreeList.pop_front();
		}
		else
		{
			object = new (std::nothrow) T;
			if (object == NULL)
				return NULL;
			m_List.insert(object);
		}
		object->Init();
		return object;
	}
	// OFFSET: 0x006950DB
	// FUNCTION: fn_16575
	void Free(T* in_pObject)  // 0x6950db
	{
		if (m_List.end() != m_List.find(in_pObject))
			m_FreeList.push_back(in_pObject);
	}
	unsigned int GetUsedSize() const { return m_List.size() - m_FreeList.size(); }  // name ours

private:
	std::deque<T*> m_FreeList;  // +4
	std::set<T*> m_List;  // +0x18: all that were made, free or not
	const unsigned int m_Max;  // +0x20
};

class CZGuildMgr : public CGuildMgr
{
public:
	CZGuildMgr();
	virtual ~CZGuildMgr();
	void AddGuildExp(unsigned long GDID, unsigned long AID, int exp);
	void SendPacket(unsigned long GDID, short cmd, int size, const char* packet);
	void MakeGuild(unsigned long GDID, GUILDINFO* info);
	void Init(int count);
	CGuild* AllocGuild();
	virtual void FreeGuild(CGuild* guild, int force);
	void AddAgitGuild(unsigned long GDID);
	void OnChangeAgitGuild(const char* map, unsigned long oldGDID, unsigned long newGDID);
	int GetGuildSkillLevel(unsigned long GDID, unsigned short skill);
	unsigned long GetFreeSize();  // 0x6951a4: the start's text, 0 there
	int GetMaxSize() const { return m_MaxGuildCounter; }  // name ours
	int JoinInsertGID(unsigned long GDID, unsigned long joinGID);
	int JoinChkeckGID(unsigned long GDID, unsigned long joinGID);
	int isAgitGuild(unsigned long GDID);
private:
	CRecycleObjMgr<CZGuildInfo> m_zGuildMPool;  // +0xc
	std::set<unsigned long> m_set;  // +0x38
	int m_MaxGuildCounter;  // +0x48
};

extern CZGuildMgr g_ZGuildMgr;
