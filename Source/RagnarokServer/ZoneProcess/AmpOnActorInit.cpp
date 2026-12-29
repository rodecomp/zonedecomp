// CAmpOnActorInit (AmpOnActorInit.obj, base build PDB): the asynchronous monopoly process that runs when a player's
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include <windows.h>
#include <string.h>
#include "AmpOnActorInit.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "PCStuff.h"
#include "PCClientUpdater.h"
#include "PCEquipedItemIV.h"
#include "PCPacketHandler.h"
#include "MAPMOVE_MSG.h"
#include "PCBattle.h"
#include "NpcHomun.h"
#include "AgitMapRes.h"
#include "MAPMOVE_MSG.h"
#include "MapRes.h"
#include "MapTypeProperty.h"
#include "ZGuildInfo.h"
#include "ZGuildMgr.h"
#include "ExpParameter.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "NCriticalErrorLog.h"
#include "PartyBookingPacket.h"
#include "ClanPackets.h"
#include "CheckAttendance/CAsyncWorkCheckAttendanceUpdate.h"
#include "CheckAttendance/CCheckAttendanceMgr.h"
#include "CheckAttendance/PACKET_ZC_CHECK_ATTENDANCE.h"
#include "Rodex/CRodexMgr.h"
#include "TimeEventNotify.h"

namespace
{
void EXCEPTION_StepFunc_End_CallHomun(CPC* pc);
}

#pragma pack(push, 1)
struct AegisAoaiMapProperty  // PACKET_ZC_NOTIFY_MAPPROPERTY2 (0x2e7)
{
	short PacketType;
	short PacketLength;
	short type;
	unsigned char info[0x1d];
};
struct AegisAoaiMapPropertyR2  // PACKET_ZC_MAPPROPERTY_R2 (0x99b), 8 bytes
{
	short PacketType;
	short type;
	unsigned int flags;
};
struct AegisAoaiShort { short PacketType; short value; };
struct AegisAoaiIServer { short PacketType; unsigned long AID; unsigned long GID; };
#pragma pack(pop)

#define g_characterMgr (*InstanceCCharacterMgr())
#define g_aoaiFile "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\amponactorinit.cpp"

namespace {  // the base build's name is in an anonymous namespace
// OFFSET: 0x00702BD4
// FUNCTION: fn_19348
__declspec(noinline) int RemovePUSHCART(int& flag)
{
	int old = flag;
	flag &= 0xfffff877;
	if (old & 0x400) return 5;
	if (old & 0x200) return 4;
	if (old & 0x100) return 3;
	if (old & 0x80) return 2;
	if (old & 8) return 1;
	return 0;
}
}

// OFFSET: 0x00702AF5
// FUNCTION: fn_19346
bool CAmpOnActorInit::operator()()
{
	switch (m_Step)
	{
	case 0: return StepFunc_Start();
	case 1: return StepFunc_Notify();
	case 2: return StepFunc_Map();
	case 3: return StepFunc_End();
	case 4: return StepFunc_Complete();
	}
	return false;
}

// OFFSET: 0x00703315
// FUNCTION: fn_19353
bool CAmpOnActorInit::StepFunc_Start()
{
	m_pc->SetMapLoadingFlag(0);
	if (!m_pc->m_isValid)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(g_aoaiFile, 77, "Actor Init Fail");
		m_pc->AddErrorCnt(g_aoaiFile, 78, 4, timeGetTime());
		return false;
	}
	m_pc->m_pcClientUpdater.SetSendable(1);
	m_pc->m_pcClientUpdater.NotifyLongParameter(VAR_MAXEXP, g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job));
	m_pc->m_pcClientUpdater.NotifyLongParameter(VAR_MAXJOBEXP, g_expParameter.GetNextJobExp((short)m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.job));
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, m_pc->GetBodyMaxItemWeight());
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_WEIGHT, m_pc->GetBodyItemWeight());
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_SPPOINT, m_pc->m_characterInfo.sppoint);
	m_Step = 1;
	return true;
}

// OFFSET: 0x00703308
// FUNCTION: fn_19352
bool CAmpOnActorInit::StepFunc_Complete()  // 0x703308
{
	m_pc->m_isEntering = false;
	return false;
}

// OFFSET: 0x00703231
// FUNCTION: fn_19351
bool CAmpOnActorInit::StepFunc_Notify()
{
	m_pc->InitEnemyInfo();
	m_pc->m_pcClientUpdater.ReqStatus();
	if (m_pc->m_isEntering == true)
	{
	int n = RemovePUSHCART(m_pc->m_characterPInfo.effectState);
	if (n != 0)
		m_pc->SetEffective(EFST_ON_PUSH_CART, 0x270f, n, 0, 0, 0);
	if (m_pc->GetParameterValue64(VAR_ISCARTON) > 0)
		m_pc->AsyncLoadCart(false);
	}
	if ((m_pc->m_characterPInfo.effectState & (EFFECTSTATE_BIRD | EFFECTSTATE_WUG)) == 0x100010)
	{
		m_pc->m_characterPInfo.effectState &= ~EFFECTSTATE_WUG;
		m_pc->m_characterPInfo.effectState &= ~EFFECTSTATE_BIRD;
	}
	m_pc->SetEffectState(m_pc->m_characterPInfo.effectState);
	((CPC*)m_pc)->m_loadingCompleteTime = timeGetTime();
	m_pc->m_scrollItemIndex = 0;
	m_Step = 2;
	return true;
}

// OFFSET: 0x007030CD
// FUNCTION: fn_19350
bool CAmpOnActorInit::StepFunc_Map()  // ASB6 0x652601
{
	if (m_pc->m_mapRes != NULL)
	{
		const int mapType = m_pc->m_mapRes->m_mapType;  // +0x40: the type, not the map's ID
		{
			AegisAoaiMapPropertyR2 prop = { 0 };
			prop.PacketType = HEADER_ZC_MAPPROPERTY_R2;
			prop.type = (short)mapType;
			prop.flags = m_pc->m_mapRes->GetPropertyFlags().value;
			m_pc->Send(sizeof(prop), (const char*)&prop);
		}
		AegisAoaiShort s1 = { 0x1d6, (short)mapType };
		m_pc->Send(4, (const char*)&s1);
		if (m_pc->IsItPossible(10))
		{
			AegisAoaiShort s = { 0x199, 4 };
			m_pc->Send(4, (const char*)&s);
		}
		else if (m_pc->IsItPossible(0xb))
		{
			AegisAoaiShort s = { 0x199, 5 };
			m_pc->Send(4, (const char*)&s);
		}
		if (m_pc->IsItPossible(0x11))
			m_pc->UpdatePVPWinPoint(0);
		if (m_pc->m_characterInfo.GroupID != 0 && m_pc->IsItPossible(0x12))
		{
			AegisAoaiIServer p;
			p.PacketType = HEADER_ZI_REQ_LEAVE_GROUP;
			p.AID = m_pc->GetAccountID();
			p.GID = m_pc->GetCharacterID();
			g_characterMgr.SendToIServer(sizeof(p), (const char*)&p);
			m_pc->SendZCMsg(MSI_NOPARTY);
		}
		if (m_pc->IsItPossible(0x14))
			(&m_pc->m_pcitemInventoryMgr.m_equipedItem)->ForceChangeSpriteNonCostume();
		else
			(&m_pc->m_pcitemInventoryMgr.m_equipedItem)->ForceChangeSpriteCostume();
	}
	m_Step = 3;
	return true;
}

namespace {  // the base build's name is in an anonymous namespace; despite the name it has no try block
// OFFSET: 0x00702B2D
// FUNCTION: fn_19347
__declspec(noinline) void EXCEPTION_StepFunc_End_CallHomun(CPC* pc)
{
	CPCBattle* battle = &pc->m_pcBattle;
	if (battle->IsCallableHomun())
	{
		battle->CallHomun(0);
	}
	else if (pc->m_pcBattle.m_myHomunID != 0)
	{
		CNpcHomun* homun = battle->GetMyHomun();
		if (homun)
		{
			// base builds a MAPMOVE_MSG (type 0, x/y shorts, name at +8): CNPC::OnTeleportCharacter reads the name at +8
			MAPMOVE_MSG info;
			strncpy(info.mapName, pc->m_characterInfo.mapName, 16);
			info.xPos = (short)pc->m_pathInfo.m_moveInfo.xPos;
			info.yPos = (short)pc->m_pathInfo.m_moveInfo.yPos;
			info.type = 0;
			g_characterMgr.SendMsg(pc, homun, CM_MAPMOVE, (int)&info, 3, 0, MSGpar::CVar());
			homun->SendStateHomun(0, 0);
		}
	}
}
}  // namespace

// OFFSET: 0x00702C1D
// FUNCTION: fn_19349
bool CAmpOnActorInit::StepFunc_End()
{
	if (m_pc->IsSiegeMode() || m_pc->IsBattleFieldMode())
		m_pc->ResetEffective(EFST_ENDURE, 0);
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_SPEED, m_pc->GetSpeed());
	m_pc->m_pcClientUpdater.NotifySpiritsInfo(m_pc);
	m_pc->m_pcClientUpdater.NotifyShieldInfo(m_pc);  // 0x702c83
	if (m_pc->GetEffective(EFST_BDPLAYING, 0))
		m_pc->m_pcSkill.SetPosPlayingSkill(m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos);
	if (m_pc->GetEffective(EFST_SG_WARM, 0))
		m_pc->m_pcSkill.SetPosPlayingSkill(m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos);
	m_pc->m_pcClientUpdater.NotifySpriteChange(m_pc, 2, m_pc->m_characterInfo.weapon);
	if (m_pc->m_bWorldEntrance)
	{
		PERSONAL_INFO::SendPacket_PACKET_ZC_PERSONAL_INFOMATION(m_pc);
	}
	m_pc->m_pcClientUpdater.NotifyBattleFieldCampInfo(m_pc);
	m_pc->m_packetHandler.NotifyBattleFieldPoint();
	if (m_pc->m_bWorldEntrance)  // 0x702d28: only at the log-on, not at every change of the map
	{
		m_pc->m_packetHandler.ResetReqGuildTime();
		int gdid = 0;
		m_pc->GetParameterValue(VAR_GDID, gdid);
		if (gdid != 0)
		{
			CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(gdid);
			if (guild != NULL)
			{
				guild->SendGuildNotice(m_pc->GetAccountID());
				if (guild->IsMaster(m_pc->m_characterInfo.characterID))
					m_pc->m_pcSkill.SetMasterSkill(guild);
			}
		}
	}
	m_pc->SetEffective(EFST_BLOCKING_PLAY, 20000, 1, timeGetTime(), 0, 0);
	if (!m_pc->m_pcClientUpdater.AddSectionMgr())
	{
		NCriticalErrorLog::GetObj()->WriteFmt(g_aoaiFile, 354, "Add Section Fail");
		m_pc->AddErrorCnt(g_aoaiFile, 355, 4, timeGetTime());
		return false;
	}
	EXCEPTION_StepFunc_End_CallHomun(m_pc);
	if ((char)m_pc->m_pcBattle.m_Mercenary.isCall() == 1)
	{
		if (!m_pc->m_pcBattle.MercenaryCall((CPCBattle::enumMercenary_CallType)1, 0))
		{
			NCriticalErrorLog::GetObj()->WriteFmt(g_aoaiFile, 366, "MercenaryCall Fail");
			m_pc->AddErrorCnt(g_aoaiFile, 367, 4, timeGetTime());
			return false;
		}
	}
	if (m_pc->m_mapRes != NULL && m_pc->m_mapRes->IsAgit() == true)
	{
		if (!((CAgitMapRes*)m_pc->GetMapRes())->IsAigitMapInit(m_pc->GetAccountID()))
			m_pc->m_pcClientUpdater.ReStart(0);
	}
	if (m_pc->GetMapRes())
		m_pc->GetMapRes()->Insert_QuestArlimiCheck(m_pc->GetAccountID());
	// the first count of the unread mails; the effect's end asks for the next one
	if (m_pc->GetEffective(EFST_GET_CNT_UNREAD_RODEX_CHARDB, 0) == 0)
		TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(1000, TIME_EVENT_NOTIFY::EVENT_UNREAD_MAIL, m_pc->GetAccountID(), 0, 0, 0, 0);
	else if (m_pc->m_bWorldEntrance)
		m_pc->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_CHARDB, 0);
	if (m_pc->GetEffective(EFST_GET_CNT_UNREAD_RODEX_GLOBALDB, 0) == 0)
	{
		if (RODEX_SYSTEM::CRoDexMgr::GetObj()->IsUseGlobalDB())
			TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(1000, TIME_EVENT_NOTIFY::EVENT_UNREAD_ACCOUNT_MAIL, m_pc->GetAccountID(), 0, 0, 0, 0);
	}
	else if (m_pc->m_bWorldEntrance)
		m_pc->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_GLOBALDB, 0);
	if (m_pc->m_bWorldEntrance == true)
	{
		SYSTEMTIME now = { 0 };
		GetLocalTime(&now);
		const int today = (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
		const int lastDate = m_pc->m_attendanceDate;
		if (m_pc->m_attendanceCount != 0 && !CCheckAttendanceMgr::GetObj()->IsInPeriod(lastDate))
		{
			m_pc->m_attendanceCount = 0;
			const unsigned int waitID = CAsyncWorkMgr::GetObj()->RequestCheckAttendanceUpdate(m_pc->GetAccountID(), m_pc->m_attendanceDate,
				m_pc->m_attendanceCount, false);
			if (waitID != 0)
				m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, waitID, timeGetTime(), 0, 0);
		}
		if (CCheckAttendanceMgr::GetObj()->IsInPeriod(today) == true && today > lastDate
			&& m_pc->m_attendanceCount < CCheckAttendanceMgr::MAX_COUNT)
		{
			PACKET_ZC_OPEN_UI_V2 packet;
			SecureZeroMemory(&packet, sizeof(packet));
			packet.PacketType = 0xae2;
			packet.type = 7;
			packet.data = m_pc->m_attendanceCount * 10;
			m_pc->Send(sizeof(packet), (const char*)&packet);
		}
	}
	m_pc->m_bWorldEntrance = false;
	PACKET_ZI_REQ_USER_CLANINFO packet = { 0 };  // CClanSystem::AckUserClanInfo takes the answer
	packet.PacketType = HEADER_ZI_REQ_USER_CLANINFO;
	packet.GID = m_pc->GetCharacterID();
	g_characterMgr.SendToIServer(sizeof(packet), (const char*)&packet);
	m_Step = 4;  // operator() ends there
	return true;
}

