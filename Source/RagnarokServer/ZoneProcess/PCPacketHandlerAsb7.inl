// The packets only ASB7 takes (included by PCPacketHandler.cpp behind AEGIS_ASB7): attendance check and macro detector.
// The functions' names are ours.
#include "SectionMgr.h"
#include "CheckAttendance/CAsyncWorkCheckAttendanceUpdate.h"
#include "CheckAttendance/CCheckAttendanceMgr.h"
#include "CheckAttendance/PACKET_ZC_CHECK_ATTENDANCE.h"
#include "CListPacket.h"
#include "CStoreAssistant.h"
#include "MapRes.h"
#include "MacroDetector/CMacroDetectorMgr.h"
#include "MacroDetector/MacroDetectorPackets.h"

#pragma pack(push, 1)
struct PACKET_ZC_MSG_COLOR_ASB7
{
	short PacketType;  // 0x9cd
	short msgID;
	int color;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_DISMISS_ASSISTANT_GM  // 0xaf9, name ours
{
	short PacketType;
	unsigned long AID;
};
#pragma pack(pop)

namespace
{
enum { ZONE_ID_MACRO_DETECTOR = 20 };  // name ours: the account may use the macro detector (idtable.txt)

}

namespace
{
#pragma pack(push, 1)
struct PACKET_CZ_OPEN_ASSISTANT_VENDING  // 0xa7f, name ours; the goods follow
{
	short PacketType;
	short PacketLength;
	char storeName[80];
	short xPos;
	short yPos;
};
struct PACKET_CZ_OPEN_ASSISTANT_BUYING  // 0xa92, name ours; the goods follow
{
	short PacketType;
	short PacketLength;
	__int64 zeny;
	char storeName[80];
	short xPos;
	short yPos;
};
#pragma pack(pop)

struct PACKET_ZC_ASSISTANT_OPEN_RESULT  // 0xa81, name ours
{
	short PacketType;
	unsigned char skill;
	unsigned char result;
};
}

// CZ 0xa7f, ASB7 0x515fa0: too many goods are refused only while one of the two values is 0, as in the target
// OFFSET: 0x00515FA0
// FUNCTION: fn_05980
void CPCPacketHandler::OnOpenAssistantVending(char* in_pPacket, int in_Length)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x702e, 4, timeGetTime());
		return;
	}
	const int length = in_Length - static_cast<int>(sizeof(PACKET_CZ_OPEN_ASSISTANT_VENDING));
	if (length <= 0 || length % sizeof(STORE_ASSISTANT_OFFER) != 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7038, 4, timeGetTime());
		return;
	}
	const int maxCount = m_pc->GetInstantVar((CInstantVar::enumVAR)0x6b);
	const int expiry = m_pc->GetInstantVar((CInstantVar::enumVAR)0x7d);
	const int count = length / sizeof(STORE_ASSISTANT_OFFER);
	if ((maxCount == 0 || expiry == 0) && maxCount < count)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7044, 4, timeGetTime());
		return;
	}
	PACKET_CZ_OPEN_ASSISTANT_VENDING* const packet = reinterpret_cast<PACKET_CZ_OPEN_ASSISTANT_VENDING*>(in_pPacket);
	if (!m_pc->m_mapRes->IsMovableCell(packet->xPos, packet->yPos))
	{
		PACKET_ZC_ASSISTANT_OPEN_RESULT result = { 0xa81, StoreAssistant::RESULT_SKILL_VENDING, StoreAssistant::RESULT_NO_PLACE };
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	if (StoreAssistant::IsNearOther(packet->xPos, packet->yPos, m_pc->m_mapRes) == true)
	{
		PACKET_ZC_ASSISTANT_OPEN_RESULT result = { 0xa81, StoreAssistant::RESULT_SKILL_VENDING, StoreAssistant::RESULT_NEAR_OTHER };
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	packet->storeName[sizeof(packet->storeName) - 1] = 0;
	const STORE_ASSISTANT_OFFER* const items = reinterpret_cast<const STORE_ASSISTANT_OFFER*>(packet + 1);
	const std::vector<STORE_ASSISTANT_OFFER> list(items, items + count);
	StoreAssistant::ReqOpenVending(m_pc, packet->xPos, packet->yPos, packet->storeName, list);
}

// CZ 0xa92, ASB7 0x515dfa. As in the target an amount below 0 is not refused.
// OFFSET: 0x00515DFA
// FUNCTION: fn_05979
void CPCPacketHandler::OnOpenAssistantBuying(char* in_pPacket, int in_Length)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7077, 4, timeGetTime());
		return;
	}
	const int length = in_Length - static_cast<int>(sizeof(PACKET_CZ_OPEN_ASSISTANT_BUYING));
	if (length <= 0 || length % sizeof(STORE_ASSISTANT_WANTED) != 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7081, 4, timeGetTime());
		return;
	}
	const int count = length / sizeof(STORE_ASSISTANT_WANTED);
	const int maxCount = m_pc->GetInstantVar((CInstantVar::enumVAR)0x7e);
	const int expiry = m_pc->GetInstantVar((CInstantVar::enumVAR)0x7d);
	if ((maxCount == 0 || expiry == 0) && maxCount < count)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x708d, 4, timeGetTime());
		return;
	}
	PACKET_CZ_OPEN_ASSISTANT_BUYING* const packet = reinterpret_cast<PACKET_CZ_OPEN_ASSISTANT_BUYING*>(in_pPacket);
	if (m_pc->m_characterInfo.money < packet->zeny)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x709a, 4, timeGetTime());
		return;
	}
	if (!m_pc->m_mapRes->IsMovableCell(packet->xPos, packet->yPos))
	{
		PACKET_ZC_ASSISTANT_OPEN_RESULT result = { 0xa81, StoreAssistant::RESULT_SKILL_BUYING, StoreAssistant::RESULT_NO_PLACE };
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	if (StoreAssistant::IsNearOther(packet->xPos, packet->yPos, m_pc->m_mapRes) == true)
	{
		PACKET_ZC_ASSISTANT_OPEN_RESULT result = { 0xa81, StoreAssistant::RESULT_SKILL_BUYING, StoreAssistant::RESULT_NEAR_OTHER };
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	packet->storeName[sizeof(packet->storeName) - 1] = 0;
	const STORE_ASSISTANT_WANTED* const items = reinterpret_cast<const STORE_ASSISTANT_WANTED*>(packet + 1);
	const std::vector<STORE_ASSISTANT_WANTED> list(items, items + count);
	StoreAssistant::ReqOpenBuying(m_pc, packet->xPos, packet->yPos, packet->storeName, packet->zeny, list);
}

// CZ 0xaef, ASB7 0x515b9d
// OFFSET: 0x00515B9D
// FUNCTION: fn_05975
void CPCPacketHandler::OnCheckAttendance()
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	const int today = (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
	if (today > m_pc->m_attendanceDate && CCheckAttendanceMgr::GetObj()->IsInPeriod(today) == true
		&& m_pc->m_attendanceCount < CCheckAttendanceMgr::MAX_COUNT)
	{
		m_pc->m_attendanceDate = today;
		++m_pc->m_attendanceCount;
		const unsigned int waitID = CAsyncWorkMgr::GetObj()->RequestCheckAttendanceUpdate(m_pc->GetAccountID(), m_pc->m_attendanceDate,
			m_pc->m_attendanceCount, true);
		if (waitID != 0)
			m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, waitID, timeGetTime(), 0, 0);
		return;
	}
	PACKET_ZC_CHECK_ATTENDANCE packet;
	packet.count = 0;
	packet.PacketType = 0xaf0;
	packet.result = 1;
	packet.count = m_pc->m_attendanceCount;
	m_pc->Send(sizeof(packet), (const char*)&packet);
}

// CZ 0xa68, ASB7 0x5182f3
// OFFSET: 0x005182F3
// FUNCTION: fn_06011
void CPCPacketHandler::OnOpenUI(const PACKET_CZ_OPEN_UI& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6ee5, 4, timeGetTime());
		return;
	}
	switch (in_Packet.type)
	{
	case 2:
	case 3:
	{
		PACKET_ZC_OPEN_UI packet;
		if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
		{
			packet.PacketType = 0xa38;
			packet.type = in_Packet.type;
			m_pc->Send(sizeof(packet), (const char*)&packet);
		}
		break;
	}
	case 5:
	{
		SYSTEMTIME now = { 0 };
		GetLocalTime(&now);
		const int today = (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
		if (!CCheckAttendanceMgr::GetObj()->IsInPeriod(today))
		{
			PACKET_ZC_MSG_COLOR_ASB7 packet = { 0x9cd, 0xd92, 0xff };
			m_pc->Send(sizeof(packet), (const char*)&packet);
			return;
		}
		PACKET_ZC_OPEN_UI_V2 packet;
		SecureZeroMemory(&packet, sizeof(packet));
		packet.PacketType = 0xae2;
		packet.type = 7;
		packet.data = m_pc->m_attendanceCount * 10;
		if (today <= m_pc->m_attendanceDate)
			++packet.data;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		break;
	}
	}
}

// CZ 0xa52, ASB7 0x517c24
// OFFSET: 0x00517C24
// FUNCTION: fn_06004
void CPCPacketHandler::OnCaptchaRegister(const PACKET_CZ_CAPTCHA_REGISTER& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6f30, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
		CMacroDetectorMgr::GetObj()->StartUpload(m_pc, in_Packet.answer, in_Packet.imageSize);
}

// CZ 0xa54, ASB7 0x518474
// OFFSET: 0x00518474
// FUNCTION: fn_06013
void CPCPacketHandler::OnCaptchaUpload(const PACKET_CZ_CAPTCHA_UPLOAD* in_pPacket, int in_Length)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6f40, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
	{
		const int size = in_Length - sizeof(PACKET_CZ_CAPTCHA_UPLOAD);
		if (size < 1 || size > 1024)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6f4f, 4, timeGetTime());
			return;
		}
		CMacroDetectorMgr::GetObj()->Upload(m_pc, in_pPacket->key, (const char*)(in_pPacket + 1), size);
	}
}

// CZ 0xa69, ASB7 0x516e6f
// OFFSET: 0x00516E6F
// FUNCTION: fn_05995
void CPCPacketHandler::OnCaptchaPreview(const PACKET_CZ_CAPTCHA_PREVIEW& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6f69, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
		CMacroDetectorMgr::GetObj()->ReqPreview(m_pc, in_Packet.imageID);
}

// CZ 0xa6c, ASB7 0x516ca9: the account IDs of the players in a square, to report them
// OFFSET: 0x00516CA9
// FUNCTION: fn_05994
void CPCPacketHandler::OnPlayerAIDInRange(const PACKET_CZ_PLAYER_AID_IN_RANGE& in_Packet)
{
	if (!m_pc->IsValid())
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6f7b, 4, timeGetTime());
		return;
	}
	if (!g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
		return;
	if (m_pc->m_mapRes == NULL)
		return;
	CListPacket<PACKET_ZC_PLAYER_AID_IN_RANGE> packet;
	packet.GetHeader()->PacketType = 0xa6d;
	NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
	m_pc->m_mapRes->GetNeighborhoodSections(in_Packet.x, in_Packet.y, in_Packet.range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* const character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != PC_TYPE)
				continue;
			int x = 0;
			int y = 0;
			character->GetParameterValue(VAR_CURXPOS, x);
			character->GetParameterValue(VAR_CURYPOS, y);
			if (abs(in_Packet.x - x) > in_Packet.range)
				continue;
			if (abs(in_Packet.y - y) > in_Packet.range)
				continue;
			const unsigned long AID = character->GetAccountID();
			packet.Add((const char*)&AID, sizeof(AID));
		}
	}
	packet.GetHeader()->PacketLength = (short)packet.size();
	m_pc->Send(packet.GetHeader()->PacketLength, (const char*)packet.GetHeader());
}

// CZ 0xaf9, ASB7 0x513f9e: an operator dismisses an assistant
// OFFSET: 0x00513F9E
// FUNCTION: fn_05939
void CPCPacketHandler::OnDismissAssistantGM(const PACKET_CZ_DISMISS_ASSISTANT_GM& in_Packet)
{
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_MACRO_DETECTOR))
		CCharacterMgr::GetObj()->SendMsg(NULL, in_Packet.AID, CM_DISMISS_ASSISTANT, m_pc->GetAccountID(), 1, 0, MSGpar::CVar());
}

// ours: the cases of the target's packet switch (0x50cd60) for these headers; false: another header
bool CPCPacketHandler::DispatchPacketAsb7(short in_Header, int in_Length)
{
	CMacroDetectorMgr* const macroDetector = CMacroDetectorMgr::GetObj();
	switch (in_Header)
	{
	case 0xa52:
		{
			PACKET_CZ_CAPTCHA_REGISTER packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnCaptchaRegister(packet);
		}
		break;
	case 0xa54:
		{
			std::vector<char> buffer(in_Length);
			m_recvQueue->GetData(in_Length, &buffer[0]);
			OnCaptchaUpload((const PACKET_CZ_CAPTCHA_UPLOAD*)&buffer[0], in_Length);
		}
		break;
	case 0xa56:
		{
			PACKET_CZ_MACRO_REPORTER_REPORT packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			macroDetector->Report(m_pc, packet.AID);
		}
		break;
	case 0xa5a:
		{
			PACKET_CZ_MACRO_DETECTOR_IMAGE_RECEIVED packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			macroDetector->OnImageReceived(m_pc);
		}
		break;
	case 0xa5c:
		{
			PACKET_CZ_MACRO_DETECTOR_ANSWER packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			macroDetector->OnAnswer(m_pc, packet.answer);
		}
		break;
	case 0xa68:
		{
			PACKET_CZ_OPEN_UI packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnOpenUI(packet);
		}
		break;
	case 0xa69:
		{
			PACKET_CZ_CAPTCHA_PREVIEW packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnCaptchaPreview(packet);
		}
		break;
	case 0xa6c:
		{
			PACKET_CZ_PLAYER_AID_IN_RANGE packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnPlayerAIDInRange(packet);
		}
		break;
	case 0xa7f:
	case 0xa92:
		{
			std::vector<char> buffer(in_Length);
			m_recvQueue->GetData(in_Length, &buffer[0]);
			if (in_Header == 0xa7f)
				OnOpenAssistantVending(&buffer[0], in_Length);
			else
				OnOpenAssistantBuying(&buffer[0], in_Length);
		}
		break;
	case 0xa80:
		{
#pragma pack(push, 1)
			struct
			{
				short PacketType;
				unsigned long AID;
			} packet = { 0 };
#pragma pack(pop)
			m_recvQueue->GetData(in_Length, (char*)&packet);
			StoreAssistant::ReqDismiss(m_pc, packet.AID);
		}
		break;
	case 0xa8c:
	case 0xa94:
		{
			short packet = 0;
			m_recvQueue->GetData(in_Length, (char*)&packet);
			if (in_Header == 0xa8c)
				StoreAssistant::CancelVending(m_pc);
			else
				StoreAssistant::CancelBuying(m_pc);
		}
		break;
	case 0xaf9:
		{
			PACKET_CZ_DISMISS_ASSISTANT_GM packet = { 0 };
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnDismissAssistantGM(packet);
		}
		break;
	case 0xaef:
		{
			short packet = 0;
			m_recvQueue->GetData(in_Length, (char*)&packet);
			OnCheckAttendance();
		}
		break;
	default:
		return false;
	}
	return true;
}
