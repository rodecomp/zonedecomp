// NLuaMonsterAIGlueFunc: the C functions NLuaMonsterAIMgr registers for the monster AI scripts (m_LuaGlueFuncTable).
// Every function takes the Lua state, reads its arguments with lua_tointeger and finds the NPC through the character
// manager by account id. Skill, IsRechargeTime, Attack, Trace, SummaryUpdate, GetAttackRange and Move yield to the
// script (lua_yield); the others return their results.
#include "stdafx.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "NPC.h"
#include "NpcMob.h"
#include "NPCSkill.h"
#include "NpcSvr.h"
#include "NPCStateUpdater.h"
#include "NLuaMonsterAI.h"
#include "NLuaMonsterAIMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "NeighborCache.h"
#include <string>
#include "SkillTypeInfoMgr.h"
#include "PC.h"
#include "Item.h"
#include "MapResMgr.h"
#include "CMapInfoMgr.h"
#include "MonParameterMgr.h"
#include "CStaticNPCAIDGenerator.h"
#include "PACKET_NZ_NEWNPC.h"
#include "ZoneProcessStuff.h"
#include <vector>
#include <set>
#include "PCPacketHandlerPackets.h"
#include "ZoneEnums.h"
#include <timeapi.h>
#include <string.h>

#define g_characterMgr (*InstanceCCharacterMgr())

// CNPC::OnMove is protected (NPC.h's svc46 additions befriend this)
struct AegisSvc46Glue
{
	static __forceinline int RevengeEnemy(CNPC* npc, CCharacter* target)
	{
		return npc->m_npcStateUpdater.OnRevengeEnemy(target);
	}
	static __forceinline int Move(CNPC* npc, PACKET_CZ_REQUEST_MOVE* packet)
	{
		return npc->OnMove(packet);
	}
	static __forceinline void Revival(CNPC* npc)
	{
		npc->m_npcStateUpdater.OnRevival(0);
	}
	static __forceinline const char* ItemName(CItem* item)
	{
		return item->m_itemInfo.name;
	}
	static __forceinline void SetAIApp(CNPC* npc, int app)
	{
		static_cast<CNpcMob*>(npc)->m_SvrScriptAppID = app;
	}
};

// the TELEPORT message (no source in the base build's headers): the script gets its two numbers and its text
struct AegisSvc46NMSG_TELEPORT : public LuaMonsterAIStuff::NMSG
{
	int m_a;
	int m_b;
	const char* m_text;
};

// the colour table {R=, G=, B=} at stack index 2, as 0xBBGGRR
// OFFSET: 0x0073CC64
// FUNCTION: fn_20935
__declspec(noinline) int mylua_tocolor(lua_State* L, int in_Index)
{
	lua_pushstring(L, "R");
	lua_gettable(L, in_Index);
	int r = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	lua_pushstring(L, "G");
	lua_gettable(L, in_Index);
	int g = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	lua_pushstring(L, "B");
	lua_gettable(L, in_Index);
	int b = (int)lua_tonumber(L, -1);
	lua_settop(L, -2);
	return (((b << 8) + g) << 8) + r;
}

// the account id PutMob holds for the new NPC; it goes back to the pool when the call ends
class CStaticNPCAID
{
public:
	CStaticNPCAID(int aid) : m_aid(aid) {}
	virtual ~CStaticNPCAID() { CStaticNPCAIDGenerator::GetObj()->Free(m_aid); }
	int m_aid;
};

extern "C"
{
// OFFSET: 0x0073D654
// FUNCTION: fn_20949
int LuaGlueFunc_IsTarget(lua_State* L)
{
	unsigned long a = lua_tointeger(L, 1);
	unsigned long b = lua_tointeger(L, 2);
	unsigned long flag = lua_tointeger(L, 3);
	CCharacter* self = g_characterMgr.FastFindCharacter(a);
	if (self != NULL && self->GetState() != CHARACTER_STATE_DEAD)
	{
		CCharacter* target = g_characterMgr.FastFindCharacter(b);
		if (target != NULL)
		{
			if (target->GetState() == CHARACTER_STATE_DEAD && (target->GetEffective(EFST_TRICKDEAD, 0) == 0 || (flag & 2) == 0))
				goto out;
			int value = 0;
			target->GetParameterValue(VAR_EFFECTSTATE, value);
			if (value & 0x40)
				goto out;
			if ((value & 4) && !(flag & 1))
				goto out;
			if ((value & 2) && !(flag & 4))
				goto out;
			if (target->GetEffective(EFST_CAMOUFLAGE, 0) != 0 && !(flag & 8))
				goto out;
			lua_pushboolean(L, target->IsTarget(self, 0));
			return 1;
		}
	}
out:
	lua_pushboolean(L, 0);
	return 1;
}

// OFFSET: 0x0073DCE9
// FUNCTION: fn_20953
int LuaGlueFunc_Skill(lua_State* L)
{
	unsigned long id = lua_tointeger(L, 1);
	int target = lua_tointeger(L, 2);
	const char* name = lua_tolstring(L, 3, 0);
	unsigned short skill = g_skillTypeInfoMgr.GetSKID(name);
	CNPC* npc = (CNPC*)g_characterMgr.FastFindCharacter(id);
	if (npc != NULL && npc->GetState() != CHARACTER_STATE_DEAD)
		npc->m_npcSkill.ForceUseSkill(target, skill, 1, 1000, 0);  // ASB7 0x73dd4a
	return lua_yield(L, 0);
}

// OFFSET: 0x0073D54E
// FUNCTION: fn_20947
int LuaGlueFunc_IsRechargeTime(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (npc == NULL || npc->GetState() == CHARACTER_STATE_DEAD || npc->IsRechargeTime() == 0)
	{
		lua_pushboolean(L, 0);
		return lua_yield(L, 1);
	}
	lua_pushboolean(L, 1);
	return lua_yield(L, 1);
}

// OFFSET: 0x0073CD0B
// FUNCTION: fn_20936
int LuaGlueFunc_Attack(lua_State* L)
{
	unsigned long a = lua_tointeger(L, 1);
	unsigned long b = lua_tointeger(L, 2);
	CNPC* npc = (CNPC*)g_characterMgr.FastFindCharacter(a);
	if (npc != NULL && npc->GetState() != CHARACTER_STATE_DEAD)
	{
		CCharacter* target = g_characterMgr.FastFindCharacter(b);
		if (target != NULL)
			AegisSvc46Glue::RevengeEnemy(npc, target);
	}
	return lua_yield(L, 0);
}

int LuaGlueFunc_Trace(lua_State* L)
{
	lua_tolstring(L, 1, 0);
	return lua_yield(L, 0);
}

// OFFSET: 0x0073DD6D
// FUNCTION: fn_20954
int LuaGlueFunc_SummaryUpdate(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (npc != NULL)
	{
		lua_pushinteger(L, timeGetTime());
		lua_pushinteger(L, npc->m_pathInfo.m_moveInfo.xPos);
		lua_pushinteger(L, npc->m_pathInfo.m_moveInfo.yPos);
		lua_pushinteger(L, npc->m_currentState);
		lua_pushinteger(L, npc->m_pathInfo.m_moveInfo.state);
		return lua_yield(L, 5);
	}
	lua_pushinteger(L, timeGetTime());
	lua_pushinteger(L, 0);
	lua_pushinteger(L, 0);
	lua_pushinteger(L, 0);
	lua_pushinteger(L, 0);
	return lua_yield(L, 5);
}

// OFFSET: 0x0073CFF1
// FUNCTION: fn_20941
int LuaGlueFunc_GetAttackRange(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (npc != NULL)
	{
		lua_pushinteger(L, npc->m_characterInfo.attackRange);
		return lua_yield(L, 1);
	}
	lua_pushinteger(L, -1);
	return lua_yield(L, 1);
}

// OFFSET: 0x0073D747
// FUNCTION: fn_20950
int LuaGlueFunc_Move(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	const int x = lua_tointeger(L, 2);
	const int y = lua_tointeger(L, 3);
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (npc == NULL || npc->GetState() == CHARACTER_STATE_DEAD)
	{
		lua_pushboolean(L, 0);
		return lua_yield(L, 1);
	}
	PACKET_CZ_REQUEST_MOVE packet = { 0 };
	packet.dest[0] = (unsigned char)(x >> 2);
	packet.dest[1] = (unsigned char)((x << 6) | ((y >> 4) & 0x3f));
	packet.dest[2] = (unsigned char)(y << 4);
	if (AegisSvc46Glue::Move(npc, &packet) == 0)
	{
		lua_pushboolean(L, 0);
		return lua_yield(L, 1);
	}
	lua_pushboolean(L, 1);
	return lua_yield(L, 1);
}

// OFFSET: 0x0073D032
// FUNCTION: fn_20942
int LuaGlueFunc_GetCurPos(lua_State* L)
{
	int a = lua_tointeger(L, 1);
	int b = lua_tointeger(L, 2);
	CCharacter* c1 = g_characterMgr.FastFindCharacter(a);
	if (c1 != NULL)
	{
		CCharacter* c2 = g_characterMgr.FastFindCharacter(b);
		if (c2 != NULL && c1->m_mapRes == c2->m_mapRes)
		{
			int x = 0;
			int y = 0;
			c2->GetParameterValue(VAR_CURXPOS, x);
			c2->GetParameterValue(VAR_CURYPOS, y);
			lua_pushinteger(L, x);
			lua_pushinteger(L, y);
			return lua_yield(L, 2);
		}
	}
	lua_pushinteger(L, 0);
	lua_pushinteger(L, 0);
	return lua_yield(L, 2);
}

// OFFSET: 0x0073DC96
// FUNCTION: fn_20952
int LuaGlueFunc_Revival(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CNPC* ch = (CNPC*)CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch == NULL)
		return lua_yield(L, 0);
	if (ch->GetState() == CHARACTER_STATE_DEAD || ch->m_currentState == DEAD_ST)
		AegisSvc46Glue::Revival(ch);
	return lua_yield(L, 0);
}

// OFFSET: 0x0073CEDB
// FUNCTION: fn_20940
int LuaGlueFunc_GetAsyncMsg(lua_State* L)
{
	int id = lua_tointeger(L, 1);
	NLuaMonsterAI* ai = NLuaMonsterAIMgr::GetObj()->GetAppPtr(id);
	if (ai == NULL)
		return lua_yield(L, 0);
	std::pair<bool, std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> > msg = ai->GetAsyncMsg();
	if (!msg.first)
		return lua_yield(L, 0);
	LuaMonsterAIStuff::NMSG* m = msg.second.get();
	switch (m->GetMSGID())
	{
	case LuaMonsterAIStuff::MSGID_ATTACKED:
	{
		LuaMonsterAIStuff::NMSG_ATTACKED* a = (LuaMonsterAIStuff::NMSG_ATTACKED*)m;
		lua_pushinteger(L, 1);
		lua_pushinteger(L, a->m_AID);
		lua_pushinteger(L, a->m_Damage);
		return lua_yield(L, 3);
	}
	case LuaMonsterAIStuff::MSGID_DEAD:
	{
		LuaMonsterAIStuff::NMSG_DEAD* d = (LuaMonsterAIStuff::NMSG_DEAD*)m;
		lua_pushinteger(L, 2);
		lua_pushinteger(L, d->m_AID);
		return lua_yield(L, 2);
	}
	case LuaMonsterAIStuff::MSGID_LOG:
		lua_pushinteger(L, 3);
		return lua_yield(L, 1);
	case LuaMonsterAIStuff::MSGID_TELEPORT:
	{
		AegisSvc46NMSG_TELEPORT* t = (AegisSvc46NMSG_TELEPORT*)m;
		lua_pushinteger(L, 4);
		lua_pushinteger(L, t->m_a);
		lua_pushinteger(L, t->m_b);
		lua_pushstring(L, t->m_text);
		return lua_yield(L, 4);
	}
	}
	return lua_yield(L, 0);
}

// OFFSET: 0x0073D0D9
// FUNCTION: fn_20943
int LuaGlueFunc_GetNeighborNum(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch != NULL)
	{
		lua_pushinteger(L, ch->m_neighborCache.GetNum());
		return lua_yield(L, 1);
	}
	lua_pushinteger(L, 0);
	return lua_yield(L, 1);
}

int LuaGlueFunc_timeGetTime(lua_State* L)
{
	lua_pushinteger(L, timeGetTime());
	return 1;
}

// OFFSET: 0x0073CDE0
// FUNCTION: fn_20938
int LuaGlueFunc_DebugMsg(lua_State* L)
{
	int id = lua_tointeger(L, 1);
	const char* text = lua_tolstring(L, 2, NULL);
	CCharacter* ch = g_characterMgr.FastFindCharacter(id);
	if (ch->GetType() != NPC_MOB_TYPE)
		return lua_yield(L, 0);
	CMapRes* mapRes = ch->m_mapRes;
	if (mapRes == NULL)
		return lua_yield(L, 0);
	std::string line(text);
	BROADCAST_INFO info;
	info.command = 0x9a;
	info.flag = 0;
	info.text = (char*)line.c_str();
	mapRes->Broadcast(&info);
	return lua_yield(L, 0);
}

// OFFSET: 0x0073D11E
// FUNCTION: fn_20944
int LuaGlueFunc_GetObjects(lua_State* L)
{
	int id = lua_tointeger(L, 1);
	int cx = lua_tointeger(L, 2);
	int cy = lua_tointeger(L, 3);
	int range = lua_tointeger(L, 4);
	lua_createtable(L, 0, 0);
	CCharacter* self = g_characterMgr.FastFindCharacter(id);
	if (self->GetType() != NPC_MOB_TYPE)
		return lua_yield(L, 1);
	if (self->m_mapRes == NULL)
		return lua_yield(L, 1);
	{
		NEIGHBORHOOD_SECTION ns;
		ns.section[0] = NULL;
		ns.section[1] = NULL;
		ns.section[2] = NULL;
		ns.section[3] = NULL;
		self->m_mapRes->m_sectionMgr.GetNeighborhoodSections(cx, cy, range, &ns);
		for (int i = 0; i < 4; i++)
		{
			std::vector<CCharacter*>* section = ns.section[i];
			if (section == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
			{
				CCharacter* obj = *it;
				if (obj == NULL || self == obj)
					continue;
				int attr = 0;
				int x = 0;
				int y = 0;
				obj->GetParameterValue(VAR_CURXPOS, x);
				obj->GetParameterValue(VAR_CURYPOS, y);
				if (abs(cx - x) <= range && abs(cy - y) <= range)
				{
					int value = 0;
					obj->GetParameterValue(VAR_EFFECTSTATE, value);
					if (value & 0x40)
						attr = 2;
					if (value & 4)
						attr |= 1;
					if (value & 2)
						attr |= 0x10;
					if (obj->GetState() == CHARACTER_STATE_DEAD)
					{
						attr |= 4;
						if (obj->GetEffective(EFST_TRICKDEAD, 0) != 0)
							attr |= 8;
					}
					if (obj->GetEffective(EFST_CAMOUFLAGE, 0) != 0)
						attr |= 0x20;
					lua_pushnumber(L, (double)obj->GetAccountID());
					lua_createtable(L, 0, 0);
					lua_pushstring(L, "type");
					lua_pushnumber(L, (double)obj->GetType());
					lua_settable(L, -3);
					lua_pushstring(L, "attr");
					lua_pushnumber(L, (double)attr);
					lua_settable(L, -3);
					lua_settable(L, -3);
				}
			}
		}
	}
	return lua_yield(L, 1);
}

// OFFSET: 0x0073D3BA
// FUNCTION: fn_20946
int LuaGlueFunc_GetV(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch == NULL)
	{
		lua_pushnil(L);
		return lua_yield(L, 1);
	}
	std::vector<int> keys;
	for (int idx = 2; lua_isnumber(L, idx); idx++)
		keys.push_back(lua_tointeger(L, idx));
	for (std::vector<int>::iterator it = keys.begin(); it != keys.end(); ++it)
	{
		const int key = *it;
		switch (key)
		{
		case 0xc6:
		{
			const char* name = "unknown";
			switch (ch->GetType())
			{
			case PC_TYPE:
				name = ((CPC*)ch)->m_characterInfo.characterName;
				break;
			case NPC_TYPE:
			case NPC_MOB_TYPE:
				name = ((CNPC*)ch)->m_characterInfo.accountName;
				break;
			case ITEM_TYPE:
				name = AegisSvc46Glue::ItemName((CItem*)ch);
				break;
			}
			lua_pushstring(L, name);
			break;
		}
		case 0xc7:
		{
			if (ch->GetType() == NPC_TYPE || ch->GetType() == NPC_MOB_TYPE)
				lua_pushnumber(L, (double)((CNPC*)ch)->m_currentState);
			else
				lua_pushnil(L);
			break;
		}
		default:
		{
			int val = 0;
			ch->GetParameterValue(key, val);
			lua_pushnumber(L, (double)val);
			break;
		}
		}
	}
	return lua_yield(L, (int)keys.size());
}

// OFFSET: 0x0073CD75
// FUNCTION: fn_20937
int LuaGlueFunc_Chat(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	const int color = mylua_tocolor(L, 2);
	const char* text = lua_tolstring(L, 3, 0);
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch == NULL)
		return lua_yield(L, 0);
	switch (ch->GetType())
	{
	case NPC_MOB_TYPE:
	case NPC_ELEMENTAL_TYPE:
		((CNPC*)ch)->Chat(text, color);
		break;
	}
	return lua_yield(L, 0);
}

// OFFSET: 0x0073CE85
// FUNCTION: fn_20939
int LuaGlueFunc_Emotion(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	const int emotion = lua_tointeger(L, 2);
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch == NULL)
		return lua_yield(L, 0);
	switch (ch->GetType())
	{
	case NPC_MOB_TYPE:
		((CNPC*)ch)->OnEmotion(emotion);
		break;
	}
	return lua_yield(L, 0);
}

// OFFSET: 0x0073DDF7
// FUNCTION: fn_20955
int LuaGlueFunc_Teleport(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	int x = lua_tointeger(L, 2);
	int y = lua_tointeger(L, 3);
	const char* map = lua_tolstring(L, 4, 0);
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(id);
	if (ch == NULL || ch->GetState() == CHARACTER_STATE_DEAD)
		return lua_yield(L, 0);
	{
		CMapRes* mapRes = map == NULL ? ch->m_mapRes : CMapResMgr::GetObj()->GetMapRes(map);
		if (mapRes != NULL && mapRes->GetValidPos(x, y) != 0)
		{
			COMMAND_QUEUE c;
			c.commandID = TELEPORT_IN;
			c.executionTime = timeGetTime() + 500;
			c.sender = id;
			c.par1 = (unsigned long)mapRes->m_mapName;
			c.par2 = x;
			c.par3 = y;
			c.par4 = 0;
			ch->InsertCommand(&c);
		}
	}
	return lua_yield(L, 0);
}

// OFFSET: 0x0073D379
// FUNCTION: fn_20945
int LuaGlueFunc_GetOwnerAID(lua_State* L)
{
	const int id = lua_tointeger(L, 1);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(id, 1);
	if (ch != NULL)
	{
		lua_pushinteger(L, ((CNPC*)ch)->GetParentAID());
		return lua_yield(L, 1);
	}
	lua_pushinteger(L, 0);
	return lua_yield(L, 1);
}

// OFFSET: 0x0073D5A7
// FUNCTION: fn_20948
int LuaGlueFunc_IsServiceMap(lua_State* L)
{
	const char* name = lua_tolstring(L, 1, 0);
	std::string mapName = name + std::string(".gat");
	if (GetLocalServerID() == CMapInfoMgr::GetObj()->GetServerID(std::string(mapName.c_str())))
	{
		lua_pushboolean(L, 1);
		return lua_yield(L, 1);
	}
	lua_pushboolean(L, 0);
	return lua_yield(L, 1);
}

// OFFSET: 0x0073D7F8
// FUNCTION: fn_20951
int LuaGlueFunc_PutMob(lua_State* L)
{
	const char* map = lua_tolstring(L, 1, 0);
	int x = lua_tointeger(L, 2);
	int y = lua_tointeger(L, 3);
	int width = lua_tointeger(L, 4);
	int height = lua_tointeger(L, 5);
	const char* mobName = lua_tolstring(L, 6, 0);
	int regenMin = lua_tointeger(L, 7);
	int regenMax = lua_tointeger(L, 8);
	int regenType = lua_tointeger(L, 9);
	const char* npcName = lua_tolstring(L, 10, 0);
	const int isBoss = lua_toboolean(L, 11);
	const char* script = lua_tolstring(L, 12, 0);

	int jobID = g_monParameter.GetJobID(std::string(mobName));
	if (jobID <= 0)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, "unknown mob name");
		return lua_yield(L, 2);
	}
	std::string mapName = map + std::string(".gat");
	if (GetLocalServerID() != CMapInfoMgr::GetObj()->GetServerID(std::string(mapName.c_str())))
	{
		lua_pushboolean(L, 1);
		return lua_yield(L, 1);
	}
	if (width < 0)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, "width is minus value");
		return lua_yield(L, 2);
	}
	if (height < 0)
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, "height is minus value");
		return lua_yield(L, 2);
	}
	std::string name = "";
	const char* defName = g_monParameter.GetMonsterName(jobID);
	if (defName != NULL)
		name.assign(defName);
	if (npcName != NULL)
		name.assign(npcName);
	if (name.empty())
	{
		lua_pushboolean(L, 0);
		lua_pushstring(L, "name is empty");
		return lua_yield(L, 2);
	}

	PACKET_NZ_NEWNPC packet = { 0 };
	packet.xSize = (unsigned char)width;
	packet.ySize = (unsigned char)height;
	packet.spriteType = (short)jobID;
	packet.RegenMinTime = regenMin;
	packet.RegenMaxTime = regenMax;
	packet.RegenType = regenType;
	packet.force = false;
	packet.npcType = 0x27;
	packet.direction = 0;
	memcpy_s(packet.mapName, sizeof(packet.mapName), mapName.c_str(), sizeof(packet.mapName));
	const unsigned int nameLength = min(name.size(), sizeof(packet.NPCName) - 1);
	memcpy_s(packet.NPCName, sizeof(packet.NPCName), name.c_str(), nameLength);
	packet.NPCName[nameLength] = 0;
	{
		const int AID = CStaticNPCAIDGenerator::GetObj()->Alloc();
		CStaticNPCAID staticAID(AID);
		if (AID != 0)
		{
			packet.NAID = AID;
			packet.xPos = (short)x;
			packet.yPos = (short)y;
			CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&packet, 0, 0);
			if (npc != NULL)
			{
				staticAID.m_aid = 0;
				if (npc->GetType() == NPC_MOB_TYPE)
				{
					const int app = NLuaMonsterAIMgr::GetObj()->CreateApp(npc->GetAccountID(), std::string(script), false);
					if (app == 0)
					{
						CCharacterMgr::GetObj()->Free(npc);
						lua_pushboolean(L, 0);
						lua_pushstring(L, "server script create error");
						return lua_yield(L, 2);
					}
					AegisSvc46Glue::SetAIApp(npc, app);
				}
				{
					std::string registeredName(packet.NPCName);
					g_npcSvr.AddNpcName(registeredName);
				}
				if (isBoss != 0)
					CCharacterMgr::GetObj()->RegisterBossInMap(npc);
			}
		}
	}
	lua_pushboolean(L, 1);
	return lua_yield(L, 1);
}
}
