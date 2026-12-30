// C2CharacterServerClientPacketHandler (Client\CharacterServerClient\C2CharacterServerClientPacketHandler.cpp, base
// build PDB; line numbers from the base build's log calls).
#include "AegisChanges.h"
#include "stdafx.h"
#include "C2CharacterServerClientPacketHandler.h"
#include "PACKET_HZ_PERSONAL_INFORMATION_TW.h"
#include "CharacterMgr.h"
#include "CDumpAnalysisHelper.h"
#include "CPCFriendClass.h"
#include "PCStuff.h"
#include "PC.h"
#include "C2CharacterServerClient.h"
#include "HSvrIOPacketHandlerPackets.h"
#include "ExpParameter.h"
#include "PacketLengthExMgr.h"
#include "NCriticalErrorLog.h"
#include <malloc.h>
#include <timeapi.h>

// the last packet cut from the queue (the log of an unknown packet names it); LTCG put them in CIL, next to the
// C2 clients' m_cpSelf, and this unit is their only user
// GLOBAL: gl_03489
int oldHeader;
// GLOBAL: gl_03490
int oldLen;

// OFFSET: 0x0074A2A0
// FUNCTION: fn_21428
C2CharacterServerClientPacketHandler::C2CharacterServerClientPacketHandler()
{
	m_dwLastRecvPacketTM = timeGetTime();
}

// OFFSET: 0x0074A2D5
// FUNCTION: fn_21429
C2CharacterServerClientPacketHandler::~C2CharacterServerClientPacketHandler()
{
}

// OFFSET: 0x0074A76D
// FUNCTION: fn_21433
int C2CharacterServerClientPacketHandler::OnProcess()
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
			length = fixedPart >> 16;
			if (length < ret.second)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp",
					184, "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d)", header, length,
					ret.second);
				C2CharacterServerClient::GetObj()->AddDisconnectReqCnt(
					"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp", 0xb9);
				return 0;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp",
				197, "unknown packet receive header(%d) oldHeader(%d) oldLen(%d)", header, oldHeader, oldLen);
			return 0;
		}

		if (length == 0 || length >= 0x800)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp",
				0xcc, "OnProcess PacketSize error %d", (unsigned short)length);
			C2CharacterServerClient::GetObj()->AddDisconnectReqCnt(
				"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp", 0xcd);
			return 0;
		}
		unsigned short packetSize = length;
		if (queueSize < packetSize)
			return -1;

		if (m_recvQueue->GetSize() >= packetSize)
		{
			oldHeader = header;
			oldLen = packetSize;
			int result = this->DispatchPacket(header, packetSize);
			if (result != -1)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp",
					220, "InterServer DispatchPacket error- %d  Header:%d FreeSize=%d QueueSize:%d", packetSize, header,
					m_recvQueue->GetFreeSize(), m_recvQueue->GetSize());
				return result;
			}
		}

		m_dwLastRecvPacketTM = timeGetTime();
		++loopCnt;
	}
	return -1;
}

// OFFSET: 0x0074A670
// FUNCTION: fn_21432
void C2CharacterServerClientPacketHandler::OnHZ_PERSONAL_INFORMATION_TW(const PACKET_HZ_PERSONAL_INFORMATION_TW* in_pPacket)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_pPacket->AID, 0);
	if (pc == NULL)
		return;

	pc->m_bWorldEntrance = (in_pPacket->flag & 1) != 0;

	PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO PCBang = { PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO::DETAIL_PC_EXP_INFO, 0 };
	PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO Premium = { PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO::DETAIL_PRM_EXP_INFO, 0 };
	PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO Tplus = { PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO::DETAIL_TPLUS, 0 };

	int count = (in_pPacket->PacketLength - sizeof(PACKET_HZ_PERSONAL_INFORMATION_TW)) / sizeof(PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO);
	const unsigned char* entries = reinterpret_cast<const unsigned char*>(in_pPacket) + sizeof(PACKET_HZ_PERSONAL_INFORMATION_TW);
	for (int i = 1; i <= count; ++i, entries += sizeof(PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO))
	{
		const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO* entry = reinterpret_cast<const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO*>(entries);
		switch (entry->InfoType)
		{
		case PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO::DETAIL_PC_EXP_INFO:
			PCBang = *entry;
			break;
		case PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO::DETAIL_PRM_EXP_INFO:
			Premium = *entry;
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclientpackethandler.cpp",
				710, "unknown type : %d", entry->InfoType);
			return;
		}
	}

	CPCFriendClass::SetPERSONAL_INFOMATION(pc, false, 0, 0, 0, 0, 0, 0, 0, in_pPacket->MaxStoreCnt, in_pPacket->Exp,
		in_pPacket->Death, in_pPacket->Drop, PCBang, Premium, Tplus);
	if (in_pPacket->flag & 2)
		PERSONAL_INFO::SendPacket_PACKET_ZC_PERSONAL_INFOMATION(pc);
}

// OFFSET: 0x0074A339
// FUNCTION: fn_21431
int C2CharacterServerClientPacketHandler::DispatchPacket(short in_Header, int in_Length)
{
	CDumpAnalysisHelper::GetObj()->SetCharacterServerPacket(in_Header, in_Length);
	switch (in_Header)
	{
	case 0x2f20:
	{
		char data[134] = { 0 };
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case HEADER_HZ_PING_LIVE:
	{
		PACKET_HZ_PING_LIVE packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		break;
	}
	case HEADER_HZ_LOGON_KOR:
	{
		char data[20];
		m_recvQueue->GetData(20, data);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_PHL:
	{
		std::vector<char> data(in_Length, 0);
		m_recvQueue->GetData(in_Length, &data[0]);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_THAI:
	{
		std::vector<char> data(in_Length, 0);
		m_recvQueue->GetData(in_Length, &data[0]);
		break;
	}
	case HEADER_HZ_PERSONAL_INFORMATION_TW:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			this->OnHZ_PERSONAL_INFORMATION_TW(reinterpret_cast<const PACKET_HZ_PERSONAL_INFORMATION_TW*>(buffer));
			_freea(buffer);
		}
		break;
	}
	case 0x2ac3:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2ac4:
	{
		char data[44];
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2ad5:
	{
		char data[43] = { 0 };
		m_recvQueue->GetData(in_Length, data);
		break;
	}
	case 0x2ad7:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2ad8:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2adb:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2adf:
	{
		char data[82];
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2ae1:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2ae3:
	{
		char data[74] = { 0 };
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2ae5:
	{
		char data[18] = { 0 };
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2ae8:
	{
		std::vector<char> data(in_Length, 0);
		m_recvQueue->GetData(in_Length, &data[0]);
		break;
	}
	case 0x2ae9:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2aea:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2aeb:
	{
		char data[42];
		m_recvQueue->GetData(sizeof(data), data);
		break;
	}
	case 0x2aed:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2aee:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2ee9:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	case 0x2f36:
	{
		char* buffer = (char*)_malloca(in_Length);
		if (buffer != NULL)
		{
			m_recvQueue->GetData(in_Length, buffer);
			_freea(buffer);
		}
		break;
	}
	default:
		return CHSvrIOPacketHandler::DispatchPacket(in_Header, in_Length);
	}
	return -1;
}
