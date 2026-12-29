// CDynamicNpcMgr, CPCDynamicNpc (see CDynamicNpcMgr.h), ASB7 0x6fd846-0x6ffa00. An NPC that nobody uses leaves after
// 60 s. A name is called by the script command callDynamicNPC and by the client's packet 0xa16; the answer to a call
// that fails is 0xa17. LoadLuaFile's messages are Gravity's.
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include "AegisBuilds.h"
#include "ExpParameter.h"
#include "CDynamicNpcMgr.h"

#include <algorithm>
#include <memory>
#include <new>
#include <stdio.h>
#include <vector>
#include "PC.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "CStaticNPCAIDGenerator.h"
#include "MapRes.h"
#include "NpcMgr.h"
#include "NpcSvr.h"
#include "PACKET_NZ_NEWNPC.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "NLuaMonsterAIMgr.h"

namespace
{
const unsigned long TASK_DYNAMIC_NPC = 0x75;  // name ours
const unsigned long UNUSED_TIME = 60000;
const int MAX_CALLED_NPC = 10;

class CRandomPred  // the name in the RTTI
{
public:
	CRandomPred() {}
	// OFFSET: 0x006FDA75
	// FUNCTION: fn_19181
	virtual ~CRandomPred() {}
	int operator()(int in_Count) const
	{
		const unsigned int random = GetServerRandom(0, 20000);
		if (random != 0)
			return random % in_Count;
		return 0;
	}
};

class CStaticNPCAID
{
public:
	explicit CStaticNPCAID(int in_AID) : m_aid(in_AID) {}
	virtual ~CStaticNPCAID() { CStaticNPCAIDGenerator::GetObj()->Free(m_aid); }
	int m_aid;
};

// each second: the NPC goes when its player is gone, or when nobody has used it for 60 s (0x6fda7c)
class CTask_DYNAMIC_NPC : public ActorScheduler::CTask
{
public:
	CTask_DYNAMIC_NPC(unsigned long in_OwnerAID)
		: CTask(TASK_DYNAMIC_NPC, timeGetTime()), m_ownerAID(in_OwnerAID)
	{
		m_lastUseTime = m_Time = timeGetTime();
	}
	virtual ~CTask_DYNAMIC_NPC() {}

	virtual bool operator()(CActor* in_cpActor);

private:
	const unsigned long m_ownerAID;  // +0xc
	unsigned long m_lastUseTime;  // +0x10
};

// OFFSET: 0x006FDA7C
// FUNCTION: fn_19182
bool CTask_DYNAMIC_NPC::operator()(CActor* in_cpActor)
{
	if (in_cpActor == NULL || in_cpActor->GetType() != NPC_EVT_TYPE)
		return true;
	CNPC* npc = static_cast<CNPC*>(in_cpActor);
	CPC* owner = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerAID, PC_TYPE);
	if (owner == NULL || !owner->m_dynamicNpc.IsMine(npc->GetAccountID()))
	{
		g_npcSvr.m_staticNpcMgr.Delete(npc->GetAccountID());
		npc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npc(non player character)\\dynamicnpc\\cpcdynamicnpc.cpp", 0x5d, 4, timeGetTime());
		return true;
	}
	if (!npc->m_isDynamicInUse)
	{
		if (timeGetTime() - m_lastUseTime > UNUSED_TIME)
		{
#pragma pack(push, 1)
			struct { short PacketType; unsigned long GID; unsigned char type; } vanish = {0};
#pragma pack(pop)
			vanish.PacketType = HEADER_ZC_NOTIFY_VANISH;
			vanish.GID = npc->GetAccountID();
			vanish.type = 2;
			owner->Send(sizeof(vanish), (const char*)&vanish);
			owner->m_dynamicNpc.Erase(npc->GetAccountID());
			g_npcSvr.m_staticNpcMgr.Delete(npc->GetAccountID());
			npc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npc(non player character)\\dynamicnpc\\cpcdynamicnpc.cpp", 0x75, 4, timeGetTime());
			return true;
		}
	}
	else
	{
		m_lastUseTime = timeGetTime();
	}
	m_Time += 1000;
	return false;
}

// OFFSET: 0x006FF444
// FUNCTION: fn_19236
const char* FormatText(const char* in_Format, ...)
{
	// GLOBAL: gl_03467
	static char buffer[2048];
	va_list va;
	va_start(va, in_Format);
	_vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_Format, va);
	va_end(va);
	return buffer;
}
}

// OFFSET: 0x006FDA32
// FUNCTION: fn_19180
CPCDynamicNpc::~CPCDynamicNpc()
{
}

// GLOBAL: gl_00169
CDynamicNpcMgr* CDynamicNpcMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

// OFFSET: 0x006FF81D
// FUNCTION: fn_19255
extern "C" int LuaGlueFunc_InsertDynamicCreateNPCName(lua_State* L)  // 0x6ff81d
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, FormatText("argment 1 is must string"));
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, FormatText("argment 2 is must string"));
	const std::string callName = lua_tostring(L, -2);
	const std::string npcName = lua_tostring(L, -1);
	if (!CDynamicNpcMgr::GetObj()->InsertName(callName, npcName))
		LUA_RESULT(L, false, FormatText("insert fail"));
	LUA_RESULT(L, true, FormatText("good"));
}

// OFFSET: 0x006FEC9E
// FUNCTION: fn_19216
CDynamicNpcMgr::CDynamicNpcMgr()
{
	m_bOK = true;
}

// OFFSET: 0x006FF00C
// FUNCTION: fn_19228
bool CDynamicNpcMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CDynamicNpcMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006FF08B
// FUNCTION: fn_19229
void CDynamicNpcMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006FF338
// FUNCTION: fn_19235
bool CDynamicNpcMgr::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertDynamicCreateNPCName", ::LuaGlueFunc_InsertDynamicCreateNPCName);

	if (luaL_loadfile(luaState, "DynamicNPC.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, DynamicNPC.lua", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "failed lua_pcall(LuaState, 0, 0, 0)", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_pcall(LuaState,0,1,0)", NULL, MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> second return value is not string...", "luaL_loadfile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_toboolean(LuaState, -1)", NULL, MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x006FF0A3
// FUNCTION: fn_19230
std::pair<bool, std::string> CDynamicNpcMgr::GetNpcName(const std::string& in_CallName) const
{
	stdext::hash_map<std::string, std::string>::const_iterator it = m_names.find(in_CallName);
	if (it != m_names.end())
		return std::make_pair(true, it->second);
	return std::make_pair(false, "unknown");
}

// OFFSET: 0x006FF111
// FUNCTION: fn_19231
std::pair<bool, NpcSvrNpcInfo> CDynamicNpcMgr::GetInfo(const std::string& in_NpcName) const
{
	static const NpcSvrNpcInfo NONE;  // 0x97f7d0
	stdext::hash_map<std::string, NpcSvrNpcInfo>::const_iterator it = m_infos.find(in_NpcName);
	if (it == m_infos.end())
		return std::make_pair(false, NONE);
	return std::make_pair(true, it->second);
}

// OFFSET: 0x006FF1DC
// FUNCTION: fn_19232
unsigned long CDynamicNpcMgr::GetTemplateAID(const std::string& in_NpcName) const
{
	stdext::hash_map<std::string, unsigned long>::const_iterator it = m_templateAIDs.find(in_NpcName);
	if (it == m_templateAIDs.end())
		return 0;
	return it->second;
}

// OFFSET: 0x006FF205
// FUNCTION: fn_19233
bool CDynamicNpcMgr::InsertName(std::string in_CallName, std::string in_NpcName)
{
	return m_names.insert(stdext::hash_map<std::string, std::string>::value_type(in_CallName, in_NpcName)).second;
}

// OFFSET: 0x006FF26D
// FUNCTION: fn_19234
bool CDynamicNpcMgr::InsertInfo(const std::string in_NpcName, const unsigned long in_AID, const NpcSvrNpcInfo in_Info)
{
	stdext::hash_map<std::string, NpcSvrNpcInfo>::iterator it = m_infos.find(in_NpcName);
	if (it != m_infos.end())
		return false;
	m_infos.insert(stdext::hash_map<std::string, NpcSvrNpcInfo>::value_type(in_NpcName, in_Info));
	m_templateAIDs.insert(stdext::hash_map<std::string, unsigned long>::value_type(in_NpcName, in_AID));
	return true;
}

// OFFSET: 0x006FF7EB
// FUNCTION: fn_19254
bool CDynamicNpcMgr::IsDynamic(const std::string& in_NpcName) const
{
	for (stdext::hash_map<std::string, std::string>::const_iterator it = m_names.begin(); it != m_names.end(); ++it)
	{
		if (it->second.compare(in_NpcName) == 0)
			return true;
	}
	return false;
}

// OFFSET: 0x006FE3C0
// FUNCTION: fn_19190
void CPCDynamicNpc::Clear()
{
	m_owner = NULL;
	m_npcs.clear();
}

// OFFSET: 0x006FE3C9
// FUNCTION: fn_19191
bool CPCDynamicNpc::IsMine(unsigned long in_AID) const
{
	return m_npcs.end() != m_npcs.find(in_AID);
}

// OFFSET: 0x006FE3F0
// FUNCTION: fn_19192
bool CPCDynamicNpc::IsCalled(std::string in_NpcName) const
{
	for (std::map<unsigned long, std::string>::const_iterator it = m_npcs.begin(); it != m_npcs.end(); ++it)
	{
		const std::string& name = it->second;
		if (strcmp(name.c_str(), in_NpcName.c_str()) == 0)
			return true;
	}
	return false;
}

// OFFSET: 0x006FE136
// FUNCTION: fn_19188
void CPCDynamicNpc::Erase(unsigned long in_AID)
{
	std::map<unsigned long, std::string>::iterator it = m_npcs.find(in_AID);
	if (m_npcs.end() != it)
		m_npcs.erase(it);
}

// OFFSET: 0x006FDC10
// FUNCTION: fn_19185
bool CPCDynamicNpc::SetInUse(unsigned long in_AID)
{
	if (!m_owner->m_dynamicNpc.IsMine(in_AID))
		return false;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, NPC_TYPE);
	if (npc == NULL)
		return false;
	if (npc->m_isDynamic == true)
		npc->m_isDynamicInUse = true;
	return true;
}

// OFFSET: 0x006FE45A
// FUNCTION: fn_19193
bool CPCDynamicNpc::ClearInUse(unsigned long in_AID)
{
	if (!m_owner->m_dynamicNpc.IsMine(in_AID))
		return false;
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, NPC_TYPE);
	if (npc == NULL)
		return false;
	if (npc->m_isDynamic == true)
		npc->m_isDynamicInUse = false;
	return true;
}

namespace
{
struct CELL
{
	int xPos;
	int yPos;
	CELL() {}
	CELL(int in_xPos, int in_yPos) : xPos(in_xPos), yPos(in_yPos) {}
	CELL& operator=(const CELL& in_other) { xPos = in_other.xPos; yPos = in_other.yPos; return *this; }
	bool operator==(const CELL& in_other) const { return in_other.xPos == xPos && in_other.yPos == yPos; }
};
}

// OFFSET: 0x006FE168
// FUNCTION: fn_19189
CPCDynamicNpc::PLACE CPCDynamicNpc::GetPlace(int in_xPos, int in_yPos)
{
	std::vector<CELL> places;
	for (int dx = -2; dx <= 2; ++dx)
	{
		for (int dy = -2; dy <= 2; ++dy)
		{
			if (m_owner->m_mapRes->IsDirectPath2(in_xPos, in_yPos, in_xPos + dx, in_yPos + dy, 1))
			{
				CELL place;
				place.xPos = in_xPos + dx;
				place.yPos = in_yPos + dy;
				places.push_back(place);
			}
		}
	}

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_owner->m_mapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, 2, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* character = *it;
			if (character == NULL)
				continue;
			int xPos = 0;
			int yPos = 0;
			character->GetParameterValue(VAR_CURXPOS, xPos);
			character->GetParameterValue(VAR_CURYPOS, yPos);
			std::vector<CELL>::iterator found = std::find(places.begin(), places.end(), CELL(xPos, yPos));
			if (found != places.end())
				places.erase(found);
		}
	}

	if (places.empty())
	{
		PLACE place;
		place.xPos = in_xPos;
		place.yPos = in_yPos;
		return place;
	}
	std::random_shuffle(places.begin(), places.end(), CRandomPred());
	PLACE place;
	place.xPos = places[0].xPos;
	place.yPos = places[0].yPos;
	return place;
}

// OFFSET: 0x006FDD7A
// FUNCTION: fn_19187
int CPCDynamicNpc::Call(std::string in_NpcName)
{
	if ((int)m_npcs.size() >= MAX_CALLED_NPC)
		return RESULT_TOO_MANY;
	if (!CDynamicNpcMgr::GetObj()->IsDynamic(in_NpcName))
		return RESULT_NOT_DYNAMIC;
	if (IsCalled(in_NpcName) == true)
		return RESULT_ALREADY_CALLED;
	const unsigned long templateAID = CDynamicNpcMgr::GetObj()->GetTemplateAID(in_NpcName);
	if (templateAID == 0)
		return RESULT_FAIL;

	int xPos = 0;
	int yPos = 0;
	m_owner->GetParameterValue(VAR_CURXPOS, xPos);
	m_owner->GetParameterValue(VAR_CURYPOS, yPos);
	const PLACE place = GetPlace(xPos, yPos);

	const std::pair<bool, NpcSvrNpcInfo> found = CDynamicNpcMgr::GetObj()->GetInfo(in_NpcName);
	if (!found.first)
		return RESULT_FAIL;
	NpcSvrNpcInfo info = found.second;
	info.zone = m_owner->GetMapName();
	info.x = place.xPos;
	info.y = place.yPos;

	CNpc* source = g_npcSvr.m_staticNpcMgr.Get(templateAID);
	if (source == NULL)
		return RESULT_FAIL;
	CStaticNPCAID aid(CStaticNPCAIDGenerator::GetObj()->Alloc());
	CNpc* npc = g_npcSvr.m_staticNpcMgr.Add(aid.m_aid);
	if (npc == NULL)
		return RESULT_FAIL;
	npc->SetInfo(aid.m_aid, &info);
	npc->m_OnInit = true;
	npc->CopyScript(*source);

	PACKET_NZ_NEWNPC packet;
	memset(&packet, 0, sizeof(packet));
	packet.NAID = aid.m_aid;
	packet.npcType = (unsigned char)info.type;
	packet.xPos = (short)(info.x + info.dx);
	packet.yPos = (short)(info.y + info.dy);
	packet.spriteType = (short)info.sprite;
	packet.direction = (char)info.direction;
	packet.RegenMinTime = info.regenMin;
	packet.RegenMaxTime = info.regenMax;
	packet.RegenType = info.regenType;
	packet.xSize = 0;
	packet.ySize = 0;
	packet.force = false;
	packet.isDynamic = true;
	_snprintf_s(packet.NPCName, sizeof(packet.NPCName), _TRUNCATE, "%s", info.name.c_str());
	memcpy_s(packet.mapName, sizeof(packet.mapName), m_owner->GetMapName(), 16);
	packet.mapName[15] = 0;

	m_npcs.insert(std::map<unsigned long, std::string>::value_type(packet.NAID, in_NpcName));  // stays when AddNPC fails
	CNPC* actor = CCharacterMgr::GetObj()->AddNPC(&packet, 0, 0);
	if (actor == NULL)
	{
		g_npcSvr.m_staticNpcMgr.Delete(aid.m_aid);
		return RESULT_FAIL;
	}
	actor->m_characterInfo.IsRegen = 0;
	actor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_DYNAMIC_NPC(m_owner->GetAccountID())));
	aid.m_aid = 0;
	return RESULT_OK;
}
