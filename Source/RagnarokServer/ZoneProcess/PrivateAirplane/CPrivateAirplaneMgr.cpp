// CPrivateAirplaneMgr (ASB7, see the header).
#include "../PC.h"  // first: winsock2.h before windows.h
#include "CPrivateAirplaneMgr.h"
#include "ZoneEnums.h"
#include "../CharacterMgr.h"
#include "../ITPMgr.h"
#include "../ItemLog.h"
#include "../MapRes.h"
#include "../../shared/CMapInfoMgr.h"
#include "../../../common/luautility/NLuaState.h"
#include "../../shared/ThreadText.h"
#include <new>
#include <stdio.h>

extern CITPMgr g_itpMgr;
#include "AdvancedDBLog/LogDBWorks.h"

CPrivateAirplaneMgr* CPrivateAirplaneMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

// OFFSET: 0x0070E40F
// FUNCTION: fn_19667
static int LuaGlueFunc_InsertStartableMap(lua_State* L)  // 0x70e40f
{
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "[InsertStartableMap] argument 1st is must string");
	const std::string mapName = lua_tostring(L, -1) + std::string(".gat");  // the scripts leave out .gat
	if (CMapInfoMgr::GetObj()->GetMapID(mapName.c_str()) == -1)
		LUA_RESULT(L, false, ThreadText("[InsertStartableMap] Check MapName : %s", mapName.c_str()));
	CPrivateAirplaneMgr::GetObj()->InsertStartableMap(mapName);
	LUA_RESULT(L, true, "good");
}

// OFFSET: 0x0070E2F1
// FUNCTION: fn_19666
static int LuaGlueFunc_InsertEndableMap(lua_State* L)  // 0x70e2f1
{
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "[InsertEndableMap] argument 1st is must string");
	const std::string mapName = lua_tostring(L, -1) + std::string(".gat");  // the scripts leave out .gat
	if (CMapInfoMgr::GetObj()->GetMapID(mapName.c_str()) == -1)
		LUA_RESULT(L, false, ThreadText("[InsertEndableMap] Check MapName : %s", mapName.c_str()));
	CPrivateAirplaneMgr::GetObj()->InsertEndableMap(mapName);
	LUA_RESULT(L, true, "good");
}

// (item number, item name): the two must agree
// OFFSET: 0x0070E1D3
// FUNCTION: fn_19665
static int LuaGlueFunc_InsertNeedItem(lua_State* L)  // 0x70e1d3
{
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "[InsertNeedItem] argument 1st is must number")
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "[InsertNeedItem] argument 2nd is must string")
	const int ITID = (int)lua_tonumber(L, -2);
	if (ITID == 0)
		LUA_RESULT(L, false, ThreadText("[InsertNeedItem] Check ITID : %d", ITID));
	const std::string name = lua_tostring(L, -1);
	if (ITID != g_itpMgr.GetITID(name.c_str()))
		LUA_RESULT(L, false, ThreadText("[InsertNeedItem] Check ItemName : %s", name.c_str()))
	CPrivateAirplaneMgr::GetObj()->InsertNeedItem(ITID);
	LUA_RESULT(L, true, "good")
}

// OFFSET: 0x0070DB8C
// FUNCTION: fn_19650
CPrivateAirplaneMgr::CPrivateAirplaneMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0070DE87
// FUNCTION: fn_19654
bool CPrivateAirplaneMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CPrivateAirplaneMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void CPrivateAirplaneMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0070DF1E
// FUNCTION: fn_19656
bool CPrivateAirplaneMgr::Init()
{
	if (LoadLuaFile() == false)
		return false;
	return true;
}

// OFFSET: 0x0070E061
// FUNCTION: fn_19663
bool CPrivateAirplaneMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertStartableMap", LuaGlueFunc_InsertStartableMap);
	lua_register(L, "InsertEndableMap", LuaGlueFunc_InsertEndableMap);
	lua_register(L, "InsertNeedItem", LuaGlueFunc_InsertNeedItem);

	if (luaL_loadfile(L, "PrivateAirplane.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPrivateAirplaneMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPrivateAirplaneMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPrivateAirplaneMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CPrivateAirplaneMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CPrivateAirplaneMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0070DF80
// FUNCTION: fn_19659
void CPrivateAirplaneMgr::InsertStartableMap(std::string in_MapName)
{
	m_StartableMap.insert(in_MapName);
}

// OFFSET: 0x0070DF29
// FUNCTION: fn_19657
void CPrivateAirplaneMgr::InsertEndableMap(std::string in_MapName)
{
	m_EndableMap.insert(in_MapName);
}

// OFFSET: 0x0070DF62
// FUNCTION: fn_19658
void CPrivateAirplaneMgr::InsertNeedItem(int in_ITID)
{
	m_NeedItem.insert(in_ITID);
}

// OFFSET: 0x0070E022
// FUNCTION: fn_19662
bool CPrivateAirplaneMgr::IsStartableMap(std::string in_MapName) const
{
	if (m_StartableMap.find(in_MapName) == m_StartableMap.end())
		return false;
	return true;
}

// OFFSET: 0x0070DFB9
// FUNCTION: fn_19660
bool CPrivateAirplaneMgr::IsEndableMap(std::string in_MapName) const
{
	if (m_EndableMap.find(in_MapName) == m_EndableMap.end())
		return false;
	return true;
}

// OFFSET: 0x0070DFF8
// FUNCTION: fn_19661
bool CPrivateAirplaneMgr::IsNeedItem(int in_ITID) const
{
	std::set<int>::const_iterator iter = m_NeedItem.find(in_ITID);
	return iter != m_NeedItem.end();
}

// OFFSET: 0x0070E1AF
// FUNCTION: fn_19664
void CPrivateAirplaneMgr::SendResult(CPC* in_pPC, int in_Result)
{
#pragma pack(push, 1)
	struct { short PacketType; int result; } packet;
#pragma pack(pop)
	packet.PacketType = 0xa4a;
	packet.result = in_Result;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0070DC73
// FUNCTION: fn_19653
void CPrivateAirplaneMgr::Use(CPC* in_pPC, std::string in_MapName, int in_ITID)
{
	if (in_pPC == NULL)
		return;
	if (in_pPC->GetOpenWindows(0x3fffff0) != 0 || in_pPC->GetState() == CHARACTER_STATE_DEAD  // dead
		|| in_pPC->GetEffective(EFST_NOACTION_WAIT, 0) != 0)  // EFST_NOACTION_WAIT
	{
		SendResult(in_pPC, RESULT_BUSY);
		return;
	}
	if (!IsStartableMap(in_pPC->GetMapName()))
	{
		SendResult(in_pPC, RESULT_BAD_START);
		return;
	}
	if (NULL == in_MapName.data() || !IsEndableMap(in_MapName))
	{
		SendResult(in_pPC, RESULT_BAD_DESTINATION);
		return;
	}
	if (strcmp(in_pPC->GetMapName(), in_MapName.c_str()) == 0)
	{
		SendResult(in_pPC, RESULT_BAD_DESTINATION);
		return;
	}
	if (!IsNeedItem(in_ITID))
	{
		SendResult(in_pPC, RESULT_NO_ITEM);
		return;
	}
	if (in_pPC->ConsumeItem((ITEMID)in_ITID, 1, NULL, 0) == 0)
	{
		SendResult(in_pPC, RESULT_NO_ITEM);
		return;
	}
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		CITP* itp = g_itpMgr.GetITP((ITEMID)in_ITID);
		if (itp != NULL && itemLogDB->SetCITPLog(0x4b, in_pPC, NULL, itp, 0, -1))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}

	SendResult(in_pPC, RESULT_OK);
	struct { unsigned long aid; short x; short y; char map[0x10]; } move = { 0 };  // the CM_MAPMOVE parameter: anywhere on the map
	memcpy_s(move.map, sizeof(move.map), in_MapName.c_str(), sizeof(move.map));
	CCharacterMgr::GetObj()->SendMsg(in_pPC, in_pPC, 2 /* CM_MAPMOVE */, (int)&move, 3, 0, MSGpar::CVar());
}
