// CInstantMapCtrl (base build: InstantMapCtrl.obj; log line numbers from the base build). See InstantMapCtrl.h.
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "stdafx.h"
#include "InstantMapCtrl.h"
#include "IMWTWork.h"
#include "IMWTWork_LoadMap.h"
#include "InstantMapRes.h"
#include "InstantMapConfiguration.h"
#include "InstantMapWorkerThread.h"
#include "InstantMapMgr.h"
#include "InstantMapTrace.h"
#include "CharacterMgr.h"
#include "MapResMgr.h"
#include "NpcSvr.h"
#include "PC.h"
#include "CMapInfoMgr.h"
#include "ServerInfo.h"
#include "CZSAcceptHandler.h"
#include "NCriticalErrorLog.h"
#include "N3MessageMgr.h"
#include "N3MessageQueue.h"
#include "Memorial_Dungeon/CMemorialDungeonFileLog.h"
#include <new>
#include <string.h>
#include <time.h>

#define g_characterMgr (*InstanceCCharacterMgr())

namespace
{
enum
{
	MSG_TIMER = 0x650000,
	MSG_REQUEST_MAPLOADING = 0x650001,
	MSG_REQUEST_DESTROY2 = 0x650002,
	MSG_DESTROY_KICK = 0x650003,  // name ours; the others are one higher than the base build's
	MSG_DESTROY_SKILL = 0x650004,
	MSG_DESTROY_ITEM = 0x650005,
	MSG_DESTROY_NPCEVENT = 0x650006,
	MSG_DESTROY_NPC = 0x650007,
	MSG_DESTROY_FINISH = 0x650008,
	MSG_REGISTERED_MAPRES = 0x650009,
	MSG_SCRIPT_FIRSTEVENT = 0x65000a,
	MSG_WORKER_RESPONSE = 0x640002,
	MSG_WORKER_REQUEST = 0x640001,
};
}

extern CNpcSvr g_npcSvr;

// OFFSET: 0x00739A4C
// FUNCTION: fn_20814
bool CInstantMapCtrl::IsPartyMap(const int in_PartyID, const char* in_mapName) const
{
	if (m_PartyID == in_PartyID && m_mapName == std::string(in_mapName))
		return true;
	return false;
}

// OFFSET: 0x00739890
// FUNCTION: fn_20810
CInstantMapCtrl::CInstantMapCtrl(unsigned int in_hRequester, int in_mapID, std::string in_mapName, int in_mapType,
	int in_PartyID)
	: m_mapID(in_mapID), m_mapName(in_mapName), m_mapType(in_mapType), m_PartyID(in_PartyID), m_hRequester(in_hRequester),
	  m_cpInstantMapRes(NULL), m_createTime(0), m_State(0), m_ProcFunc(&CInstantMapCtrl::ProcCreate)
{
	m_bOK = false;
	if (GetMyID() > 0)
	{
		N3MessageMgr::GetObj()->Insert(GetMyID(), this);
		m_ProcFunc = &CInstantMapCtrl::ProcCreate;
		N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_MAPLOADING, 0, 0);
		m_bOK = true;
	}
}

// OFFSET: 0x00739974
// FUNCTION: fn_20811
CInstantMapCtrl::~CInstantMapCtrl()
{
	InstanceCMapResMgr()->InstantMapRemove(m_cpInstantMapRes);  // 0x66a0a5
	if (m_cpInstantMapRes != NULL)
	{
		delete m_cpInstantMapRes;
		m_cpInstantMapRes = NULL;
	}
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x0073A510
// FUNCTION: fn_20820
void CInstantMapCtrl::Process()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)  // ASB6 0x66a9bd
		return;
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> msg = m_MessageQueue.Get();
	if (std::tr1::get<0>(msg) == true)
		(this->*m_ProcFunc)(std::tr1::get<1>(msg), std::tr1::get<2>(msg), std::tr1::get<3>(msg));
}

// OFFSET: 0x0073A554
// FUNCTION: fn_20821
void CInstantMapCtrl::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0073A451
// FUNCTION: fn_20819
void CInstantMapCtrl::ProcOperation(int in_Msg, int in_wParam, int in_lParam)
{
	switch (in_Msg)
	{
	case MSG_TIMER:
		Sleep(0);
		break;
	case MSG_REQUEST_DESTROY2:
		CMapInfoMgr::GetObj()->SetPlayerEnter(std::string(m_mapName), false);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 103, "Request Destroy InstantMap MapID(%d)",
			m_mapID);
		m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
		N3MessageMgr::GetObj()->Post(GetMyID(), MSG_TIMER, 0, 0);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 113, "unknown message receive(Msg:0x%X)", in_Msg);
		break;
	}
}

// ASB6 0x66aa0c: every step repeats until the map has none left of its kind (players, script events, NPCs, skills,
// items), so a big map is taken down over many rounds; the finish no longer repeats the steps.
// OFFSET: 0x0073A22E
// FUNCTION: fn_20818
void CInstantMapCtrl::ProcDestroy(int in_Msg, int in_wParam, int in_lParam)
{
	if (!g_zsAcceptHandler.GetAcceptable())
	{
		N3MessageMgr::GetObj()->Post(GetMyID(), in_Msg, in_wParam, in_lParam);
		return;
	}
	switch (in_Msg)
	{
	case MSG_WORKER_RESPONSE:
	case MSG_REQUEST_DESTROY2:
		break;
	case MSG_TIMER:
		m_cpInstantMapRes->SetClosing("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x41c, 4, timeGetTime());
		N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_KICK, 0, 0);
		break;
	case MSG_DESTROY_KICK:
	{
		CPC* pc = CCharacterMgr::GetObj()->GetOnePlayerInMap(m_mapID);
		if (pc != NULL)
		{
			pc->ForceMapMove_To_RestartMap();
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_KICK, 0, 0);
		}
		else if (CCharacterMgr::GetObj()->KickPlayerInMap(m_mapID) > 0)
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_KICK, 0, 0);
		else
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_NPCEVENT, 0, 0);
		break;
	}
	case MSG_DESTROY_SKILL:
		if (CCharacterMgr::GetObj()->FinalDungeon_Skill(m_cpInstantMapRes) > 0)
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_SKILL, 0, 0);
		else
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_ITEM, 0, 0);
		break;
	case MSG_DESTROY_ITEM:
		if (CCharacterMgr::GetObj()->FinalDungeon_Item(m_cpInstantMapRes) > 0)
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_ITEM, 0, 0);
		else
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_FINISH, 0, 0);
		break;
	case MSG_DESTROY_NPCEVENT:
		if (CCharacterMgr::GetObj()->FinalDungeon_NpcEvent(m_cpInstantMapRes) > 0)
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_NPCEVENT, 0, 0);
		else
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_NPC, 0, 0);
		break;
	case MSG_DESTROY_NPC:
		if (CCharacterMgr::GetObj()->FinalDungeon_Npc(m_cpInstantMapRes) > 0)
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_NPC, 0, 0);
		else
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_DESTROY_SKILL, 0, 0);
		break;
	case MSG_DESTROY_FINISH:
		InstanceCMapResMgr()->InstantMapRemove(m_cpInstantMapRes);
		CCharacterMgr::GetObj()->InstantMapRemove(m_mapID, std::string(m_mapName));
		if (m_cpInstantMapRes != NULL)
		{
			delete m_cpInstantMapRes;
			m_cpInstantMapRes = NULL;
		}
		m_State = 3;
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 1155,
			"myID(0x%X) State(%d) unknown message receive(Msg:0x%X)", GetMyID(), m_State, in_Msg);
		break;
	}
}

// OFFSET: 0x00739F39
// FUNCTION: fn_20816
void CInstantMapCtrl::ProcCreate_MSG_REQUEST_MAPLOADING()
{
	CIMWTWork_LoadMap* work = NULL;
	m_cpInstantMapRes = new(std::nothrow) CInstantMapRes(m_mapType);
	// base flow: no work is created when the map resource allocation fails
	if (m_cpInstantMapRes != NULL)
	{
		if (!m_cpInstantMapRes->isOK())
		{
			delete m_cpInstantMapRes;
			m_cpInstantMapRes = NULL;
		}
		else
		{
			work = new(std::nothrow) CIMWTWork_LoadMap(m_mapID, std::string(m_mapName), m_mapType, m_cpInstantMapRes);
			if (work != NULL)
			{
				if (!work->isOK())
				{
					delete work;
					work = NULL;
				}
				else
				{
					N3MessageMgr::GetObj()->Post(InstanceCInstantMapWorkerThread()->GetMyID(), MSG_WORKER_REQUEST, (unsigned int)work, GetMyID());
					WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x129, m_hRequester, 0, "instantmap request loading start..");
					MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x134, m_hRequester, 0,
						"instantmap request loading start..");
					return;
				}
			}
		}
	}
	WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x12d, m_hRequester, 0, "instantmap request loading fail");
	MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x138, m_hRequester, 0,
		"instantmap request loading fail");
	if (m_cpInstantMapRes != NULL)
	{
		delete m_cpInstantMapRes;
		m_cpInstantMapRes = NULL;
	}
	delete work;
	InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, false);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 317, "Request MapLoading Failed.");
	m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
}

// OFFSET: 0x0073A0EF
// FUNCTION: fn_20817
void CInstantMapCtrl::ProcCreate_WorkerThread_MSG_RESPONSE_WORK(const CIMWTWork* in_cpWork)
{
	switch (in_cpWork->GetType())
	{
	case CIMWTWork::TYPE_LOADMAP:
		switch (static_cast<const CIMWTWork_LoadMap*>(in_cpWork)->GetResult())
		{
		case CIMWTWork_LoadMap::RESULT_SUCCESS:
		MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x14f, m_hRequester, 0,
			"instantmap request loading sucess");
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x141, m_hRequester, 0, "instantmap request loading sucess");
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REGISTERED_MAPRES, 0, 0);
			break;
		case CIMWTWork_LoadMap::RESULT_ERROR:
		MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x157, m_hRequester, 0,
			"instantmap request loading fail");
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x149, m_hRequester, 0, "instantmap request loading fail");
			InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, false);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 345, "CIMWTWork_LoadMap::RESULT_ERROR. Request Destroy2 Msg.");
			m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_DESTROY2, 0, 0);
			break;
		default:
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x152, m_hRequester, 0, "instantmap request loading fail unknown");
			MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x164, m_hRequester, 0,
				"instantmap request loading fail unknown");
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 357, "unknown message receive(From: CInstantMapWorkerThread)");
			break;
		}
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 365, "unknown message receive(From: CInstantMapWorkerThread)");
		break;
	}
}

// OFFSET: 0x00739ABC
// FUNCTION: fn_20815
void CInstantMapCtrl::ProcCreate(int in_Msg, int in_wParam, int in_lParam)
{
	switch (in_Msg)
	{
	case MSG_REQUEST_MAPLOADING:
		ProcCreate_MSG_REQUEST_MAPLOADING();
		break;
	case MSG_SCRIPT_FIRSTEVENT:
		if (in_wParam == 1)
		{
			MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x17a, m_hRequester, 0,
				"instantmap script first event success");
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x168, m_hRequester, 0, "instantmap script first event success");
			InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, true);
			m_ProcFunc = &CInstantMapCtrl::ProcOperation;
		}
		else
		{
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x16f, m_hRequester, 0, "instantmap script first event fail");
			MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x181, m_hRequester, 0,
				"instantmap script first event fail");
			InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, false);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 387, "MSG_SCRIPT_FIRSTEVENT_FAILED. Request Destroy2 Msg.");
			m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_DESTROY2, 0, 0);
		}
		break;
	case MSG_REGISTERED_MAPRES:
		// base: a null resource logs only the 0x182 line; the bool results are tested == true
		if (m_cpInstantMapRes != NULL)
		{
			if (InstanceCMapResMgr()->InstantMapAdd(m_cpInstantMapRes) == true)
			{
				CMapInfo info;
				info.bPlayerEnter = false;
				info.ZSID = g_serverInfo.GetLocalServerID();
				info.type = m_mapType;
				info.MapID = m_mapID;
				strncpy_s(info.Name, sizeof(info.Name), m_mapName.c_str(), _TRUNCATE);
				info.Name[sizeof(info.Name) - 1] = 0;
				if (CCharacterMgr::GetObj()->InstantMapAdd(m_mapID, info) == true)
				{
					if (g_npcSvr.AddDunGeon(m_mapName.c_str(), GetMyID()) == true)
					{
						m_createTime = _time32(NULL);
						return;
					}
					CCharacterMgr::GetObj()->InstantMapRemove(m_mapID, std::string(m_mapName));
				}
				if (m_cpInstantMapRes != NULL)
					InstanceCMapResMgr()->InstantMapRemove(m_cpInstantMapRes);
			}
			else
			{
				WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x1e3, m_hRequester, 0, "instantmap register mapres fail ( InstanceCMapResMgr()->InstantMapAdd( m_cpInstantMapRes ) )");
				MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x1fa, m_hRequester, 0,
					"instantmap register mapres fail ( InstanceCMapResMgr()->InstantMapAdd( m_cpInstantMapRes ) )");
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 507, "[MD] InstanceCMapResMgr()->InstantMapAdd( m_cpInstantMapRes ) fail");
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 508, "[MD] name = %s", m_cpInstantMapRes->m_mapName);
				InstanceCMapResMgr()->OutputAll();
			}
		}
		else
		{
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x1eb, m_hRequester, 0, "instantmap register mapres fail ( null == m_cpInstantMapRes)");
			MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x202, m_hRequester, 0,
				"instantmap register mapres fail ( null == m_cpInstantMapRes)");
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 515, "[MD] null == m_cpInstantMapRes");
		}
		InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, false);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x207, "MSG_REGISTERED_MAPRES. Request Destroy2 Msg.");
		m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
		N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_DESTROY2, 0, 0);
		break;
	case MSG_REQUEST_DESTROY2:
		m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x215, "MSG_REQUEST_DESTROY2. Request Destroy2 Msg.");
		N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_DESTROY2, 0, 0);
		break;
	case MSG_TIMER:
	{
		const unsigned long now = _time32(NULL);
		if (m_createTime != 0 && m_createTime < now && now - m_createTime > static_cast<unsigned long>(CInstantMapConfiguration::GetObj()->GetFirstScriptEventRunSecond()))
		{
			MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x226, m_hRequester, 0,
				"instantmap script first event timeout(%d / %d)", now - m_createTime,
				CInstantMapConfiguration::GetObj()->GetFirstScriptEventRunSecond());
			WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x205, m_hRequester, 0, "instantmap script first event timeout(%d / %d)", now - m_createTime, CInstantMapConfiguration::GetObj()->GetFirstScriptEventRunSecond());
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 551, "[instantmap] you check [/npcdata/DungeonList.txt]");
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 552,
				"\xc0\xce\xbd\xba\xc5\xcf\xc6\xae\xb8\xca \xc3\xb9\xb9\xf8\xc0\xe7 \xc0\xcc\xba\xa5\xc6\xae\xbd\xc7\xc7\xe0\xbd\xc3\xb0\xa3\xc0\xcc \xc3\xca\xb0\xfa \xb0\xc9\xb8\xb0\xbd\xc3\xb0\xa3(%d\xc3\xca)",
				now - m_createTime);
			m_createTime = 0;
			InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(m_hRequester, std::string(m_mapName), m_mapID, false);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 0x22c, "MSG_NONE2. Request Destroy2 Msg.");
			m_ProcFunc = &CInstantMapCtrl::ProcDestroy;
			N3MessageMgr::GetObj()->Post(GetMyID(), MSG_REQUEST_DESTROY2, 0, 0);
		}
		break;
	}
	case MSG_WORKER_RESPONSE:
		ProcCreate_WorkerThread_MSG_RESPONSE_WORK(reinterpret_cast<CIMWTWork*>(in_wParam));
		delete reinterpret_cast<CIMWTWork*>(in_wParam);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapctrl.cpp", 583,
			"myID(0x%X) m_State(%d) unknown message receive(Msg:0x%X) ", GetMyID(), m_State, in_Msg);
		break;
	}
}
