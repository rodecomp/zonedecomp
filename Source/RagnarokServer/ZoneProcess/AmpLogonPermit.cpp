// CAmpLogonPermit (AmpLogonPermit.obj, base build PDB): the asynchronous monopoly process that logs a character on from
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "stdafx.h"
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "AmpLogonPermit.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "ObjectRecycleMgr.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "PCStuff.h"
#include "PCClientUpdater.h"
#include "PCPacketHandler.h"
#include "PCBattle.h"
#include "PCSkill.h"
#include "NpcHomun.h"
#include "MapRes.h"
#include "MapResMgr.h"
#include "Skill.h"
#include "MakerRankMgr.h"
#include "CUserBlockMgr.h"
#include "AdvancedDBLog/CPlayTimeMapLogMgr.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "GVar.h"
#include "ServerInfo.h"
#include "AsyncDBWork/CUpdateMapNameToRestartMapADBWork.h"
#include "AsyncDBWork/FamilyHomunADBWorks.h"
#include "AsyncDBWork/NAsyncWork.h"
#include "Instant_Map/InstantMapMgr.h"
#include "PetEvolution/CPetEvolutionMgr.h"
#include "CStoreAssistant.h"
#include "PACKET_ZH_CHAR_EXIT2.h"
#include "ZoneScript.h"
#include "StatusPlusInfoByJLV.h"
#include "MercenaryDB.h"
#include "CHSvrIOPacketHandler.h"
#include "ZoneProcessStuff.h"
#include "Achievement/CAchievementMgr.h"
#include <malloc.h>
#include <new>
#include "NMemoryHelper.h"
#include "PCItemListAsb7.h"
#include "InstantMapLib.h"
#include "CMapInfoMgr.h"
#include "NCriticalErrorLog.h"
#include "ZoneEnums.h"
#pragma pack(push, 1)
struct AegisAlpShort { short PacketType; unsigned long AID; };
struct AegisAlpByte { short PacketType; unsigned char value; };
struct AegisAlpInt { short PacketType; int value; };
struct AegisAlpValue { short PacketType; short value; };
struct AegisAlpHServer  // 0x2a85 HEADER_ZH_START2RD
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int AuthCode;
	int curPlayChar;
};
struct AegisAlpIServer  // 0x2916
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	unsigned long sex;
	short head;
	short headpalette;
	short clevel;
	short job;
	char accountName[24];
	char characterName[24];
	char mapName[16];
};
#pragma pack(pop)

#define g_characterMgr (*InstanceCCharacterMgr())
#define ALP_FILE "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\amplogonpermit.cpp"

bool IsBaby(short in_Job);
extern int g_ZenyChecksum;
extern int g_ZoneInterLoginValue;
extern int g_isMobileEventOn;

// OFFSET: 0x00701495
// FUNCTION: fn_19326
__declspec(noinline) bool IsCreatedRedCellBySkill(CMapRes* in_cpMapRes, int in_X, int in_Y)
{
	std::vector<CCharacter*>* list = in_cpMapRes->m_sectionMgr.GetSectionByCellPos(in_X, in_Y);
	if (!list)
		return false;
	for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
	{
		CCharacter* ch = *it;
		if (ch && ch->GetType() == SKILL_TYPE)
		{
			int x = 0;
			int y = 0;
			ch->GetParameterValue(VAR_CURXPOS, x);
			ch->GetParameterValue(VAR_CURYPOS, y);
			if (x == in_X && y == in_Y && ((CSkill*)ch)->GetSKID() == 0x57)
				return true;
		}
	}
	return false;
}

// FOLDED: fn_00608
bool CAsyncMonopolyProcess::operator()()
{
	return true;
}

// OFFSET: 0x00700EBE
// FUNCTION: fn_19314
CAmpLogonPermit::CAmpLogonPermit(CPC* in_cpPlayer, CLogonPermitADBWork* in_cpLogonPermitADBWork)
	: CAsyncMonopolyProcess(2), m_cpPlayer(in_cpPlayer), m_cpLogonPermitADBWork(in_cpLogonPermitADBWork),
	  m_AID(in_cpLogonPermitADBWork->m_AID), m_GID(in_cpLogonPermitADBWork->m_GID), m_Step(0)
{
}

// OFFSET: 0x0070104C
// FUNCTION: fn_24751
inline CLogonSendTaskPtr::~CLogonSendTaskPtr()
{
	if (m_cpTask != NULL)
	{
		delete m_cpTask;
		m_cpTask = NULL;
	}
}

// OFFSET: 0x00700F6D
// FUNCTION: fn_19316
CAmpLogonPermit::~CAmpLogonPermit()
{
	CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Put(m_cpLogonPermitADBWork);
	m_cpLogonPermitADBWork = 0;
}

// OFFSET: 0x00701085
// FUNCTION: fn_19320
bool CAmpLogonPermit::operator()()
{
	switch (m_Step)
	{
	case 0: return preliminary_inspection();
	case 1: return mercenary();
	case 2: return actor_infomation_first();
	case 3: return actor_infomation_second();
	case 4: return protect();
	case 5: return unknown_first();
	case 6: return skill();
	case 7: return item();
	case 8: return quest();
	case 9: return wedding();
	case 10: return unknown_second();
	case 11: return effect();
	case 12: return client_setting();
	case 13: return friend_and_achievement();
	case 14: return nothing();
	case 15: return attendance();
	case 16: return item_list();
	case 17: return item_list_send();
	case 18: return expost();
	}
	return false;
}

// OFFSET: 0x0070254B
// FUNCTION: fn_19340
bool CAmpLogonPermit::preliminary_inspection()
{
	if (!m_cpPlayer)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 124, "OnLogonPermit : m_cpPlayer = NULL");
		return false;
	}
	if (m_cpPlayer->m_isValid)
	{
		m_cpPlayer->AddErrorCnt(ALP_FILE, 129, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 130, "Valid Client");
		return false;
	}
	if (!m_cpPlayer->m_pcitemInventoryMgr.IsBodyItemEmpty())
	{
		m_cpPlayer->AddErrorCnt(ALP_FILE, 136, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 137, "OnLogonPermit : AID[%d], BodyItem Is Not Empty!", m_AID);
		return false;
	}
	m_Step = 1;
	return true;
}

// OFFSET: 0x00702362
// FUNCTION: fn_19337
bool CAmpLogonPermit::mercenary()
{
	m_cpPlayer->m_pcBattle.m_Mercenary = m_cpLogonPermitADBWork->m_MercenaryData.m_Owner;
	if (m_cpPlayer->m_pcBattle.m_Mercenary.m_bCall == 1)
	{
		m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_Info = m_cpLogonPermitADBWork->m_MercenaryData.m_Info;
		m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength = m_cpLogonPermitADBWork->m_MercenaryData.m_EffectLength;
		if (m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength > 0)
			memcpy_s(m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectData, 0x200, m_cpLogonPermitADBWork->m_MercenaryData.m_EffectData, m_cpLogonPermitADBWork->m_MercenaryData.m_EffectLength);
		m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength = m_cpLogonPermitADBWork->m_MercenaryData.m_StateLength;
		if (m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength > 0)
			memcpy_s(m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateData, 0x200, m_cpLogonPermitADBWork->m_MercenaryData.m_StateData, m_cpLogonPermitADBWork->m_MercenaryData.m_StateLength);
		m_cpPlayer->m_pcBattle.m_Mercenary.m_ProxyDB.m_bLoad = true;
	}
	m_Step = 2;
	return true;
}

// 0x70151e: an instant map takes the accounts of the zone's script table and the party it was made for
// OFFSET: 0x0070151E
// FUNCTION: fn_19327
bool CAmpLogonPermit::CanEnterInstantMap(const std::string in_AccountName, const unsigned long in_AID, const int in_PartyID,
	const std::string in_MapName)
{
	if (!CMapInfoMgr::GetObj()->GetPlayerEnter(in_MapName))
		return false;
	if (g_zoneScript.CheckAccount(in_AccountName, in_AID, 0x14))
		return true;
	return CInstantMapMgr::GetObj()->IsPartyMap(in_PartyID, in_MapName.c_str());
}

// OFFSET: 0x007016D7
// FUNCTION: fn_19331
bool CAmpLogonPermit::actor_infomation_first()
{
	CHARINFO_FROM_CHARACTERDB& info = m_cpLogonPermitADBWork->m_CharacterInfo.m_data;

	m_cpPlayer->m_pcClientUpdater.SetAccountName(m_cpLogonPermitADBWork->m_IDstr);
	CMapRes* map = g_mapResMgr.GetMapRes(info.mapname);
	if (InstantMap::IsInstantMap(std::string(info.mapname))
		&& (map == NULL || !CanEnterInstantMap(m_cpPlayer->GetAccountName(), info.AID, m_cpLogonPermitADBWork->m_PartyID, info.mapname)))
	{
		NAsyncWorkPtr restart(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UpdateMapNameToRestartMapADBWork);
		CUpdateMapNameToRestartMapADBWork* restartWork = static_cast<CUpdateMapNameToRestartMapADBWork*>(restart.Get());
		if (restartWork != NULL)
		{
			restartWork->Init(info.AID, info.GID);
			CAsyncWorkMgr::GetObj()->Request(restart);
		}
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x12b, 4, timeGetTime());
		PACKET_ZH_CHAR_EXIT2 exit = { 0 };
		exit.PacketType = HEADER_ZH_CHAR_EXIT2;
		exit.AID = m_cpPlayer->m_pcClientUpdater.GetAccountID();
		exit.disconnetedType = m_cpPlayer->m_pcClientUpdater.m_disconnectType;
		exit.curUser = g_characterMgr.GetCurPlayChar() - 1;
		g_characterMgr.SendToHServer(sizeof(exit), (const char*)&exit);
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 0x138, " Not Exsist Memorial Dungeon(%s)  (%s, GID=%d), ",
			info.mapname, info.name, info.GID);
		return false;
	}
	if (!map)
	{
		map = g_mapResMgr.GetFirstMap();
		if (!map)
		{
			m_cpPlayer->AddErrorCnt(ALP_FILE, 322, 4, timeGetTime());
			MessageBoxA(NULL, "error zone server include more than one map", NULL, 0);
			return false;
		}
		memcpy_s(info.mapname, 0x10, map->m_mapName, 0x10);
	}
	memcpy_s(m_cpPlayer->m_characterInfo.mapName, 0x10, info.mapname, 0x10);
	m_cpPlayer->m_mapRes = map;
	m_cpPlayer->m_characterInfo.mapID = map->GetID();
	if (!map->IsMovableCell(info.xPos, info.yPos) && !IsCreatedRedCellBySkill(map, info.xPos, info.yPos))
	{
		int x = 0;
		int y = 0;
		map->GetRandomPos(x, y);
		info.xPos = (short)x;
		info.yPos = (short)y;
	}

	if (info.sex != 'c')  // the character's own, not the account's
		m_cpPlayer->m_characterInfo.sex = info.sex;
	const unsigned long totalUsingTime = m_cpLogonPermitADBWork->m_TotalUsingTime;
	m_cpPlayer->m_characterTimeInfo.TotalUsingTime = totalUsingTime;
	m_cpPlayer->m_characterInfo.job = info.job;
	m_cpPlayer->m_characterInfo.speed = info.speed;
	m_cpPlayer->m_pcClientUpdater.SetCharacterName(info.name);
	m_cpPlayer->m_characterPInfo.effectState = info.effectstate & ~0x40;
	m_cpPlayer->m_characterInfo.exp = info.exp;
	if (m_cpPlayer->m_characterPInfo.effectState < 0)
		m_cpPlayer->m_characterPInfo.effectState = 0;
	if (info.hp < 0)
		m_cpPlayer->m_HPAmount = 1;
	else
		m_cpPlayer->m_HPAmount = info.hp;
	CSPAmount& SPAmount = m_cpPlayer->m_SPAmount;
	SPAmount = info.sp;
	m_cpPlayer->m_characterInfo.clevel = info.clevel;
	m_cpPlayer->m_characterInfo.sppoint = info.sppoint;
	m_cpPlayer->m_characterInfo.jobpoint = info.jobpoint;
	m_cpPlayer->m_characterInfo.Str = info.Str;
	m_cpPlayer->m_characterInfo.Agi = info.Agi;
	m_cpPlayer->m_characterInfo.Vit = info.Vit;
	m_cpPlayer->m_characterInfo.Int = info.Int;
	m_cpPlayer->m_characterInfo.Dex = info.Dex;
	m_cpPlayer->m_characterInfo.Luk = info.Luk;
	m_cpPlayer->m_characterInfo.neverDie = info.virtue;
	STATUS* plus = g_StatusPlusnfoByJLV.GetResultPlusStatusInfo(info.job, info.joblevel, m_cpPlayer->m_characterInfo.neverDie);
	const int plusDex = plus->Dex;
	m_cpPlayer->m_plusStatusByJob.Dex = plusDex;
	const int plusStr = plus->Str;
	m_cpPlayer->m_plusStatusByJob.Str = plusStr;
	const int plusInt = plus->Int;
	m_cpPlayer->m_plusStatusByJob.Int = plusInt;
	const int plusLuk = plus->Luk;
	m_cpPlayer->m_plusStatusByJob.Luk = plusLuk;
	const int plusAgi = plus->Agi;
	m_cpPlayer->m_plusStatusByJob.Agi = plusAgi;
	const int plusVit = plus->Vit;
	m_cpPlayer->m_plusStatusByJob.Vit = plusVit;
	m_cpPlayer->m_characterInfo.money = info.money < 0 ? 0 : info.money;
	m_cpPlayer->m_characterInfo.jobexp = info.jobexp;
	m_cpPlayer->m_characterInfo.virtue = 0;
	m_cpPlayer->m_characterInfo.haircolor = info.haircolor;
	m_cpPlayer->m_characterInfo.head = info.head;
	m_cpPlayer->m_characterInfo.bodyStyle = info.body;
	m_cpPlayer->m_characterInfo.joblevel = info.joblevel;
	m_cpPlayer->m_characterPInfo.bodyState = info.bodystate;
	m_cpPlayer->m_characterPInfo.healthState = info.healthstate;
	m_cpPlayer->m_characterInfo.sxPos = info.sxPos;
	m_cpPlayer->m_characterInfo.syPos = info.syPos;
	m_cpPlayer->m_characterInfo.headpalette = info.headpalette;
	m_cpPlayer->m_characterInfo.bodypalette = info.bodypalette;
	m_cpPlayer->m_characterInfo.cookMastery = info.cookMastery;
	m_cpPlayer->m_characterPInfo.effectState = info.effectstate;
	m_cpPlayer->m_characterInfo.honor = info.honor;
	m_cpPlayer->m_characterInfo.m_nChrSlotChangeCnt = info.chrSlotChangeCnt;
	m_cpPlayer->m_characterInfo.m_nCharNameChangeCnt = info.charNameChangeCnt;

	if (g_ZenyChecksum != 0)
	{
		int checksum;
		memcpy_s(&checksum, 4, info.ZenyCheckSum, 4);
		if (info.money != 0)
		{
			const int computed = m_cpPlayer->m_characterInfo.characterID ^ checksum ^ 0x294029;
			if (computed != info.money && g_ZenyChecksum == 1)
			{
				m_cpPlayer->AddErrorCnt(ALP_FILE, 580, 4, timeGetTime());
				NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 581, "Error _ZENY_CHECKSUM (GID=%d), %d, %d",
					m_cpPlayer->m_characterInfo.characterID, computed, info.money);
				g_UserBlockMgr.AddR2(CUserBlock::TYPE_BLOCK, CUserBlock::REASON_ZENY_ERROR, m_cpPlayer->GetAccountID(), 0x15180);
				CAdvancedDBLogMgr::GetObj()->AddZenyCheckSumLog(g_serverInfo.GetServerName(CGVar::GetObj()->GetHSID()),
					g_serverInfo.GetLocalServerID(), m_cpPlayer->GetAccountID(), m_cpPlayer->GetCharacterID(),
					m_cpPlayer->m_characterInfo.characterName, info.money, computed);
				return false;
			}
		}
	}
	const CLogonPermitADBWork::CCharacterInfoEx2& infoEx2 = m_cpLogonPermitADBWork->m_CharacterInfoEx2;
	m_cpPlayer->m_characterInfo.titleID = infoEx2.m_Value;
	if (!m_cpPlayer->m_pcitemInventoryMgr.SetExtendBodyItemSize((short)infoEx2.m_BodyItemExtendSize))
	{
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x278, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 0x279, "Error SetExtendBodyItemSize (GID=%d), %d",
			m_cpPlayer->GetCharacterID(), (short)infoEx2.m_BodyItemExtendSize);
		return false;
	}
	{
		AegisAlpValue extend = { 0 };
		extend.PacketType = 0xb18;
		extend.value = m_cpPlayer->m_pcitemInventoryMgr.m_BodyItemExtendSize;
		m_cpPlayer->ForceSend(sizeof(extend), (char*)&extend);
	}
	g_characterMgr.AddPCToIndexInfo(m_cpPlayer);
	m_Step = 3;
	return true;
}

// OFFSET: 0x00701E97
// FUNCTION: fn_19332
bool CAmpLogonPermit::actor_infomation_second()
{
	CLogonPermitADBWork* work = m_cpLogonPermitADBWork;
	memcpy_s(m_cpPlayer->m_characterInfo.restartMapName, 0x10, work->m_CharacterInfo.m_data.restartMapName, 0x10);
	m_cpPlayer->m_characterInfo.targetMapName[0] = 0;
	m_cpPlayer->m_pcClientUpdater.InitPosition(work->m_CharacterInfo.m_data.xPos, work->m_CharacterInfo.m_data.yPos, 0);
	m_cpPlayer->m_pcClientUpdater.SetParameterPointValue();
	if (CPlayTimeMapLogMgr::GetObj()->IsLogMap(m_cpPlayer->m_characterInfo.mapID) == true)
		m_cpPlayer->m_mapEnterTime = timeGetTime();
	m_cpPlayer->m_characterInfo.tolerFactor = 1.0f;
	if (GetPureJob(work->m_CharacterInfo.m_data.job) == JT_DO_SUMMONER)  // the Summoner
	{
		m_cpPlayer->m_characterInfo.tolerFactor = 1.2f;
		m_cpPlayer->UpdateRaceInfo(0x70, 7, 20, 0);
		m_cpPlayer->UpdateRaceInfo(0x70, 10, 20, 0);
		m_cpPlayer->UpdateRaceInfo(0x67, 7, 10, 0);
		m_cpPlayer->UpdateRaceInfo(0x67, 10, 10, 0);
	}
	AegisAlpShort pkt;
	pkt.PacketType = HEADER_ZC_AID;
	pkt.AID = m_AID;
	m_cpPlayer->ForceSend(6, (char*)&pkt);
	m_Step = 4;
	return true;
}

// OFFSET: 0x00702606
// FUNCTION: fn_19341
bool CAmpLogonPermit::protect()
{
	m_Step = 5;
	return true;
}

class CLogonPlayer : public CPC
{
public:
	void WritePlayerLog(const char* in_Name, const char* in_Value);
};

// FOLDED: fn_01349
__declspec(noinline) void CLogonPlayer::WritePlayerLog(const char*, const char*)
{
}

// OFFSET: 0x00702722
// FUNCTION: fn_24741
bool CAmpLogonPermit::unknown_first()
{
	AegisAlpInt overweight = { 0 };
	overweight.PacketType = 0xade;
	overweight.value = CGVar::GetObj()->GetRecoverPenaltyOverweight();
	m_cpPlayer->ForceSend(sizeof(overweight), (char*)&overweight);
	m_cpPlayer->m_characterInfo.font = m_cpLogonPermitADBWork->m_CharacterInfo.m_data.font;
	SendPacket_ZC_ACCEPT_ENTER2(m_cpPlayer);
	const CLogonPermitADBWork::FamilyInfo& family = m_cpLogonPermitADBWork->m_FamilyInfo;
	m_cpPlayer->SetFamilyInfo(family.index, family.father_GID, family.mother_GID, family.baby_GID, family.FatherName,
		family.motherName, family.babyName, family.Time);
	if (family.index == 0)
	{
		CPC* player = m_cpPlayer;
		if (IsBaby(player->m_characterInfo.job) == true)
			player->ChangeBabyToAdult(true);
	}
	char buffer[20];
	_itoa(m_cpPlayer->m_characterInfo.characterID, buffer, 10);
	static_cast<CLogonPlayer*>(m_cpPlayer)->WritePlayerLog("ChatLog", buffer);
	m_cpPlayer->m_pcClientUpdater.SetSendable(1);
	m_Step = 6;
	return true;
}

// OFFSET: 0x007026D5
// FUNCTION: fn_19343
bool CAmpLogonPermit::skill()
{
	if (!m_cpPlayer->m_pcSkill.LoadSkill3rd(m_cpLogonPermitADBWork->m_Skill3rdData))
	{
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x36b, 4, timeGetTime());
		return false;
	}
	m_Step = 7;
	return true;
}

// OFFSET: 0x007022E8
// FUNCTION: fn_19336
bool CAmpLogonPermit::item()
{
	if (!m_cpPlayer->m_pcitemInventoryMgr.ParseDBFmtBodyItemData(m_cpLogonPermitADBWork->m_BodyItemInfo.m_length, m_cpLogonPermitADBWork->m_BodyItemInfo.m_Data))
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 893, "Parse Error BodyItemData(GID=%d)", m_cpPlayer->GetCharacterID());
		m_cpPlayer->AddErrorCnt(ALP_FILE, 894, 4, timeGetTime());
		return false;
	}
	m_Step = 8;
	return true;
}

// OFFSET: 0x00702610
// FUNCTION: fn_19342
bool CAmpLogonPermit::quest()
{
	if (!m_cpPlayer->m_questEvent.AsyncDBRenewal_LoadQuest(m_cpLogonPermitADBWork->m_questData.m_List))
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 918, "Parse Error QuestEventData(GID=%d)", m_cpPlayer->GetCharacterID());
		m_cpPlayer->AddErrorCnt(ALP_FILE, 919, 4, timeGetTime());
		return false;
	}
	if (!m_cpPlayer->m_questEvent.AsyncDBRenewal_LoadQuest_EX(m_cpLogonPermitADBWork->m_questExData.m_List))
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 0x39d, "Parse Error QuestEventData(GID=%d) AsyncDBRenewal_LoadQuest_EX",
			m_cpPlayer->GetCharacterID());
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x39e, 4, timeGetTime());
		return false;
	}
	m_Step = 9;
	return true;
}

// OFFSET: 0x00702A99
// FUNCTION: fn_19344
bool CAmpLogonPermit::wedding()
{
	CLogonPermitADBWork* work = m_cpLogonPermitADBWork;
	if (work->m_CoupleInfo.FemaleGID != 0 && work->m_CoupleInfo.MaleGID != 0)
		m_cpPlayer->SetCoupleInfo(work->m_CoupleInfo.MaleGID, work->m_CoupleInfo.FemaleGID, work->m_CoupleInfo.MaleName,
			work->m_CoupleInfo.FemaleName, work->m_CoupleInfo.WeddingTime, false);
	else
		m_cpPlayer->DeleteMarriagering();
	m_Step = 10;
	return true;
}

// OFFSET: 0x00702826
// FUNCTION: fn_24742
bool CAmpLogonPermit::unknown_second()
{
	(*CMakerRankMgr::GetObj()).GetMakerRank(m_cpPlayer->GetCharacterID(), m_cpPlayer->m_makerRankPoint);
	m_cpPlayer->GetPKInfo();
	m_cpPlayer->m_mannerPoint.LoadMPInfo();
	m_cpPlayer->SetStateDBFmt(m_cpLogonPermitADBWork->m_StateData.m_Data, m_cpLogonPermitADBWork->m_StateData.m_Length);
	m_cpPlayer->m_pcitemInventoryMgr.ParseSwapEquipItem(m_cpLogonPermitADBWork->m_SwapEquipItemData.m_List);
	m_Step = 11;
	return true;
}

// OFFSET: 0x00701FDB
// FUNCTION: fn_19334
bool CAmpLogonPermit::effect()
{
	m_cpPlayer->LoadEffect3rd(m_cpLogonPermitADBWork->m_Effect3rd.m_List);
	const int vendingExpiry = GetAssistantVendingExpiryDate(m_cpPlayer->GetAccountID());
	if (vendingExpiry > 0)
		m_cpPlayer->SetEffective(EFST_ASSISTANT_VENDING, 0x270f, vendingExpiry, 0, 0, 0);
	const int buyingExpiry = GetAssistantBuyingExpiryDate(m_cpPlayer->GetAccountID());
	if (buyingExpiry > 0)
		m_cpPlayer->SetEffective(EFST_ASSISTANT_BUYING, 0x270f, buyingExpiry, 0, 0, 0);
	m_Step = 12;
	return true;
}

namespace {
// OFFSET: 0x007013DC
// FUNCTION: fn_19325
__declspec(noinline) void EXCEPTION_expost_CannotCallHomun(CPC* in_cpPlayer, HOMUN_DBINFO& in_Info)
{
	if (!(in_Info.modified & 0x16) && 0 == in_cpPlayer->m_pcSkill.GetSkillLevel(SKID_AM_CALLHOMUN, 0))
	{
		in_Info.modified |= 2;
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UpdateHomun);
		if (work.Get() != NULL)
		{
			static_cast<CUpdateHomunADBWork*>(work.Get())->Init(in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID(), in_Info);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
}
}  // namespace

// OFFSET: 0x007028FA
// FUNCTION: fn_24743
bool CAmpLogonPermit::client_setting()
{
	CHARINFO_FROM_CHARACTERDB& info = m_cpLogonPermitADBWork->m_CharacterInfo.m_data;
#pragma pack(push, 1)
	struct SHORTCUTKEY { unsigned char isSkill; unsigned long ID; short count; };
	struct KEYLIST { short PacketType; unsigned char Rotate; SHORTCUTKEY ShortCutKey[38]; };
	struct CONFIG { short PacketType; bool bOpenEquipmentWin; bool bCall; bool bPetAutoFeeding; bool bHomunAutoFeeding; };
#pragma pack(pop)
	m_cpPlayer->SetShortCutKey(m_cpLogonPermitADBWork->m_UserConfigData.m_ShortCutKeyRotate, m_cpLogonPermitADBWork->m_UserConfigData.m_ShortCutKeyData);
	KEYLIST keys = { 0 };
	keys.PacketType = 0xa00;
	keys.Rotate = (unsigned char)m_cpLogonPermitADBWork->m_UserConfigData.m_ShortCutKeyRotate;
	memcpy_s(keys.ShortCutKey, sizeof(keys.ShortCutKey), m_cpLogonPermitADBWork->m_UserConfigData.m_ShortCutKeyData, sizeof(m_cpLogonPermitADBWork->m_UserConfigData.m_ShortCutKeyData));
	m_cpPlayer->ForceSend(sizeof(keys), (char*)&keys);

	m_cpPlayer->m_characterInfo.Party = info.Party.Config;
	AegisAlpByte party = { 0 };
	party.PacketType = HEADER_ZC_PARTY_CONFIG;
	party.value = m_cpPlayer->m_characterInfo.Party & 1;
	m_cpPlayer->ForceSend(3, (char*)&party);

	if (!CPetEvolutionMgr::GetObj()->IsAutoFeeding((int)m_cpPlayer->m_InstantVar(CInstantVar::CALLED_PET_EGG)))
		info.bPetAutoFeeding = false;
	m_cpPlayer->m_characterInfo.bOpenEquipmentWin = info.bOpenEquipmentWin;
	m_cpPlayer->m_characterInfo.bCallConfig = info.bCallConfig;
	m_cpPlayer->m_characterInfo.bPetAutoFeeding = info.bPetAutoFeeding;
	m_cpPlayer->m_characterInfo.bHomunAutoFeeding = info.bHomunAutoFeeding;
	CONFIG config;
	SecureZeroMemory(&config, sizeof(config));
	config.PacketType = 0xadc;
	config.bOpenEquipmentWin = m_cpPlayer->m_characterInfo.bOpenEquipmentWin;
	config.bCall = m_cpPlayer->m_characterInfo.bCallConfig;
	config.bPetAutoFeeding = m_cpPlayer->m_characterInfo.bPetAutoFeeding;
	config.bHomunAutoFeeding = m_cpPlayer->m_characterInfo.bHomunAutoFeeding;
	m_cpPlayer->ForceSend(sizeof(config), (char*)&config);
	m_Step = 13;
	return true;
}

// OFFSET: 0x00701636
// FUNCTION: fn_19330
bool CAmpLogonPermit::friend_and_achievement()
{
	m_cpPlayer->m_InstantVar((CInstantVar::enumVAR)0x6c, m_cpLogonPermitADBWork->m_AchievementData.m_FriendCount);
	if (!m_cpPlayer->m_achievementMgr.Load(m_cpLogonPermitADBWork->m_AchievementData.m_List))
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 0x4c7, "Parse Error AchievementData(GID=%d)", m_cpPlayer->GetCharacterID());
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x4c8, 4, timeGetTime());
		return false;
	}
	CAchievementMgr::GetObj()->CheckCompleted(m_cpPlayer->m_achievementMgr);
	m_Step = 14;
	return true;
}

// OFFSET: 0x00701FB3
// FUNCTION: fn_19333
bool CAmpLogonPermit::attendance()
{
	m_cpPlayer->m_attendanceDate = m_cpLogonPermitADBWork->m_CheckAttendance.m_Date;
	m_cpPlayer->m_attendanceCount = m_cpLogonPermitADBWork->m_CheckAttendance.m_Count;
	m_Step = 16;
	return true;
}

// OFFSET: 0x007015D2
// FUNCTION: fn_19328
bool CLogonSendTaskPtr::Process(CPC* in_cpPlayer)
{
	if (m_cpTask == NULL)
		return false;
	if ((*m_cpTask)(in_cpPlayer) == true)
	{
		Reset();
		return false;
	}
	return true;
}

namespace
{
	// 0x701145: the body's items, at most 50 to a packet and one packet of a kind each turn; name ours
	class CTask_GetAll_InventoryItemList : public CLogonSendTask
	{
		const std::vector<unsigned char> m_NormalList;
		const std::vector<unsigned char> m_EquipList;
		int m_Pos;
		int m_Step;
	public:
		// OFFSET: 0x00700F18
		// FUNCTION: fn_19315
		__declspec(noinline) CTask_GetAll_InventoryItemList(const std::vector<unsigned char>& in_NormalList, const std::vector<unsigned char>& in_EquipList)
			: m_NormalList(in_NormalList), m_EquipList(in_EquipList), m_Pos(0), m_Step(0)
		{
		}
		// OFFSET: 0x00700FE3
		// FUNCTION: fn_19317
		virtual ~CTask_GetAll_InventoryItemList() {}
		// OFFSET: 0x00701145
		// FUNCTION: fn_19321
		virtual bool operator()(CPC* in_cpPlayer)
		{
			if (in_cpPlayer->GetType() != PC_TYPE)
				return true;
			if (m_Step == 0)
			{
				const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 50 * 36;
				unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
				if (Buffer != NULL)
				{
					NMemoryHelper Helper(Buffer, BufferSize);
					P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
					const int MaxSize = 50 * ITEMLIST_NORMAL_SIZE;
					const int Total = m_NormalList.size();
					const int Left = Total - m_Pos;
					const int Size = Left > MaxSize ? MaxSize : Left;
					Packet->PacketType = 0xb09;
					Packet->type = ITEMLIST_BODY;
					if (Size > 0)
						memcpy_s(Helper.Get(Size), Size, &m_NormalList[m_Pos], Size);
					Packet->PacketLength = (short)Helper.GetUsedBytes();
					in_cpPlayer->ForceSend(Packet->PacketLength, (char*)Packet);
					if (Left <= MaxSize)
					{
						m_Pos = 0;
						m_Step = 1;
					}
					else
						m_Pos += Size;
					_freea(Buffer);
				}
			}
			if (m_Step == 1)
			{
				const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 50 * 69;
				unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
				if (Buffer != NULL)
				{
					NMemoryHelper Helper(Buffer, BufferSize);
					P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
					const int MaxSize = 50 * ITEMLIST_EQUIP_SIZE;
					const int Total = m_EquipList.size();
					const int Left = Total - m_Pos;
					const int Size = Left > MaxSize ? MaxSize : Left;
					Packet->PacketType = 0xb0a;
					Packet->type = ITEMLIST_BODY;
					if (Size > 0)
						memcpy_s(Helper.Get(Size), Size, &m_EquipList[m_Pos], Size);
					Packet->PacketLength = (short)Helper.GetUsedBytes();
					in_cpPlayer->ForceSend(Packet->PacketLength, (char*)Packet);
					if (Left <= MaxSize)
					{
						m_Pos = 0;
						m_Step = 2;
					}
					else
						m_Pos += Size;
					_freea(Buffer);
				}
			}
			if (m_Step == 2)
			{
				P7_PACKET_ITEMLIST_END Packet = { 0xb0b, ITEMLIST_BODY, 0 };
				in_cpPlayer->ForceSend(sizeof(Packet), (char*)&Packet);
				return true;
			}
			return false;
		}
	};
}

// The list of the second equipment set comes only after a list with items.
// OFFSET: 0x00702438
// FUNCTION: fn_19338
bool CAmpLogonPermit::item_list()
{
	std::vector<unsigned char> NormalList;
	std::vector<unsigned char> EquipList;
	m_cpPlayer->m_pcitemInventoryMgr.GetBodyItemList(NormalList, EquipList);

	P7_PACKET_ITEMLIST Packet;
	Packet.PacketType = 0xb08;
	Packet.PacketLength = sizeof(Packet);
	Packet.type = ITEMLIST_BODY;
	m_cpPlayer->ForceSend(sizeof(Packet), (char*)&Packet);
	if (NormalList.empty() && EquipList.empty())
	{
		m_Step = 18;
		return true;
	}
	m_SendTask.Set(new (std::nothrow) CTask_GetAll_InventoryItemList(NormalList, EquipList));
	m_Step = 17;
	item_list_send();
	return true;
}

// OFFSET: 0x00702520
// FUNCTION: fn_19339
bool CAmpLogonPermit::item_list_send()
{
	if (m_SendTask.Process(m_cpPlayer) == false)
	{
		m_cpPlayer->m_pcitemInventoryMgr.SendSwapEquipList();
		m_Step = 18;
	}
	return true;
}

// OFFSET: 0x00702AEB
// FUNCTION: fn_19345
bool CAmpLogonPermit::nothing()
{
	m_Step = 15;
	return true;
}

// OFFSET: 0x0070205B
// FUNCTION: fn_19335
bool CAmpLogonPermit::expost()
{
	CHARINFO_FROM_CHARACTERDB& info = m_cpLogonPermitADBWork->m_CharacterInfo.m_data;
	m_cpPlayer->LoadHuntingList();
	m_cpPlayer->LoadTimeList();
	if (m_cpLogonPermitADBWork->m_HomunData.m_bExist == 1)
	{
		EXCEPTION_expost_CannotCallHomun(m_cpPlayer, m_cpLogonPermitADBWork->m_HomunData.m_Data);
		m_cpPlayer->m_pcBattle.SetHomunDBInfo(&m_cpLogonPermitADBWork->m_HomunData.m_Data);
		m_cpPlayer->m_pcBattle.SetHomunDBFmt(m_cpLogonPermitADBWork->m_HomunData);
	}
	m_cpPlayer->SetBattleFieldInfo(m_cpLogonPermitADBWork->m_battleFieldData.m_campID, m_cpLogonPermitADBWork->m_battleFieldData.m_x, m_cpLogonPermitADBWork->m_battleFieldData.m_y, false);
	if (g_isMobileEventOn)
		m_cpPlayer->InitMobileEvent();
	m_cpPlayer->UpdateParameterValue(VAR_UNKNOWN_01, 0);
	m_cpPlayer->UpdateParameterValue(VAR_UNKNOWN_05, 0);
	m_cpPlayer->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	m_cpPlayer->UpdateParameterValue(VAR_MDEFPOWER, 0);
	m_cpPlayer->m_pcClientUpdater.SetSendable(0);
	m_cpPlayer->m_characterTimeInfo.LastNPCEventAnswerTime = 0;

	AegisAlpIServer pkt;
	pkt.PacketType = HEADER_ZI_LOGON;
	pkt.AID = m_AID;
	pkt.GID = m_cpPlayer->m_pcClientUpdater.GetCharacterID();
	pkt.sex = m_cpPlayer->m_characterInfo.sex;
	pkt.clevel = info.clevel;
	pkt.job = info.job;
	pkt.head = info.head;
	pkt.headpalette = info.headpalette;
	memcpy_s(pkt.mapName, 16, info.mapname, 16);
	memcpy_s(pkt.accountName, 24, m_cpLogonPermitADBWork->m_IDstr, 24);
	memcpy_s(pkt.characterName, 24, info.name, 24);
	g_characterMgr.SendToIServer(0x56, (const char*)&pkt);

	++g_ZoneInterLoginValue;
	const CLogonPermitADBWork::CElementalData& elemental = m_cpLogonPermitADBWork->m_Elemental;
	if (elemental.m_Kind != 0 && elemental.m_Scale != 0)
		m_cpPlayer->m_Elemental.Load(m_cpPlayer, elemental);
	m_cpPlayer->m_isValid = 1;
	AegisAlpHServer start = { 0 };
	start.PacketType = HEADER_ZH_START2RD;
	start.AID = m_cpPlayer->GetAccountID();
	start.GID = m_cpPlayer->GetCharacterID();
	start.AuthCode = m_cpPlayer->m_pcClientUpdater.GetAuthCode();
	start.curPlayChar = g_characterMgr.GetCurPlayChar();
	g_characterMgr.SendToHServer(sizeof(start), (const char*)&start);
	if (!m_cpPlayer->m_ReassemblyPacketAuth.Start(m_cpPlayer))
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ALP_FILE, 0x6be, "reassembly packet start error");
		m_cpPlayer->AddErrorCnt(ALP_FILE, 0x6bf, 4, timeGetTime());
	}
	return false;
}

inline void CPCBattle::SetHomunDBFmt(const CLogonPermitADBWork::CHomunLogonData& in_Data)
{
	m_Homun.SetHomunDBFmt(in_Data);
}

// OFFSET: 0x00701606
// FUNCTION: fn_19329
void CPCBattleHomun::SetHomunDBFmt(const HomunDataStuff::CHomunData& in_Data)
{
	m_EfstList = in_Data.m_EfstList;
	m_Skill = in_Data.m_Skill;
}
