// CCountSummonMgr (ASB7, see the header).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "CCountSummonMgr.h"

#include "CharacterMgr.h"
#include "CZNPC2Msg.h"
#include "MapRes.h"
#include "MapResMgr.h"
#include "MonParameterMgr.h"
#include "NpcObj.h"
#include "NpcSvr.h"
#include "PACKET_NZ_NEWNPC.h"
#include "CMapInfoMgr.h"
#include "NLuaMonsterAIMgr.h"
#include "ThreadText.h"
#include <new>
#include <stdio.h>
#include <string.h>

struct CCountSummonEventPair
{
	const int first;
	std::vector<CCountSummonMgr::CountEventInfo> second;
	// OFFSET: 0x00422CAE
	// FUNCTION: fn_01059
	__declspec(dllexport) CCountSummonEventPair(CCountSummonEventPair&&) = default;
};

namespace std {
// OFFSET: 0x00422D00
// FUNCTION: fn_01060
template<>
vector<CCountSummonMgr::CountEventInfo>::vector(const vector& _Right)
	: _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal()))
{
	if (_Buy(_Right.size()))
	{
		_TRY_BEGIN
		this->_Mylast() = _Ucopy(_Right._Myfirst(), _Right._Mylast(), this->_Myfirst());
		_CATCH_ALL
		_Tidy();
		_RERAISE;
		_CATCH_END
	}
}
}

CCountSummonMgr* CCountSummonMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

// 0x423b77: (map, monster that appears, NPC, number of dead players, number of any monsters, number of listed monsters, position type,
// x, y, event only, { { monster, number }, ... })
// OFFSET: 0x00423B77
// FUNCTION: fn_01096
static int LuaGlueFunc_CountSummon_InsertMonsterInfo(lua_State* L)
{
	if (!lua_isstring(L, -11))
		LUA_RESULT(L, false, ThreadText("argment 1st is must string"));
	if (!lua_isstring(L, -10))
		LUA_RESULT(L, false, ThreadText("argment 2nd is must string"));
	if (!lua_isstring(L, -9))
		LUA_RESULT(L, false, ThreadText("argment 3rd is must string"));
	if (!lua_isnumber(L, -8))
		LUA_RESULT(L, false, ThreadText("argment 4th is must number"));
	if (!lua_isnumber(L, -7))
		LUA_RESULT(L, false, ThreadText("argment 5th is must number"));
	if (!lua_isnumber(L, -6))
		LUA_RESULT(L, false, ThreadText("argment 6th is must number"));
	if (!lua_isnumber(L, -5))
		LUA_RESULT(L, false, ThreadText("argment 7th is must number"));
	if (!lua_isnumber(L, -4))
		LUA_RESULT(L, false, ThreadText("argment 8th is must number"));
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, ThreadText("argment 9th is must number"));
	if (!lua_isboolean(L, -2))
		LUA_RESULT(L, false, ThreadText("argment 10th is must boolean"));
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, ThreadText("argment 11th is must table"));

	CCountSummonMgr::CountEventInfo event;
	int number = 1;
	for (;; ++number)
	{
		lua_pushinteger(L, number);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
			break;
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		const int job = g_monParameter.GetJobID(std::string(lua_tostring(L, -1)));
		lua_pop(L, 1);
		if (job == -1)
			LUA_RESULT(L, false, ThreadText("Invalid SpriteType"));
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		const unsigned short max = (unsigned short)(int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pop(L, 1);
		CCountSummonMgr::lcMob mob;
		mob.max = max;
		mob.count = 0;
		event.mobs.insert(std::pair<const int, CCountSummonMgr::lcMob>(job, mob));
	}
	lua_pop(L, 2);
	event.kindMax = (unsigned short)(number - 1);
	event.isEventOnly = lua_toboolean(L, -1) != 0;
	lua_pop(L, 1);
	event.yPos = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.xPos = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.positionType = (int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.listedMax = (unsigned short)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.allMax = (unsigned short)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.playerMax = (unsigned short)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	event.npcName = std::string(lua_tostring(L, -1));
	lua_pop(L, 1);
	event.mobName = std::string(lua_tostring(L, -1));
	lua_pop(L, 1);
	const std::string mapName = lua_tostring(L, -1);
	lua_pop(L, 1);

	CMapRes* mapRes = g_mapResMgr.GetMapRes(mapName.c_str());
	if (mapRes != NULL)  // a map of another zone is no error
		CCountSummonMgr::GetObj()->Insert(mapRes->m_mapID, event);
	LUA_RESULT(L, true, ThreadText("good"));
}

// OFFSET: 0x00422E79
// FUNCTION: fn_01063
CCountSummonMgr::CountEventInfo::CountEventInfo()
	: playerMax(0), playerCount(0), allMax(0), allCount(0), kindMax(0), kindCount(0), listedMax(0), listedCount(0),
	  positionType(0), xPos(-1), yPos(-1), isEventOnly(false), isSummoned(false)
{
}

// OFFSET: 0x00423074
// FUNCTION: fn_01070
CCountSummonMgr::CountEventInfo::~CountEventInfo()
{
}

// OFFSET: 0x00422D6B
// FUNCTION: fn_01061
CCountSummonMgr::CCountSummonMgr()
	: m_FileName("CountSummonEvent.lua"), m_bOK(true)
{
}

// OFFSET: 0x004232D7
// FUNCTION: fn_01077
bool CCountSummonMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CCountSummonMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK || !m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00423352
// FUNCTION: fn_01078
void CCountSummonMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0042336A
// FUNCTION: fn_01079
bool CCountSummonMgr::Init()
{
	if (LoadLuaFile() == false)
		return false;
	return true;
}

// OFFSET: 0x00423375
// FUNCTION: fn_01080
bool CCountSummonMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "CountSummon_InsertMonsterInfo", LuaGlueFunc_CountSummon_InsertMonsterInfo);
	if (luaL_loadfile(L, m_FileName.c_str()) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCountEvent::LoadLuaFile()", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCountEvent::LoadLuaFile()", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCountEvent::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CCountEvent::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CCountEvent::LoadLuaFile()", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00423178
// FUNCTION: fn_01074
void CCountSummonMgr::Insert(int in_MapID, const CountEventInfo& in_Event)
{
	std::map<int, std::vector<CountEventInfo> >::iterator found = m_Table.find(in_MapID);
	if (m_Table.end() == found)
	{
		std::vector<CountEventInfo> events;
		events.push_back(in_Event);
		m_Table.insert(std::map<int, std::vector<CountEventInfo> >::value_type(in_MapID, events));
	}
	else
		found->second.push_back(in_Event);
}

// OFFSET: 0x004234F2
// FUNCTION: fn_01081
void CCountSummonMgr::MobDead(int in_MapID, int in_Job, int in_xPos, int in_yPos)
{
	std::map<int, std::vector<CountEventInfo> >::iterator found = m_Table.find(in_MapID);
	if (m_Table.end() == found)
		return;
	for (std::vector<CountEventInfo>::iterator event = found->second.begin(); event != found->second.end(); ++event)
	{
		if (event->isSummoned == true)
		{
			if (in_Job == g_monParameter.GetJobID(event->mobName))
				Reset(*event);
			continue;
		}
		if (0 != event->allMax && Count(event->allCount, event->allMax, *event, in_xPos, in_yPos, in_MapID) == true)
			continue;
		std::map<int, lcMob>::iterator mob = event->mobs.find(in_Job);
		if (event->mobs.end() == mob)
			continue;
		if (0 != event->listedMax
			&& Count(event->listedCount, event->listedMax, *event, in_xPos, in_yPos, in_MapID) == true)
			continue;
		std::map<int, lcMob>::iterator info = mob;
		if (info->second.count + 1 == info->second.max
			&& Count(event->kindCount, event->kindMax, *event, in_xPos, in_yPos, in_MapID) == true)
			continue;
		++info->second.count;
	}
}

// OFFSET: 0x0042363B
// FUNCTION: fn_01082
void CCountSummonMgr::PlayerDead(int in_MapID, int in_xPos, int in_yPos)
{
	std::map<int, std::vector<CountEventInfo> >::iterator found = m_Table.find(in_MapID);
	if (m_Table.end() == found)
		return;
	for (std::vector<CountEventInfo>::iterator event = found->second.begin(); event != found->second.end(); ++event)
	{
		if (event->isSummoned != true && 0 != event->playerMax)
			Count(event->playerCount, event->playerMax, *event, in_xPos, in_yPos, in_MapID);
	}
}

// true: the event is over, nothing more is counted for this monster
// OFFSET: 0x0042320F
// FUNCTION: fn_01075
bool CCountSummonMgr::Count(unsigned short& inout_Count, unsigned short in_Max, CountEventInfo& in_Event, int in_xPos,
	int in_yPos, int in_MapID)
{
	if (inout_Count + 1 == in_Max)
	{
		if (in_Event.positionType == POSITION_LAST_DEAD)
		{
			in_Event.xPos = in_xPos;
			in_Event.yPos = in_yPos;
		}
		in_Event.isSummoned = Summon(in_Event.mobName, in_Event.npcName.c_str(), in_Event.positionType, in_Event.xPos,
			in_Event.yPos, in_MapID, in_Event.isEventOnly);
		if (in_Event.isEventOnly == true)
		{
			Reset(in_Event);
			return true;
		}
		if (!in_Event.isSummoned)
			return false;  // the count waits below the maximum until the summoning succeeds
	}
	++inout_Count;
	return in_Event.isSummoned;
}

// OFFSET: 0x00423293
// FUNCTION: fn_01076
void CCountSummonMgr::Reset(CountEventInfo& in_Event)
{
	in_Event.allCount = 0;
	in_Event.playerCount = 0;
	in_Event.kindCount = 0;
	in_Event.listedCount = 0;
	for (std::map<int, lcMob>::iterator mob = in_Event.mobs.begin(); mob != in_Event.mobs.end(); ++mob)
		mob->second.count = 0;
	in_Event.isSummoned = false;
}

// OFFSET: 0x004236A3
// FUNCTION: fn_01083
bool CCountSummonMgr::Summon(const std::string& in_MobName, const char* in_NpcName, const int& in_PositionType,
	int in_xPos, int in_yPos, int in_MapID, bool in_isEventOnly)
{
	if (strncmp(in_NpcName, "0", 2) != 0)
	{
		char label[16] = "CountSummon";
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CALLEVENT);
		msg.par1 = 6;
		msg.par2 = (int)label;
		CNpc* npc = g_npcSvr.GetNpcFromName(in_NpcName);
		if (npc == NULL)
			return false;
		g_npcSvr.SendMsg(0, npc->m_id, &msg);
	}
	if (!in_isEventOnly)
	{
		std::pair<bool, CMapInfo> info = CMapInfoMgr::GetObj()->GetMapInfo(in_MapID);
		if (!info.first)
			return false;
		CMapRes* mapRes = g_mapResMgr.GetMapRes(info.second.Name);
		if (mapRes == NULL)
			return false;
		int x = 0;
		int y = 0;
		switch (in_PositionType)
		{
		case POSITION_RANDOM:
			mapRes->GetRandomPos(x, y);
			break;
		case POSITION_LAST_DEAD:
		case POSITION_FIXED:
			x = in_xPos;
			y = in_yPos;
			break;
		default:
			mapRes->GetRandomPos(x, y);
			break;
		}

		PACKET_NZ_NEWNPC packet;
		memset(&packet, 0, sizeof(packet));
		packet.xPos = (short)x;
		packet.yPos = (short)y;
		packet.xSize = 0;
		packet.ySize = 0;
		packet.force = true;
		packet.spriteType = (short)g_monParameter.GetJobID(in_MobName);
		packet.direction = 0;
		packet.npcType = (unsigned char)g_monParameter.GetMonsterType(packet.spriteType);
		packet.RegenMinTime = 1;
		packet.RegenMaxTime = 1;
		packet.RegenType = 0;
		_snprintf_s(packet.mapName, sizeof(packet.mapName), _TRUNCATE, "%s", info.second.Name);
		const char* name = g_monParameter.GetMonsterName(packet.spriteType);
		if (name == NULL)
			return false;
		_snprintf_s(packet.NPCName, sizeof(packet.NPCName), _TRUNCATE, "%s", name);
		CCharacterMgr::GetObj()->AddNPC(&packet, 0, 0);
	}
	return true;
}
