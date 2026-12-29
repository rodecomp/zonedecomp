// CNpcEvt: an NPC that runs a script (a shop, a warper, an arena master). The NPC server sends it messages; it turns them
// into messages to the players.
#include "AegisChanges.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "NpcEvt.h"
#include "CashItemShopScript.h"
#include "CharacterMgr.h"
#include "CMsg.h"
#include "CZNPC2Msg.h"
#include "MobTombInfo.h"
#include "MSG_TYPE.h"
#include "CVarLenPacketPtr.h"
#include "CListPacket.h"
#include "GVar.h"
#include "C2InterServerClient.h"
#include "MapRes.h"
#include "PC.h"
#include "Room.h"
#include "RoomMgr.h"
#include "ItemLog.h"
#include "NCriticalErrorLog.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "NeighborCache.h"
#include "ZGuildMgr.h"
#include "Guild.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "SkillTypeInfoMgr.h"
#include "ExpParameter.h"
#define g_characterMgr (*CCharacterMgr::GetObj())

extern CItemLog g_itemLog;  // ItemLog.cpp


#define CNpcEvtTrace(...) ((void)0)

// the NPC server's messages to the zone (CMsg::GetMsgID(), CZNPC2Msg)
enum
{
	NPC2ZMSG_CASH_TRADERCMD = 66,
	NPC2ZMSG_CASH_ITEMLIST = 67,
	NPC2ZMSG_RELOAD_MOBILEEVENT = 71,
	NPC2ZMSG_EVENTITEM = 72,
	NPC2ZMSG_MYMOB_SKILLUSE = 78,
	NPC2ZMSG_MYMOB_SKILLUSE2 = 79,  // our name; base handles 78 and 79 alike
	NPC2ZMSG_WIDEMOB_SKILLUSE = 80,
	NPC2ZMSG_WIDEMOB_SKILLUSE2 = 81,
	NPC2ZMSG_NONSLOT_GETITEMSOCKET = 83,
	NPC2ZMSG_MOBTOMBCLICK = 84,
	NPC2ZMSG_NONSLOT_GETITEMSOCKET2 = 85,
};
/* CNpcEvt: an NPC that runs a script (a shop, a warper, an arena master).
   The NPC server sends it messages; it turns them into messages to the PCs. */

#pragma pack(push, 1)
/* A request of the script engine of the NPC server, ZC 0x2719. */
struct PACKET_ZN_NPCEVENT {
	short header;
	unsigned long npcID;
	unsigned long key;
	unsigned char cmd;
	int value;
};

struct PACKET_ZC_SELLITEM {
	short header;
	short length;
};

struct SELLITEM_INFO {
	int price;
	int discountPrice;
	unsigned char type;
	unsigned short ITID;
};

struct MAPNAME {
	char s[16];
};

struct PACKET_WARP {
	unsigned long aid;
	short x;
	short y;
	MAPNAME mapName;
};

struct PACKET_COMPASS {
	short header;
	unsigned short npcID;
	unsigned long aid;
	short x;
	short y;
	MAPNAME mapName;
};

struct PACKET_SOUND {
	short header;
	char name[24];
	unsigned char act;
	unsigned long term;
	unsigned long aid;
};

struct PACKET_NPC_REQUEST {  // NZ_DIALOG_ACK as FuncDialog and Dialog build it: header, npc AID, length, then the PC AID at +8
	char m_0[8];
	unsigned long aid;  // +8: the base OnOpenDiaLog reads -0x14(%ebp), the request copy's +8
};

struct PACKET_NPC_DIALOG {
	short header;
	unsigned long aid;
};
#pragma pack(pop)



// OFFSET: 0x00548456
// FUNCTION: fn_06941
CNpcEvt::CNpcEvt()
{
	m_type = 6;
}

// OFFSET: 0x005485CD
// FUNCTION: fn_06945
CNpcEvt::~CNpcEvt()
{
}

// OFFSET: 0x00548A2F
// FUNCTION: fn_06957
void CNpcEvt::InitCore()
{
	CNPC::InitCore();
	m_tradeList.clear();  // the exe leaves the market list
	m_cashMap.clear();
	m_isArenaPossible = 1;
	m_arenaEventSize = 0;
	m_flagGraffitiNum = 0;
	m_touchObjects.clear();
	m_isSecertChshShop = false;
	m_isCinematic = false;
	SecureZeroMemory(&m_lookAccessory2, sizeof(int) * 5);  // the five looks
}

// OFFSET: 0x0054A5F7
// FUNCTION: fn_07005
void CNpcEvt::OnProcess()
{
	if (m_characterInfo.isValid != 0) {
		CheckTouchObjects();
		m_npcUpdater.CheckMove();
		m_npcStateUpdater.CheckInput();
		if (m_isDynamic == true)
			m_Scheduler.Process(this);  // the called NPC's end (CDynamicNpcMgr)
	}
}


// OFFSET: 0x00548FD0
// FUNCTION: fn_06968
void CNpcEvt::OnBroadcastInthemap(CMsg *msg)
{
	char buf[1024];
	BROADCAST_INFO info;

	if (msg != 0 && (int)msg->par1 <= 950) {
		sprintf_s(buf, sizeof(buf), "%s: %s", m_characterInfo.accountName, (char *)msg->par2);
		info.command = 0x9a;
		info.flag = 0;
		info.text = buf;
		m_mapRes->Broadcast(&info);
	}
}

// OFFSET: 0x00548EEB
// FUNCTION: fn_06967
void CNpcEvt::OnBroadcast(CMsg *msg) const
{
	BROADCAST_INFO *info = (BROADCAST_INFO *)msg->par1;

	if (msg->GetMsgID() == NPC2ZMSG_BROADCASTINTHEMAP2) {
		m_mapRes->Broadcast(info);
		return;
	}
	int textLen = (int)strlen(info->text) > 0x100 ? 0x100 : (int)strlen(info->text);
	int packetLen = (int)textLen + 5;
	char *buf = (char *)_malloca(packetLen);
	if (buf != 0) {
		*(short *)buf = HEADER_ZI_BROADCAST;
		*(unsigned short *)(buf + 2) = (unsigned short)packetLen;
		memcpy_s(buf + 4, packetLen - 4, info->text, textLen);
		buf[packetLen - 1] = 0;
		CCharacterMgr::GetObj()->SendToIServer(*(unsigned short *)(buf + 2), buf);
		_freea(buf);
	}
}

// OFFSET: 0x0054A501
// FUNCTION: fn_07004
void CNpcEvt::OnOpenDiaLog(CMsg *msg)
{
	if (msg != 0 && msg->par1 < 128 && msg->par3 < 1024) {
		PACKET_NPC_REQUEST req;
		memcpy_s(&req, sizeof(req), (void *)msg->par2, sizeof(req));
		char *buf = (char *)_malloca(msg->par3);
		memcpy_s(buf, msg->par3, (void *)msg->par4, msg->par3);
		CCharacterMgr::GetObj()->SendMsg(this, req.aid, CM_DIALOG, GetAccountID(), msg->par3, (int)buf, MSGpar::CVar());
		_freea(buf);
	}
}

// OFFSET: 0x00549AB0
// FUNCTION: fn_06990
void CNpcEvt::OnMapMove(CMsg *msg)
{

	if (msg != 0) {
		PACKET_WARP pkt = { 0 };
		_snprintf_s((char*)&pkt.mapName, sizeof(pkt.mapName), _TRUNCATE, "%s", (char *)msg->par2);  // 0x4f644f
		pkt.x = (short)msg->par3;
		pkt.y = (short)msg->par4;
		pkt.aid = GetAccountID();
		CCharacterMgr::GetObj()->SendMsg(this, msg->par5, CM_MAPMOVE, (int)&pkt, 0, 0, MSGpar::CVar());
	}
}

// 0x5497b7, 0x5497f8: the character that the message comes from, not one the message names
// OFFSET: 0x005497B7
// FUNCTION: fn_06980
void CNpcEvt::OnDisableItemMove(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_DISABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005497F8
// FUNCTION: fn_06982
void CNpcEvt::OnEnableItemMove(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_ENABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054AA7D
// FUNCTION: fn_07020
void CNpcEvt::OnSuccessRefItem(int aid, int position)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_SUCCESSOFITEMREF, position, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00549862
// FUNCTION: fn_06985
void CNpcEvt::OnFailedRefItem(int aid, int position)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_FAILUREOFITEMREF, position, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054A85B
// FUNCTION: fn_07011
void CNpcEvt::OnSetEffectState(int aid, int state)
{
	if (state == 0xd) {
		CCharacterMgr::GetObj()->SendMsg(this, aid, CM_SETEFFECTIVE, 0x2a1, 0x270f, 0, MSGpar::CVar());
		return;
	}
	if (state == 0xe)
		state = 0x10;
	else if (state == 0xf)
		state = 0x20;
	else if (state == 0x11)
		state = 0x80000;
	else if (state == 0x12)
		state = 0x100000;
	else if (state == 0x13)
		state = 0x200000;
	else if (state == 0x14)
		state = 0x400000;
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_SET_EFFFECTSTATE, state, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054A8F7
// FUNCTION: fn_07014
void CNpcEvt::OnSetFeeZeny(int aid, int zeny)
{
	CRoom *room = GetMyRoom();
	if (room != 0)
		room->SetFee(zeny);
}

// OFFSET: 0x0054A8EF
// FUNCTION: fn_07013
void CNpcEvt::OnSetFeeItem(int aid, int itid, int count)
{
	GetMyRoom();
}

// OFFSET: 0x0054A93F
// FUNCTION: fn_07016
void CNpcEvt::OnSetLevel(int aid, int low, int high)
{
	CRoom *room = GetMyRoom();
	if (room != 0)
		room->SetLevel(low, high);
}

// OFFSET: 0x0054A8D5
// FUNCTION: fn_07012
void CNpcEvt::OnSetExJob(int aid, int job)
{
	CRoom *room = GetMyRoom();
	if (room != 0)
		room->AddExJob(job);
}

// OFFSET: 0x0054A7A5
// FUNCTION: fn_07009
void CNpcEvt::OnResetStat(int aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_RESET_STAT, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054A787
// FUNCTION: fn_07008
void CNpcEvt::OnResetSkill(int aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_RESET_SKILL, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054A97F
// FUNCTION: fn_07018
void CNpcEvt::OnShowImage(unsigned long aid, int image, int type)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_SHOW_IMAGE, image, type, 0, MSGpar::CVar());
}

// OFFSET: 0x005495DC
// FUNCTION: fn_06973
void CNpcEvt::OnChangePalete(unsigned long aid, int type, int index)
{
	if (type < 0 || type > 1)
		type = 0;
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_CHANGEPALETTE, type, index, 0, MSGpar::CVar());
}

// OFFSET: 0x005496DB
// FUNCTION: fn_06977
void CNpcEvt::OnCompass(unsigned long aid, int a, int b, int c, int d, int e)
{
	__int64 v[4];  // 0x5496db

	v[0] = b;
	v[1] = c;
	v[2] = a;
	v[3] = e;
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_NZ_COMPASS, GetAccountID(), d, (int)v , MSGpar::CVar());
}

#pragma pack(push, 1)
struct AegisNpc36CheckPointPacket
{
	unsigned short header;
	unsigned long npcID;
	unsigned long aid;
	short x;
	short y;
	char mapName[16];
};
#pragma pack(pop)


// OFFSET: 0x00549637
// FUNCTION: fn_06975
void CNpcEvt::OnCheckPoint(unsigned long aid, int x, int y, __int64 name)
{
	AegisNpc36CheckPointPacket pkt;

	pkt.header = HEADER_NZ_CHECKPOINT;
	pkt.x = (short)x;
	pkt.y = (short)y;
	memcpy_s(pkt.mapName, sizeof(pkt.mapName), (const void *)name, 16);
	pkt.aid = aid;
	pkt.npcID = GetAccountID();
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_CHECKPOINT, (int)&pkt, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054AACD
// FUNCTION: fn_07022
void CNpcEvt::OnWaitDialog(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_WAIT_DIALOG, GetAccountID(), 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x005496B0
// FUNCTION: fn_06976
void CNpcEvt::OnCloseDialog(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_CLOSE_DIALOG, GetAccountID(), 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x0054A911
// FUNCTION: fn_07015
void CNpcEvt::OnSetItem(unsigned long aid, int itid, int count)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_SET_ITEM, GetAccountID(), itid, count , MSGpar::CVar());
}

// OFFSET: 0x0054960A
// FUNCTION: fn_06974
void CNpcEvt::OnChangeVar(unsigned long aid, int var, int value)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc != 0)
		pc->UpdateParameterValue(var, value);
}

// OFFSET: 0x00549749
// FUNCTION: fn_06978
void CNpcEvt::OnDLG_Write(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_DLG_WRITE, GetAccountID(), 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x0054A4BB
// FUNCTION: fn_07002
void CNpcEvt::OnNude(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_NUDE, 0, 0, 0, MSGpar::CVar());
}

void CNpcEvt::OnCartOn(unsigned long aid)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc != NULL)
		static_cast<CPC*>(pc)->AsyncLoadCart(true);
}

// OFFSET: 0x0054A49D
// FUNCTION: fn_07001
void CNpcEvt::OnNotifyStoredItem(unsigned long aid)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_NOTIFY_STOREDITEM, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00549B33
// FUNCTION: fn_06991
void CNpcEvt::OnMenu(unsigned long aid, int a, int b)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_MENU_LIST, GetAccountID(), a, b , MSGpar::CVar());
}

// OFFSET: 0x0054A95C
// FUNCTION: fn_07017
void CNpcEvt::OnShowDigit(unsigned long aid, int digit)
{
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, aid, CM_SHOWDIGIT, digit, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00549816
// FUNCTION: fn_06983
void CNpcEvt::OnEnableSkill(unsigned long aid, int skill, int level)
{
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, aid, CM_NPCEVENTADDSKILL, skill, level, 0, MSGpar::CVar());
}

// OFFSET: 0x005497D5
// FUNCTION: fn_06981
void CNpcEvt::OnDisableSkill(unsigned long aid, int skill)
{
	CCharacterMgr::GetObj()->SendMsg((CCharacter *)0, aid, CM_NPCEVENTDELETESKILL, skill, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054A9A1
// FUNCTION: fn_07019
void CNpcEvt::OnSound(unsigned long aid, CMsg *msg)
{
	PACKET_SOUND pkt;
	const char *text = (const char *)msg->par1;
	int mode = msg->par2;
	int act = msg->par3;
	int term = msg->par4;

	if (text != 0) {
		pkt.header = HEADER_ZC_SOUND;
		memcpy_s(pkt.name, 24, text, 24);
		pkt.name[23] = 0;
		pkt.act = (unsigned char)act;
		pkt.term = term;
		if (mode == 0) {
			CCharacter *pc = CCharacterMgr::GetObj()->FastFindCharacter(aid);
			if (pc != 0) {
				pkt.aid = 0;
				((CPC *)pc)->Send(0x23, (char *)&pkt);
			}
		} else if (mode == 1) {
			CCharacter *pc = CCharacterMgr::GetObj()->FastFindCharacter(aid);
			if (pc != 0) {
				pkt.aid = GetAccountID();
				((CPC *)pc)->Send(0x23, (char *)&pkt);
			}
		} else if (mode == 2) {
			pkt.aid = 0;
			m_mapRes->Send(0x23, (char *)&pkt, 0, 0);
		}
	}
}

// OFFSET: 0x00549774
// FUNCTION: fn_06979
void CNpcEvt::OnDLG_WriteStr(unsigned long aid)
{
	PACKET_NPC_DIALOG pkt;

	CCharacter *pc = CCharacterMgr::GetObj()->FastFindCharacter(aid);
	if (pc != 0) {
		pkt.header = HEADER_ZC_OPEN_EDITDLGSTR;
		pkt.aid = GetAccountID();
		((CPC *)pc)->Send(6, (char *)&pkt);
	}
}

// OFFSET: 0x0054B020
// FUNCTION: fn_07028
void CNpcEvt::OnZNCloseDialog(int key)
{
	PACKET_ZN_NPCEVENT pkt;

	pkt.header = HEADER_ZN_ANSWER;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	pkt.cmd = 6;
	pkt.value = 0;
	CCharacterMgr::GetObj()->SendToNPCServer(sizeof(pkt), (char *)&pkt);
}

// OFFSET: 0x00549925
// FUNCTION: fn_06987
void CNpcEvt::OnInputEditDlg(int value, unsigned long key)
{
	PACKET_ZN_NPCEVENT pkt;

	pkt.header = HEADER_ZN_ANSWER;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	pkt.cmd = 5;
	pkt.value = value;
	CCharacterMgr::GetObj()->SendToNPCServer(sizeof(pkt), (char *)&pkt);
}

// OFFSET: 0x00549975
// FUNCTION: fn_06988
void CNpcEvt::OnInputEditDlgStr(int value, unsigned long key)
{
	PACKET_ZN_NPCEVENT pkt;

	pkt.header = HEADER_ZN_ANSWER;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	pkt.cmd = 7;
	pkt.value = value;
	CCharacterMgr::GetObj()->SendToNPCServer(sizeof(pkt), (char *)&pkt);
}

// OFFSET: 0x0054AC19
// FUNCTION: fn_07024
void CNpcEvt::OnWarpCharBetweenServer(unsigned long aid)
{
	CNpcEvtTrace("OnWarpCharBetweenServer\n");
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc != 0)
		((CPC *)pc)->ServerMove();
}

// OFFSET: 0x0054B251
// FUNCTION: fn_07033
void CNpcEvt::UseSkillToPC(unsigned long aid, unsigned long src, int skill, int level, int a, int b)
{

	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == 0)
		return;
	switch (skill) {
	case SKID_AL_HEAL:
	{
		if (pc->IsRightProperty(PROPERTY_UNDEAD) != 0)
			return;
		const int factor = level * 8 + 4;
		const int amount = level == 10 ? 9999 : ((a + b) / 8) * factor;
		CCharacterMgr::GetObj()->SendMsg(this, pc, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
		((CPC *)pc)->NotifyUseSkill(SKID_AL_HEAL, aid, src, (AEGIS_USESKILL_LEVEL)amount, true);
		return;
	}
	case SKID_AL_INCAGI:
	{
		const int amount = (level + 2) * 20000;
		pc->SetEffective(EFST_INC_AGI, amount, level, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, pc, CM_AGI_CHANGE, level + 2, amount, skill, MSGpar::CVar());
		break;
	}
	case SKID_AL_BLESSING:
	{
		const int time = (level * 5 + 10) * 4000;
		CCharacterMgr::GetObj()->SendMsg(this, pc, CM_BLESSING_FROM_ACOLYTE, level, (level + 2) * 20000, 0, MSGpar::CVar());  // 0x54b339: no hit bonus
		break;
	}
	case SKID_AL_CURE:
		CCharacterMgr::GetObj()->SendMsg(this, pc, CM_CURE_FROM_ACOLYTE, 0, 0, 0, MSGpar::CVar());
		break;
	default:
		if (g_skillTypeInfoMgr.GetType((unsigned short)skill) == 2) {
			MSG_TYPE1_TWODWORD pos = { 0 };
			pos.data1 = pc->GetParameterValue64(VAR_CURXPOS);
			pos.data2 = pc->GetParameterValue64(VAR_CURYPOS);
			g_skillTypeInfoMgr.SendMsg(pc, skill, SM_USE_SKILL, level, 0, (int)&pos, MSGpar::CVar());
		} else {
			g_skillTypeInfoMgr.SendMsg(pc, skill, SM_USE_SKILL, level, pc->GetAccountID(), 0, MSGpar::CVar());
		}
		return;
	}
	((CPC *)pc)->NotifyUseSkill((unsigned short)skill, aid, src, level, true);
}

// OFFSET: 0x00548744
// FUNCTION: fn_06949
void CNpcEvt::CheckTouchObjects()
{
	std::set<unsigned long>::iterator it = m_touchObjects.begin();
	while (it != m_touchObjects.end()) {
		CCharacter *pc = CCharacterMgr::GetObj()->FastFindCharacter(*it);
		if (pc == 0) {
			it = m_touchObjects.erase(it);
		} else {
			int x;
			int y;
			int map;
			pc->GetParameterValue(VAR_CURXPOS, x);
			pc->GetParameterValue(VAR_CURYPOS, y);
			pc->GetParameterValue(VAR_MAPID, map);
			if (abs(m_pathInfo.m_moveInfo.xPos - x) > m_characterInfo.xSize || abs(m_pathInfo.m_moveInfo.yPos - y) > m_characterInfo.ySize || m_characterInfo.mapID != map)
				it = m_touchObjects.erase(it);
			else
				++it;
		}
	}
}

// OFFSET: 0x00548BC6
// FUNCTION: fn_06962
bool CNpcEvt::IsTouchObject(unsigned long aid)
{
	if (m_touchObjects.find(aid) == m_touchObjects.end())
		return false;
	return true;
}

// OFFSET: 0x00548723
// FUNCTION: fn_06948
void CNpcEvt::AddTouchObjects(unsigned long aid)
{
	m_touchObjects.insert(aid);
}

// OFFSET: 0x00549D06
// FUNCTION: fn_06994
void CNpcEvt::OnMsgFromNPCServer(unsigned long senderAID, unsigned long receiverAID, CMsg *msg, unsigned long par1, unsigned long par2)
{
	if (msg == 0)
		return;
	switch (msg->GetMsgID()) {
	case NPC2ZMSG_ADDSKILL:
		AddSkill(msg);
		return;
	case NPC2ZMSG_SETARENAEVENTSIZE:
		CNpcEvtTrace("NPC2ZMSG_SETARENAEVENTSIZE%d\n", msg->par1);
		m_arenaEventSize = msg->par1;
		return;
	case NPC2ZMSG_MAKEWAITINGROOM:
		CNpcEvtTrace("NPC2ZMSG_MAKEWAITINGROOM\n");
		OnMakeWaitingRoom(msg->par1, msg->par2, msg->par3);
		return;
	case NPC2ZMSG_ENABLEARENA:
		CNpcEvtTrace("NPC2ZMSG_ENABLEARENA\n");
		m_isArenaPossible = 1;
		return;
	case NPC2ZMSG_DISABLEARENA:
		CNpcEvtTrace("NPC2ZMSG_DISABLEARENA\n");
		m_isArenaPossible = 0;
		return;
	case NPC2ZMSG_WARPWAITINGPCTOARENA:
		CNpcEvtTrace("NPC2ZMSG_WARPWAITINGPCTOARENA\n");
		OnWarpWaitingPCTOARENA(msg);
		return;
	case NPC2ZMSG_RESETMYMOB:
		CNpcEvtTrace("NPC2ZMSG_RESETMYMOB\n");
		OnResetMyMob();
		return;
	case NPC2ZMSG_WARPALLPCINTHEMAP:
		CNpcEvtTrace("NPC2ZMSG_WARPALLPCINTHEMAP\n");
		OnWarpAllPCInTheMap(msg);
		return;
	case NPC2ZMSG_BROADCASTINTHEMAP:
		OnBroadcastInthemap(msg);
		return;
	case NPC2ZMSG_BROADCASTINTHEMAP2:
	case NPC2ZMSG_BROADCASTINSERVER:
		OnBroadcast(msg);
		return;
	case NPC2ZMSG_OPENDIALOG:
		OnOpenDiaLog(msg);
		return;
	case NPC2ZMSG_OPENDIALOG2:
		OnOpenDiaLog2(msg);
		return;
	case NPC2ZMSG_ENABLENPC:
		Enable();
		return;
	case NPC2ZMSG_DISABLENPC:
		Disable();
		return;
	case NPC2ZMSG_MAPMOVE:
		OnMapMove(msg);
		return;
	case NPC2ZMSG_DISABLEITEMMOVE:
		OnDisableItemMove(senderAID);
		return;
	case NPC2ZMSG_ENABLEITEMMOVE:
		OnEnableItemMove(senderAID);
		return;
	case NPC2ZMSG_SUCCESSREFITEM:
		OnSuccessRefItem(senderAID, (int)msg->par1);
		return;
	case NPC2ZMSG_FAILEDREFITEM:
		OnFailedRefItem(senderAID, (int)msg->par1);
		return;
	case NPC2ZMSG_SETEFFECTSTATE:
		OnSetEffectState(senderAID, msg->par2);
		return;
	case NPC2ZMSG_ARENAROOM_SETFEEZENY:
		OnSetFeeZeny(senderAID, msg->par1);
		return;
	case NPC2ZMSG_ARENAROOM_SETFEEITEM:
		OnSetFeeItem(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_ARENAROOM_SETLEVEL:
		OnSetLevel(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_ARENAROOM_SETEXJOB:
		OnSetExJob(senderAID, msg->par1);
		return;
	case NPC2ZMSG_CHANGE_MONEY:
		OnChangeMoney(senderAID, msg->par1);
		return;
	case NPC2ZMSG_RESET_STAT:
		OnResetStat(senderAID);
		return;
	case NPC2ZMSG_RESET_SKILL:
		OnResetSkill(senderAID);
		return;
	case NPC2ZMSG_SHOWIMAGE:
		OnShowImage(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_CHANGEPALLETE:
		OnChangePalete(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_COMPASS:
		OnCompass(senderAID, msg->par1, msg->par2, msg->par3, msg->par4, msg->par5);
		return;
	case NPC2ZMSG_CHECKPOINT:
		OnCheckPoint(senderAID, msg->par1, msg->par2, msg->par3);
		return;
	case NPC2ZMSG_WAITDIALOG:
		OnWaitDialog(senderAID);
		return;
	case NPC2ZMSG_WAITDIALOG2:
		OnWaitDialog2(senderAID, msg->par1);
		return;
	case NPC2ZMSG_CLOSEDIALOG:
		OnCloseDialog(senderAID);
		return;
	case NPC2ZMSG_SETITEM:
		OnSetItem(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_CHANGEITEM:
		OnChangeItem(senderAID, msg->par1, msg->par2, msg->par3, msg->par4, msg->par5);
		return;
	case NPC2ZMSG_HEAL:
		CCharacterMgr::GetObj()->SendMsg(this, senderAID, CM_HEAL_BYPERCENT, msg->par1, msg->par2, 0, MSGpar::CVar());
		return;
	case NPC2ZMSG_CHANGEVAR:
		OnChangeVar(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_DLGWRITE:
		OnDLG_Write(senderAID);
		return;
	case NPC2ZMSG_NUDE:
		OnNude(senderAID);
		return;
	case NPC2ZMSG_STORE:
		OnNotifyStoredItem(senderAID);
		return;
	case NPC2ZMSG_MENU:
		OnMenu(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_TRADERCMD:
		if (msg->par1 == 0)
			AddTradeItem((int)msg->par2, (int)msg->par3);
		else if (msg->par1 == 2)  // 0x549fba
			AddMarketItem((int)msg->par2, (int)msg->par3, (int)msg->par4, (int)msg->par5);
		return;
	case 0x58:
		OnTradeBuy(senderAID, (int)msg->par1);
		return;
	case 0x59:
		OnTradeSell(senderAID);
		return;
	case 0x5a:
		OnMarketOpen(CCharacterMgr::GetObj()->FindCharacter(senderAID, PC_TYPE), (int)msg->par1);
		return;
	case 0x5c:
		OnSeparateCard(senderAID, msg, par1);
		return;
	case 0x5e:
		ClearTradeItem((int)msg->par1);
		return;
	case NPC2ZMSG_SHOWDIGIT:
		OnShowDigit(senderAID, msg->par1);
		return;
	case NPC2ZMSG_ENABLESKILL:
		OnEnableSkill(senderAID, msg->par1, msg->par2);
		return;
	case NPC2ZMSG_DISABLESKILL:
		OnDisableSkill(senderAID, msg->par1);
		return;
	case NPC2ZMSG_SOUND:
		OnSound(senderAID, msg);
		return;
	case NPC2ZMSG_DLGWRITESTR:
		OnDLG_WriteStr(senderAID);
		return;
	case NPC2ZMSG_CHANGE_EXP:
		CCharacterMgr::GetObj()->SendMsg(this, senderAID, CM_ADD_EXP, msg->par1, 0, 0, MSGpar::CVar());
		return;
	case NPC2ZMSG_USESKILL_TO_PC:
		UseSkillToPC(senderAID, receiverAID, msg->par1, msg->par2, msg->par3, msg->par4);
		return;
	case NPC2ZMSG_CASH_TRADERCMD:
		OnCashTradeNpcCommandRegister(receiverAID, msg);
		return;
	case NPC2ZMSG_RELOAD_MOBILEEVENT:
		OnReloadMobileEvent(senderAID, msg);
		return;
	case NPC2ZMSG_EVENTITEM:
		OnEventItem(senderAID, (int)msg->par1, (int)msg->par2, (int)msg->par3);
		return;
	case NPC2ZMSG_MYMOB_SKILLUSE:
	case NPC2ZMSG_MYMOB_SKILLUSE2:
		OnMyMobSkillUse(  msg);
		return;
	case NPC2ZMSG_WIDEMOB_SKILLUSE:
		OnWideMobSkillUse(senderAID, msg, par1, par2);
		return;
	case NPC2ZMSG_WIDEMOB_SKILLUSE2:
		OnWideMobSkillUse2(senderAID, msg);
		return;
	case NPC2ZMSG_GETITEMSOCKET:
		OnGetItemSocket(senderAID, msg, par1);
		return;
	case NPC2ZMSG_NONSLOT_GETITEMSOCKET:
		OnNonSlotGetItemSocket(senderAID, msg, par1);
		return;
	case NPC2ZMSG_MOBTOMBCLICK:
		MobTombClick(senderAID);
		return;
	default:
		return;
	}
}

// OFFSET: 0x0054951F
// FUNCTION: fn_06972
void CNpcEvt::OnChangeMoney(int aid, int zeny)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_CHANGE_MONEY, zeny, 0, 0, MSGpar::CVar());
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (ch != NULL)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			itemLogDB->SetMoneyLog(0x12, (CPC*)ch, NULL, zeny, 0, 0, 0);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
}

// OFFSET: 0x0054A4D9
// FUNCTION: fn_07003
void CNpcEvt::OnOpenDiaLog2(CMsg* msg)
{
	CCharacterMgr::GetObj()->SendMsg(this, msg->par1, CM_DIALOG2, msg->par2, msg->par3, msg->par4, MSGpar::CVar());
}

// OFFSET: 0x0054AA9D
// FUNCTION: fn_07021
void CNpcEvt::OnWaitDialog2(unsigned long aid, int value)
{
	CCharacterMgr::GetObj()->SendMsg(this, aid, CM_WAIT_DIALOG2, value, GetAccountID(), 0, MSGpar::CVar());
}

// OFFSET: 0x0054A766
// FUNCTION: fn_07007
void CNpcEvt::OnReloadMobileEvent(unsigned long aid, CMsg* msg)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, aid, CM_NPCEVENT_RELOADMOBILEEVENT, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0054983B
// FUNCTION: fn_06984
void CNpcEvt::OnEventItem(unsigned long aid, int par1, int par2, int par3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, aid, CM_QUEST_EVENTITEM, par1, par2, par3, MSGpar::CVar());
}

// OFFSET: 0x00548B3D
// FUNCTION: fn_06959
int CNpcEvt::IsArenaPossible()
{
	if (m_isArenaPossible != 0)
	{
		CRoom* room = g_roomMgr.SearchRoom(GetRoomID());
		if (room != NULL)
		{
			const int size = m_arenaEventSize;
			if (room->GetSize() > size)
				return 1;
		}
	}
	return 0;
}

// OFFSET: 0x0054897F
// FUNCTION: fn_06955
CRoom* CNpcEvt::GetMyRoom()
{
	unsigned long roomID = GetRoomID();
	if (g_roomMgr.GetOwner(roomID) == GetAccountID())
		return g_roomMgr.SearchRoom(roomID);
	return NULL;
}

// OFFSET: 0x00548947
// FUNCTION: fn_06954
int CNpcEvt::GetEmblemVersion()
{
	if (m_characterInfo.GuildID <= 0)
		return 0;
	CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild == NULL)
		return 0;
	if (m_flagGraffitiNum == 0)
		return guild->GetEmblemVersion();
	return -m_flagGraffitiNum;
}


// OFFSET: 0x005499C5
// FUNCTION: fn_06989
void CNpcEvt::OnMakeWaitingRoom(int len, __int64 name, int fee)
{
	char buf[128];
	unsigned long roomID;

	memset(buf, 0, sizeof(buf));
	if (len > 128)
		return;
	memcpy_s(buf, 128, (char*)name, len);
	unsigned char result = g_roomMgr.CreateRoom(buf, m_characterInfo.accountName, GetAccountID(), fee, roomID, "");
	CRoom* room = g_roomMgr.SearchRoom(roomID);
	if (room != NULL)
	{
		if (fee != 0)
			room->SetRoomType(2);
		else
			room->SetRoomType(3);
	}
	if (result == 0)
	{
		SetRoomID(roomID);
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_MULTICAST_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x0054AC3B
// FUNCTION: fn_07025
void CNpcEvt::OnWarpWaitingPCTOARENA(CMsg *msg)
{
	char name[16];
	PACKET_WARP pkt;

	if (msg == 0 || msg->par1 >= 16)
		return;
	memset(name, 0, sizeof(name));
	memcpy_s(name, sizeof(name), (void *)msg->par2, msg->par1);
	int x = msg->par3;
	int y = msg->par4;
	unsigned long roomID = GetRoomID();
	if (g_roomMgr.GetOwner(roomID) != GetAccountID())
		return;
	CRoom *room = g_roomMgr.SearchRoom(roomID);
	if (room == 0)
		return;
	const int max = m_arenaEventSize;
	if (room->GetSize() <= max)
		return;
	unsigned long aid = room->GetFirstMemberAID();
	for (int i = 0; aid != 0 && i < m_arenaEventSize; i++) {
		OnChangeMoney(aid, -room->GetFee());
		room->ExitRoom(aid);
		memcpy_s(&pkt.mapName, sizeof(pkt.mapName), name, sizeof(name));
		pkt.x = (short)(rand() % 3 + x);
		pkt.y = (short)(rand() % 3 + y);
		pkt.aid = GetAccountID();
		CCharacterMgr::GetObj()->SendMsg(this, aid, CM_MAPMOVE, (int)&pkt, 0, 0, MSGpar::CVar());
		aid = room->GetFirstMemberAID();
	}
}

// OFFSET: 0x0054AAF8
// FUNCTION: fn_07023
void CNpcEvt::OnWarpAllPCInTheMap(CMsg *msg)
{
	if (msg == 0 || msg->par1 >= 16)
		return;

	int mapID = m_mapRes->GetID();
	std::vector<unsigned long> aids;
	m_mapRes->ForEach([&aids, mapID](CCharacter* ch)
	{
		if (ch != 0 && ch->GetType() == PC_TYPE)
		{
			int curMap = 0;
			ch->GetParameterValue(VAR_MAPID, curMap);
			if (curMap == mapID)
				aids.push_back(ch->GetAccountID());
		}
	});

	char name[16] = { 0 };
	memcpy_s(name, sizeof(name), (void *)msg->par2, msg->par1);
	int x = msg->par3;
	int y = msg->par4;
	for (std::vector<unsigned long>::iterator it = aids.begin(); it != aids.end(); ++it)
	{
		unsigned long aid = *it;
		PACKET_WARP pkt;
		memcpy_s(&pkt.mapName, sizeof(pkt.mapName), name, sizeof(name));
		pkt.x = (short)(rand() % 3 + x);
		pkt.y = (short)(rand() % 3 + y);
		pkt.aid = GetAccountID();
		CCharacterMgr::GetObj()->SendMsg(this, aid, CM_MAPMOVE, (int)&pkt, 0, 0, MSGpar::CVar());
	}
}

#pragma pack(push, 1)
struct AegisSellItemInfo {
	int price;
	int discountPrice;
	unsigned char type;
	ITEMID ITID;
};
#pragma pack(pop)



// OFFSET: 0x00549BEB
// FUNCTION: fn_06993
int CNpcEvt::OnMsg(CCharacter *sender, CCharacter *target, unsigned long msg, int a, int b, int c, MSGpar::CVar var)
{
	switch (msg) {
	case CM_WARP_CHARACTER_BETWEENSERVER:
		OnWarpCharBetweenServer(a);
		return 0;
	case CM_PURCHASE_ITEM:
		OnPurchaseItem(sender, 0);  // 0x549beb: no trade number
		return 0;
	case CM_ZN_CLOSE_DIALOG:
		OnZNCloseDialog(a);
		return 0;
	case CM_INPUT_EDITDLG:
		OnInputEditDlg(a, b);
		return 0;
	case CM_INPUT_EDITDLGSTR:
		OnInputEditDlgStr(a, b);
		return 0;
	case CM_PC_TOUCH_IN_NPC:
		if (sender->GetType() == PC_TYPE) {
			switch (m_npcType) {
			case 1:
			case 2:
			case 4:
				m_npcStateUpdater.OnCallClickEvent((CPC *)sender, 0);
				return 0;
			case 3:
				m_npcStateUpdater.OnTradeStart((CPC *)sender, 0);
				return 0;
			case 0x24:
				m_npcStateUpdater.OnCashTradeStart((CPC *)sender, target->GetAccountID(), 0);
				return 0;
			case 0x2e:
				m_npcStateUpdater.OnClickMobTombEvent((CPC *)sender, 0);
				return 0;
			}
		}
		break;
	case CM_MULTICAST_ROOM_NEWENTRY:
		MulticastRoomNewEntry(a);
		return 0;
	default:
		CNPC::OnMsg(sender, target, msg, a, b, c, var);
		break;
	}
	return 0;
}

// OFFSET: 0x00548DA6
// FUNCTION: fn_06964
void CNpcEvt::MulticastRoomNewEntry(unsigned long roomID)
{
	if (g_roomMgr.GetOwner(roomID) == GetAccountID()) {
		std::vector<ClientCache *> &list = m_neighborCache.GetListPoint();
		for (std::vector<ClientCache *>::iterator it = list.begin(); it != list.end(); ++it) {
			CPC *pc = CCharacterMgr::GetObj()->FindCharacterByIndex((*it)->AID, 0);
			if (pc == 0)
				continue;
			unsigned long pcRoom = pc->GetRoomID();
			if (pcRoom != GetRoomID())
				CCharacterMgr::GetObj()->SendMsg(this, pc, CM_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
		}
	}
}

// OFFSET: 0x0054A27A
// FUNCTION: fn_06995
void CNpcEvt::OnMyMobSkillUse(  CMsg *msg)
{
	unsigned long mob = FindMyMobAID((const char *)msg->par1);
	if (mob > 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, mob, CM_NPC_FORCE_USE_SKILL, (int)msg, 0, 0, MSGpar::CVar());
}

#pragma pack(push, 1)
struct AegisNpcDialogPacket {
	short header;
	unsigned long aid;
	unsigned short length;
	unsigned int type;
};
#pragma pack(pop)


// OFFSET: 0x0054880D
// FUNCTION: fn_06950
void CNpcEvt::Dialog(const char *text, unsigned int type)
{
	int len = (int)strlen(text) + 1;
	AegisNpcDialogPacket pkt;
	pkt.header = 0x2721;
	pkt.length = (unsigned short)(len + 12);
	pkt.aid = GetAccountID();
	pkt.type = type;
	CZNPC2Msg msg;
	msg.SetMsgID(NPC2ZMSG_OPENDIALOG);
	msg.par1 = 0xc;
	msg.par2 = (int)&pkt;
	msg.par3 = len;
	msg.par4 = (int)text;
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(0, GetAccountID(), &msg, 0, 0);
}

struct AegisWideMobSkillInfo {
	int x;
	int y;
	int range;
	const char *name;
	int data[4];
};


// OFFSET: 0x0054ADA4
// FUNCTION: fn_07026
void CNpcEvt::OnWideMobSkillUse2(unsigned long aid, CMsg *msg)
{
	AegisWideMobSkillInfo *info = (AegisWideMobSkillInfo *)msg->par1;
	CMsg data;
	data.par2 = info->data[0];
	data.par3 = info->data[1];
	data.par4 = info->data[2];
	data.par5 = info->data[3];
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(info->x, info->y, info->range, &sections);
	for (int i = 0; i < 4; i++) {
		std::vector<CCharacter *> *list = sections.section[i];
		if (list == NULL)
			continue;
		for (std::vector<CCharacter *>::iterator it = list->begin(); it != list->end(); ++it) {
			CCharacter *target = *it;
			if (target == NULL || target->GetType() != NPC_MOB_TYPE)
				continue;
			CCharacter *npc = CCharacterMgr::GetObj()->FindCharacter(target->GetAccountID(), 1);
			if (npc == NULL || strcmp(((CNPC *)npc)->m_characterInfo.accountName, info->name) != 0)
				continue;
			int tx;
			int ty;
			target->GetParameterValue(VAR_CURXPOS, tx);
			target->GetParameterValue(VAR_CURYPOS, ty);
			if (abs(info->x - tx) > info->range || abs(info->y - ty) > info->range)
				continue;
			CCharacterMgr::GetObj()->SendMsg(NULL, target->GetAccountID(), CM_NPC_FORCE_USE_SKILL, (int)&data, 0, 0,
				MSGpar::CVar());
			return;
		}
	}
}

#pragma pack(push, 1)
// The answer of the socket requests, ZC 0x2719: the NPC id and key, command 4 and 2 (no item) or 3 (an item).
struct AegisNpcSocketPacket {
	short header;
	unsigned long npcID;
	unsigned long key;
	unsigned char cmd;
	int value;
};
#pragma pack(pop)


// OFFSET: 0x00549882
// FUNCTION: fn_06986
void CNpcEvt::OnGetItemSocket(unsigned long aid, CMsg *msg, int key)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == NULL)
		return;
	AegisNpcSocketPacket pkt;
	pkt.header = 0x2719;
	pkt.cmd = 4;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	int sockets[4] = { 0 };
	sockets[0] = msg->par2;
	sockets[1] = msg->par3;
	sockets[2] = msg->par4;
	sockets[3] = msg->par5;
	IVItItem *item = ((CPC *)pc)->m_pcitemInventoryMgr.OnGetItemSocket(msg->par1, sockets);
	pkt.value = (item != NULL) + 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char *)&pkt);
}

// OFFSET: 0x0054A3F8
// FUNCTION: fn_07000
void CNpcEvt::OnNonSlotGetItemSocket(unsigned long aid, CMsg *msg, int key)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == NULL)
		return;
	AegisNpcSocketPacket pkt;
	pkt.header = 0x2719;
	pkt.cmd = 4;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	int sockets[4] = { 0 };
	sockets[0] = msg->par2;
	sockets[1] = msg->par3;
	sockets[2] = msg->par4;
	sockets[3] = msg->par5;
	IVItItem *item = ((CPC *)pc)->m_pcitemInventoryMgr.OnGetNonSlotItemSocket((ITEMID)msg->par1, sockets, 0);
	pkt.value = (item != NULL) + 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char *)&pkt);
}

void CNpcEvt::OnNonSlotGetItemSocket2(unsigned long aid, CMsg *msg, int key)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == NULL)
		return;
	unsigned char kind = (unsigned char)msg->par1;
	unsigned short index = (unsigned short)((unsigned int)msg->par1 >> 16);
	AegisNpcSocketPacket pkt;
	pkt.header = 0x2719;
	pkt.cmd = 4;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	int sockets[4] = { 0 };
	sockets[0] = msg->par2;
	sockets[1] = msg->par3;
	sockets[2] = msg->par4;
	sockets[3] = msg->par5;
	if (kind > 0x14)
		kind = 0x14;
	IVItItem *item = ((CPC *)pc)->m_pcitemInventoryMgr.OnGetNonSlotItemSocket(index, sockets, kind);
	pkt.value = (item != NULL) + 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char *)&pkt);
}

// 0x54a33e: called by the script itself, since the message's par1 has no room for the whole item number
// OFFSET: 0x0054A33E
// FUNCTION: fn_06999
void CNpcEvt::OnNonSlotGetItemSocket2(unsigned long aid, ITEMID itemID, int refLevel, int card1, int card2, int card3, int card4, int key)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == NULL)
		return;
	AegisNpcSocketPacket pkt;
	pkt.header = 0x2719;
	pkt.cmd = 4;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	int sockets[4] = { card1, card2, card3, card4 };
	if (refLevel > 0x14)
		refLevel = 0x14;
	if (refLevel < 0)
		refLevel = 0;
	IVItItem *item = ((CPC *)pc)->m_pcitemInventoryMgr.OnGetNonSlotItemSocket(itemID, sockets, (unsigned char)refLevel);
	pkt.value = (item != NULL) + 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char *)&pkt);
}

// OFFSET: 0x0054AEEF
// FUNCTION: fn_07027
void CNpcEvt::OnWideMobSkillUse(unsigned long aid, CMsg *msg, int x, int y)
{
	CMsg data;
	data.par2 = msg->par2;
	data.par3 = msg->par3;
	data.par4 = msg->par4;
	data.par5 = msg->par5;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(x, y, msg->par1, &sections);
	for (int i = 0; i < 4; i++) {
		std::vector<CCharacter *> *list = sections.section[i];
		if (list == NULL)
			continue;
		for (std::vector<CCharacter *>::iterator it = list->begin(); it != list->end(); ++it) {
			CCharacter *target = *it;
			if (target == NULL || target->GetType() != NPC_MOB_TYPE)
				continue;
			int tx;
			int ty;
			target->GetParameterValue(VAR_CURXPOS, tx);
			target->GetParameterValue(VAR_CURYPOS, ty);
			if (abs(x - tx) > msg->par1 || abs(y - ty) > msg->par1)
				continue;
			CCharacterMgr::GetObj()->SendMsg(NULL, target->GetAccountID(), CM_NPC_FORCE_USE_SKILL, (int)&data, 0, 0,
				MSGpar::CVar());
		}
	}
}

// OFFSET: 0x00548BF3
// FUNCTION: fn_06963
void CNpcEvt::MobTombClick(unsigned int clicker)
{
	const stMobTombInfo &tomb = GetMapRes()->GetMobTombInfo(GetAccountID());
	if (tomb.Mob_Name.size() == 0)
		return;
	char buf[128] = { 0 };
	const CScriptMobTombInfo::MobTombInfo &info = InstanceCScriptMobTombInfo()->GetMobTombInfo();
	sprintf_s(buf, sizeof(buf), "[ ^FF0000%s^000000 ]", tomb.Mob_Name.c_str());
	Dialog(buf, clicker);
	sprintf_s(buf, sizeof(buf), "%s", info.DialogMsg[0].c_str());
	Dialog(buf, clicker);
	sprintf_s(buf, sizeof(buf), "%s : ^FF0000%d:%d^000000", info.DialogMsg[1].c_str(), tomb.Dead_hour, tomb.Dead_min);
	Dialog(buf, clicker);
	sprintf_s(buf, sizeof(buf), "%s", info.DialogMsg[2].c_str());
	Dialog(buf, clicker);
	sprintf_s(buf, sizeof(buf), "[^FF0000%s^000000]", tomb.MPV_Name.c_str());
	Dialog(buf, clicker);
	CMsg msg;
	msg.SetMsgID(NPC2ZMSG_CLOSEDIALOG);
	CCharacterMgr::GetObj()->SendMsgFromNPCServer(clicker, GetAccountID(), &msg, 0, 0);
}

#pragma pack(push, 1)
struct AegisCashListHeader {
	short header;
	short length;
	int count;
	int point;
};

struct AegisCashErrorPacket {
	short header;
	int zero;
	int point;
	short code;
};
#pragma pack(pop)


// OFFSET: 0x005491B0
// FUNCTION: fn_06970
void CNpcEvt::OnCashTradeNpcCommandRegister(unsigned long aid, CMsg *msg)
{
	char *name = (char *)msg->par1;
	if (name == NULL || name[0] == 0)  // 0x5491c7
		return;
	if (m_npcType != 0x24)
		return;
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 1);
	if (pc == NULL)
		return;
	NpcInfo *info = &static_cast<CNPC *>(pc)->m_characterInfo;  // type 1: an NPC
	if (info == NULL)
		return;
	strcpy(info->cashShopName, name);
	std::vector<CCashItemShopScript::CProduct> *products = CCashItemShopScript::GetObj()->GetStandMapPtr(std::string(name));
	if (products == NULL || products->begin() == products->end())
		return;
	std::vector<CCashItemShopScript::CProduct> &cash = *(std::vector<CCashItemShopScript::CProduct> *)&m_cashMap;
	for (std::vector<CCashItemShopScript::CProduct>::iterator it = products->begin(); it != products->end(); ++it)
		cash.push_back(*it);
}

// OFFSET: 0x0054904F
// FUNCTION: fn_06969
void CNpcEvt::OnCashItemList(CPC* pc, int in_CashPoint, int in_Point)
{
	char buf[0x800];
	int len = 0;
	AegisSellItemInfo item;
	if (in_CashPoint < 0)
	{
		AegisCashErrorPacket err;
		err.header = 0x289;
		err.zero = 0;
		err.point = 0;
		err.code = 2;
		pc->Send(sizeof(err), (char*)&err);
		return;
	}
	for (std::vector<CCashItemShopScript::CProduct>::iterator it = m_cashMap.begin(); it != m_cashMap.end(); it++)
	{
		const int price = it->price;
		if ((int)it->ITID < 1)
			continue;
		CITP* itp = g_itpMgr.GetITP(it->ITID);
		if (itp == NULL)
			continue;
		item.price = price;
		item.discountPrice = price;
		item.type = (unsigned char)itp->GetType();
		item.ITID = itp->m_ITID;
		memcpy_s(buf + len, sizeof(buf) - len, &item, sizeof(item));
		len += sizeof(item);
		if (len > 2000)
			break;
	}
	{
		AegisCashListHeader head;
		head.header = 0x287;
		head.count = in_CashPoint;
		head.point = in_Point;
		head.length = (short)(len + sizeof(head));
		pc->Send(sizeof(head), (char*)&head);
		pc->Send(len, buf);
	}
}

// a player's name with its last two characters hidden when `mask` is set (the special item announcement)
// OFFSET: 0x004F587A
// FUNCTION: fn_05580
std::vector<char> GetMarkingName(const char *name, bool mask)
{
	std::vector<char> result(name, name + 0x18);
	if (!mask)
		return result;
	unsigned int pos = 0;
	for (int i = 0; i < 0x18; ) {
		if (name[i] == 0)
			break;
		pos = (pos << 16) + i;
		if (IsDBCSLeadByte(name[i]))
			i += 2;
		else
			i++;
	}
	int last = pos & 0xffff;
	if (last >= 2) {
		if (IsDBCSLeadByte(name[last])) {
			for (int j = 0; j < 2; j++)
				result[last + j] = '*';
			return result;
		}
		result[last] = '*';
	}
	int prev = pos >> 16;
	if (prev >= 2) {
		if (IsDBCSLeadByte(name[prev])) {
			for (int j = 0; j < 2; j++)
				result[prev + j] = '*';
		} else {
			result[prev] = '*';
		}
	}
	return result;
}

// OFFSET: 0x00549244
// FUNCTION: fn_06971
void CNpcEvt::OnChangeItem(unsigned long aid, int itid, int count, int key, int announce, int log)
{
	CCharacter *pc = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (pc == NULL)
		return;
	AegisNpcSocketPacket pkt;
	pkt.header = 0x2719;
	pkt.cmd = 4;
	pkt.npcID = GetAccountID();
	pkt.key = key;
	IVItItem *item = ((CPC *)pc)->UpdateBodyItemCountByNPC((ITEMID)itid, count, true);
	if (item != NULL) {
		pkt.value = 3;
		if (announce > 0) {
			CVarLenPacketPtr<PACKET_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN, 0x18> packet;
			packet->PacketType = HEADER_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN;
			packet->type = 2;
			packet->ITID = (ITEMID)itid;
			const bool isMask = CGVar::GetObj()->m_bIsMaskPlayerNameBSI;
			std::vector<char> name = GetMarkingName(static_cast<CPC *>(pc)->m_characterInfo.characterName, isMask);
			unsigned char len = (unsigned char)name.size();
			packet.add(&len, 1);
			packet.add((unsigned char *)&name[0], len);
			unsigned char two = sizeof(ITEMID);
			packet.add(&two, 1);
			const ITEMID boxITID = itid;
			packet.add((unsigned char *)&boxITID, sizeof(boxITID));
			packet->PacketLength = (short)packet.size();
			C2InterServerClient::GetObj()->Send(packet->PacketLength, (char *)packet);
}
		const bool isLog = itid == 0x6337 ? true : log > 0;  // 0x5493b1: this item is always written, as type 0x4b
		if (isLog) {
			CITP *itp = g_itpMgr.GetITP(itid);
			if (itp != NULL) {
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL) {
					if (itp->IsApparel()) {
						if (itemLogDB->SetItemLog(ITEMLOG_GETITEM2, (CPC *)pc, this, item, 0, 1, 0, 0, "", 0))
							CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
					else {
						if (itemLogDB->SetItemLog(itid == 0x6337 ? 0x4b : 0x2a, (CPC *)pc, this, item, 0, count, 0, 0, "", 0))
							CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
			}
		}
	}
	else
		pkt.value = 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char *)&pkt);
}

#include "NpcEvtAsb7.inl"
