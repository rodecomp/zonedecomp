// The rest of ASB7's client packets that 2013 does not have: the refining window, the styling shop, the private airplane,
// the magnifier, the closing of the password windows, and those that the zone only reads. ASB7 only; included by
// PCPacketHandler.cpp behind AEGIS_ASB7. Read from the ASB7 exe's DispatchPacket; function names ours.
#include "MAPMOVE_MSG.h"
#include "PetDefaultValue.h"
#include "PrivateAirplane/CPrivateAirplaneMgr.h"
#include "Refining/CRefiningMgr.h"
#include "StylingShop/CStylingShopMgr.h"

#pragma pack(push, 1)
struct PACKET_CZ_REQ_STYLE_CHANGE  // 0xa46, and 0xafc with the body; shop IDs, 0: nothing
{
	short PacketType;
	unsigned short headPalette;
	unsigned short head;
	unsigned short bodyPalette;
	unsigned short costumeTop;
	unsigned short costumeMid;
	unsigned short costumeBottom;
	unsigned short body;  // 0xafc only
};
struct PACKET_CZ_PRIVATE_AIRPLANE  // 0xa49
{
	short PacketType;
	char mapName[16];
	int ITID;
};
struct PACKET_CAMERA_INFO  // 0xa77, and 0xa78 back; the names of the floats are not known
{
	short PacketType;
	char type;
	float value[3];
};
struct PACKET_CZ_REFINING_ADD_ITEM  // 0xaa1
{
	short PacketType;
	unsigned short index;
};
struct PACKET_CZ_REFINING  // 0xaa3
{
	short PacketType;
	unsigned short index;
	int materialITID;
	unsigned char isUseBlessing;
};
#pragma pack(pop)

namespace
{
const int MYCHECK_CAMERA_INFO = 0x15;  // the account list of those who may move the camera
const int NPCTYPE_CASH_TRADER = 0x24;  // 36
}

// ASB7 0x514eeb (0xa97)
// OFFSET: 0x00514EEB
// FUNCTION: fn_05963
void CPCPacketHandler::OnSwapEquipAdd(const SWAP_EQUIP_ADD_PACKET& in_Packet)
{
	m_pc->m_pcitemInventoryMgr.AddSwapEquip(in_Packet.location, in_Packet.index, true, true);
}

// ASB7 0x51563c: the packet without a body
// OFFSET: 0x0051563C
// FUNCTION: fn_05969
void CPCPacketHandler::OnStyleChange_0xa46(const PACKET_CZ_REQ_STYLE_CHANGE& in_Packet)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6cf5, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	CStylingShopMgr::GetObj()->BuyStyle(m_pc, in_Packet.headPalette, in_Packet.head, in_Packet.bodyPalette, in_Packet.costumeTop,
		in_Packet.costumeMid, in_Packet.costumeBottom, 0);
}

// ASB7 0x5155bf
// OFFSET: 0x005155BF
// FUNCTION: fn_05968
void CPCPacketHandler::OnStyleChange(const PACKET_CZ_REQ_STYLE_CHANGE& in_Packet)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6d0b, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	CStylingShopMgr::GetObj()->BuyStyle(m_pc, in_Packet.headPalette, in_Packet.head, in_Packet.bodyPalette, in_Packet.costumeTop,
		in_Packet.costumeMid, in_Packet.costumeBottom, in_Packet.body);
}

// ASB7 0x5185fe: accounts of a list get their camera values back
// OFFSET: 0x005185FE
// FUNCTION: fn_06016
void CPCPacketHandler::OnCameraInfo(const PACKET_CAMERA_INFO& in_Packet)
{
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), MYCHECK_CAMERA_INFO) == 0)
		return;
	PACKET_CAMERA_INFO packet = { 0 };
	packet.PacketType = 0xa78;
	packet.type = in_Packet.type;
	packet.value[0] = in_Packet.value[0];
	packet.value[1] = in_Packet.value[1];
	packet.value[2] = in_Packet.value[2];
	m_pc->Send(sizeof(packet), (char*)&packet);
}

// ASB7 0x514689: an item is put in the refining window
// OFFSET: 0x00514689
// FUNCTION: fn_05955
void CPCPacketHandler::OnRefiningAddItem(const PACKET_CZ_REFINING_ADD_ITEM& in_Packet)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x70d1, 4, timeGetTime());
		return;
	}
	IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(0, in_Packet.index);
	if (item == NULL || item->GetType() != INVENTORYITEMTYPE_EQUIPITEM || g_petDefaultValue.IsPetEgg(item->m_ID))
		return;
	CITP* const itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
		return;
	if (!itp->IsRefinable())
	{
		PACKET_ZC_REFINING_MATERIAL_LIST packet;
		packet.PacketType = 0xaa2;
		packet.PacketLength = sizeof(packet);
		packet.index = -1;
		packet.blacksmithBlessing = 0;
		m_pc->Send(packet.PacketLength, (char*)&packet);
		return;
	}
	if (m_pc->m_pcitemInventoryMgr.IsSwapEquipItem(in_Packet.index, false))
	{
		PACKET_ZC_REFINING_MATERIAL_LIST packet;
		packet.PacketType = 0xaa2;
		packet.PacketLength = sizeof(packet);
		packet.index = -1;
		packet.blacksmithBlessing = 0;
		m_pc->Send(packet.PacketLength, (char*)&packet);
		return;
	}
	const int job = m_pc->m_characterInfo.job;
	CRefiningMgr::GetObj()->GetUIMgr().SendMaterialList(m_pc, itp->GetLocation(job), in_Packet.index,
		(unsigned char)itp->GetItemLevel(), (unsigned char)item->GetRefiningLevel());
}

// ASB7 0x512fb1 (0xa8b): the password window of the cash shop was closed
// OFFSET: 0x00512FB1
// FUNCTION: fn_05914
void CPCPacketHandler::OnCloseCashShopPassword(const short& in_Packet)
{
	m_pc->m_fvarb_MoveBlock.Reset(CPC::MOVEBLOCK_CASHSHOP_PASSWORD);
	m_pc->SetInstantVar((CInstantVar::enumVAR)CPC::INSTANTVAR_CASHSHOP_PASSWORD, m_pc->GetInstantVar((CInstantVar::enumVAR)CPC::INSTANTVAR_CASHSHOP_PASSWORD) - 1);
	if (m_pc->m_lastNPCAID != 0 && CCharacterMgr::GetObj()->GetNpcType(m_pc->m_lastNPCAID) == NPCTYPE_CASH_TRADER)
	{
		m_pc->m_lastNPCAID = 0;
		m_pc->m_isTraderOpen = 0;
	}
}

// ASB7 0x51301f (0xa8e): that of the storage
// OFFSET: 0x0051301F
// FUNCTION: fn_05915
void CPCPacketHandler::OnCloseStorePassword(const short& in_Packet)
{
	m_pc->m_fvarb_MoveBlock.Reset(CPC::MOVEBLOCK_STORE_PASSWORD);
	m_pc->SetInstantVar((CInstantVar::enumVAR)CPC::INSTANTVAR_STORE_PASSWORD, m_pc->GetInstantVar((CInstantVar::enumVAR)CPC::INSTANTVAR_STORE_PASSWORD) - 1);
}

// ASB7 0x5156b5 (0xaaf)
// OFFSET: 0x005156B5
// FUNCTION: fn_05970
void CPCPacketHandler::OnPacketAAF(const char* in_pPacket)
{
	if (m_pc->m_isValid == 0)
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7137, 4, timeGetTime());
}

// ASB7 0x5176ef (0xaa3)
// OFFSET: 0x005176EF
// FUNCTION: fn_06000
void CPCPacketHandler::OnRefining(const PACKET_CZ_REFINING& in_Packet)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x70f9, 4, timeGetTime());
		return;
	}
	m_pc->m_pcitemInventoryMgr.RefineItem(in_Packet.index, in_Packet.materialITID, in_Packet.isUseBlessing > 0);
}

// OFFSET: 0x00513319
// FUNCTION: fn_05922
void CPCPacketHandler::OnCloseRefining()
{
	m_pc->m_pcitemInventoryMgr.CloseRefiningUI();
}

// ASB7 0x516ef8 (0xa49)
// OFFSET: 0x00516EF8
// FUNCTION: fn_05996
void CPCPacketHandler::OnPrivateAirplane(const PACKET_CZ_PRIVATE_AIRPLANE& in_Packet)
{
	const std::string mapName(in_Packet.mapName,
		strlen(in_Packet.mapName) > sizeof(in_Packet.mapName) ? sizeof(in_Packet.mapName) : strlen(in_Packet.mapName));
	CPrivateAirplaneMgr::GetObj()->Use(m_pc, mapName, in_Packet.ITID);
}

#pragma pack(push, 1)
struct PACKET_ZI_MOVE_AID  // 0x2a2a, name ours: a GM goes to a player of another zone or calls them
{
	short PacketType;
	int type;  // 0 go there, 2 call them here
	unsigned long AID;
	int xPos;
	int yPos;
	unsigned long targetAID;
	int unknown16;
	char name[24];  // empty
};
#pragma pack(pop)

// ASB7 0x5129a9 (0x843): the GM goes to the player with this AID
// OFFSET: 0x005129A9
// FUNCTION: fn_05906
void CPCPacketHandler::OnCZRemoveAID_SSO()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long AID; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xb) == 0)
		return;
	char text[256];
	memset(text, 0, sizeof(text));
	sprintf_s(text, sizeof(text), "Remove AID %d DestAid %d", m_pc->GetAccountID(), packet.AID);
	g_errorLogs.MoveLog(text);
	CPC* const target = (CPC*)CCharacterMgr::m_cpSelf->FindCharacter(packet.AID, 0);
	if (target == NULL)
	{
		PACKET_ZI_MOVE_AID move;
		memset(&move, 0, sizeof(move));
		move.PacketType = HEADER_ZI_MOVE_2;
		move.AID = m_pc->GetAccountID();
		move.xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
		move.yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
		move.targetAID = packet.AID;
		move.unknown16 = 0;
		CCharacterMgr::m_cpSelf->SendToIServer(sizeof(move), (char*)&move);
		return;
	}
	int xPos = 0;
	int yPos = 0;
	target->GetParameterValue(VAR_CURXPOS, xPos);
	target->GetParameterValue(VAR_CURYPOS, yPos);
	if (target->m_mapRes == NULL)
		return;
	MAPMOVE_MSG msg;
	memcpy_s(msg.mapName, sizeof(msg.mapName), target->m_mapRes->m_mapName, sizeof(msg.mapName));
	msg.xPos = (short)xPos;
	msg.yPos = (short)yPos;
	msg.type = 0;
	CCharacterMgr::m_cpSelf->SendMsg(m_pc, m_pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	ResetReqGuildTime();
}

// ASB7 0x512b92 (0x842): the GM calls the player with this AID
// OFFSET: 0x00512B92
// FUNCTION: fn_05908
void CPCPacketHandler::OnCZRecall_SSO()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long AID; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xc) == 0)
		return;
	char text[256];
	memset(text, 0, sizeof(text));
	sprintf_s(text, sizeof(text), "ReCall AID %d Target %d", m_pc->GetAccountID(), packet.AID);
	g_errorLogs.MoveLog(text);
	CCharacter* const target = CCharacterMgr::m_cpSelf->FindCharacter(packet.AID, 4);
	if (target == NULL)
	{
		PACKET_ZI_MOVE_AID move;
		memset(&move, 0, sizeof(move));
		move.type = 2;
		move.PacketType = HEADER_ZI_MOVE_2;
		move.AID = m_pc->GetAccountID();
		move.xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
		move.yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
		move.targetAID = packet.AID;
		move.unknown16 = 0;
		CCharacterMgr::m_cpSelf->SendToIServer(sizeof(move), (char*)&move);
		return;
	}
	int xPos = 0;
	int yPos = 0;
	m_pc->GetParameterValue(VAR_CURXPOS, xPos);
	m_pc->GetParameterValue(VAR_CURYPOS, yPos);
	if (m_pc->m_mapRes == NULL)
		return;
	MAPMOVE_MSG msg;
	memcpy_s(msg.mapName, sizeof(msg.mapName), m_pc->m_mapRes->m_mapName, sizeof(msg.mapName));
	msg.xPos = (short)xPos;
	msg.yPos = (short)yPos;
	msg.type = 0;
	CCharacterMgr::m_cpSelf->SendMsg(target, target, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
}

// ASB7 0x518fee
// OFFSET: 0x00518FEE
// FUNCTION: fn_06028
void CPCPacketHandler::OnChooseMenu(const PACKET_CZ_CHOOSE_MENU& in_Packet)
{
	m_pc->m_characterTimeInfo.LastNPCEventAnswerTime = GetTickCount();
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x246f, 4, timeGetTime());
		return;
	}
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (SendMsgItemScriptEvent(in_Packet.NAID, CM_MENU_LIST, in_Packet.num, 0, 0) == true)
		return;
	CCharacter* const npc = CCharacterMgr::m_cpSelf->FindCharacter(in_Packet.NAID, 1);
	if (npc == NULL || m_pc->IsMyArea(npc, 18) == 0 || npc->GetType() != NPC_EVT_TYPE)
		return;
	PACKET_ZN_NPC_INPUT reply;
	reply.PacketType = HEADER_ZN_ANSWER;
	reply.AID = m_pc->GetAccountID();
	reply.npcID = npc->GetAccountID();
	reply.value = in_Packet.num;
	reply.kind = 2;
	CCharacterMgr::m_cpSelf->SendToNPCServer(15, (char*)&reply);
}

// ASB7 0x513cc1
// OFFSET: 0x00513CC1
// FUNCTION: fn_05935
void CPCPacketHandler::OnInputEditDlgStr(const char* in_pPacket)
{
	struct HEADER { unsigned short PacketType; unsigned short PacketLength; unsigned long NAID; };
	const HEADER& packet = *(const HEADER*)in_pPacket;
	enum { MAX_TEXT = 362 };
	const int length = packet.PacketLength - (int)sizeof(HEADER);
	if (length > MAX_TEXT)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5155, 4, timeGetTime());
		return;
	}
	char text[MAX_TEXT];
	memset(text, 0, sizeof(text));
	memcpy_s(text, sizeof(text), in_pPacket + sizeof(HEADER), length);
	text[(unsigned int)length < sizeof(text) - 1 ? length : sizeof(text) - 1] = 0;
	if (SendMsgItemScriptEvent(packet.NAID, CM_INPUT_EDITDLGSTR, (int)text, 0, 0) == true)
		return;
	CCharacterMgr::GetObj()->SendMsg(m_pc, packet.NAID, CM_INPUT_EDITDLGSTR, (int)text, m_pc->GetAccountID(), 0, MSGpar::CVar());
}

// ASB7 0x51698c (0x9b6)
// OFFSET: 0x0051698C
// FUNCTION: fn_05991
void CPCPacketHandler::OnPacket9B6(const char* in_pPacket)
{
	if (m_pc->GetAccountID() != *(const unsigned long*)(in_pPacket + 2))
		return;
	struct { short PacketType; short result; } reply = { 0x9b7, 0 };
	m_pc->Send(sizeof(reply), (char*)&reply);
}

// ASB7 0x513cb4 (0xaee)
void CPCPacketHandler::OnPacketAEE(const char* in_pPacket)
{
	m_pc->m_unknown81d = true;
}

// ASB7 0x5141b7 (0xae8)
// OFFSET: 0x005141B7
// FUNCTION: fn_05946
void CPCPacketHandler::OnTakeOffCosplay()
{
	if (m_pc == NULL)
		return;
	m_pc->InsertCommandNow(72, 0x1000);
	m_pc->InsertCommandNow(72, 0x40000);
	m_pc->InsertCommandNow(72, 0x10000);
	m_pc->InsertCommandNow(72, 0x8000000);
	m_pc->InsertCommandNow(72, 0x10000000);
	m_pc->InsertCommandNow(73, 0x358);
}

// ASB7 0x5180cd (0xa01): another bar of the hotkeys is on top
// OFFSET: 0x005180CD
// FUNCTION: fn_06009
void CPCPacketHandler::OnShortcutKeyRotate(const char* in_pPacket)
{
	m_pc->m_isChangeShortCutKey = 1;
	m_pc->m_ShortCutKeyRotate = in_pPacket[2];
}

// ASB7 0x516149 (0xa9c)
// OFFSET: 0x00516149
// FUNCTION: fn_05982
void CPCPacketHandler::OnSwapAllEquip()
{
	const int result = m_pc->m_pcitemInventoryMgr.SwapAllEquip();
	if (result == 0)
		m_pc->SetEffective(EFST_SWAP_EQUIPITEM, m_pc->m_pcitemInventoryMgr.m_swapEquip.size() * 30, 1, 0, 0, 0);
	struct { short PacketType; short result; } reply;
	reply.PacketType = 0xa9d;
	reply.result = (short)result;
	m_pc->Send(sizeof(reply), (char*)&reply);
}

// ASB7 0x51977a (0xb46): the master has put a new emblem on the web; the other zones hear its version
// OFFSET: 0x0051977A
// FUNCTION: fn_06042
void CPCPacketHandler::OnGuildEmblemVersion()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long GDID; int version; } packet = { 0 };
	struct { short PacketType; unsigned long GDID; int version; unsigned long AID; } notify;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CGuild* const guild = g_ZGuildMgr.SearchGuild(packet.GDID);
	if (guild == NULL || guild->IsMaster(m_pc->GetCharacterID()) == 0)
		return;
	guild->m_emblemVersion = packet.version;
	notify.GDID = packet.GDID;
	notify.PacketType = 0x2f31;
	notify.version = packet.version;
	notify.AID = m_pc->GetAccountID();
	CCharacterMgr::m_cpSelf->SendToIServer(sizeof(notify), (char*)&notify);
}

// ASB7 0x5142d9 (0x804)
// OFFSET: 0x005142D9
// FUNCTION: fn_05949
void CPCPacketHandler::OnPartyBookingSearch(const char* in_pPacket)
{
#pragma pack(push, 1)
	struct SEARCH { short PacketType; short Level; short MapID; unsigned short Job; unsigned long LastIndex; unsigned short ResultCount; };
#pragma pack(pop)
	const SEARCH& packet = *(const SEARCH*)in_pPacket;
	CPartyBookingSystemMgr::GetObj()->RequestSearch(m_pc, packet.MapID, packet.Level, packet.Job, packet.LastIndex, packet.ResultCount);
}

// ASB7 0x514308 (0x2c8)
// OFFSET: 0x00514308
// FUNCTION: fn_05950
void CPCPacketHandler::OnCZ_PARTY_CONFIG(const char* in_pPacket)
{
	m_pc->m_characterInfo.Party = (m_pc->m_characterInfo.Party & ~1) | (in_pPacket[2] & 1);
#pragma pack(push, 1)
	struct { short PacketType; unsigned char flag; } reply;
#pragma pack(pop)
	reply.flag = 0;
	reply.PacketType = HEADER_ZC_PARTY_CONFIG;
	reply.flag = m_pc->m_characterInfo.Party & 1;
	m_pc->Send(sizeof(reply), (char*)&reply);
}

// ASB7 0x51447e (0x2c7)
// OFFSET: 0x0051447E
// FUNCTION: fn_05952
void CPCPacketHandler::OnCZ_PARTY_JOIN_REQ_ACK(const char* in_pPacket)
{
	const PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer answer = in_pPacket[6] != 0 ? PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_ACCEPT : PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_REFUSE;
	Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(m_pc->GetAccountID(), *(const unsigned long*)(in_pPacket + 2), answer);
}

// ASB7 0x513309 (0xb19)
void CPCPacketHandler::OnCloseExtendBodyItemSize(const short& in_Packet)
{
	m_pc->m_openWindows &= ~CPC::OPENWINDOW_EXTEND_BODYITEM;
}

// ASB7 0x511c2f: the parents and their child, all here, the parents of level 70 or more
// OFFSET: 0x00511C2F
// FUNCTION: fn_05884
bool CPCPacketHandler::IsFamilyGroup(CPC* in_cpPC)
{
	if (in_cpPC->m_familyInfo.baby == 0 || in_cpPC->m_groupMember.size() != 3)
		return false;
	for (std::list<unsigned long>::iterator iter = in_cpPC->m_groupMember.begin(); iter != in_cpPC->m_groupMember.end(); ++iter)
	{
		CPC* const member = (CPC*)CCharacterMgr::m_cpSelf->FindCharacter(*iter, 0);
		if (member == NULL || member->m_mapRes != in_cpPC->m_mapRes)
			return false;
		const unsigned long characterID = member->GetCharacterID();
		if (characterID == in_cpPC->m_familyInfo.father)
		{
			if (in_cpPC->m_characterInfo.clevel < 0x46)
				return false;
		}
		else if (characterID == in_cpPC->m_familyInfo.mother)
		{
			if (in_cpPC->m_characterInfo.clevel < 0x46)
				return false;
		}
		else if (characterID != in_cpPC->m_familyInfo.baby)
			return false;
	}
	return true;
}

bool CPCPacketHandler::DispatchPacketMisc(short in_Header, int in_Length)
{
	switch (in_Header)
	{
	// the exe takes these out of the queue and does nothing with them
	case 0xa7c: case 0xa88: case 0xaae: case 0xaaf: case 0xaba: case 0xad5: case 0xad7: case 0xad8: case 0xae6:
	case HEADER_CZ_GUILD_ZENY:  // 0x519fbc
	case 0xaee: case 0x9b6:
	case 0xaf8: case 0xb0f: case 0xb10: case 0xb11: case 0xb12: case 0xb1c: case 0xb23: case 0xb24: case 0xb28: case 0xb2c:
	case 0xb34: case 0xb35: case 0xb4a: case 0xb4c: case 0xb4f: case 0xb51: case 0xb53: case 0xb57: case 0xb58: case 0xb59:
	case 0xb5b: case 0xb5c: case 0xb66:
	case 0xa46: case 0xa48: case 0xa49: case 0xa77: case 0xa8b: case 0xa8e: case 0xaa1: case 0xaa3: case 0xaa4:
	case 0xae8: case 0xafc:
		break;
	case 0xa35:
		OnReqOneClickItemIdentify();
		return true;
	default:
		return false;
	}

	const int MIN_LENGTH = 0x20;  // no packet with a handler here is longer
	std::vector<char> buffer(in_Length < MIN_LENGTH ? MIN_LENGTH : in_Length);
	m_recvQueue->GetData((short)in_Length, &buffer[0]);
	const char* const data = &buffer[0];
	switch (in_Header)
	{
	case 0xaaf: OnPacketAAF(data); break;
	case 0xa46: OnStyleChange_0xa46(*(const PACKET_CZ_REQ_STYLE_CHANGE*)data); break;
	case 0xafc: OnStyleChange(*(const PACKET_CZ_REQ_STYLE_CHANGE*)data); break;
	case 0xa48: m_pc->m_isStylingShopOpen = false; break;
	case 0xa49: OnPrivateAirplane(*(const PACKET_CZ_PRIVATE_AIRPLANE*)data); break;
	case 0xa77: OnCameraInfo(*(const PACKET_CAMERA_INFO*)data); break;
	case 0xa8b: OnCloseCashShopPassword(*(const short*)data); break;
	case 0xa8e: OnCloseStorePassword(*(const short*)data); break;
	case 0xaa1: OnRefiningAddItem(*(const PACKET_CZ_REFINING_ADD_ITEM*)data); break;
	case 0xaa3: OnRefining(*(const PACKET_CZ_REFINING*)data); break;
	case 0xaa4: OnCloseRefining(); break;
	case 0xae8: OnTakeOffCosplay(); break;
	case 0xaee: OnPacketAEE(data); break;
	case 0x9b6: OnPacket9B6(data); break;
	}
	return true;
}

// the client closed the trader's window (0x513696)
// OFFSET: 0x00513696
// FUNCTION: fn_05926
void CPCPacketHandler::OnCloseTrader()
{
	m_pc->m_isTraderOpen = 0;
	m_pc->ResetEffective(EFST_NOACTION, 0);
	m_pc->m_dynamicNpc.ClearInUse(m_pc->m_lastNPCAID);
}

#pragma pack(push, 1)
struct PACKET_CALL_DYNAMICNPC  // 0xa16, name ours
{
	short PacketType;
	char name[24];
};
#pragma pack(pop)

// INLINED
static __forceinline void SendDynamicNpcResult(CPC* in_pc, const int in_result)
{
	PACKET_DYNAMICNPC_RESULT packet;
	packet.PacketType = 0xa17;
	packet.result = in_result;
	in_pc->Send(sizeof(packet), (const char*)&packet);
}

// calls a dynamic NPC by its call name (0x5136c8)
// OFFSET: 0x005136C8
// FUNCTION: fn_05927
void CPCPacketHandler::OnCallDynamicNpc(const PACKET_CALL_DYNAMICNPC& in_packet)
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 || m_pc->GetEffective(EFST_NOACTION, 0) != 0)
	{
		SendDynamicNpcResult(m_pc, 1);
		return;
	}
	char callName[25] = { 0 };
	_snprintf_s(callName, sizeof(callName), _TRUNCATE, "%s", in_packet.name);
	const std::pair<bool, std::string> npcName = CDynamicNPCMgr::GetObj()->GetNpcName(callName);
	if (!npcName.first)
	{
		SendDynamicNpcResult(m_pc, 2);
		return;
	}
	const int result = m_pc->m_dynamicNpc.Call(npcName.second);
	switch (result)
	{
	case CPCDynamicNpc::RESULT_OK:
		break;
	case CPCDynamicNpc::RESULT_ALREADY_CALLED:
		SendDynamicNpcResult(m_pc, 3);
		break;
	default:
		SendDynamicNpcResult(m_pc, 1);
		break;
	}
}
