// CMemorialDungeonMgr: the memorial dungeons the zone knows by their ID (MemorialDungeonMgr.cpp, base build PDB). A
// singleton made by the zone's startup; the inter server tells the zone of a dungeon (Add) and of its end (Remove).
#pragma once
#include <map>
#include <string>
#include "MemorialDungeon.h"

#pragma pack(push, 1)
struct PACKET_ZI_MEMORIALDUNGEON_OPENSTATE
{
	enum enumRequest
	{
		REQUEST_OPEN = 0,
		REQUEST_CLOSE = 1,
		REQUEST_UPDATE = 2,
	};

	short PacketType;
	enumRequest Request;
	unsigned long RequestGID;
	unsigned long RequestAID;
};
#pragma pack(pop)

namespace MemorialDungeon
{
void SendPacket_ZI_MEMORIALDUNGEON_OPENSTATE(PACKET_ZI_MEMORIALDUNGEON_OPENSTATE::enumRequest in_Request,
	unsigned long in_GID, unsigned long in_AID);
}

class CMemorialDungeonMgr
{
public:
	enum enumOpenState
	{
		OPENSTATE_UNKNOWN = 0,
		OPENSTATE_OPEN = 1,
		OPENSTATE_CLOSE = 2,
	};
private:
	bool Create();
public:
	bool isOK() const { return m_bOK; }
	void Add(const unsigned long in_ExistZSID, const std::string in_Name, const unsigned long in_hPartyID,
		const std::string in_PartyName, const unsigned long in_MemorialDungeonID, const int in_Factor);
	void Remove(const unsigned long in_MemorialDungeonID);
	bool Exist(const unsigned long in_MemorialDungeonID, const std::string in_Name);
	void DisconnectISVR();
	__forceinline enumOpenState GetOpenState() const { return m_OpenState; }
	__forceinline int GetCount() const { return (int)m_Container.size(); }
	void SetOpenState(const enumOpenState in_State) { m_OpenState = in_State; }
	// --- end isvr65 additions ---
	static bool CreateInstance();
	static void DestroyInstance();
	static CMemorialDungeonMgr* GetObj() { return m_cpSelf; }
private:

	static CMemorialDungeonMgr* m_cpSelf;

	bool m_bOK;  // +4
	std::map<unsigned long, CMemorialDungeon> m_Container;  // +8
	enumOpenState m_OpenState;  // +0x18
	CMemorialDungeonMgr();
	virtual ~CMemorialDungeonMgr();
};
