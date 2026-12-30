#include "MemorialDungeonMgr.h"
#include "C2InterServerClient.h"
#include "NCriticalErrorLog.h"
#include "ExpParameter.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CMemorialDungeonMgr* CMemorialDungeonMgr::m_cpSelf = NULL;

// OFFSET: 0x0073B92D
// FUNCTION: fn_20886
void MemorialDungeon::SendPacket_ZI_MEMORIALDUNGEON_OPENSTATE(PACKET_ZI_MEMORIALDUNGEON_OPENSTATE::enumRequest in_Request,
	unsigned long in_GID, unsigned long in_AID)
{
	PACKET_ZI_MEMORIALDUNGEON_OPENSTATE packet = { 0 };
	packet.PacketType = HEADER_ZI_MEMORIALDUNGEON_OPENSTATE;
	packet.Request = in_Request;
	packet.RequestGID = in_GID;
	packet.RequestAID = in_AID;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0073B47E
// FUNCTION: fn_20872
CMemorialDungeonMgr::CMemorialDungeonMgr()
{
	m_OpenState = OPENSTATE_UNKNOWN;
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0073B5D1
// FUNCTION: fn_20877
CMemorialDungeonMgr::~CMemorialDungeonMgr()
{
}

// FOLDED: fn_00608
bool CMemorialDungeonMgr::Create()
{
	return true;
}

// OFFSET: 0x0073B7D9
// FUNCTION: fn_20881
bool CMemorialDungeonMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMemorialDungeonMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0073B843
// FUNCTION: fn_20882
void CMemorialDungeonMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0073B881
// FUNCTION: fn_20884
bool CMemorialDungeonMgr::Exist(const unsigned long in_MemorialDungeonID, const std::string in_Name)
{
	std::map<unsigned long, CMemorialDungeon>::iterator iter = m_Container.find(in_MemorialDungeonID);
	if (iter != m_Container.end() && iter->second.m_Name == in_Name)
		return true;
	return false;
}

// OFFSET: 0x0073B693
// FUNCTION: fn_20880
void CMemorialDungeonMgr::Add(const unsigned long in_ExistZSID, const std::string in_Name,
	const unsigned long in_hPartyID, const std::string in_PartyName, const unsigned long in_MemorialDungeonID,
	const int in_Factor)
{
	std::map<unsigned long, CMemorialDungeon>::iterator iter = m_Container.find(in_hPartyID);  // base keys them by the party: Remove gets that too
	if (iter != m_Container.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\memorial dungeon\\memorialdungeonmgr.cpp", 0x51, "memorial dungeon add error");
		return;
	}
	bool bInserted = m_Container.insert(std::make_pair(in_hPartyID,
		CMemorialDungeon(in_ExistZSID, in_Name, in_hPartyID, in_PartyName, in_MemorialDungeonID, in_Factor))).second;
	if (!bInserted)
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\memorial dungeon\\memorialdungeonmgr.cpp", 0x57, "memorial dungeon add error");
}

// OFFSET: 0x0073B8DC
// FUNCTION: fn_20885
void CMemorialDungeonMgr::Remove(const unsigned long in_MemorialDungeonID)
{
	std::map<unsigned long, CMemorialDungeon>::iterator iter = m_Container.find(in_MemorialDungeonID);
	if (iter == m_Container.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\memorial dungeon\\memorialdungeonmgr.cpp", 0x62, "memorial dungeon remove error");
		return;
	}
	m_Container.erase(iter);
}

// OFFSET: 0x0073B85B
// FUNCTION: fn_20883
void CMemorialDungeonMgr::DisconnectISVR()
{
	for (std::map<unsigned long, CMemorialDungeon>::iterator iter = m_Container.begin(); iter != m_Container.end();)
		iter = m_Container.erase(iter);
}
