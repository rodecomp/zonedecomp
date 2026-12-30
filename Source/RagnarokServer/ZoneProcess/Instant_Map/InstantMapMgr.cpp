// CInstantMapMgr (base build: InstantMapMgr.obj; log line numbers from the base build). Its map's tree functions
// are the base build's folded (ICF) ones. The configuration string Create builds is not used (the base build's code
// builds it anyway).
#include "AegisChanges.h"
#include "PartyBookingPacket.h"
#include "stdafx.h"
#include "InstantMapMgr.h"
#include "InstantMapCtrl.h"
#include "InstantMapConfiguration.h"
#include "InstantMapWorkerThread.h"
#include "InstantMapTrace.h"
#include "Memorial_Dungeon/CMemorialDungeonFileLog.h"
#include "CharacterMgr.h"
#include "C2InterServerClient.h"
#include "CMapInfoMgr.h"
#include "ServerInfo.h"
#include "NCriticalErrorLog.h"
#include "N3MessageMgr.h"
#include <new>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

extern char g_dbPWD[];
// the ODBC file DSN of the IP information: a header's const array in the base build (CIL's .rdata, no public)
const char IPINFO_DSN_FILE[] = "ipinfo.dsn";

CInstantMapMgr* CInstantMapMgr::m_cpSelf = NULL;

// OFFSET: 0x0073A560
// FUNCTION: fn_20822
CInstantMapMgr::CInstantMapMgr()
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0073A5A2
// FUNCTION: fn_20823
CInstantMapMgr::~CInstantMapMgr()
{
	Destory();
}

// OFFSET: 0x0073A728
// FUNCTION: fn_20826
bool CInstantMapMgr::Create()
{
	if (!CInstantMapConfiguration::CreateInstance())
		return false;
	if (!CInstantMapWorkerThread::CreateInstance())
		return false;
	return true;
}

// OFFSET: 0x0073A7AA
// FUNCTION: fn_20828
void CInstantMapMgr::Destory()
{
	CInstantMapWorkerThread::DestoryInstance();
	for (std::map<unsigned int, CInstantMapCtrl*>::iterator iter = m_Ctrls.begin(); iter != m_Ctrls.end(); ++iter)
	{
		if (iter->second != NULL)
			delete iter->second;
	}
	m_Ctrls.clear();
	CInstantMapConfiguration::DestroyInstance();
}

// OFFSET: 0x0073AC11
// FUNCTION: fn_20839
bool CInstantMapMgr::Start()
{
	if (!InstanceCInstantMapWorkerThread()->Start())
		return false;
	return true;
}

void CInstantMapMgr::Stop()
{
	if (this != NULL)
		InstanceCInstantMapWorkerThread()->Stop();
}

// OFFSET: 0x0073A740
// FUNCTION: fn_20827
bool CInstantMapMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CInstantMapMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0073A7EF
// FUNCTION: fn_20829
void CInstantMapMgr::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0073A880
// FUNCTION: fn_20832
bool CInstantMapMgr::IsPartyMap(const int in_PartyID, const char* in_mapName) const
{
	for (std::map<unsigned int, CInstantMapCtrl*>::const_iterator iter = m_Ctrls.begin(); iter != m_Ctrls.end(); ++iter)
	{
		if (iter->second->IsPartyMap(in_PartyID, in_mapName) == true)
			return true;
	}
	return false;
}

// OFFSET: 0x0073A8C0
// FUNCTION: fn_20833
void CInstantMapMgr::Process()
{
	std::map<unsigned int, CInstantMapCtrl*>::iterator iter = m_Ctrls.begin();
	while (iter != m_Ctrls.end())
	{
		CInstantMapCtrl* ctrl = iter->second;
		if (ctrl->GetProcessStep() == 3)
		{
			delete ctrl;  // 0x66ae70; the base build leaks it
			iter = m_Ctrls.erase(iter);
		}
		else
		{
			ctrl->Process();
			++iter;
		}
	}
}

// OFFSET: 0x0073AB96
// FUNCTION: fn_20837
void InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(const unsigned int in_hRequester, const std::string in_mapName,
	const int in_result, const bool in_bSuccess)
{
#pragma pack(push, 1)
	struct PACKET_ZI_INSTANTMAP_CREATE_RES
	{
		short PacketType;
		unsigned int hRequester;
		char mapName[16];
		int result;
		bool bSuccess;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZI_INSTANTMAP_CREATE_RES;
	packet.hRequester = in_hRequester;
	strncpy(packet.mapName, in_mapName.c_str(), sizeof(packet.mapName));
	packet.mapName[15] = '\0';
	packet.result = in_result;
	packet.bSuccess = in_bSuccess;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}


// OFFSET: 0x0073AA81
// FUNCTION: fn_20836
void CInstantMapMgr::RequestDestory(const int in_mapID, const std::string in_mapName)
{
	std::map<unsigned int, CInstantMapCtrl*>::iterator iter = m_Ctrls.begin();
	for (; iter != m_Ctrls.end(); ++iter)
	{
		const bool bSame = in_mapID == iter->second->m_mapID && in_mapName == iter->second->GetMapName();
		if (bSame)
		{
			CInstantMapCtrl* ctrl = iter->second;
			if (ctrl == NULL)
				break;
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapmgr.cpp", 219,
				"RequestDestory : MapID(%d), MapName(%s) Request Destroy2 Msg.", in_mapID, in_mapName.c_str());
			N3MessageMgr::GetObj()->Post(ctrl->GetMyID(), N3MSGID(N3Object::CInstantMapCtrl, MSG_REQ_DESTROY), 0, 0);
			return;
		}
	}
	CCharacterMgr::GetObj()->InstantMapRemove(in_mapID, in_mapName);
}


// OFFSET: 0x0073A96E
// FUNCTION: fn_20835
bool CInstantMapMgr::RequestCreate(const unsigned int in_hRequester, const int in_mapID, const std::string in_mapName,
	const int in_mapType, const int in_PartyID)
{
	CInstantMapCtrl* ctrl = new (std::nothrow) CInstantMapCtrl(in_hRequester, in_mapID, in_mapName, in_mapType, in_PartyID);
	if (ctrl == NULL)
		return false;
	if (!ctrl->isOK())
	{
		delete ctrl;
		return false;
	}
	if (!m_Ctrls.insert(std::make_pair(ctrl->GetMyID(), ctrl)).second)
	{
		delete ctrl;
		return false;
	}
	MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapmgr.cpp", 0x109, in_hRequester, 0,
		"recv from Inter server request create instant map [%s](%d)", in_mapName.c_str(), in_mapID);
	WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapmgr.cpp", 0x106, in_hRequester, 0, "recv from Inter server request create instant map [%s](%d)", in_mapName.c_str(), in_mapID);
	return true;
}

// OFFSET: 0x0073A61D
// FUNCTION: fn_20825
void CInstantMapMgr::Add(const int in_ZSID, const std::string in_mapName, const int in_mapID, const int in_mapType,
	const bool in_bPlayerEnter)
{
	CMapInfo mapInfo;
	mapInfo.bPlayerEnter = in_bPlayerEnter;
	mapInfo.type = in_mapType;
	mapInfo.ZSID = in_ZSID;
	mapInfo.MapID = in_mapID;
	strncpy_s(mapInfo.Name, sizeof(mapInfo.Name), in_mapName.c_str(), _TRUNCATE);
	mapInfo.Name[sizeof(mapInfo.Name) - 1] = '\0';
	if (in_ZSID != g_serverInfo.GetLocalServerID())
	{
		std::pair<bool, CMapInfo> found = CMapInfoMgr::GetObj()->GetMapInfo(in_mapID);
		if (true == found.first)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapmgr.cpp", 314,
				"[IM] already registered ZSID(%d) %s(%d)", mapInfo.ZSID, mapInfo.Name, mapInfo.MapID);
	}
	CCharacterMgr::GetObj()->InstantMapRemove(mapInfo.MapID, std::string(mapInfo.Name));
	CCharacterMgr::GetObj()->InstantMapAdd(in_mapID, mapInfo);
}

// OFFSET: 0x0073A910
// FUNCTION: fn_20834
void CInstantMapMgr::Remove(const int in_ZSID, const std::string in_mapName, const int in_mapID)
{
	if (in_ZSID != g_serverInfo.GetLocalServerID())
		CCharacterMgr::GetObj()->InstantMapRemove(in_mapID, in_mapName);
}

// OFFSET: 0x0073AC02
// FUNCTION: fn_20838
void CInstantMapMgr::SetPlayerEnter(const int in_mapID, const bool in_bPlayerEnter)
{
	CMapInfoMgr::GetObj()->SetPlayerEnter(in_mapID, in_bPlayerEnter);
}

// OFFSET: 0x0073A807
// FUNCTION: fn_20830
void CInstantMapMgr::DisconnectISVR()
{
	for (std::map<unsigned int, CInstantMapCtrl*>::iterator iter = m_Ctrls.begin(); iter != m_Ctrls.end(); ++iter)
		N3MessageMgr::GetObj()->Post(iter->second->GetMyID(), N3MSGID(N3Object::CInstantMapCtrl, MSG_REQ_DESTROY), 0, 0);
}
