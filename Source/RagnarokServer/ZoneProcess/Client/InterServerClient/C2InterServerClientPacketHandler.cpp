// C2InterServerClientPacketHandler (Client\InterServerClient\C2InterServerClientPacketHandler.cpp, base build PDB; line
// numbers from the base build's log calls). The twin of the character server client's handler.
#include "stdafx.h"
#include "AegisBuilds.h"
#include "ExpParameter.h"
#include "C2InterServerClientPacketHandler.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "NpcSvr.h"
#include "CDumpAnalysisHelper.h"
#include "MacroDetector/CMacroDetectorMgr.h"
#include "MacroDetector/MacroDetectorPackets.h"
#include "NpcEvent.h"
#include "ThreadText.h"
#include "ZoneEnums.h"
#include <vector>
#include "NRecvPacketHistory.h"
#include "PCStuff.h"
#include "ZoneScript.h"
#include "PacketLengthExMgr.h"
#include "Client/C2StreamObject.h"
#include "Instant_Map/InstantMapMgr.h"
#include "C2InterServerClient.h"
#include "HSvrIOPacketHandlerPackets.h"
#include "NCriticalErrorLog.h"
#include <malloc.h>
#include <mmsystem.h>
#include <string>

#pragma pack(push, 1)
struct PACKET_IZ_INSTANTMAP_ADD3
{
	short PacketType;
	int mapID;
	char mapName[16];
	int serverID;
	int mapType;
	bool bPlayerEnter;
};

struct PACKET_IZ_INSTANTMAP_REMOVE3
{
	short PacketType;
	int mapID;
	int serverID;
	char mapName[16];
};

struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER3
{
	short PacketType;
	int mapID;
	bool bPlayerEnter;
};

struct PACKET_IZ_OTHER_ZONE_PC_SEND_MSG  // 0x2a95
{
	short PacketType;
	unsigned short msg;
	unsigned long AID;
};

struct PACKET_IZ_ACK_WHISPER02  // 0x2ee8; the field at 6 is what the client's 0x9df carries
{
	short PacketType;
	unsigned long SenderAID;
	unsigned long ReceiverGID;
	unsigned char Result;
};

struct PACKET_IZ_WHISPER02  // 0x2ee6, name ours; the text follows
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long ReceiverAID;
	unsigned long SenderAID;
	unsigned long SenderGID;
	char Sender[24];
	char SenderAccountName[24];
};

struct PACKET_ZI_ACK_WHISPER02  // 0x2ee7, name ours
{
	short PacketType;
	unsigned long SenderAID;
	char Sender[24];
	unsigned long ReceiverGID;
	unsigned char Result;  // 0 told, 1 not here, 2 the sender is refused, 3 everybody is refused
};

struct PACKET_ZC_WHISPER02  // 0x9de, the text follows
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long SenderGID;
	char Sender[24];
	bool isAdmin;
};

struct PACKET_IZ_CALL_REFUSED  // 0x2efd, name ours
{
	short PacketType;
	unsigned long AID;
	char Name[24];
};

struct PACKET_IZ_CSAUTH_STATE  // 0x2ef0, name ours
{
	short PacketType;
	unsigned long AID;
	unsigned char isOn;
};

struct PACKET_ZC_ACK_WHISPER02  // 0x9df
{
	short PacketType;
	unsigned char Result;
	unsigned long GID;
};

// the guild storage's packets, field names ours
struct PACKET_IZ_ACK_OPEN_GUILD_STORAGE  // 0x2ac7
{
	short PacketType;
	short result;
	unsigned short right;
	unsigned long GID;
};

struct PACKET_IZ_ACK_CLOSE_GUILD_STORAGE  // 0x2ac9
{
	short PacketType;
	unsigned short result;
	unsigned long GID;
	unsigned char isTimeOver;
};

struct PACKET_IZ_ACK_GUILDSTORAGE_PERM  // 0x2eec
{
	short PacketType;
	unsigned char error;
	int result;
	unsigned long AID;
};

struct PACKET_ZC_ACK_OPEN_GUILD_STORAGE  // 0x9bb
{
	short PacketType;
	short result;
	short right;
};

struct PACKET_ZC_ACK_CLOSE_GUILD_STORAGE  // 0x9bf
{
	short PacketType;
	short result;  // 1 closed, 2 closed because the player did nothing for two minutes
};
#pragma pack(pop)

// OFFSET: 0x007487CE
// FUNCTION: fn_21378
C2InterServerClientPacketHandler::C2InterServerClientPacketHandler()
{
	m_dwLastRecvPacketTM = timeGetTime();
}

// OFFSET: 0x00748806
// FUNCTION: fn_21379
C2InterServerClientPacketHandler::~C2InterServerClientPacketHandler()
{
}

static NRecvPacketHistory g_recvPacketHistory(5);  // 0x97fa5c, name ours

#define HANDLER_FILE "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclientpackethandler.cpp"

// OFFSET: 0x0074962F
// FUNCTION: fn_21399
int C2InterServerClientPacketHandler::OnProcess()
{
	int loopCnt = 0;
	while (loopCnt < 700)
	{
		int queueSize = m_recvQueue->GetSize();
		if (queueSize < 2)
			return -1;

		short header = 0;
		m_recvQueue->PeekData(2, (char*)&header);
		std::pair<CPacketLengthExMgr::enumFixedPacketRet, int> ret = g_packetLenMapEx.IsFixedPacket(header);
		unsigned short length;
		if (ret.first == CPacketLengthExMgr::FIXED)
		{
			length = (unsigned short)ret.second;
		}
		else if (ret.first == CPacketLengthExMgr::VARIABLE)
		{
			if (queueSize < 4)
				return -1;
			unsigned long fixedPart = 0;
			m_recvQueue->PeekData(4, (char*)&fixedPart);
			length = (unsigned short)(fixedPart >> 16);
			if (length < ret.second)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 254,
					"[ISVR] variable packet size minimum guarantee: header(%d) len(%d) min(%d)", header, length, ret.second);
				NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 255, "[ISVR] history:%s", g_recvPacketHistory.GetText().c_str());
				C2InterServerClient::GetObj()->AddDisconnectReqCnt(HANDLER_FILE, 256);
				return 0;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 267, "[ISVR] unknown packet receive header(%d) len(%d)", header, 0);
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 268, "[ISVR] history:%s", g_recvPacketHistory.GetText().c_str());
			return 0;
		}

		if (length == 0 || length >= 0x5000)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 276, "[ISVR] packet size fail header(%d) len(%d)", header, length);
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 277, "[ISVR] history:%s", g_recvPacketHistory.GetText().c_str());
			C2InterServerClient::GetObj()->AddDisconnectReqCnt(HANDLER_FILE, 278);
			return 0;
		}
		if (queueSize < length)
			return -1;

		int result = this->DispatchPacket(header, length);
		if (result != -1)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 287, "[ISVR] dispatchpacket error header(%d) len(%d)", header, length);
			NCriticalErrorLog::GetObj()->WriteFmtAlways(HANDLER_FILE, 288, "[ISVR] history:%s", g_recvPacketHistory.GetText().c_str());
			return result;
		}

		g_recvPacketHistory.Add(header, length);
		m_dwLastRecvPacketTM = timeGetTime();
		++loopCnt;
	}
	return -1;
}

// OFFSET: 0x0074928C
// FUNCTION: fn_21392
void C2InterServerClientPacketHandler::OnIZ_INSTANTMAP_ADD3(const PACKET_IZ_INSTANTMAP_ADD3& in_Packet)
{
	CInstantMapMgr::GetObj()->Add(in_Packet.mapID, std::string(in_Packet.mapName), in_Packet.serverID, in_Packet.mapType,
		in_Packet.bPlayerEnter);
}

// OFFSET: 0x007492F2
// FUNCTION: fn_21394
void C2InterServerClientPacketHandler::OnIZ_INSTANTMAP_REMOVE3(const PACKET_IZ_INSTANTMAP_REMOVE3& in_Packet)
{
	CInstantMapMgr::GetObj()->Remove(in_Packet.mapID, std::string(in_Packet.mapName), in_Packet.serverID);
}

// OFFSET: 0x007492D5
// FUNCTION: fn_21393
void C2InterServerClientPacketHandler::OnIZ_INSTANTMAP_PLAYER_ENTER3(const PACKET_IZ_INSTANTMAP_PLAYER_ENTER3& in_Packet)
{
	CInstantMapMgr::GetObj()->SetPlayerEnter(in_Packet.mapID, in_Packet.bPlayerEnter);
}


// ASB6 0x67a58f: another zone sends one of our players a message
// OFFSET: 0x00749333
// FUNCTION: fn_21395
void C2InterServerClientPacketHandler:: OnIZ_OTHER_ZONE_PC_SEND_MSG(const PACKET_IZ_OTHER_ZONE_PC_SEND_MSG& in_Packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
	if (pc != NULL)
		pc->SendZCMsg(in_Packet.msg);
}

// ASB6 0x67a6f0
// OFFSET: 0x0074917C
// FUNCTION: fn_21388
void C2InterServerClientPacketHandler:: OnIZ_ACK_WHISPER02(const PACKET_IZ_ACK_WHISPER02& in_Packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.SenderAID, 0);
	if (pc == NULL)
		return;
	PACKET_ZC_ACK_WHISPER02 packet = { 0 };
	packet.PacketType = 0x9df;
	packet.Result = in_Packet.Result;
	packet.GID = in_Packet.ReceiverGID;
	pc->Send(sizeof(packet), (const char*)&packet);
}

// 0x749443: a player anywhere whispers to one of ours (ASB6 read it and left it to 0x2919)
// OFFSET: 0x00749443
// FUNCTION: fn_21398
void C2InterServerClientPacketHandler:: OnIZ_WHISPER02(const PACKET_IZ_WHISPER02& in_Packet)
{
	unsigned long receiverGID = 0;
	unsigned char result = 1;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.ReceiverAID, 0);
	if (pc != NULL)
	{
		receiverGID = pc->GetCharacterID();
		char account[24] = { 0 };
		_snprintf_s(account, sizeof(account), _TRUNCATE, "%s", in_Packet.SenderAccountName);
		const bool isAdmin = g_zoneScript.CheckAccount(account, in_Packet.SenderAID, 0x12);
		if (isAdmin != true && pc->m_characterInfo.isWhisperAcceptable == 0)
		{
			result = 3;
		}
		else
		{
			char sender[24] = { 0 };
			_snprintf_s(sender, sizeof(sender), _TRUNCATE, "%s", in_Packet.Sender);
			if (isAdmin != true && pc->SearchWhisperList(sender) != 0)
			{
				result = 2;
			}
			else
			{
				const int textLen = in_Packet.PacketLength - (int)sizeof(in_Packet);
				const int length = (int)sizeof(PACKET_ZC_WHISPER02) + textLen;
				PACKET_ZC_WHISPER02* const packet = (PACKET_ZC_WHISPER02*)_malloca(length);
				if (packet != NULL)
				{
					packet->PacketType = 0x9de;
					packet->PacketLength = (unsigned short)length;
					packet->SenderGID = in_Packet.SenderGID;
					memcpy_s(packet->Sender, sizeof(packet->Sender), sender, sizeof(sender));
					packet->isAdmin = isAdmin;
					memcpy_s(packet + 1, length - sizeof(PACKET_ZC_WHISPER02), &in_Packet + 1, textLen);
					pc->Send(packet->PacketLength, (const char*)packet);
					_freea(packet);
				}
				result = 0;
			}
		}
	}

	PACKET_ZI_ACK_WHISPER02 ack = { 0 };
	ack.PacketType = 0x2ee7;
	ack.SenderAID = in_Packet.SenderAID;
	ack.ReceiverGID = receiverGID;
	ack.Result = result;
	memcpy_s(ack.Sender, sizeof(ack.Sender), in_Packet.Sender, sizeof(in_Packet.Sender));
	CCharacterMgr::GetObj()->SendToIServer(sizeof(ack), (const char*)&ack);
}

// 0x7491c2: the player on another zone that ours has called takes no calls
// OFFSET: 0x007491C2
// FUNCTION: fn_21389
void C2InterServerClientPacketHandler:: OnIZ_CALL_REFUSED(const PACKET_IZ_CALL_REFUSED& in_Packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
	if (pc != NULL && strlen(in_Packet.Name) != 0)
		SendZCMsgText(pc, 0xb92, 0xff, in_Packet.Name);
}

// ASB6 0x67a738, 0x45b36d: tells the player, as a whisper from "SERVER"
// ASB6 0x67ad0f: the answer to the script's IsPermGuildStorage; on an error the script waits on (as the exe does)
// OFFSET: 0x00749022
// FUNCTION: fn_21386
void C2InterServerClientPacketHandler:: OnIZ_ACK_GUILDSTORAGE_PERM(const PACKET_IZ_ACK_GUILDSTORAGE_PERM& in_Packet)
{
	if (in_Packet.error == 1)
		return;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
	if (pc != NULL)
	{
		pc->m_InstantVar(CInstantVar::GUILD_STORAGE_USE_PERM, in_Packet.result);
		g_npcSvr.OnAnswer(pc->m_eventNo);
	}
}

// OFFSET: 0x00749208
// FUNCTION: fn_21390
void C2InterServerClientPacketHandler:: OnIZ_CSAUTH_STATE(const PACKET_IZ_CSAUTH_STATE& in_Packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
	if (pc == NULL)
		return;
	pc->SendServerWhisper(ThreadText("csauth : %s", in_Packet.isOn != 0 ? "on" : "off"));
}

// ASB6 0x67ab5b: may the player open the guild storage they asked for
// OFFSET: 0x0074906F
// FUNCTION: fn_21387
void C2InterServerClientPacketHandler:: OnIZ_OPEN_GUILDSTORAGE(const PACKET_IZ_ACK_OPEN_GUILD_STORAGE& in_Packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_Packet.GID);
	if (pc == NULL)
		return;
	PACKET_ZC_ACK_OPEN_GUILD_STORAGE ack = { 0 };
	ack.PacketType = 0x9bb;
	pc->m_isGuildStoreUsable = false;
	switch (in_Packet.result)
	{
	case 0:
		ack.result = 0;
		break;
	case 1:
		if (0 == in_Packet.right)
		{
			ack.right = 0;
			ack.result = 1;
			break;
		}
		if (1 == in_Packet.right)
		{
			pc->m_isGuildStoreUsable = true;
			ack.right = 1;
		}
		ack.result = 1;
		pc->Send(sizeof(ack), (char*)&ack);
		pc->SetEffective(EFST_GUILD_STORAGE, 120000, pc->GetAccountID(), timeGetTime(), 0, 0);
		pc->AsyncLoadGuildStore();
		return;
	case 2:
		ack.result = 2;
		break;
	case 3:
		ack.result = 3;
		ack.right = 0;
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclientpackethandler.cpp", 1125,
			"wrong value result packet. [value: %d]", in_Packet.result);
		return;
	}
	pc->Send(sizeof(ack), (char*)&ack);
}

// ASB6 0x67ac68: the inter server has closed the player's guild storage, or (2) wants it closed
// OFFSET: 0x00748F7C
// FUNCTION: fn_21385
void C2InterServerClientPacketHandler:: OnIZ_CLOSE_GUILDSTORAGE(const PACKET_IZ_ACK_CLOSE_GUILD_STORAGE& in_Packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_Packet.GID);
	if (pc == NULL)
		return;
	PACKET_ZC_ACK_CLOSE_GUILD_STORAGE ack = { 0 };
	ack.PacketType = 0x9bf;
	if (1 == in_Packet.result)
	{
		if (in_Packet.isTimeOver == 1)
			ack.result = 2;
		else
			ack.result = 1;
	}
	else if (2 == in_Packet.result)
	{
		if (pc->GetEffective(EFST_GUILD_STORAGE, 0) != 0)
			pc->ResetEffective(EFST_GUILD_STORAGE, pc->GetAccountID());
		else
			pc->CloseGuildStore(false);
		return;
	}
	else
	{
		ack.result = 0;
	}
	pc->m_isGuildStoreOpen = false;
	pc->Send(sizeof(ack), (char*)&ack);
}

#include "AsyncDBWork/BargainSaleADBWorks.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "ITPMgr.h"
#include "SimpleCashItemShopScript.h"

// the bargain sale's packets that the inter server sends to every zone (0x2abc); field names ours
#pragma pack(push, 1)
struct PACKET_IZ_RELAY_NOTIFY
{
	enum enumRelay
	{
		RELAY_IZ_BUY_BARGAIN_SALE_ITEM = 0,
		RELAY_IZ_APPLY_BARGAIN_SALE_ITEM = 1,
		RELAY_IZ_REMOVE_BARGAIN_SALE_ITEM = 2
	};
	short PacketType;
	short PacketLength;
	int identity;
};
struct RELAY_BARGAIN_SALE_SOLD
{
	int itemID;
	int count;
	short tab;
};
#pragma pack(pop)

// 0x67aabb: the zone where the last one goes ends the sale
// OFFSET: 0x00748EC0
// FUNCTION: fn_21384
void C2InterServerClientPacketHandler:: OnBargainSaleSold(const RELAY_BARGAIN_SALE_SOLD& in_Sold)
{
	if (0 == in_Sold.itemID)
		return;
	if (NULL == g_itpMgr.GetITP(static_cast<ITEMID>(in_Sold.itemID)))
		return;
	if (-1 == CSimpleCashShopScript::GetObj()->GetPrice(8, in_Sold.itemID))
		return;
	const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(static_cast<ITEMID>(in_Sold.itemID));
	if (item.first == false)
		return;
	if (item.second.state != BARGAIN_SALE_ITEM::STATE_SALE)
		return;
	const int count = CCashBargainSaleMgr::GetObj()->DecCount(static_cast<ITEMID>(in_Sold.itemID), in_Sold.count);
	if (count == -1)
		return;
	if (count == 0)
	{
		CCashBargainSaleMgr::GetObj()->SetState(static_cast<ITEMID>(in_Sold.itemID), BARGAIN_SALE_ITEM::STATE_END);
		PACKET_ZI_BARGAIN_SALE_ITEM packet = {0};
		packet.PacketType = 0x2abe;
		packet.ITID = static_cast<ITEMID>(in_Sold.itemID);
		CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
	}
}

// 0x67aa27
// OFFSET: 0x00748E57
// FUNCTION: fn_21383
void C2InterServerClientPacketHandler:: OnBargainSaleApplied(const ITEMID in_ITID)
{
	if (0 == in_ITID)
		return;
	if (NULL == g_itpMgr.GetITP(in_ITID))
		return;
	if (-1 == CSimpleCashShopScript::GetObj()->GetPrice(8, in_ITID))
		return;
	CBargainSaleItemSelectADBWork* const work = CObjectRecycleMgr<CBargainSaleItemSelectADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(in_ITID);
	if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
		CObjectRecycleMgr<CBargainSaleItemSelectADBWork>::Instance()->Put(work);
}

// 0x67aa85
// OFFSET: 0x007498E7
// FUNCTION: fn_21400
void C2InterServerClientPacketHandler:: OnBargainSaleRemoved(const ITEMID in_ITID)
{
	if (0 == in_ITID)
		return;
	if (NULL == g_itpMgr.GetITP(in_ITID))
		return;
	if (-1 == CSimpleCashShopScript::GetObj()->GetPrice(8, in_ITID))
		return;
	CCashBargainSaleMgr::GetObj()->SetState(in_ITID, BARGAIN_SALE_ITEM::STATE_END);
}

// 0x67a636
// OFFSET: 0x0074935F
// FUNCTION: fn_21396
void C2InterServerClientPacketHandler:: OnIZ_RELAY(const int in_Length, const char* in_pPacket)
{
	const PACKET_IZ_RELAY_NOTIFY& packet = *reinterpret_cast<const PACKET_IZ_RELAY_NOTIFY*>(in_pPacket);
	switch (packet.identity)
	{
	case PACKET_IZ_RELAY_NOTIFY::RELAY_IZ_BUY_BARGAIN_SALE_ITEM:
	{
		RELAY_BARGAIN_SALE_SOLD sold = {0};
		memcpy_s(&sold, sizeof(sold), in_pPacket + sizeof(packet), sizeof(sold));
		OnBargainSaleSold(sold);
		break;
	}
	case PACKET_IZ_RELAY_NOTIFY::RELAY_IZ_APPLY_BARGAIN_SALE_ITEM:
	{
		ITEMID ITID = 0;
		memcpy_s(&ITID, sizeof(ITID), in_pPacket + sizeof(packet), sizeof(ITID));
		OnBargainSaleApplied(ITID);
		break;
	}
	case PACKET_IZ_RELAY_NOTIFY::RELAY_IZ_REMOVE_BARGAIN_SALE_ITEM:
	{
		ITEMID ITID = 0;
		memcpy_s(&ITID, sizeof(ITID), in_pPacket + sizeof(packet), sizeof(ITID));
		OnBargainSaleRemoved(ITID);
		break;
	}
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclientpackethandler.cpp", 395,
			"Wrong Relay Identity Value. [ID: %d]", packet.identity);
		break;
	}
}

#pragma pack(push, 1)
struct PACKET_IZ_REFINING_BROADCAST  // 0x2f0a: what came out of a refining
{
	short PacketType;
	char data[30];
};
// read and dropped by DispatchPacket, by size (names ours)
struct PACKET_IZ_IGNORED3
{
	short PacketType;
	char value;
};
struct PACKET_IZ_IGNORED4
{
	short PacketType;
	short value;
};
struct PACKET_IZ_IGNORED6
{
	short PacketType;
	int value;
};
struct PACKET_IZ_IGNORED7
{
	short PacketType;
	int value;
	char flag;
};
struct PACKET_IZ_FAMILY_END  // 0x2efb: the family of a player here has ended on another zone
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int FamilyIndex;
};
#pragma pack(pop)

// OFFSET: 0x00749927
// FUNCTION: fn_21401
void C2InterServerClientPacketHandler::OnIZ_REFINING_BROADCAST(PACKET_IZ_REFINING_BROADCAST& in_Packet)
{
	in_Packet.PacketType = 0xada;  // goes on to every player
	CCharacterMgr::GetObj()->BroadCast(sizeof(in_Packet), (char*)&in_Packet);
}

// OFFSET: 0x00749252
// FUNCTION: fn_21391
void C2InterServerClientPacketHandler::OnIZ_FAMILY_END(const PACKET_IZ_FAMILY_END& in_Packet)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, PC_TYPE);
	if (pc != NULL && in_Packet.GID == pc->GetCharacterID())
		pc->OnBabyIndependence(in_Packet.FamilyIndex);
}

// OFFSET: 0x0074942B
// FUNCTION: fn_21397
void C2InterServerClientPacketHandler::OnIZ_MACRO_DETECTOR_IMAGE(const PACKET_ZI_MACRO_DETECTOR_IMAGE& in_Packet)
{
	CMacroDetectorMgr::GetObj()->OnNewImage(in_Packet.imageID);
}

// FOLDED: fn_01372
void CISvrIOPacketHandler::On2f39(const PACKET_IZ_IGNORED<0xb>&)
{
}

// OFFSET: 0x0074886D
// FUNCTION: fn_21381
int C2InterServerClientPacketHandler::DispatchPacket(short in_Header, int in_Length)
{
	CDumpAnalysisHelper::GetObj()->SetInterServerPacket(in_Header, in_Length);
	switch (in_Header)
	{
	case HEADER_IZ_PING_LIVE:
	{
		PACKET_IZ_PING_LIVE packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case HEADER_IZ_OTHER_ZONE_PC_SEND_MSG:
	{
		PACKET_IZ_OTHER_ZONE_PC_SEND_MSG packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_OTHER_ZONE_PC_SEND_MSG(packet);
	}
	break;
	case HEADER_IZ_INSTANTMAP_ADD3:
	{
		PACKET_IZ_INSTANTMAP_ADD3 packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnIZ_INSTANTMAP_ADD3(packet);
	}
	break;
	case HEADER_IZ_INSTANTMAP_REMOVE3:
	{
		PACKET_IZ_INSTANTMAP_REMOVE3 packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnIZ_INSTANTMAP_REMOVE3(packet);
	}
	break;
	case HEADER_IZ_INSTANTMAP_PLAYER_ENTER3:
	{
		PACKET_IZ_INSTANTMAP_PLAYER_ENTER3 packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnIZ_INSTANTMAP_PLAYER_ENTER3(packet);
	}
	break;
	case 0x2f3a:
	{
		PACKET_IZ_IGNORED6 packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2f3c:
	{
		PACKET_IZ_IGNORED6 packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2f1a:
	{
		PACKET_IZ_IGNORED6 packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2f2c:
	{
		PACKET_IZ_IGNORED<0xb> packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2f28:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
	}
	break;
	case 0x2f2a:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
	}
	break;
	case 0x2abc:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer == NULL)
			return -1;
		m_recvQueue->GetData(in_Length, buffer);
		OnIZ_RELAY(in_Length, buffer);
		_freea(buffer);
	}
	break;
	case 0x2ac7:
	{
		PACKET_IZ_ACK_OPEN_GUILD_STORAGE packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_OPEN_GUILDSTORAGE(packet);
	}
	break;
	case 0x2ac9:
	{
		PACKET_IZ_ACK_CLOSE_GUILD_STORAGE packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_CLOSE_GUILDSTORAGE(packet);
	}
	break;
	case 0x2ee8:
	{
		PACKET_IZ_ACK_WHISPER02 packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnIZ_ACK_WHISPER02(packet);
	}
	break;
	case 0x2ee6:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			OnIZ_WHISPER02(*reinterpret_cast<const PACKET_IZ_WHISPER02*>(buffer));
			_freea(buffer);
		}
	}
	break;
	case 0x2ef0:
	{
		PACKET_IZ_CSAUTH_STATE packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnIZ_CSAUTH_STATE(packet);
	}
	break;
	case 0x2eec:
	{
		PACKET_IZ_ACK_GUILDSTORAGE_PERM packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_ACK_GUILDSTORAGE_PERM(packet);
	}
	break;
	// those without a handler are read and dropped
	case 0x2ae7:
	{
		PACKET_IZ_IGNORED7 packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2f18:
	{
		PACKET_IZ_IGNORED<0xa> packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case 0x2ef5:
	{
		PACKET_ZI_MACRO_DETECTOR_IMAGE packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_MACRO_DETECTOR_IMAGE(packet);
	}
	break;
	case 0x2efb:
	{
		PACKET_IZ_FAMILY_END packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_FAMILY_END(packet);
	}
	break;
	case 0x2efd:
	{
		PACKET_IZ_CALL_REFUSED packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_CALL_REFUSED(packet);
	}
	break;
	case 0x2f00:
	{
		PACKET_IZ_IGNORED<0x1e> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f03:
	{
		PACKET_IZ_IGNORED<0x12> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f04:
	{
		PACKET_IZ_IGNORED3 packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f05:
	{
		PACKET_IZ_IGNORED6 packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f06:
	{
		PACKET_IZ_IGNORED<0xe> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f07:
	{
		PACKET_IZ_IGNORED4 packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f0a:
	{
		PACKET_IZ_REFINING_BROADCAST packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIZ_REFINING_BROADCAST(packet);
	}
	break;
	case 0x2f2e:
	{
		PACKET_IZ_IGNORED<0x1a> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f30:
	{
		PACKET_IZ_IGNORED<0x1a> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f34:
	{
		PACKET_IZ_IGNORED<0x22> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	case 0x2f38:
	{
		PACKET_IZ_IGNORED<0x21> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
	}
	break;
	default:
		return CISvrIOPacketHandler::DispatchPacket(in_Header, in_Length);
	}
	return -1;
}
