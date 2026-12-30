#pragma once
#include "GuildMgr.h"
#include "ZGuildInfo.h"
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
	virtual ~CRecycleObjMgr();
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

// OFFSET: 0x00694E5B
// FUNCTION: fn_16567
template <typename T> CRecycleObjMgr<T>::~CRecycleObjMgr()
{
	for (typename std::set<T*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		delete *iter;
	m_List.clear();
	m_FreeList.clear();
}

class CZGuildMgr : public CGuildMgr, public CRecycleObjMgr<CZGuildInfo>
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
	unsigned long GetFreeSize();
	int GetMaxSize() const { return m_MaxGuildCounter; }  // name ours
	int JoinInsertGID(unsigned long GDID, unsigned long joinGID);
	int JoinChkeckGID(unsigned long GDID, unsigned long joinGID);
	int isAgitGuild(unsigned long GDID);
	// INLINED
	void AddGuildSkillID(const int in_SKID) { m_guildSkillIDs.insert(in_SKID); }
private:
	std::set<unsigned long> m_set;  /* 0030 */
	int m_MaxGuildCounter;  /* 0038 */
	std::set<int> m_guildSkillIDs;  /* 003C */
};

extern CZGuildMgr g_ZGuildMgr;
