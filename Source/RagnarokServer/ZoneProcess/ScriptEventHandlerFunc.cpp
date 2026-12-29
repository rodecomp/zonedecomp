#define _USE_32BIT_TIME_T  // time_t as the zone has it
// CScriptEventHandler's script functions (base build: ScriptEventHandlerFunc.obj, #241): the Func* that OnFunc
// (ScriptEventHandler.cpp) dispatches to. Dialog functions suspend the script and send the player a message; the
#include "AegisBuilds.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include <set>
#include "ScriptEventHandler.h"
#include "CharacterMgr.h"
#include "CMsg.h"
#include "ITZMsg.h"
#include "ExpParameter.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "CMapInfoMgr.h"
#include "CStaticNPCAIDGenerator.h"
#include "MonParameterMgr.h"
#include "NPC.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "EStateTypeInfo.h"
#include "EStateTypeInfoMgr.h"
#include "ITZMsg.h"
#include "NpcObj.h"
#include "NpcSvr.h"
#include "PACKET_NZ_NEWNPC.h"
#include "ZoneProcessStuff.h"
#include "SectionLog.h"
#include "NCriticalErrorLog.h"
#include "GlobalVarDB.h"
#include "CAgitInvestMgr.h"
#include "MapResMgr.h"
#include <malloc.h>  // _malloca
#define EventLog(...) ((void)0)  // none of this file's log texts are in ASB7's exe
#include "ServerInfo.h"
#include "ZGuildMgr.h"
#include "ZGuildInfo.h"
#include "SkillID.h"
#include "AgitMapRes.h"
#include "AegisChanges.h"
#include "BattleFieldMapRes.h"
#include "C2InterServerClient.h"
#include "Refining/CRefiningPercentage.h"
#include "CEntryQueueMgr.h"
#include <time.h>

bool IsFirstJob(int job);
bool IsSecondJob(int job);

// OFFSET: 0x006B7F32
// FUNCTION: fn_17287
bool CScriptEventHandler::FuncBroadcastServer(char*, int, int, int, int, char* msg)
{
	// base: the text is the 6th script argument (STR(5)); the others go unused
	if (strlen(msg) > 0x100)
	{
		EventLog("FuncBroadcastServer, Too long\n");
		return true;
	}
	char buf[0x400] = { 0 };
	*(short*)buf = 0x291e;
	*(short*)(buf + 2) = (short)(strlen(msg) + 5);
	strcpy(buf + 4, msg);
	CCharacterMgr::GetObj()->SendToIServer(*(unsigned short*)(buf + 2), buf);
	return true;
}

// OFFSET: 0x006B8310
// FUNCTION: fn_17295
bool CScriptEventHandler::FuncClearDialog(int id)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_CLEAR_DIALOG, id, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006B852F
// FUNCTION: fn_17302
bool CScriptEventHandler::FuncDialog(char* text, int id)
{
	char buf[0x400];
	memset(buf, 0, sizeof(buf));
	strcpy(buf, text);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_DIALOG, id, (int)strlen(buf) + 1, (int)buf, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006B9ABD
// FUNCTION: fn_17364
bool CScriptEventHandler::FuncMenu(ParmQ& parm, int id)
{
	if (parm.size() < 1)
		return false;
	std::string menu("");
	for (ParmQ::iterator it = parm.begin(); it != parm.end(); ++it)
	{
		if (it->IsStr())
		{
			const char* str = it->GetStr();
			menu.append(str, strlen(str));
			menu += ':';
		}
	}
	m_nParamSize = (int)parm.size() - 1;
	const char* text = menu.c_str();
	Suspend(0xbd, 0x3c);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_MENU_LIST, id, (int)strlen(text) + 1, (int)text, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006B84F6
// FUNCTION: fn_17301
bool CScriptEventHandler::FuncDialog2(const char* const text, int id, int type)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_DIALOG2, (int)text, (int)strlen(text) + 1, id,
		MSGpar::CVar());
	return true;
}

namespace
{
struct NAVI_INFO
{
	char map[0x10];
	unsigned char a;
	unsigned char b;
	bool c;
	short d;
	short e;
	char f[0x18];

	void Set(const char* in_map, int in_a, int in_b, bool in_c, int in_d, int in_e, const char* in_f);
};
}

// OFFSET: 0x006B9D20
// FUNCTION: fn_17369
bool CScriptEventHandler::FuncNavigationActive(const char* map, int a, int b, int c, int d, int e, const char* f)
{
	NAVI_INFO info = { 0 };
	info.Set(map, a, b, c > 0, d, e, f);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_NAVIGATION_ACTIVE, (int)&info, 0, 0, MSGpar::CVar());
	return true;
}

void NAVI_INFO::Set(const char* in_map, int in_a, int in_b, bool in_c, int in_d, int in_e, const char* in_f)  // 0x6badde
{
	strcpy_s(map, sizeof(map), in_map);
	strcpy_s(f, sizeof(f), in_f);
	a = (unsigned char)in_a;
	b = (unsigned char)in_b;
	c = in_c;
	d = (short)in_d;
	e = (short)in_e;
}

// OFFSET: 0x006B8335
// FUNCTION: fn_17296
bool CScriptEventHandler::FuncCloseDialog(int id)
{
	Suspend(0xc4, 0x3c);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_CLOSE_DIALOG, id, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BACD2
// FUNCTION: fn_17404
bool CScriptEventHandler::FuncWaitDialog(int id)
{
	Suspend(0xc3, 0x3c);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_WAIT_DIALOG, id, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BAC9B
// FUNCTION: fn_17403
bool CScriptEventHandler::FuncWaitDialog2(int id, int type)
{
	Suspend(0xc3, 0x3c);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_WAIT_DIALOG2, id, type, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA506
// FUNCTION: fn_17383
bool CScriptEventHandler::FuncResetSkill()
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_RESET_SKILL, 0, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA8B2
// FUNCTION: fn_17397
bool CScriptEventHandler::FuncShowImage(char* name, int type)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SHOW_IMAGE, type, (int)name, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA0A5
// FUNCTION: fn_17376
bool CScriptEventHandler::FuncPcName(TokenData& ret)
{
	char* name = CCharacterMgr::GetObj()->GetCharName(m_ownerID);
	if (name == NULL)
		return false;
	ret.Set(name);
	return true;
}

// OFFSET: 0x006B85A7
// FUNCTION: fn_17303
bool CScriptEventHandler::FuncDlgWriteStr(int id)
{
	Suspend(0x110, 0xb4);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_OPEN_EDITDLGSTR, id, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006B9474
// FUNCTION: fn_17346
bool CScriptEventHandler::FuncInputStr(TokenData& ret)
{
	ret.Set(m_inputstr.c_str());
	return true;
}

void SetMapName(char* out , size_t size, const char* zone);

// the account ID of a script NPC while its NPC is made: given back unless the NPC is kept
class CStaticNPCAID
{
public:
	// INLINED
	explicit CStaticNPCAID(int in_AID) : m_aid(in_AID) {}
	// INLINED
	virtual ~CStaticNPCAID() { CStaticNPCAIDGenerator::GetObj()->Free(m_aid); }
	int m_aid;
};

// OFFSET: 0x006BA10E
// FUNCTION: fn_17378
bool CScriptEventHandler::FuncPutMob(const char* zone, int x, int y, int w, int h, int count, int mobId, int regenMin, int regenMax, int regenType, char* name, bool boss, bool tomb)
{
	if (count <= 0)
		return false;
	if (w < 0)
		return false;
	if (h < 0)
		return false;
	const char* mobName = g_monParameter.GetMonsterName(mobId);
	if (mobName == NULL)
		return true;
	const std::string mapName = GetMapFileName(zone);
	const int serverID = CMapInfoMgr::GetObj()->GetServerID(mapName);
	if (GetLocalServerID() != serverID)
		return true;
	NpcSvrNpcInfo info;
	info.SetDefault();
	info.type = g_monParameter.GetMonsterType(mobId);
	info.x = x;
	info.y = y;
	info.w = w;
	info.h = h;
	info.sprite = mobId;
	info.direction = 0;
	info.zone = zone != NULL ? zone : "";
	info.regenMin = regenMin;
	info.regenMax = regenMax;
	info.regenType = regenType;
	info.name = name != NULL ? name : mobName;
	int dx = 0;
	int dy = 0;
	for (int i = 0; i < count; ++i)
	{
		if (w != 0 && h != 0)
		{
			dx = rand() % w;
			if (rand() % 2)
				dx = -dx;
			dy = rand() % h;
			if (rand() % 2)
				dy = -dy;
		}
		info.dx = dx;
		info.dy = dy;
		CStaticNPCAID aid(CStaticNPCAIDGenerator::GetObj()->Alloc());
		if (aid.m_aid != 0)
		{
			CNPC* npc = AddNpc(aid.m_aid, mapName, &info);
			if (npc != NULL)
			{
				npc->m_TombInfo.bUse = tomb;
				if (boss == true)
					CCharacterMgr::GetObj()->RegisterBossInMap(npc);
				aid.m_aid = 0;
			}
		}
	}
	return true;
}

// OFFSET: 0x006B7D2B
// FUNCTION: fn_17282
CNPC* CScriptEventHandler::AddNpc(int in_AID, std::string in_mapName, NpcSvrNpcInfo* info)
{
	PACKET_NZ_NEWNPC pkt;
	memset(&pkt, 0, sizeof(pkt));
	pkt.NAID = in_AID;
	pkt.xPos = (short)(info->x + info->dx);
	pkt.yPos = (short)(info->y + info->dy);
	pkt.xSize = (unsigned char)info->w;
	pkt.ySize = (unsigned char)info->h;
	pkt.spriteType = (short)info->sprite;
	pkt.direction = (char)info->direction;
	pkt.npcType = (unsigned char)info->type;
	pkt.RegenMinTime = info->regenMin;
	pkt.RegenMaxTime = info->regenMax;
	pkt.RegenType = info->regenType;
	pkt.force = false;
	_snprintf_s(pkt.mapName, sizeof(pkt.mapName), _TRUNCATE, "%s", in_mapName.c_str());
	_snprintf_s(pkt.NPCName, sizeof(pkt.NPCName), _TRUNCATE, "%s", info->name.c_str());
	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&pkt, 0, 0);
	if (npc != NULL)
		g_npcSvr.AddNpcName(info->name);
	return npc;
}

// an NPC comes to this player (DynamicNPC.lua)
// OFFSET: 0x006B7FC2
// FUNCTION: fn_17288
bool CScriptEventHandler::FuncCallDynamicNPC(const char* in_callName)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	const std::pair<bool, std::string> npcName = CDynamicNpcMgr::GetObj()->GetNpcName(in_callName);
	if (!npcName.first)
	{
		PACKET_DYNAMICNPC_RESULT packet;
		packet.PacketType = 0xa17;
		packet.result = 2;
		pc->Send(sizeof(packet), (const char*)&packet);
		return false;
	}
	switch (pc->m_dynamicNpc.Call(npcName.second))
	{
	case CPCDynamicNpc::RESULT_OK:
		return true;
	case CPCDynamicNpc::RESULT_ALREADY_CALLED:
	{
		PACKET_DYNAMICNPC_RESULT packet;
		packet.PacketType = 0xa17;
		packet.result = 3;
		pc->Send(sizeof(packet), (const char*)&packet);
		return false;
	}
	default:
	{
		PACKET_DYNAMICNPC_RESULT packet;
		packet.PacketType = 0xa17;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		return false;
	}
	}
}

// A free function of the base build that returns 0 (its call is folded with the other `return 0` virtuals at 0x52aa95);
// the cut adds it to the refining percent. The linker folded it, so the base build has no public for it: it is local here.
__declspec(noinline) static int GetRefineryBonus() { return 0; }
// OFFSET: 0x006B8B45
// FUNCTION: fn_17326
bool CScriptEventHandler::FuncGetEquipIsSuccessRefinery(int equipType, TokenData& ret, bool advanced)
{
	const int location = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (item != NULL && pc != NULL)
	{
		const ITEMID ITID = item->m_ID;
		const int level = item->GetRefiningLevel();
		CITP* itp = g_itpMgr.GetITP(ITID);
		const int itemLevel = itp->GetItemLevel();
		const int percent = CRefiningPercentage::GetObj()->GetPercent(itemLevel, level, advanced) + pc->GetPlusRefinerySuccessPercent();
		ret = (rand() % 100 < percent && itp->IsRefinable()) ? 1 : 0;
		EventLog("FuncGetEquipIsSuccessRefinery : part:%d %d, SuccessPercent[%d]\n", equipType, ret.GetNum(), percent);
	}
	return true;
}

// OFFSET: 0x006B8E44
// FUNCTION: fn_17329
bool CScriptEventHandler::FuncGetEquipPercentRefinery(int equipType, TokenData& ret, bool advanced)
{
	const int location = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (item != NULL && pc != NULL)
	{
		const ITEMID ITID = item->m_ID;
		const int level = item->GetRefiningLevel();
		const int itemLv = g_itpMgr.GetITP(ITID)->GetItemLevel();
		ret = CRefiningPercentage::GetObj()->GetPercent(itemLv, level, advanced) + pc->GetPlusRefinerySuccessPercent();
		EventLog("FuncGetEquipPercentRefinery : part:%d %d, itmLv:%d, refiningLevel:%d\n", equipType, ret, itemLv, level);
	}
	return true;
}

// OFFSET: 0x006B8F5D
// FUNCTION: fn_17332
bool CScriptEventHandler::FuncGetEquipWeaponLv(int equipType, TokenData& ret)
{
	const int equipLocation = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, equipLocation);
	if (item != NULL)
	{
		ret = g_itpMgr.GetITP(item->m_ID)->GetItemLevel();
		EventLog("FuncGetEquipWeaponLv : part:%d %d\n", equipType, ret.GetNum());
	}
	return true;
}

// OFFSET: 0x006B92BB
// FUNCTION: fn_17341
bool CScriptEventHandler::FuncGetWeaponClass(int equipType, TokenData& ret)
{
	const int equipLocation = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, equipLocation);
	if (item != NULL)
	{
		ret = g_itpMgr.GetITP(item->m_ID)->GetClass();
		EventLog("FuncGetWeaponClass : part:%d %d\n", equipType, ret.GetNum());
	}
	return true;
}

// OFFSET: 0x006B8ECC
// FUNCTION: fn_17330
bool CScriptEventHandler::FuncGetEquipSlotAmount(int equipType, TokenData& ret)
{
	const int location = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(GetOwnerID(), location);
	if (item != NULL)
	{
		ret = g_itpMgr.GetITP(item->m_ID)->GetMaxSlot();
		EventLog("FuncGetEquipSlotAmount : part:%d %d\n", equipType, ret.GetNum());
	}
	return true;
}

// OFFSET: 0x006BA520
// FUNCTION: fn_17384
bool CScriptEventHandler::FuncSetBuff(const char* name, int time, int val1, int val2, int val3)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(name);
	if (state == NULL)
		return false;
	int efstID = state->GetID();
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 4);
	if (ch == NULL || !ch->IsActor())
		return false;
	if (state->IsGC_POISON())
		static_cast<CActor*>(ch)->SetEffective_POISONINGWEAPON(efstID, ch, time);
	else
		ch->SetEffective(efstID, time, val1, val2, val3, 0);
	return true;
}

// OFFSET: 0x006B8A38
// FUNCTION: fn_17322
bool CScriptEventHandler::FuncGetBuffValue(char* name, TokenData& ret)
{
	int efstID = EStateTypeInfoMgr::GetObj()->GetEStateID(name);
	if (efstID == -1)
		return false;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 4);
	if (ch == NULL)
		return false;
	ret = ch->GetEffective(efstID, 0);
	return true;
}

// OFFSET: 0x006B98A1
// FUNCTION: fn_17362
bool CScriptEventHandler::FuncLoudSpeaker(char* name, int, int, int, int, char* a5)
{
	char* msg = a5;  // base: the text is the 6th script argument (STR(5)); the four numbers go unused
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	// 0x6b98a1: any length, and the text goes without its closing zero
	const size_t size = strlen(name) + strlen(msg) + strlen("micc") + 0x1c;
	char* buf = (char*)_malloca(size);
	if (buf != NULL)
	{
		*(short*)buf = 0x291e;
		*(short*)(buf + 2) = (short)size;
		memcpy_s(buf + 4, size - 4, "micc", strlen("micc"));
		size_t off = strlen("micc") + 4;
		memcpy_s(buf + off, size - off, static_cast<CPC*>(ch)->m_characterInfo.characterName, 0x18);
		off += 0x18;
		memcpy_s(buf + off, size - off, name, strlen(name));
		off += strlen(name);
		memcpy_s(buf + off, size - off, msg, strlen(msg));
		CCharacterMgr::GetObj()->SendToIServer(*(unsigned short*)(buf + 2), buf);
		_freea(buf);
	}
	return true;
}

// OFFSET: 0x006BAC2E
// FUNCTION: fn_17402
bool CScriptEventHandler::FuncTargetAttackedBuff(int func, int a1, int a2, char* name, int a4, int a5)
{
	CITZMsg msg;
	msg.m_command = func;
	msg.m_pad0 = a1;
	msg.m_statusID = a2;
	msg.m_amount = EStateTypeInfoMgr::GetObj()->GetEStateID(name);
	msg.m_pad3 = a4;
	msg.m_pad4 = a5;
	CCharacterMgr::GetObj()->SendCommand(m_ownerID, &msg);
	return true;
}

// OFFSET: 0x006B9174
// FUNCTION: fn_17336
bool CScriptEventHandler::FuncGetMapName(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 4);
	if (ch == NULL)
		return false;
	if (ch->m_mapRes == NULL)
		return false;
	const char* mapName = ch->m_mapRes->GetName();
	char name[24] = {0};
	strncpy(name, mapName, strlen(mapName) - 4);
	ret.Set(name);
	return true;
}

// OFFSET: 0x006B8976
// FUNCTION: fn_17318
bool CScriptEventHandler::FuncGetActivatedSkill(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret.Set((int)static_cast<CPC*>(ch)->m_pcBattle.m_skillActiveInfo.lastActivatedSkill);
	return true;
}

// OFFSET: 0x006B8B16
// FUNCTION: fn_17325
bool CScriptEventHandler::FuncGetDeactivatedSkill(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret.Set((int)static_cast<CPC*>(ch)->m_pcBattle.m_skillActiveInfo.lastDeactivatedSkill);
	return true;
}

// OFFSET: 0x006B9652
// FUNCTION: fn_17353
bool CScriptEventHandler::FuncIsSuccessRuneUse(int item, TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret.Set(((CPC*)ch)->IsSuccessRuneUse(item));
	return true;
}

// OFFSET: 0x006B921A
// FUNCTION: fn_17338
bool CScriptEventHandler::FuncGetPetRelationship(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret.Set(((CPC*)ch)->GetPetRelationship());
	return true;
}

// OFFSET: 0x006BA5E3
// FUNCTION: fn_17386
bool CScriptEventHandler::FuncSetEffectStatus(int status)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	if (status == 0xd)
	{
		ch->SetEffective(EFST_ON_PUSH_CART, 0x270f, 1, 0, 0, 0);
		return true;
	}
	if (status == 0xe)
		status = 0x10;
	else if (status == 0xf)
		status = 0x20;
	else if (status == 0x11)
		status = 0x80000;
	else if (status == 0x12)
		status = 0x100000;
	else if (status == 0x13)
		status = 0x200000;
	else if (status == 0x14)
		status = 0x400000;
	((CPC*)ch)->SetEffectState(status);
	return true;
}

// OFFSET: 0x006B94E7
// FUNCTION: fn_17348
bool CScriptEventHandler::FuncIsEffectStatus(int status, TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	if (status == 0xd)
	{
		if (ch->GetEffective(EFST_ON_PUSH_CART, 0) != 0)
			ret.Set(1);
		else
			ret.Set(0);
		return true;
	}
	if (status == 0xe)
		status = 0x10;
	else if (status == 0xf)
		status = 0x20;
	else if (status == 0x11)
		status = 0x80000;
	else if (status == 0x12)
		status = 0x100000;
	else if (status == 0x13)
		status = 0x200000;
	else if (status == 0x14)
		status = 0x400000;
	if (ch->GetEffectState() & status)
		ret.Set(1);
	else
		ret.Set(0);
	return true;
}

// OFFSET: 0x006BA3C5
// FUNCTION: fn_17379
bool CScriptEventHandler::FuncRand(int a, int b, TokenData& ret)
{
	if (b < a)
	{
		int temp = a;
		a = b;
		b = temp;
	}
	int range = b - a + 1;
	if (range == 0)
		ret = a;
	ret = a + rand() % range;
	return true;
}

// OFFSET: 0x006B960D
// FUNCTION: fn_17352
bool CScriptEventHandler::FuncIsPremiumPcCafe(TokenData& ret)
{
	CPC* pc = dynamic_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return false;
	ret = pc->m_PersonalInfo.PremiumType;
	return true;
}

// OFFSET: 0x006B8FA3
// FUNCTION: fn_17333
bool CScriptEventHandler::FuncGetExdEquipIsSuccessRefinery(int equipType, bool advanced, TokenData& ret)
{
	const int location = GetEquipLocation(equipType);
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, location);
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (item != NULL && pc != NULL)
	{
		const ITEMID ITID = item->m_ID;
		const int level = item->GetRefiningLevel();
		CITP* itp = g_itpMgr.GetITP(ITID);
		const int itemLevel = itp->GetItemLevel();
		const int percent = CRefiningPercentage::GetObj()->GetPercent(itemLevel, level, advanced) + pc->GetPlusRefinerySuccessPercent();
		if (rand() % 100 < percent && itp->IsRefinable())
			ret = 1;
		else if (level >= 10 && rand() % 100 <= 80)
			ret = 2;
		else
			ret = 3;
		EventLog("FuncGetExdEquipIsSuccessRefinery : part:%d %d, SuccessPercent[%d]\n", equipType, ret.GetNum(), percent);
	}
	return true;
}

// OFFSET: 0x006B85DF
// FUNCTION: fn_17304
bool CScriptEventHandler::FuncDownRefItem(int equipType, int amount)
{
	const int location = GetEquipLocation(equipType);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return false;
	pc->DownGradeOfItemRef(location, amount);
	EventLog("FuncDownRefItem \n");
	return true;
}

// OFFSET: 0x006BABA2
// FUNCTION: fn_17401
bool CScriptEventHandler::FuncSuccessRandomRefItem(int equipType, int lo, int hi, bool, TokenData& ret)
{
	TokenData rnd;
	FuncRand(lo, hi, rnd);
	equipType = GetEquipLocation(equipType);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	((CPC*)ch)->SuccessRandomRefItem(equipType, rnd.GetNum());
	ret = rnd.GetNum();
	EventLog("FuncDownRefItem part:%d success: %d\n", equipType, rnd.GetNum());
	return true;
}

// OFFSET: 0x006BA0CD
// FUNCTION: fn_17377
bool CScriptEventHandler::FuncPlayBGM(const char* bgm)
{
	if (bgm == NULL || strlen(bgm) < 1)
		return false;
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_PLAY_BGM, (int)bgm, 0, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA9B8
// FUNCTION: fn_17400
bool CScriptEventHandler::FuncStriptPC2(int part)  // 0x6ba9b8: the shadow slots too
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return false;
	if (part != 0)
	{
		if (pc->GetEquipItem(GetEquipLocation(part)) != NULL)
			pc->m_pcitemInventoryMgr.TakeOffEquip(GetEquipLocation(part));
	}
	else
	{
		CPCItemInventoryMgr& inventoryMgr = pc->m_pcitemInventoryMgr;
		if (pc->GetEquipItem(LOCATION_HEAD) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_HEAD);
		if (pc->GetEquipItem(LOCATION_BODY) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_BODY);
		if (pc->GetEquipItem(LOCATION_LARM) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_LARM);
		if (pc->GetEquipItem(LOCATION_RARM) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_RARM);
		if (pc->GetEquipItem(LOCATION_ROBE) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_ROBE);
		if (pc->GetEquipItem(LOCATION_SHOES) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_SHOES);
		if (pc->GetEquipItem(LOCATION_ACCESSORY1) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_ACCESSORY1);
		if (pc->GetEquipItem(LOCATION_ACCESSORY2) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_ACCESSORY2);
		if (pc->GetEquipItem(LOCATION_HEAD2) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_HEAD2);
		if (pc->GetEquipItem(LOCATION_HEAD3) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_HEAD3);
		if (pc->GetEquipItem(LOCATION_ARMOR_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_ARMOR_SHADOW);
		if (pc->GetEquipItem(LOCATION_WEAPON_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_WEAPON_SHADOW);
		if (pc->GetEquipItem(LOCATION_SHIELD_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_SHIELD_SHADOW);
		if (pc->GetEquipItem(LOCATION_SHOES_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_SHOES_SHADOW);
		if (pc->GetEquipItem(LOCATION_R_ACCESSORY_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_R_ACCESSORY_SHADOW);
		if (pc->GetEquipItem(LOCATION_L_ACCESSORY_SHADOW) != NULL)
			inventoryMgr.TakeOffEquip(LOCATION_L_ACCESSORY_SHADOW);
	}
	pc->CheckWeaponState();
	return true;
}

// base: FuncGetEquipName and FuncGetEquipItemIdx inline a copy of the equip-location switch whose
// default (equipType 9 or out of range) is not 0 as in ::GetEquipLocation: there the uninitialised
// location is the slot holding the TokenData& argument, so the base passes &ret as the location mask.
// Explicit here so the value does not depend on register allocation.
static __forceinline unsigned long GetEquipLocationOr(int equipType)
{
	int location = 0;  // 0x6b8bf7
	switch (equipType)
	{
	case 1:
		location = LOCATION_HEAD;
		break;
	case 2:
		location = LOCATION_BODY;
		break;
	case 3:
		location = LOCATION_LARM;
		break;
	case 4:
		location = LOCATION_RARM;
		break;
	case 5:
		location = LOCATION_ROBE;
		break;
	case 6:
		location = LOCATION_SHOES;
		break;
	case 7:
		location = LOCATION_ACCESSORY1;
		break;
	case 8:
		location = LOCATION_ACCESSORY2;
		break;
	case 10:
		location = LOCATION_HEAD2;
		break;
	case 11:
		location = LOCATION_HEAD3;
		break;
	case 30:
		location = LOCATION_ARMOR_SHADOW;
		break;
	case 31:
		location = LOCATION_WEAPON_SHADOW;
		break;
	case 32:
		location = LOCATION_SHIELD_SHADOW;
		break;
	case 33:
		location = LOCATION_SHOES_SHADOW;
		break;
	case 34:
		location = LOCATION_R_ACCESSORY_SHADOW;
		break;
	case 35:
		location = LOCATION_L_ACCESSORY_SHADOW;
		break;
	}
	return location;
}

// OFFSET: 0x006B8CE8
// FUNCTION: fn_17328
bool CScriptEventHandler::FuncGetEquipName(int equipType, TokenData& ret)
{
	char buf[40];
	int i = 0;
	switch (equipType)
	{
	case 1: i = 1; break;
	case 2: i = 0x10; break;
	case 3: i = 0x20; break;
	case 4: i = 2; break;
	case 5: i = 4; break;
	case 6: i = 0x40; break;
	case 7: i = 8; break;
	case 8: i = 0x80; break;
	case 10: i = 0x100; break;
	case 11: i = 0x200; break;
	// this one also knows the costume slots
	case 20: i = 0x400; break;
	case 21: i = 0x800; break;
	case 22: i = 0x1000; break;
	case 23: i = 0x2000; break;
	case 30: i = 0x10000; break;
	case 31: i = 0x20000; break;
	case 32: i = 0x40000; break;
	case 33: i = 0x80000; break;
	case 34: i = 0x100000; break;
	case 35: i = 0x200000; break;
	}
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, i);
	if (item != NULL)
	{
		sprintf_s(buf, sizeof(buf), "^nItemID^%d", item->m_ID);
		ret.Set(buf);
		EventLog("FuncGetEquipName : part:%d %s\n", equipType, buf);
		return true;
	}
	ret.Set(0);
	return true;
}

// OFFSET: 0x006B8BF0
// FUNCTION: fn_17327
bool CScriptEventHandler::FuncGetEquipItemIdx(int equipType, TokenData& ret)
{
	IVItEquipItem* item = CCharacterMgr::GetObj()->GetEquipItem(m_ownerID, GetEquipLocationOr(equipType));
	ret.SetType(0);
	// base returns the inventory index (m_index, +0x14), not the item ID
	ret.Set(item != NULL ? item->GetIndex() : 0);
	EventLog("FuncGetItemIdx : part:%d %s\n", equipType, ret.GetNum());
	return true;
}

// OFFSET: 0x006BA5A1
// FUNCTION: fn_17385
bool CScriptEventHandler::FuncSetEffect(const char* name, int duration)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(name);
	if (state == NULL)
		return false;
	int efstID = state->GetID();
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SETEFFECTIVE, efstID, 9999, duration, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA405
// FUNCTION: fn_17380
bool CScriptEventHandler::FuncReSetEffect(const char* name)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(name);
	if (state == NULL)
		return false;
	int efstID = state->GetID();
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_RESETEFFECTIVE, efstID, 9999, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA07E
// FUNCTION: fn_17375
bool CScriptEventHandler::FuncOpenSearchStorInfo(int a0, int a1)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_OPEN_SEARCH_STORE_INFO, a0, a1, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006BA813
// FUNCTION: fn_17394
bool CScriptEventHandler::FuncSetReadyMutationHomun(TokenData& ret)
{
	ret = 0;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret = (int)static_cast<CPC*>(ch)->m_pcBattle.SetReadyMutationHomun();
	return true;
}

// OFFSET: 0x006B9CD7
// FUNCTION: fn_17368
bool CScriptEventHandler::FuncMutationHomon(int a0, TokenData& ret)
{
	ret = 0;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret = (int)static_cast<CPC*>(ch)->m_pcBattle.MutationHomun(a0);
	return true;
}

// OFFSET: 0x006B815D
// FUNCTION: fn_17291
bool CScriptEventHandler::FuncCheckHomunLevel(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	const HOMUN_DBINFO* info = &static_cast<CPC*>(ch)->m_pcBattle.m_homunDBInfo;
	if (info == NULL)
		return false;
	ret.Set((int)info->clevel);
	return true;
}

// OFFSET: 0x006B8192
// FUNCTION: fn_17292
bool CScriptEventHandler::FuncCheckHomunMutation(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	const HOMUN_DBINFO* info = &static_cast<CPC*>(ch)->m_pcBattle.m_homunDBInfo;
	if (info == NULL)
		return false;
	const unsigned short job = info->job;
	int value;
	if (job >= 0x17a0 && job <= 0x17a4)
		value = 2;
	else
		value = job >= 6009 && job <= 6016;
	ret.Set(value);
	return true;
}

// OFFSET: 0x006B8122
// FUNCTION: fn_17290
bool CScriptEventHandler::FuncCheckHomunCall(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret.Set(static_cast<CPC*>(ch)->m_pcBattle.GetMyHomun() != NULL ? 1 : 0);
	return true;
}

// OFFSET: 0x006BA495
// FUNCTION: fn_17382
bool CScriptEventHandler::FuncResetBuff(const char* name)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(name);
	if (state == NULL)
		return false;
	int efstID = state->GetID();
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 4);
	if (ch == NULL || !ch->IsActor())
		return false;
	CActor* actor = dynamic_cast<CActor*>(ch);
	if (actor == NULL)
		return false;
	actor->ResetEffective(efstID, 0);
	return true;
}

// OFFSET: 0x006B9C12
// FUNCTION: fn_17366
bool CScriptEventHandler::FuncMontransform(int mobID, int minutes, const char* stateName, int in_value)
{
	if ((unsigned int)minutes <= 10080 && g_monParameter.GetMonsterName(mobID) != NULL && stateName != NULL)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
		if (ch != NULL)
		{
			ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(stateName);
			if (state != NULL)
			{
				int efstID = state->GetID();
				int time = minutes * 60000;
				if (ch->SetEffective(EFST_MONSTER_TRANSFORM, time, mobID, efstID, 0, 0) == 1)
	{
					ch->SetEffective(efstID, time, in_value, 0, 0, 0);
	}
				UpdateAchievement(static_cast<CPC*>(ch), ACHEVENT_MONTRANSFORM, 1);  // 0x6b9caf: also when the transformation was refused
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x006B84C6
// FUNCTION: fn_17300
bool CScriptEventHandler::FuncDeleteAllBodyItem()
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcitemInventoryMgr.TakeOffAllEquip();
	static_cast<CPC*>(ch)->m_pcitemInventoryMgr.DeleteAllBodyItem();
	return true;
}

// OFFSET: 0x006B93A0
// FUNCTION: fn_17345
bool CScriptEventHandler::FuncIncGlobalVar(const char* name, int value)
{
	if (name == NULL)
		return false;
	if (strlen(name) > 24)
	{
		char buf[128] = {0};
		sprintf_s(buf, 128, "too long globalvar name (IncGlobalVar) %s\n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("ScriptEventHandlerFunc.cpp", 1681, buf);
		return false;
	}
	int result = InstanceCGlobalVarDB()->IncGlobalVar(name, value);
	if (result == 1)
	{
		EventLog("FuncIncGlobalVar %s\n", name);
		return true;
	}
	if (result == 0)
	{
		char buf[128] = {0};
		sprintf_s(buf, 128, "FuncIncGlobalVar failed! no %s in db \n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("ScriptEventHandlerFunc.cpp", 1702, buf);
		return false;
	}
	EventLog("FuncIncGlobalVar failed! \n", name);
	return false;
}

// OFFSET: 0x006B83F2
// FUNCTION: fn_17299
bool CScriptEventHandler::FuncDecGlobalVar(const char* name, int value)
{
	if (name == NULL)
		return false;
	if (strlen(name) > 24)
	{
		char buf[128] = {0};
		sprintf_s(buf, 128, "too long globalvar name (DecGlobalVar) %s\n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("ScriptEventHandlerFunc.cpp", 1731, buf);
		return false;
	}
	int result = InstanceCGlobalVarDB()->DecGlobalVar(name, value);
	if (result == 1)
	{
		EventLog("FuncDecGlobalVar %s\n", name);
		return true;
	}
	if (result == 0)
	{
		char buf[128] = {0};
		sprintf_s(buf, 128, "FuncDecGlobalVar failed! no %s in db \n", name);
		EventLog(buf);
		NCriticalErrorLog::GetObj()->WriteFmt("ScriptEventHandlerFunc.cpp", 1751, buf);
		return false;
	}
	EventLog("FuncDecGlobalVar failed! \n", name);
	return false;
}

// OFFSET: 0x006B89E7
// FUNCTION: fn_17320
bool CScriptEventHandler::FuncGetAgitInvestMsg(TokenData& ret)
{
	ret = InstanceCAgitInvestMgr()->GetAgitInvestMsg();
	return true;
}

// OFFSET: 0x006B7EB0
// FUNCTION: fn_17285
bool CScriptEventHandler::FuncAddStateEfstATK(int a0, const char* stateName, int a2, int a3, int a4)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(stateName);
	if (state == NULL)
		return false;
	int efstID = state->GetID();
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetBadState_EFSTATK(efstID, a2, a3, a4, a0);
	return true;
}

// OFFSET: 0x006B7E78
// FUNCTION: fn_17284
bool CScriptEventHandler::FuncAddHandicapState_Race(int a0, int a1, int a2, int a3)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetHandicapState_Race(a0, a1, a2, a3);
	return true;
}

// OFFSET: 0x006BA72B
// FUNCTION: fn_17390
bool CScriptEventHandler::FuncSetNumDef_Race(int a0, int a1, int a2, int a3)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetNumDef_Race(a0, a1, a2, a3);
	return true;
}

// OFFSET: 0x006BA763
// FUNCTION: fn_17391
bool CScriptEventHandler::FuncSetNumMDef_Race(int a0, int a1, int a2, int a3)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetNumMDef_Race(a0, a1, a2, a3);
	return true;
}

// OFFSET: 0x006BA7D7
// FUNCTION: fn_17393
bool CScriptEventHandler::FuncSetPerMDef_Self(int sign, int value)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	CPCBattle& battle = static_cast<CPC*>(ch)->m_pcBattle;
	int percent = value;
	if (sign == 0)
		percent = -percent;
	battle.SetPerMDef_Self(percent);
	return true;
}

// OFFSET: 0x006BA79B
// FUNCTION: fn_17392
bool CScriptEventHandler::FuncSetPerDef_Self(int sign, int value)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	CPCBattle& battle = static_cast<CPC*>(ch)->m_pcBattle;
	int percent = value;
	if (sign == 0)
		percent = -percent;
	battle.SetPerDef_Self(percent);
	return true;
}

// OFFSET: 0x006BA6C3
// FUNCTION: fn_17388
bool CScriptEventHandler::FuncSetMHPPerDamage_Race(int a0, int a1)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetPerDamage_Race(a0, a1, 0);
	return true;
}

// OFFSET: 0x006BA6F7
// FUNCTION: fn_17389
bool CScriptEventHandler::FuncSetMSPPerDamage_Race(int a0, int a1)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	static_cast<CPC*>(ch)->m_pcBattle.SetPerDamage_Race(a0, 0, a1);
	return true;
}

// OFFSET: 0x006B7E22
// FUNCTION: fn_17283
bool CScriptEventHandler::FuncActiveMontransform(int mobID)
{
	if (g_monParameter.GetMonsterName(mobID) == NULL)
		return false;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ch->SetEffective(EFST_ACTIVE_MONSTER_TRANSFORM, 9999, mobID, 0, 0, 0);
	return true;
}

// OFFSET: 0x006B8367
// FUNCTION: fn_17297
bool CScriptEventHandler::FuncDeActiveMontransform(int mobID)
{
	if (g_monParameter.GetMonsterName(mobID) == NULL)
		return false;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ch->ResetEffective(EFST_ACTIVE_MONSTER_TRANSFORM, 0);
	return true;
}

// OFFSET: 0x006B81E8
// FUNCTION: fn_17293
bool CScriptEventHandler::FuncCheckJobGroup(int group, TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	CPC* pc = static_cast<CPC*>(ch);
	switch (group)
	{
	case 1:
		ret = IsFirstJob(pc->m_characterInfo.job);
		break;
	case 2:
		ret = IsSecondJob(pc->m_characterInfo.job) || (pc->m_characterInfo.job >= JT_STAR_EMPEROR && pc->m_characterInfo.job <= JT_SOUL_REAPER_B);
		break;
	case 3:
		ret = IsThirdJob(pc->m_characterInfo.job);
		break;
	}
	return true;
}

// OFFSET: 0x006B8A00
// FUNCTION: fn_17321
bool CScriptEventHandler::FuncGetBaseJob(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret = GetPureJob(static_cast<CPC*>(ch)->m_characterInfo.job);
	return true;
}

// OFFSET: 0x006B932C
// FUNCTION: fn_17343
bool CScriptEventHandler::FuncGetYear(TokenData& ret)
{
	time_t now = time(NULL);
	ret = localtime(&now)->tm_year + 1900;
	return true;
}

// OFFSET: 0x006B91EE
// FUNCTION: fn_17337
bool CScriptEventHandler::FuncGetMonth(TokenData& ret)
{
	time_t now = time(NULL);
	ret = localtime(&now)->tm_mon + 1;
	return true;
}

// OFFSET: 0x006B8AEC
// FUNCTION: fn_17324
bool CScriptEventHandler::FuncGetDay(TokenData& ret)
{
	time_t now = time(NULL);
	ret = localtime(&now)->tm_mday;
	return true;
}

// OFFSET: 0x006B9302
// FUNCTION: fn_17342
bool CScriptEventHandler::FuncGetWeekDay(TokenData& ret)
{
	time_t now = time(NULL);
	ret = localtime(&now)->tm_wday;
	return true;
}

// OFFSET: 0x006BA445
// FUNCTION: fn_17381
bool CScriptEventHandler::FuncReadBook(int bookID, int page)
{
#pragma pack(push, 1)
	struct { short header; int bookID; int page; } packet;  // PACKET_ZC_READ_BOOK
#pragma pack(pop)
	packet.header = 0x294;
	packet.bookID = bookID;
	packet.page = page;
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
	return true;
}

// OFFSET: 0x006B99FF
// FUNCTION: fn_17363
bool CScriptEventHandler::FuncMapMove(const char* map, int x, int y)
{
	char mapName[0x100];
	memset(mapName, 0, sizeof(mapName));
	SetMapName(mapName , sizeof(mapName), map);
#pragma pack(push, 1)
	struct { unsigned long aid; short x; short y; char map[0x10]; } move;  // the CM_MAPMOVE parameter
#pragma pack(pop)
	memset(move.map, 0, sizeof(move.map));
	memcpy_s(move.map, sizeof(move.map), mapName, strlen(mapName));
	move.x = (short)x;
	move.y = (short)y;
	move.aid = m_ownerID;
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_MAPMOVE, (int)&move, 0, 0, MSGpar::CVar());
	EventLog("mapmove %s %d %d\n", mapName, x, y);
	return true;
}

// OFFSET: 0x006B89A5
// FUNCTION: fn_17319
bool CScriptEventHandler::FuncGetAgitEconomy(const char* mapName, TokenData& ret)
{
	if (mapName == NULL)
		return false;
	CMapRes* map = InstanceCMapResMgr()->GetMapRes(mapName);
	if (map != NULL && map->IsAgit() == true)
	{
		ret = static_cast<CAgitMapRes*>(map)->GetEconomy();
		return true;
	}
	return false;
}

// OFFSET: 0x006B935C
// FUNCTION: fn_17344
bool CScriptEventHandler::FuncIncAgitEconomy(const char* mapName, int amount)
{
	if (mapName != NULL && amount > 0)
	{
		CMapRes* map = InstanceCMapResMgr()->GetMapRes(mapName);
		if (map != NULL && map->IsAgit() == true)
		{
			((CAgitMapRes*)map)->IncAgitEconomy(amount);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x006B83AE
// FUNCTION: fn_17298
bool CScriptEventHandler::FuncDecAgitEconomy(const char* mapName, int amount)
{
	if (mapName != NULL && amount > 0)
	{
		CMapRes* map = InstanceCMapResMgr()->GetMapRes(mapName);
		if (map != NULL && map->IsAgit() == true)
		{
			((CAgitMapRes*)map)->DecAgitEconomy(amount);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x006B8A8A
// FUNCTION: fn_17323
bool CScriptEventHandler::FuncGetCategoryJob(int which, TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	CPC* pc = (CPC*)ch;
	switch (which)
	{
	case 1:
		ret = pc->GetCategoryFirstJob();
		break;
	case 2:
		ret = CPC::GetCategorySecondJob(pc->m_characterInfo.job);
		break;
	case 3:
		ret = pc->GetCategoryThirdJob();
		break;
	}
	return true;
}

// OFFSET: 0x006B9BF0
// FUNCTION: fn_17365
bool CScriptEventHandler::FuncMergeItem()
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (NULL != ch)
		((CPC*)ch)->m_pcitemInventoryMgr.SendMergeItemOpen();
	return true;
}

extern int g_storePasswordCheck;  // ZoneProcess2nd.cpp

// ASB6 0x633324: opens one of the account's numbered storages
// OFFSET: 0x006BA905
// FUNCTION: fn_17399
bool CScriptEventHandler::FuncStoreV2(int in_Number, const char* in_Name, bool in_TakeOnly)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL || pc->m_pcitemInventoryMgr.IsStoreOpen() != 0)
		return true;
	if (pc->m_isGuildStoreOpen)  // 0x6ba93c
		return true;
	pc->m_pcitemInventoryMgr.m_storeItem.SetStoreNumber(in_Number);
	pc->SetStoreName(in_Name);
	pc->m_store.SetTakeOnly(in_TakeOnly);
	if (g_storePasswordCheck == 0)
		pc->AsyncLoadStore(false, pc->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber(), pc->GetStoreName());
	else
		pc->OnCM_NOTIFY_STOREDITEM();
	return true;
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_ACK_OPEN_GUILD_STORAGE  // 0x9bb
{
	short PacketType;
	short result;  // 0 the guild hasn't the skill, 1 see right, 2 no guild, 3 another member has it open (the inter server)
	short right;  // with result 1: may the player use it
};

struct PACKET_ZI_REQ_OPEN_GUILD_STORAGE  // 0x2ac6, field names ours
{
	short PacketType;
	int GDID;
	unsigned long GID;
	int serverID;
};
#pragma pack(pop)
}

// ASB6 0x633485: asks the inter server, since only one member at a time has the storage; IZ 0x2ac7 answers
// OFFSET: 0x006B9EA0
// FUNCTION: fn_17373
bool CScriptEventHandler::FuncOpenGuildStorage()
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return false;
	if (pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return false;
	if (pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return false;
	if (pc->m_pcitemInventoryMgr.IsStoreOpen() == 1)
		return false;
	if ((int)pc->m_InstantVar(CInstantVar::MC_VENDING_RACKCNT) > 0)  // the low 32 bits: 0x6b9ea0
		return false;
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(pc->GetGDID());
	if (guild == NULL)
		return false;
	if (guild->GetSkillLevel(SKID_GD_GUILD_STORAGE) <= 0)
	{
		PACKET_ZC_ACK_OPEN_GUILD_STORAGE ack = { 0 };
		ack.PacketType = 0x9bb;
		ack.result = 0;
		pc->Send(sizeof(ack), (char*)&ack);
		return false;
	}
	if (!guild->isStorageRight(pc->GetCharacterID()))
	{
		PACKET_ZC_ACK_OPEN_GUILD_STORAGE ack = { 0 };
		ack.PacketType = 0x9bb;
		ack.right = 0;
		ack.result = 1;
		pc->Send(sizeof(ack), (char*)&ack);
		return false;
	}
	PACKET_ZI_REQ_OPEN_GUILD_STORAGE packet = { 0 };
	packet.PacketType = 0x2ac6;
	packet.GDID = pc->GetGDID();
	packet.GID = pc->GetCharacterID();
	packet.serverID = g_serverInfo.GetLocalServerID();
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
	return true;
}

// OFFSET: 0x006BAD57
// FUNCTION: fn_17407
bool CScriptEventHandler::FuncProvideExp(int in_par0, int in_par1, int in_par2, int in_minutes)
{
	// ASB6 0x633422: the inter server starts it; what the first three numbers mean only the inter server's code shows
#pragma pack(push, 1)
	struct PACKET_ZI_NPC_PROVIDE_EXPINFO
	{
		short PacketType;
		int par0;
		int par1;
		int par2;
		int duration;  // ms
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZI_NPC_PROVIDE_EXPINFO;
	packet.par0 = in_par0;
	packet.par1 = in_par1;
	packet.par2 = in_par2;
	packet.duration = in_minutes * 60000;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	return true;
}

// ASB6 0x6333a6: calls the falcon or sends it away
// OFFSET: 0x006B80A5
// FUNCTION: fn_17289
bool CScriptEventHandler::FuncCallFalcon()
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return true;
	const int effectState = pc->GetEffectState();
	if (effectState & EFFECTSTATE_BIRD)
	{
		pc->ResetEffectState(EFFECTSTATE_BIRD);
		return true;
	}
	int value = 0;
	pc->GetParameterValue(VAR_ISFALCON, value);
	if ((effectState & (EFFECTSTATE_WUG | EFFECTSTATE_WUGRIDER)) == 0 && value != 0)
	{
		pc->SetEffectState(EFFECTSTATE_BIRD);
		return true;
	}
	pc->SendZCMsg(MSI_FAILED_SET_EFFECT_BIRD);
	return true;
}

// ASB6 0x63365e
// OFFSET: 0x006B893B
// FUNCTION: fn_17317
bool CScriptEventHandler::FuncEquipmentEffect(int in_Key, int in_Effect, int in_isOn)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return false;
	if (in_isOn > 0)
		pc->AddEquipmentEffect((int)in_Key, (short)in_Effect);
	else
		pc->RemoveEquipmentEffect((int)in_Key, (short)in_Effect);
	return true;
}

// ASB6 0x62f45d
// OFFSET: 0x006B4B3B
// FUNCTION: fn_17268
bool CScriptEventHandler::FuncHomunRelationshipAdd(int in_Min, int in_Max)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return false;
	const int amount = GetServerRandom(in_Min, in_Max);
	CCharacterMgr::GetObj()->SendMsg(pc, (unsigned long)pc->m_pcBattle.GetMyHomunID(), CM_ADD_HOMUN_RELATIONSHIP, amount, 0, 0, MSGpar::CVar());
	return true;
}

// ASB6 0x6335c2
// OFFSET: 0x006B9FE3
// FUNCTION: fn_17374
bool CScriptEventHandler::FuncOpenGuildStorageLog()
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
		return false;
	if (pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return false;
	if (pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return false;
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(pc->GetGDID());
	if (guild == NULL)
		return false;
	if (guild->GetSkillLevel(SKID_GD_GUILD_STORAGE) <= 0)
	{
		PACKET_ZC_ACK_OPEN_GUILD_STORAGE ack = { 0 };
		ack.PacketType = 0x9bb;
		ack.result = 0;
		pc->Send(sizeof(ack), (char*)&ack);
		return true;
	}
	pc->ReqGuildStoreLog(0);
	return true;
}

// OFFSET: 0x006B95B3
// FUNCTION: fn_17350
bool CScriptEventHandler::FuncIsPcCafe(TokenData& ret)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (ch == NULL)
		return false;
	ret = ((CPC*)ch)->m_PersonalInfo.isPCBang;
	EventLog("IsPcCafe  return %d\n", ret);
	return true;
}

// The equipment-quest (EQ), lobby, collection, alive-member, low-level-siege and Store_V2 script functions: in the base
// build each one is `return true` (ICF folds them into one body at 0x628256, with N2IDAllocator::Create), and the
// dispatch still reads their parameters.
// OFFSET: 0x006BA8D6
// FUNCTION: fn_17398
bool CScriptEventHandler::FuncStartCollection(int ITID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return false;
	if (pc->StartCollection((ITEMID)ITID) == false)
		return false;
	return true;
}
// ASB6 0x632b84-0x632f4b: the entry queues and lobbies (CEntryQueueMgr.h)
// OFFSET: 0x006B8717
// FUNCTION: fn_17309
bool CScriptEventHandler::FuncEQMake(const char* queue, int applyTypes, int maxUser, int minLevel, int maxLevel)
{
	return CEntryQueueMgr::GetObj()->Make(queue, applyTypes, maxUser, (short)minLevel, (short)maxLevel);
}
// OFFSET: 0x006B8656
// FUNCTION: fn_17306
bool CScriptEventHandler::FuncEQCheckUser(const char* queue, int count, TokenData& ret)
{
	ret = CEntryQueueMgr::GetObj()->CheckUser(queue, count);
	return true;
}
// OFFSET: 0x006B8809
// FUNCTION: fn_17313
bool CScriptEventHandler::FuncEQNotifyAdmission(const char* queue) { return CEntryQueueMgr::GetObj()->NotifyAdmission(queue); }
// OFFSET: 0x006B869B
// FUNCTION: fn_17307
bool CScriptEventHandler::FuncEQIsReady(const char* queue, TokenData& ret)
{
	ret = CEntryQueueMgr::GetObj()->IsReady(queue);
	return true;
}
// OFFSET: 0x006B87B8
// FUNCTION: fn_17312
bool CScriptEventHandler::FuncEQMoveToRoom(const char* queue, const char* map, int x, int y)
{
	return CEntryQueueMgr::GetObj()->MoveToRoom(queue, map, x, y);
}
// OFFSET: 0x006B8840
// FUNCTION: fn_17314
bool CScriptEventHandler::FuncEQReturnToPreSpace(const char* queue)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return false;
	CEntryQueueMgr::GetObj()->ReturnToPreSpace(queue, pc->GetCharacterID());
	return true;
}
// OFFSET: 0x006B875A
// FUNCTION: fn_17310
bool CScriptEventHandler::FuncEQMoveToLobby(const char* queue, const char* lobby, int count, TokenData& ret)
{
	ret = CEntryQueueMgr::GetObj()->MoveToLobby(queue, lobby, count);
	return true;
}
// OFFSET: 0x006B9717
// FUNCTION: fn_17357
bool CScriptEventHandler::FuncLobbyMake(const char* lobby) { return CEntryLobbyMgr::GetObj()->Make(lobby); }
// OFFSET: 0x006B9849
// FUNCTION: fn_17361
bool CScriptEventHandler::FuncLobbyUserCount(const char* lobby, TokenData& ret)
{
	ret = CEntryLobbyMgr::GetObj()->GetUserCount(lobby);
	if (ret.GetNum() < 0)
		return false;
	return true;
}
bool CScriptEventHandler::FuncLobbyNotifyAdmission(const char*) { return true; }
// OFFSET: 0x006B979F
// FUNCTION: fn_17359
bool CScriptEventHandler::FuncLobbyNotifyAdmission(const char* lobby, const char* camp, int x, int y)
{
	return CEntryLobbyMgr::GetObj()->NotifyAdmission(lobby, camp, x, y);
}
// OFFSET: 0x006B96D2
// FUNCTION: fn_17356
bool CScriptEventHandler::FuncLobbyIsReady(const char* lobby, int count, TokenData& ret)
{
	ret = CEntryLobbyMgr::GetObj()->IsReady(lobby, count);
	return true;
}
// OFFSET: 0x006B974E
// FUNCTION: fn_17358
bool CScriptEventHandler::FuncLobbyMoveToRoom(const char* lobby, const char* map, int x, int y)
{
	return CEntryLobbyMgr::GetObj()->MoveToRoom(lobby, map, x, y);
}
// OFFSET: 0x006B97F0
// FUNCTION: fn_17360
bool CScriptEventHandler::FuncLobbyReturnToPreSpace(const char* lobby)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return false;
	CEntryLobbyMgr::GetObj()->ReturnToPreSpace(lobby, pc->GetCharacterID());
	return true;
}
// OFFSET: 0x006B9699
// FUNCTION: fn_17355
bool CScriptEventHandler::FuncLobbyInit(const char* lobby)
{
	CEntryLobbyMgr::GetObj()->Init(lobby);
	return true;
}
// 0x633119
// OFFSET: 0x006B86DD
// FUNCTION: fn_17308
bool CScriptEventHandler::FuncEQJobControl(const char* queue, int jobGroup)
{
	return CEntryQueueMgr::GetObj()->JobControl(queue, jobGroup);
}
// 0x633153: a player who is on the battlefield counts as alive, until the map's alive check starts
// OFFSET: 0x006B9491
// FUNCTION: fn_17347
bool CScriptEventHandler::FuncInsertAliveMember()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return true;
	if (!pc->IsBattleFieldMode())
		return false;
	CBattleFieldMapRes* map = (CBattleFieldMapRes*)pc->m_mapRes;
	if (!map->IsAliveCheck())
		map->InsertAliveMember(pc->GetCampID(), pc->GetAccountID());
	return true;
}
// 0x6331a7
// OFFSET: 0x006B8899
// FUNCTION: fn_17315
bool CScriptEventHandler::FuncEQUserInfoInit()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	if (pc == NULL)
		return true;
	if (!pc->IsBattleFieldMode())
		return false;
#pragma pack(push, 1)
	struct PACKET_ZI_ENTRY_QUEUE_DELETE_GID { short PacketType; unsigned long GID; } packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZI_ENTRY_QUEUE_DELETE_GID;
	packet.GID = pc->GetCharacterID();
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	struct { short PacketType; } init;
	init.PacketType = HEADER_ZC_ENTRY_QUEUE_INIT;
	pc->ForceSend(sizeof(init), (char*)&init);
	return true;
}
// 0x633218
// OFFSET: 0x006B9580
// FUNCTION: fn_17349
bool CScriptEventHandler::FuncIsLowLevelSiegeJob(TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0);
	ret = pc != NULL ? pc->IsLowLevelSiegeJob() : 0;
	return true;
}
// FOLDED: fn_17311
bool CScriptEventHandler::FuncLobbyCampCode(const char*, const char*, int, int) { return true; }
// FOLDED: fn_00608
bool CScriptEventHandler::FuncResetBuffLowLevelSiege() { return true; }
// OFFSET: 0x006B87B3
// FUNCTION: fn_17311
bool CScriptEventHandler::FuncEQMoveToLobbyJobMatching(const char*, const char*, const char*, TokenData&) { return true; }
bool CScriptEventHandler::FuncStoreV2(int, const char*) { return true; }
#include "ExpParameter.h"
#include "ScriptEventHandlerAsb7.inl"

// 0x47b80f: a player's job as the kind of job that the script asks for (0x2d6); the names are ours
// OFFSET: 0x0047B80F
// FUNCTION: fn_03635
static int GetScriptJobKind(CPC* in_pPC)
{
	switch (in_pPC->m_characterInfo.job)
	{
	case JT_NOVICE: case JT_NOVICE_B:
		return JT_NOVICE;
	case JT_SWORDMAN: case JT_MAGICIAN: case JT_ARCHER: case JT_ACOLYTE: case JT_MERCHANT: case JT_THIEF: case JT_SWORDMAN_B: case JT_MAGICIAN_B: case JT_ARCHER_B: case JT_ACOLYTE_B:
	case JT_MERCHANT_B: case JT_THIEF_B:
		return JT_SWORDMAN;
	case JT_KNIGHT: case JT_PRIEST: case JT_WIZARD: case JT_BLACKSMITH: case JT_HUNTER: case JT_ASSASSIN: case JT_CRUSADER: case JT_MONK: case JT_SAGE: case JT_ROGUE:
	case JT_ALCHEMIST: case JT_BARD: case JT_DANCER: case JT_KNIGHT_B: case JT_PRIEST_B: case JT_WIZARD_B: case JT_BLACKSMITH_B: case JT_HUNTER_B: case JT_ASSASSIN_B: case JT_CRUSADER_B:
	case JT_MONK_B: case JT_SAGE_B: case JT_ROGUE_B: case JT_ALCHEMIST_B: case JT_BARD_B: case JT_DANCER_B:
		return 2;
	case JT_RUNE_KNIGHT: case JT_WARLOCK: case JT_RANGER: case JT_ARCHBISHOP: case JT_MECHANIC: case JT_GUILLOTINE_CROSS: case JT_ROYAL_GUARD: case JT_SORCERER: case JT_MINSTREL: case JT_WANDERER:
	case JT_SURA: case JT_GENETIC: case JT_SHADOW_CHASER: case JT_RUNE_KNIGHT_B: case JT_WARLOCK_B: case JT_RANGER_B: case JT_ARCHBISHOP_B: case JT_MECHANIC_B: case JT_GUILLOTINE_CROSS_B: case JT_ROYAL_GUARD_B:
	case JT_SORCERER_B: case JT_MINSTREL_B: case JT_WANDERER_B: case JT_SURA_B: case JT_GENETIC_B: case JT_SHADOW_CHASER_B:
		return 3;
	case JT_SUPERNOVICE: case JT_GUNSLINGER: case JT_NINJA: case JT_SUPERNOVICE_B: case JT_TAEKWON: case JT_NINJA_B: case JT_TAEKWON_B: case JT_GUNSLINGER_B:
		return 9;
	case JT_NOVICE_H:
		return 10;
	case JT_SWORDMAN_H: case JT_MAGICIAN_H: case JT_ARCHER_H: case JT_ACOLYTE_H: case JT_MERCHANT_H: case JT_THIEF_H:
		return 11;
	case JT_KNIGHT_H: case JT_PRIEST_H: case JT_WIZARD_H: case JT_BLACKSMITH_H: case JT_HUNTER_H: case JT_ASSASSIN_H: case JT_CRUSADER_H: case JT_MONK_H: case JT_SAGE_H: case JT_ROGUE_H:
	case JT_ALCHEMIST_H: case JT_BARD_H: case JT_DANCER_H:
		return 12;
	case JT_RUNE_KNIGHT_H: case JT_WARLOCK_H: case JT_RANGER_H: case JT_ARCHBISHOP_H: case JT_MECHANIC_H: case JT_GUILLOTINE_CROSS_H: case JT_ROYAL_GUARD_H: case JT_SORCERER_H: case JT_MINSTREL_H: case JT_WANDERER_H:
	case JT_SURA_H: case JT_GENETIC_H: case JT_SHADOW_CHASER_H:
		return 13;
	case JT_STAR: case JT_STAR2: case JT_LINKER: case JT_STAR_B: case JT_LINKER_B:
		return 19;
	case JT_SUPERNOVICE2: case JT_SUPERNOVICE2_B: case JT_KAGEROU: case JT_OBORO: case JT_REBELLION: case JT_KAGEROU_B: case JT_OBORO_B: case JT_REBELLION_B: case JT_STAR_EMPEROR: case JT_SOUL_REAPER:
	case JT_STAR_EMPEROR_B: case JT_SOUL_REAPER_B:
		return 29;
	case JT_DO_SUMMONER: case JT_DO_SUMMONER_B:
		return 30;
	}
	return 99;
}

// 0x6bad26: 99 also when there is no player
// OFFSET: 0x006BAD26
// FUNCTION: fn_17406
bool CScriptEventHandler::FuncGetJobKind(TokenData& out_ret)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc == NULL)
	{
		out_ret = 99;
		return true;
	}
	out_ret = GetScriptJobKind(pc);
	return true;
}

// the script commands that take their arguments and do nothing in this build; the names are ours after the commands
// 0x6ba859
// OFFSET: 0x006BA859
// FUNCTION: fn_17395
bool CScriptEventHandler::FuncSetWarpList(int, std::string, int, int)
{
	return true;
}

// 0x6bad04
// OFFSET: 0x006BAD04
// FUNCTION: fn_17405
bool CScriptEventHandler::FuncWorldStore(int, std::string)
{
	return true;
}

// 0x6b7f04
// OFFSET: 0x006B7F04
// FUNCTION: fn_17286
bool CScriptEventHandler::FuncBroadcastExceptDead(std::string, int, int, int, int, std::string)
{
	return true;
}

// ZC_DRESSROOM_OPEN: the client opens the dressing room's window
// OFFSET: 0x006B861C
// FUNCTION: fn_17305
void CScriptEventHandler::FuncDressRoomOpen(int in_view)
{
	CCharacter* const ch = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (ch == NULL)
		return;
	struct
	{
		short PacketType;
		short view;
	} packet;
	packet.PacketType = 0xa02;
	packet.view = (short)in_view;
	ch->Send(sizeof(packet), (char*)&packet);
}
