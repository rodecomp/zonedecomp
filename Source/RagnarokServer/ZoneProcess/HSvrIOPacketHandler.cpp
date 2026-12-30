// CHSvrIOPacketHandler (HSvrIOPacketHandler.cpp, base build PDB; line numbers from the base build's log calls): the
// packet handler of the zone's connection to the H server (the character server).
#include "AegisChanges.h"
#include "stdafx.h"
#include "CHSvrIOPacketHandler.h"
#include "CharacterMgr.h"
#include "CPCFriendClass.h"
#include "PCStuff.h"
#include "PC.h"
#include "C2CharacterServerClient.h"
#include "C2InterServerClient.h"
#include "CZSAcceptHandler.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "CharacterNameDictionary.h"
#include "MSGpar.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "NCriticalErrorLog.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "ServerInfo.h"
#include "ZoneEnums.h"
#include "ExpParameter.h"
#include <malloc.h>
#include <vector>
#include "CDumpAnalysisHelper.h"

extern HWND g_hWnd;
#define HSVR_FILE AEGIS_FILE("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\hsvriopackethandler.cpp")

// OFFSET: 0x0067D495
// FUNCTION: fn_15940
CHSvrIOPacketHandler::CHSvrIOPacketHandler()
{
	m_OverPopulationCheckTM = timeGetTime();
	m_bOverPopulation = false;
}

// OFFSET: 0x0067D4B4
// FUNCTION: fn_15941
CHSvrIOPacketHandler::~CHSvrIOPacketHandler()
{
}

// OFFSET: 0x0052546A
// FUNCTION: fn_06249
int CHSvrIOPacketHandler::OnProcess()
{
	return -1;  // ASB6 0x5f3b7d, ASB7 0x52546a (virtual table 0x85c784): C2CharacterServerClientPacketHandler reads the packets now
}

// OFFSET: 0x0067DDB7
// FUNCTION: fn_15954
void CHSvrIOPacketHandler::OnInfoRemainTime(int in_Length)
{
#pragma pack(push, 1)
	struct { short header; unsigned long aid; unsigned long a; unsigned long b; } req;
	struct { short header; unsigned long a; unsigned long b; } ack;
#pragma pack(pop)
	m_recvQueue->GetData(14, (char*)&req);
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(req.aid, 0);
	if (character != NULL)
	{
		ack.header = 0x1c2;
		ack.a = req.a;
		ack.b = req.b;
		static_cast<CPC*>(character)->ForceSend(10, (char*)&ack);
	}
}

// OFFSET: 0x0067E113
// FUNCTION: fn_15959
void CHSvrIOPacketHandler::OnResRemainTime(int in_Length)
{
#pragma pack(push, 1)
	struct { short header; unsigned long aid; unsigned long a; unsigned long b; unsigned long c; } req;
	struct { short header; unsigned long a; unsigned long b; unsigned long c; } ack;
#pragma pack(pop)
	m_recvQueue->GetData(18, (char*)&req);
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(req.aid, 0);
	if (character != NULL)
	{
		ack.header = 0x1c1;
		ack.a = req.a;
		ack.b = req.b;
		ack.c = req.c;
		static_cast<CPC*>(character)->ForceSend(14, (char*)&ack);
	}
}

// OFFSET: 0x0067D9C1
// FUNCTION: fn_15948
void CHSvrIOPacketHandler::OnHZ_CHAR_DELETED(const PACKET_HZ_CHAR_DELETED& in_Packet)
{
	CCharacterNameDictionary::GetObj()->OnDeleted(in_Packet.GID);
}

// OFFSET: 0x0067D9D9
// FUNCTION: fn_15949
void CHSvrIOPacketHandler::OnHZ_CHAR_NAME_CHANGED(const PACKET_HZ_CHAR_NAME_CHANGED& in_Packet)
{
	CCharacterNameDictionary::GetObj()->LoadingReplay(in_Packet.dwGID);
}

// OFFSET: 0x0067E17D
// FUNCTION: fn_15960
void CHSvrIOPacketHandler::OnXX_CONNECT()
{
	C2CharacterServerClient::GetObj()->SetAuth(false);
	const int acceptable = (C2CharacterServerClient::GetObj()->m_bAuthenticated && C2InterServerClient::GetObj()->m_bAuthenticated) ? 1 : 0;
	g_zsAcceptHandler.m_acceptable = acceptable;

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		DWORD ip;
		short port;
		int SID;
	} ipPacket = { 0 };
#pragma pack(pop)
	ipPacket.PacketType = HEADER_ZH_AUTH_REQ;
	ipPacket.ip = g_serverInfo.m_localServerInfo.ip;
	ipPacket.port = (short)g_serverInfo.m_localServerInfo.Port;
	ipPacket.SID = g_serverInfo.m_localServerInfo.SID;
	C2CharacterServerClient::GetObj()->Send(12, (const char*)&ipPacket);

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		int MaxCount;
		int CurCount;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZH_ZSVR_INFO;
	packet.MaxCount = InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount();
	packet.CurCount = CCharacterMgr::GetObj()->GetCurPlayChar();
	C2CharacterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0067D9F1
// FUNCTION: fn_15950
void CHSvrIOPacketHandler::OnHZ_HZ_ZSVR_INFO(const PACKET_HZ_ZSVR_INFO& in_Packet)
{
	g_serverInfo.Set(in_Packet.ZSID, in_Packet.bReady != 0, in_Packet.bOverPopulation != 0);
	if (in_Packet.ZSID == g_serverInfo.m_localServerInfo.SID)
	{
		m_bOverPopulation = in_Packet.bOverPopulation != 0;
		m_OverPopulationCheckTM = timeGetTime();
	}
	NCriticalErrorLog::GetObj()->WriteFmt(HSVR_FILE, 386, "ZSVR(%d) Ready(%d) Overpopulation(%d)....",
		in_Packet.ZSID, in_Packet.bReady, in_Packet.bOverPopulation);
}

// OFFSET: 0x0067D4DD
// FUNCTION: fn_15943
int CHSvrIOPacketHandler::DispatchPacket(short in_Header, int in_Length)
{
	switch (in_Header)
	{
	case HEADER_XX_CONNECT:
	{
		PACKET_XX_CONNECT packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		this->OnXX_CONNECT();
		break;
	}
	case HEADER_PING:
	{
		char data[6];
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case HEADER_HZ_LOGON_EXIST:
		this->OnLogonPermit(in_Length);
		break;
	case HEADER_HZ_LOGON_NOTEXIST:
		this->OnLogonRefuse(in_Length);
		break;
	case HEADER_HZ_DISCONNECT:
		this->OnDisconnect(in_Length, HEADER_HZ_DISCONNECT);
		break;
	case HEADER_HZ_DISCONNECT_RIGHTNOW:
		this->OnDisconnect(in_Length, HEADER_HZ_DISCONNECT_RIGHTNOW);
		break;
	case HEADER_HZ_ACK_RESTART:
		this->OnHServerRestart(in_Length);
		break;
	case HEADER_HZ_ACK_MAPMOVE:
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned long AID;
			unsigned long GID;
		} packet = { 0 };
#pragma pack(pop)
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		this->OnMapMove(packet.AID, packet.GID);
		break;
	}
	case HEADER_HZ_RES_REMAINTIME:
		this->OnResRemainTime(in_Length);
		break;
	case HEADER_HZ_INFO_REMAINTIME:
		this->OnInfoRemainTime(in_Length);
		break;
	case HEADER_HZ_NOTIFY_PCBANG:
	{
		char data[0x36];
		m_recvQueue->GetData(0x36, data);
		break;
	}
	case HEADER_HZ_PING:
	{
		short data;
		m_recvQueue->GetData(2, (char*)&data);
		break;
	}
	case HEADER_HZ_NOTIFY_PCBANG_PLAYING_TIME:
		this->OnNotifyPCBangPlayingTime(in_Length);
		break;
	case HEADER_XX_DISCONNECT:
	{
		PACKET_XX_DISCONNECT packet = { 0 };
		m_recvQueue->GetData(2, (char*)&packet);
		this->OnXX_DISCONNECT(packet);
		break;
	}
	case HEADER_HZ_CHAR_NAME_CHANGED:
	{
		PACKET_HZ_CHAR_NAME_CHANGED packet;
		m_recvQueue->GetData(6, (char*)&packet);
		this->OnHZ_CHAR_NAME_CHANGED(packet);
		break;
	}
	case HEADER_HZ_ZSVR_INFO:
	{
		PACKET_HZ_ZSVR_INFO packet = { 0 };
		m_recvQueue->GetData(8, (char*)&packet);
		this->OnHZ_HZ_ZSVR_INFO(packet);
		break;
	}
	case HEADER_HZ_USER_COUNT_REQ:
	{
		PACKET_HZ_USER_COUNT_REQ packet;
		m_recvQueue->GetData(2, (char*)&packet);
		this->OnHZ_USER_COUNT_REQ(packet);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION:
	{
		char data[0x3a];
		m_recvQueue->GetData(0x3a, data);
		break;
	}
	case HEADER_HZ_AUTH_ACK:
	{
		PACKET_HZ_AUTH_ACK packet = { 0 };
		m_recvQueue->GetData(2, (char*)&packet);
		this->OnHZ_AUTH_ACK(packet);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_CHN:
	{
		std::vector<char> buffer(in_Length, 0);
		m_recvQueue->GetData(in_Length, &buffer[0]);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_BRZ:
	{
		std::vector<char> buffer(in_Length, 0);
		m_recvQueue->GetData(in_Length, &buffer[0]);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_2ND:
	{
		std::vector<char> buffer(in_Length, 0);
		m_recvQueue->GetData(in_Length, &buffer[0]);
		this->OnHZ_PERSONAL_INFORMATION_2ND(reinterpret_cast<const PACKET_HZ_PERSONAL_INFORMATION_2ND*>(&buffer[0]));
		break;
	}
	case HEADER_HZ_LOGON_TW:
	{
		PACKET_HZ_LOGON_TW packet = { 0 };
		m_recvQueue->GetData(0x2c, (char*)&packet);
		this->OnHZ_LOGON_TW(packet);
		break;
	}
	case HEADER_HZ_FATIGUE_INFO_CHN:
	{
		char data[0xc] = { 0 };
		m_recvQueue->GetData(0xc, data);
		break;
	}
	case HEADER_HZ_LOGON_CHN:
	{
		char data[0x34];
		m_recvQueue->GetData(0x34, data);
		break;
	}
	case 0x2aba:  // read and ignored (ASB6 0x5f3ee5)
	{
		char data[18] = { 0 };
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2f16:  // 0x67d9c1: a character was deleted
	{
		PACKET_HZ_CHAR_DELETED packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		this->OnHZ_CHAR_DELETED(packet);
		break;
	}
	case 0x2f21:  // read and ignored
	{
		char data[27] = { 0 };
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	default:
		m_recvQueue->Reset();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\hsvriopackethandler.cpp", 643, "Not Header HSvrIO Header:%d, packetSize:%d",
			in_Header, in_Length);
		return 0;
	}
	return -1;
}

// OFFSET: 0x0067DF66
// FUNCTION: fn_15956
void CHSvrIOPacketHandler::OnLogonRefuse(int in_Length)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		char rest[0x24];
	} data;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(data), (char*)&data);
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(data.AID, 0);
	if (character != NULL)
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned long AID;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_AID;
		packet.AID = data.AID;
		static_cast<CPC*>(character)->ForceSend(6, (char*)&packet);
		character->AddErrorCnt(HSVR_FILE, 696, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt(HSVR_FILE, 697, "Logon Refuse");
	}
	CCharacterMgr::GetObj()->SendMsg(NULL, data.AID, CM_REFUSE_ENTER, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0067D917
// FUNCTION: fn_15945
void CHSvrIOPacketHandler::OnDisconnect(int in_Length, int in_Header)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		unsigned char reason;
	} packet;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_NOTIFY_BAN, packet.reason, in_Header, 0,
		MSGpar::CVar());
}

// OFFSET: 0x0067E016
// FUNCTION: fn_15957
void CHSvrIOPacketHandler::OnMapMove(unsigned long in_AID, unsigned long in_Receiver)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_AID, 0);
	if (character != NULL)
	{
		char packet[0x22];
		*(short*)packet = 0x299f;
		*(unsigned long*)(packet + 2) = character->GetAccountID();
		*(unsigned long*)(packet + 6) = static_cast<CPC*>(character)->GetCharacterID();
		memcpy_s(packet + 0xa, 0x18, static_cast<CPC*>(character)->m_characterInfo.characterName, 0x18);
		CCharacterMgr::GetObj()->SendToIServer(0x22, packet);
	}
	if (in_Receiver == 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, in_AID, CM_WARP_BETWEENSERVER, 0, 0, 0, MSGpar::CVar());
	else
		CCharacterMgr::GetObj()->SendMsg(NULL, in_Receiver, CM_WARP_CHARACTER_BETWEENSERVER, in_AID, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0067D94B
// FUNCTION: fn_15946
void CHSvrIOPacketHandler::OnHServerRestart(int)
{
	PACKET_HZ_RESTART packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_RESTART_HSERVER, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0067DE19
// FUNCTION: fn_15955
void CHSvrIOPacketHandler::OnLogonPermit(int in_Length)
{
	PACKET_HZ_LOGON_PERMIT packet;
	m_recvQueue->GetData(0x2a, (char*)&packet);
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (character == NULL)
		return;

	if (character->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(HSVR_FILE, 0x457, "EFST_NOACTION_WAIT Identity(%d),Type(%d),StarTM(%d)",
			character->GetEffective(EFST_NOACTION_WAIT, 0), character->GetEffective(EFST_NOACTION_WAIT, 1), character->GetEffective(EFST_NOACTION_WAIT, 2));
		character->AddErrorCnt(HSVR_FILE, 1116, 4, timeGetTime());
	}
	else
	{
		CLogonPermitADBWork* work = CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Get();
		if (work != NULL)
		{
			work->Init(packet.AID, packet.GID, packet.selectedCharNum, packet.ID, packet.TotalUsingTime, false, false);
			if (!NAsyncDBMgr::GetObj()->RequestWork(work))
			{
				CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Put(work);
				character->AddErrorCnt(HSVR_FILE, 1149, 4, timeGetTime());
			}
			else
			{
				character->SetEffective(EFST_NOACTION_WAIT, 300000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
			}
		}
	}
}

// OFFSET: 0x0067E286
// FUNCTION: fn_15962
void SendPacket_ZC_ACCEPT_ENTER2(CPC* const in_cpPlayer)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long startTime;
		unsigned char PosDir[3];
		unsigned char xSize;
		unsigned char ySize;
		short font;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_ACCEPT_ENTER2;
	packet.startTime = in_cpPlayer->m_characterTimeInfo.connectedTime;
	packet.xSize = (unsigned char)in_cpPlayer->m_characterInfo.xSize;
	packet.ySize = (unsigned char)in_cpPlayer->m_characterInfo.ySize;
	int yPos = in_cpPlayer->m_pathInfo.m_moveInfo.yPos;
	int xPos = in_cpPlayer->m_pathInfo.m_moveInfo.xPos;
	packet.PosDir[0] = (unsigned char)(xPos >> 2);
	packet.PosDir[1] = (unsigned char)((yPos >> 4) & 0x3f | xPos << 6);
	packet.PosDir[2] = (unsigned char)(in_cpPlayer->m_pathInfo.m_moveInfo.dir & 0xf | yPos << 4);
	packet.font = in_cpPlayer->m_characterInfo.font;
	in_cpPlayer->ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0067E0B7
// FUNCTION: fn_15958
void CHSvrIOPacketHandler::OnNotifyPCBangPlayingTime(int in_Length)
{
	PACKET_HZ_AID_VALUE data;
	m_recvQueue->GetData(10, (char*)&data);
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(data.AID, 0);
	if (character != NULL)
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned long Value;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_NOTIFY_PCBANG_PLAYING_TIME;
		packet.Value = data.Value;
		static_cast<CPC*>(character)->ForceSend(6, (char*)&packet);
	}
}

// OFFSET: 0x0067DD86
// FUNCTION: fn_15953
void CHSvrIOPacketHandler::OnHZ_USER_COUNT_REQ(const PACKET_HZ_USER_COUNT_REQ& in_Packet)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		int CurCount;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZH_USER_COUNT_ACK;
	packet.CurCount = CCharacterMgr::GetObj()->GetCurPlayChar();
	C2CharacterServerClient::GetObj()->Send(6, (const char*)&packet);
}

// OFFSET: 0x0067D979
// FUNCTION: fn_15947
void CHSvrIOPacketHandler::OnHZ_AUTH_ACK(const PACKET_HZ_AUTH_ACK& in_Packet)
{
	C2CharacterServerClient::GetObj()->SetAuth(true);
	g_zsAcceptHandler.SetAccpetable(C2CharacterServerClient::GetObj()->isAuth() && C2InterServerClient::GetObj()->isAuth());
	InvalidateRect(g_hWnd, 0, 0);
}

// OFFSET: 0x0067E240
// FUNCTION: fn_15961
void CHSvrIOPacketHandler::OnXX_DISCONNECT(const PACKET_XX_DISCONNECT& in_Packet)
{
	C2CharacterServerClient::GetObj()->SetAuth(false);
	int acceptable;
	if (C2CharacterServerClient::GetObj()->m_bAuthenticated && C2InterServerClient::GetObj()->m_bAuthenticated)
		acceptable = 1;
	else
		acceptable = 0;
	g_zsAcceptHandler.m_acceptable = acceptable;
	C2CharacterServerClient::GetObj()->AddDisconnectReqCnt(HSVR_FILE, 1863);
}

// OFFSET: 0x0067DC45
// FUNCTION: fn_15952
void CHSvrIOPacketHandler::OnHZ_PERSONAL_INFORMATION_2ND(const PACKET_HZ_PERSONAL_INFORMATION_2ND* in_pPacket)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_pPacket->AID, 0);
	if (character == NULL)
		return;
	CPC* pc = static_cast<CPC*>(character);
	pc->m_bWorldEntrance = (in_pPacket->flag & 1) != 0;

	typedef PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO ExpInfo;
	unsigned int rest = in_pPacket->PacketLength - sizeof(PACKET_HZ_PERSONAL_INFORMATION_2ND);
	if (rest % sizeof(ExpInfo) != 0)
		return;
	const int count = rest / sizeof(ExpInfo);
	if (count != 3)
		return;

	const ExpInfo* PCBang = NULL;
	const ExpInfo* Premium = NULL;
	const ExpInfo* Tplus = NULL;
	const unsigned char* entries = reinterpret_cast<const unsigned char*>(in_pPacket) + sizeof(PACKET_HZ_PERSONAL_INFORMATION_2ND);
	for (int i = 1; i <= count; ++i, entries += sizeof(ExpInfo))
	{
		const ExpInfo* entry = reinterpret_cast<const ExpInfo*>(entries);
		switch (entry->InfoType)
		{
		case ExpInfo::DETAIL_PC_EXP_INFO:
			PCBang = entry;
			break;
		case ExpInfo::DETAIL_PRM_EXP_INFO:
			Premium = entry;
			break;
		case ExpInfo::DETAIL_TPLUS:
			Tplus = entry;
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\hsvriopackethandler.cpp", 2002, " unkonw type : %d", entry->InfoType);
			return;
		}
	}
	if (PCBang == NULL || Premium == NULL || Tplus == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\hsvriopackethandler.cpp", 2009, " mismatch packet struct PACKET_HZ_PERSONAL_INFORMATION_2ND");
		return;
	}
	CPCFriendClass::SetPERSONAL_INFOMATION(pc, in_pPacket->isPCBang == 1, in_pPacket->PayType, in_pPacket->ConnectionArea,
		in_pPacket->ConnectionState, in_pPacket->EventNum, in_pPacket->ConnectionTime, in_pPacket->PremiumType,
		in_pPacket->PremiumType2, in_pPacket->MaxStoreCnt, in_pPacket->Exp, in_pPacket->Death, in_pPacket->Drop,
		*PCBang, *Premium, *Tplus);
	if (in_pPacket->flag & 2)
		PERSONAL_INFO::SendPacket_PACKET_ZC_PERSONAL_INFOMATION(pc);
}

// OFFSET: 0x0067DA70
// FUNCTION: fn_15951
void CHSvrIOPacketHandler::OnHZ_LOGON_TW(const PACKET_HZ_LOGON_TW& in_Packet)
{
	if (in_Packet.bAuth)
	{
		CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
		if (character == NULL)
			return;

		if (character->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(HSVR_FILE, 0x821, "EFST_NOACTION_WAIT Identity(%d),Type(%d),StarTM(%d)",
				character->GetEffective(EFST_NOACTION_WAIT, 0), character->GetEffective(EFST_NOACTION_WAIT, 1), character->GetEffective(EFST_NOACTION_WAIT, 2));
			character->AddErrorCnt(HSVR_FILE, 2086, 4, timeGetTime());
			return;
		}

		CLogonPermitADBWork* work = CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Get();
		if (work == NULL)
			return;
		work->Init(in_Packet.AID, in_Packet.GID, in_Packet.selectedCharNum, in_Packet.ID, in_Packet.TotalUsingTime, false, false);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Put(work);
			character->AddErrorCnt(HSVR_FILE, 2103, 4, timeGetTime());
			return;
		}
		static_cast<CPC*>(character)->m_bWorldEntrance = in_Packet.bWorldEnterance;
		character->SetEffective(EFST_NOACTION_WAIT, 300000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
	}
	else
	{
		CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0);
		if (character != NULL)
		{
#pragma pack(push, 1)
			struct
			{
				short PacketType;
				unsigned long AID;
			} packet = { 0 };
#pragma pack(pop)
			packet.PacketType = HEADER_ZC_AID;
			packet.AID = in_Packet.AID;
			static_cast<CPC*>(character)->ForceSend(6, (char*)&packet);
			character->AddErrorCnt(HSVR_FILE, 2132, 4, timeGetTime());
			NCriticalErrorLog::GetObj()->WriteFmt(HSVR_FILE, 2133, "Logon Refuse[%d]", in_Packet.AID);
		}
		CCharacterMgr::GetObj()->SendMsg(NULL, in_Packet.AID, CM_REFUSE_ENTER, 0, 0, 0, MSGpar::CVar());
	}
}

