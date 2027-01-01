// CCharacterMgr (CharacterMgr.cpp): the zone's characters. Decompiled from the base build (no lobby copy); names of
// parameters and locals from its PDB.
#include "AegisChanges.h"
#include "GameNames.h"
#include "ITP.h"
#include "stdafx.h"
#include "CharacterMgr.h"
#include "CDumpAnalysisHelper.h"
#include "Character.h"
#include "PC.h"
#include "NPC.h"
#include "NpcEvt.h"
#include "NpcPet.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "NpcMob.h"
#include "NPCElemental.h"
#include "Item.h"
#include "ITEM_INFO.h"
#include "Skill.h"
#include "CStoreAssistant.h"
#include "CAsyncStreamRecycleMgr.h"
#include "CPCIndexMap.h"
#include "CPCSessionMap.h"
#include "CRecyclePCObjectMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CMsg.h"
#include "IVItItem.h"
#include "CZNPC2Msg.h"
#include "Inventory.h"
#include "ZGuildMgr.h"
#include "Client/C2StreamObject.h"
#include "PartyBookingPacket.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include "CZSAcceptHandler.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "CObjectAIDGenerator.h"
#include "CStaticNPCAIDGenerator.h"
#include "ObjectRecycleMgr.h"
#include "NpcMobRecycleMgr.h"
#include "NLuaMonsterAIMgr.h"
#include "NpcSvr.h"
#include "RoomMgr.h"
#include "MapResMgr.h"
#include "BattleFieldMapRes.h"
#include "PartyBookingSystemMgr.h"
#include "C2InterServerClient.h"
#include "C2CharacterServerClient.h"
#include "CMapInfoMgr.h"
#include "Guild.h"
#include "PACKET_ZI_EXIT.h"
#include "PACKET_ZH_CHAR_EXIT2.h"
#include "PACKET_ZH_SAVECHARINFO.h"
#include "PACKET_NZ_NEWNPC.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AdvancedDBLog/CPlayTimeMapLogMgr.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>

CCharacterMgr* CCharacterMgr::m_cpSelf;

int g_npcMemorySize;
extern int g_maxSkill;  // a global of a unit without source
bool g_IsDisconnectAll;
unsigned long g_MaxDisconnectTime;

namespace
{
int IsPossibleCreateSkill(const unsigned long in_AID, const unsigned int in_SKGroupUniqueID,
	const unsigned short in_SKID, const int in_SKLevel, const short in_x, const short in_y, CMapRes* const in_cpMapRes,
	unsigned long& io_ExpiredTime);
}

// OFFSET: 0x00597DE2
// FUNCTION: fn_08701
CCharacterMgr::CCharacterMgr() : m_curValidPlayChar(0), m_curDisconnectCountPlayChar(0), m_pPCIndexMap(NULL), m_pPCSessionMap(NULL)
{
	m_bOK = false;
	m_curPlayChar = 0;
	InitializeCriticalSection(&m_csPC);
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x005980A9
// FUNCTION: fn_08707
CCharacterMgr::~CCharacterMgr()
{
	Destroy();
	DeleteCriticalSection(&m_csPC);
}

// OFFSET: 0x00598AD9
// FUNCTION: fn_08729
bool CCharacterMgr::Create()
{
	if (m_pPCSessionMap != NULL)
		return false;
	m_pPCSessionMap = new(std::nothrow) CPCSessionMap;
	if (m_pPCSessionMap == NULL)
		return false;

	if (m_pPCIndexMap != NULL)
		return false;
	m_pPCIndexMap = new(std::nothrow) CPCIndexMap;
	return m_pPCIndexMap != NULL;
}

// OFFSET: 0x005991E4
// FUNCTION: fn_08736
void CCharacterMgr::Destroy()
{
	if (m_pPCIndexMap != NULL)
	{
		delete m_pPCIndexMap;
		m_pPCIndexMap = NULL;
	}
	if (m_pPCSessionMap != NULL)
	{
		delete m_pPCSessionMap;
		m_pPCSessionMap = NULL;
	}
}

// OFFSET: 0x00598B65
// FUNCTION: fn_08730
bool CCharacterMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CCharacterMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00599217
// FUNCTION: fn_08737
void CCharacterMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0059AA2E
// FUNCTION: fn_08781
void CCharacterMgr::Init(int MaxCharacterCount)
{
	m_itemMemoryPool.Init(3000);
	m_skillMemoryPool.Init(g_maxSkill);

	g_npcMemorySize = sizeof(CNpcEvt);
	m_WarpNPCList2nd.clear();
}


// OFFSET: 0x00598805
// FUNCTION: fn_08722
CNPC* CCharacterMgr::AllocNPC(unsigned char type)
{
	if (IsEventNpc(type))
		return new (std::nothrow) CNpcEvt();

	switch (type)
	{
	case MONSTER_TYPE_25:
		return new (std::nothrow) CNpcPet();
	case MERCENARY_TYPE_01:
		return new (std::nothrow) CNpcHomun();
	case MERCENARY_TYPE_02:
		return new (std::nothrow) CNpcMercenary();
	case LUA_ELEMENTAL_TYPE:
	case LUA_ELEMENTAL_TYPE + 1:
	case LUA_ELEMENTAL_TYPE + 2:
	case LUA_ELEMENTAL_TYPE + 3:
	case ELEMENTAL_TYPE_OFFENSIVE:
		return CObjectRecycleMgr<CNpcElemental>::Instance()->Get();
	default:
		return CNpcMobRecycleMgr::GetObj()->Get();
	}
}

// OFFSET: 0x005987C9
// FUNCTION: fn_08721
CItem* CCharacterMgr::AllocItem()
{
	CItem* item = m_itemMemoryPool.Alloc();
	if (item == NULL)
		return NULL;

	unsigned long AID = CObjectAIDGenerator::GetObj()->Alloc();
	if (AID == 0)
	{
		m_itemMemoryPool.Free(item);
		return NULL;
	}

	item->SetAccountID(AID);
	return item;
}

// OFFSET: 0x00598906
// FUNCTION: fn_08723
CSkill* CCharacterMgr::AllocSkill(const std::string in_Name)
{
	CSkill* skill = m_skillMemoryPool.Alloc();
	if (skill == NULL)
		return NULL;

	unsigned long AID = CObjectAIDGenerator::GetObj()->Alloc();
	if (AID == 0)
	{
		m_skillMemoryPool.Free(skill);
		return NULL;
	}

	skill->SetAccountID(AID);
	return skill;
}

// OFFSET: 0x0059895F
// FUNCTION: fn_08724
CStoreAssistant* CCharacterMgr::AllocStoreAssistant()
{
	CStoreAssistant* assistant = m_storeAssistantPool.Alloc();
	if (assistant != NULL)
	{
		CStaticNPCAID aid(CObjectAIDGenerator::GetObj()->Alloc());
		if (aid.m_aid == 0)
			return NULL;

		assistant->SetAccountID(aid.m_aid);
		aid.m_aid = 0;
	}
	return assistant;
}
// OFFSET: 0x00599851
// FUNCTION: fn_08752
void CCharacterMgr::Free(CCharacter* pc)
{
	if (pc == NULL)
		return;

	if (pc->m_mapRes != NULL)
		pc->m_mapRes->m_sectionMgr.RemoveCharacter(pc);

	switch (pc->GetType())
	{
	case PC_TYPE:
		CRecyclePCObjectMgr::GetObj()->Free((CPC*)pc);
		break;
	case NPC_TYPE:
	case NPC_EVT_TYPE:
	case NPC_PET_TYPE:
	case NPC_HO_TYPE:
	case NPC_MERSOL_TYPE:
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		delete pc;
		break;
	case ITEM_TYPE:
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		m_itemMemoryPool.Free((CItem*)pc);
		break;
	case SKILL_TYPE:
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		m_skillMemoryPool.Free((CSkill*)pc);
		break;
	case STORE_ASSISTANT_TYPE:
		m_storeAssistantPool.Free(static_cast<CStoreAssistant*>(pc));
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		break;
	case NPC_MOB_TYPE:
	{
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		CNpcMob* mob = (CNpcMob*)pc;
		if (mob->m_SvrScriptAppID != 0)
		{
			NLuaMonsterAIMgr::GetObj()->DestroyApp(mob->m_SvrScriptAppID);
			mob->m_SvrScriptAppID = 0;
		}
		CNpcMobRecycleMgr::GetObj()->Put(mob);
		break;
	}
	case NPC_ELEMENTAL_TYPE:
		CObjectAIDGenerator::GetObj()->Free(pc->GetAccountID());
		CObjectRecycleMgr<CNpcElemental>::Instance()->Put((CNpcElemental*)pc);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 624,
			"\xb8\xde\xb8\xf0\xb8\xae\xb8\xa6 \xbb\xe8\xc1\xa6\xc7\xcf\xbc\xbc\xbf\xe4(%d)", pc->GetType());
		break;
	}
}

// OFFSET: 0x0059B9EA
// FUNCTION: fn_08796
void CCharacterMgr::OnDisconnect_STEP_NONE(CPC* pc)
{
	pc->m_DisconnectStep = CPC::DISCONNECTSTEP_ARRANGE;
	if (pc->m_isValid != TRUE)
		pc->m_DisconnectStep = CPC::DISCONNECTSTEP_REMOVE;
}

// OFFSET: 0x0059BA09
// FUNCTION: fn_08797
void CCharacterMgr::OnDisconnect_STEP_REMOVE(CPC* pc)
{
	pc->ResetEffectOfTargets();
	pc->GetStream()->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0x2a6, false);
	pc->SetMapLoadingFlag(FALSE);
	RemoveCharacter(pc);
}

// OFFSET: 0x0059B0CE
// FUNCTION: fn_08792
void CCharacterMgr::OnDisconnect_STEP_ARRANGE(CPC* pc)
{
	pc->m_ReassemblyPacketAuth.Stop(pc);

	if (pc->m_eventNo != 0)
		g_npcSvr.CancelEvent(pc->m_eventNo);

	if (pc->m_pcClientUpdater.m_disconnectType != 1)
	{
		CPartyBookingSystemMgr::GetObj()->RequestDelete(pc, false);
		CPartyBookingSystemMgr::GetObj()->RemoveSearchWork(pc->GetAccountID());
	}
	pc->ResetEffective(EFST_H_MINE, 0);
	pc->ResetEffective(EFST_C_MARKER, 0);
	pc->m_givenEfst.Reset();

	if (pc->GetEffective(EFST_BERSERK, 0) > 0)
		pc->m_HPAmount = 100;

	if (pc->GetEffective(EFST_BLADESTOP, 0) != 0)
		pc->ResetEffective(EFST_BLADESTOP, 0);

	pc->ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
	pc->ResetEffective(EFST_CURSEDCIRCLE_TARGET, 0);

	if (pc->GetEffective(EFST_BDPLAYING, 0) != 0)
	{
		InstanceCCharacterMgr()->SendMsg(NULL, pc->m_pcSkill.GetPartnerAID(), CM_PLAYSKILL_CANCEL, 0, 0, 0,
			MSGpar::CVar());
		pc->m_pcSkill.DestroyPlayingSkill();
	}

	if (pc->GetEffective(EFST_SG_WARM, 0) != 0 || pc->GetEffective(EFST_DAURA, 0) != 0)
	{
		InstanceCCharacterMgr()->SendMsg(NULL, pc->m_pcSkill.GetPartnerAID(), CM_PLAYSKILL_CANCEL, 0, 0, 0,
			MSGpar::CVar());
		pc->m_pcSkill.DestroyPlayingSkill();
	}

	if (pc->GetEffective(EFST_CRYSTAL, 0) != 0)
	{
		pc->ResetEffectState(EFFECTSTATE_SPECIALHIDING);
		pc->m_pcClientUpdater.MapMove(pc->GetRestartMapName(), pc->m_characterInfo.sxPos, pc->m_characterInfo.syPos,
			0, 0);
	}

	pc->m_pcClientUpdater.NotifyDisconnect();
	InstanceCMapResMgr()->DeleteWinPoint(pc->m_mapRes, pc->GetAccountID());

	if (pc->m_pcClientUpdater.m_disconnectType == 1 || pc->m_pcClientUpdater.m_disconnectType == 2)
	{
		pc->RemovePet();
		pc->m_pcBattle.RemoveHomun();
	}
	else
	{
		pc->m_pcClientUpdater.RemoveSectionMgr();
		pc->RemovePet();
	}

	if (pc->GetState() == CHARACTER_STATE_DEAD && pc->GetEffective(EFST_TRICKDEAD, 0) == 0)
	{
		memcpy_s(pc->m_characterInfo.mapName, sizeof(pc->m_characterInfo.mapName), pc->GetRestartMapName(), 16);
		pc->m_pathInfo.InitPosition(pc->m_characterInfo.sxPos, pc->m_characterInfo.syPos, 0);
	}

	if (pc->GetEffective(EFST_MARIONETTE_MASTER, 0) != 0)
		SendMsg(NULL, pc->GetEffective(EFST_MARIONETTE_MASTER, 0), CM_RESETEFFECTIVE, EFST_MARIONETTE, 0, 0,
			MSGpar::CVar());

	pc->CancelExchangeItem();

	if (pc->m_pcClientUpdater.m_disconnectType == 1 || pc->m_pcClientUpdater.m_disconnectType == 2)
		pc->m_DisconnectStep = CPC::DISCONNECTSTEP_COMPLETE;
	else
		pc->m_DisconnectStep = CPC::DISCONNECTSTEP_ASYNCDB_SAVE_REQUEST;
}

// OFFSET: 0x0059B76E
// FUNCTION: fn_08795
void CCharacterMgr::OnDisconnect_STEP_COMPLETE(CPC* pc)
{
	if (pc->m_pcClientUpdater.m_disconnectType != 1 && pc->GetBodyState() == BODYSTATE_STONECURSE_ING)
		pc->SetBodyStateTimeInfo(0, 9999, 1);

	if (pc->m_exchangeItemInfo.AID != 0)
		SendMsg(pc, pc->m_exchangeItemInfo.AID, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());

	g_roomMgr.ExitRoom(pc->GetRoomID(), pc->m_characterInfo.characterName);

	if (pc->m_pcClientUpdater.m_disconnectType != 1)
	{
		PACKET_ZI_EXIT zipacket;
		zipacket.PacketType = HEADER_ZI_EXIT;
		zipacket.AID = pc->GetAccountID();
		zipacket.GID = pc->GetCharacterID();
		memcpy_s(zipacket.charName, sizeof(zipacket.charName), pc->m_characterInfo.characterName, 24);
		SendToIServer(sizeof(zipacket), (const char*)&zipacket);
	}

	if (pc->m_pcClientUpdater.m_disconnectType != 1 && pc->m_pcClientUpdater.m_disconnectType != 2)
	{
		PACKET_ZH_CHAR_EXIT2 packet = { 0 };
		packet.PacketType = HEADER_ZH_CHAR_EXIT2;
		packet.AID = pc->m_pcClientUpdater.GetAccountID();
		packet.disconnetedType = pc->m_pcClientUpdater.m_disconnectType;
		packet.curUser = InstanceCCharacterMgr()->GetCurPlayChar() - 1;
		SendToHServer(sizeof(packet), (const char*)&packet);
	}

	if (CPlayTimeMapLogMgr::GetObj()->IsLogMap(pc->m_characterInfo.mapID) == true && pc->m_mapEnterTime != 0)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPlayTimeLogDB"));
		CPlayTimeLogDB* playTimeLogDB = static_cast<CPlayTimeLogDB*>(logWork.get());
		if (playTimeLogDB != NULL)
		{
			const unsigned long mapEnterTime = pc->m_mapEnterTime;
			playTimeLogDB->SetPlayTimeLog(pc->m_characterInfo.mapName, pc->m_characterInfo.mapID, pc->GetCharacterID(),
				pc->m_characterInfo.job, (timeGetTime() - mapEnterTime) / 1000);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	pc->SavePKInfo();
	pc->SaveHuntingList();
	pc->SaveTimeList();

	if (pc->m_pcBattle.GetMercenary() != NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 929,
			"\xbf\xeb\xba\xb4\xc0\xcc \xbe\xc6\xc1\xf7\xb5\xb5 \xc1\xb8\xc0\xe7\xc7\xd1\xb4\xd9. \xbf\xc0\xb7\xf9\xc0\xcc"
			"\xb4\xd9.");
		pc->m_pcBattle.Mercenary_Release(true);
	}

	if (pc->IsBattleFieldMode())
	{
		CBattleFieldMapRes* mapRes = (CBattleFieldMapRes*)pc->m_mapRes;
		mapRes->DeleteAliveMember(pc->GetCampID(), pc->GetAccountID());
	}

	pc->m_DisconnectStep = CPC::DISCONNECTSTEP_REMOVE;
}

// OFFSET: 0x0059B460
// FUNCTION: fn_08794
void CCharacterMgr::OnDisconnect_STEP_ASYNCDB_SAVE_REQUEST(CPC* const in_pPlayer)
{
	in_pPlayer->m_DisconnectStep = CPC::DISCONNECTSTEP_COMPLETE;
	in_pPlayer->AsyncSaveGuildStore(true);

	CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
	if (cpDBWork == NULL)
		return;

	cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_DISCONNECT, in_pPlayer->GetAccountID(),
		in_pPlayer->GetCharacterID());
	in_pPlayer->GetDBInfo(TRUE, cpDBWork->m_CharacterData.m_data);
	memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName),
		in_pPlayer->m_characterInfo.characterName, 24);
	in_pPlayer->GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
	cpDBWork->m_CharacterData.m_bActive = true;

	if (in_pPlayer->m_pcSkill.m_warpInfo.size() != 0)
		cpDBWork->m_WaprpInfoData.SetWarpInfo(in_pPlayer->m_pcSkill.m_warpInfo);

	in_pPlayer->CancelMCStore();
	in_pPlayer->ResetShownNpcs();
	in_pPlayer->m_pcitemInventoryMgr.CancelBuyingStore();
	in_pPlayer->ClearMail();
	in_pPlayer->m_Open_SeSimpleCashShop = false;
	in_pPlayer->ClearSearchStoreInfo();
	in_pPlayer->m_pcitemInventoryMgr.CloseRefiningUI();

	in_pPlayer->m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
	cpDBWork->m_BodyItemData.m_bActive = true;

	in_pPlayer->GetEfstListDBFmt_And_UpdateResetFlag(cpDBWork->m_Effect3rd.m_List, true);

	cpDBWork->m_StateData.m_Length = in_pPlayer->GetStateDBFmt(cpDBWork->m_StateData.m_Data,
		sizeof(cpDBWork->m_StateData.m_Data));
	cpDBWork->m_StateData.m_bActive = true;

	if (in_pPlayer->m_pcitemInventoryMgr.IsStoreOpen())
	{
		in_pPlayer->GetStoreItemDBFormat(cpDBWork->m_StoreItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_StoreItemData.m_storeNumber = in_pPlayer->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber();
		cpDBWork->m_StoreItemData.m_bActive = true;
	}

	if (in_pPlayer->m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
	{
		in_pPlayer->m_pcitemInventoryMgr.GetCartItemDBFormat(cpDBWork->m_CartItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_CartItemData.m_bActive = true;
	}

	cpDBWork->m_MercenaryData.m_Owner.m_data = in_pPlayer->m_pcBattle.m_Mercenary;
	cpDBWork->m_MercenaryData.m_Owner.m_bActive = true;

	CNpcMercenary* cpMercenary = in_pPlayer->m_pcBattle.GetMercenary();
	if (cpMercenary != NULL)
	{
		in_pPlayer->m_pcBattle.Mercenary_SaveToProxyDB();

		CPCBattleMercenary::CProxyDB& proxyDB = in_pPlayer->m_pcBattle.m_Mercenary.m_ProxyDB;
		cpDBWork->m_MercenaryData.m_Character.m_Info = proxyDB.m_Info;
		cpDBWork->m_MercenaryData.m_Character.m_EffectLength = proxyDB.m_EffectLength;
		const int effectLength = proxyDB.m_EffectLength;
		if (effectLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_EffectData,
				sizeof(cpDBWork->m_MercenaryData.m_Character.m_EffectData), proxyDB.m_EffectData,
				effectLength);

		cpDBWork->m_MercenaryData.m_Character.m_StateLength = proxyDB.m_StateLength;
		const int stateLength = proxyDB.m_StateLength;
		if (stateLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_StateData,
				sizeof(cpDBWork->m_MercenaryData.m_Character.m_StateData), proxyDB.m_StateData,
				stateLength);

		if (cpMercenary->GetEffective(EFST_BERSERK, 0) > 0)
			cpDBWork->m_MercenaryData.m_Character.m_Info.hp = 100;

		cpDBWork->m_MercenaryData.m_Character.m_bActive = true;
	}

	in_pPlayer->m_questEvent.Update_Quest_DB();
	in_pPlayer->m_pcSkill.GetSkill3rdDBFormat(cpDBWork->m_Skill);
	in_pPlayer->m_Elemental.GetSaveData(in_pPlayer, cpDBWork->m_ElementalData);
	in_pPlayer->m_pcBattle.GetHomunDBFmt(cpDBWork->m_HomunData);

	if (in_pPlayer->m_isChangeShortCutKey != 0)
	{
		cpDBWork->m_ShortCutKeyData.m_bActive = true;
		in_pPlayer->GetShortCutKey(cpDBWork->m_ShortCutKeyData.m_Rotate, cpDBWork->m_ShortCutKeyData.m_Data);
	}
	if (in_pPlayer->m_pcitemInventoryMgr.m_isSwapEquipChanged)
	{
		in_pPlayer->m_pcitemInventoryMgr.GetSwapEquipDBFormat(cpDBWork->m_SwapEquipItemData.m_List);
		cpDBWork->m_SwapEquipItemData.m_bActive = true;
	}
	if (NAsyncDBMgr::GetObj()->RequestWork(cpDBWork) == true)
		in_pPlayer->m_DisconnectStep = CPC::DISCONNECTSTEP_ASYNCDB_SAVE_WAIT;
	else
		CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
}

// OFFSET: 0x0059B379
// FUNCTION: fn_08793
void CCharacterMgr::OnDisconnect_STEP_ASYNCDB_SAVE_COMPLETE(CPC* pc)
{
	PACKET_ZH_SAVECHARINFO outpacket;
	outpacket.PacketType = HEADER_ZH_SAVECHARINFO;
	outpacket.AID = pc->GetAccountID();
	outpacket.GID = pc->GetCharacterID();
	outpacket.AuthCode = pc->m_characterInfo.AuthCode;
	InstanceCCharacterMgr()->SendToHServer(sizeof(outpacket), (const char*)&outpacket);

	const int homunID = pc->m_pcBattle.m_myHomunID;
	if (homunID != 0)
		InstanceCCharacterMgr()->SendMsg(pc, homunID, CM_SAVE_CHARINFO, pc->GetCharacterID(), 0,
			0, MSGpar::CVar());

	pc->m_pcBattle.RemoveHomun();
	pc->RemovePet();

	if (pc->m_pcitemInventoryMgr.IsStoreOpen())
		pc->m_pcitemInventoryMgr.m_storeItem.Reset();

	Request request2;
	request2.SetID(17);
	pc->OnDispatchClientRequest(&request2);

	pc->m_pcBattle.Mercenary_Release(true);
	pc->m_Elemental.Release();
	pc->m_DisconnectStep = CPC::DISCONNECTSTEP_COMPLETE;
}

// OFFSET: 0x0059B046
// FUNCTION: fn_08791
void CCharacterMgr::OnDisconnect(CPC* pc)
{
	if (NULL != pc)
	{
		switch (pc->m_DisconnectStep)
		{
		case CPC::DISCONNECTSTEP_NONE:
			OnDisconnect_STEP_NONE(pc);
			pc->m_DisconnetTime = timeGetTime();
			break;
		case CPC::DISCONNECTSTEP_ARRANGE:
			OnDisconnect_STEP_ARRANGE(pc);
			break;
		case CPC::DISCONNECTSTEP_ASYNCDB_SAVE_REQUEST:
			OnDisconnect_STEP_ASYNCDB_SAVE_REQUEST(pc);
			break;
		case CPC::DISCONNECTSTEP_ASYNCDB_SAVE_WAIT:
			break;
		case CPC::DISCONNECTSTEP_ASYNCDB_SAVE_COMPLETE:
			OnDisconnect_STEP_ASYNCDB_SAVE_COMPLETE(pc);
			break;
		case CPC::DISCONNECTSTEP_COMPLETE:
			OnDisconnect_STEP_COMPLETE(pc);
			break;
		case CPC::DISCONNECTSTEP_REMOVE:
			OnDisconnect_STEP_REMOVE(pc);
			break;
		default:
			MessageBoxA(NULL, "unknow disconnect type found", "critical", MB_OK);
			break;
		}
	}
}

unsigned long CCharacterMgr::GetAID()
{
	return CObjectAIDGenerator::GetObj()->Alloc();
}

void CCharacterMgr::PutAID(unsigned long AID)
{
	CObjectAIDGenerator::GetObj()->Free(AID);
}

// OFFSET: 0x00598338
// FUNCTION: fn_08716
int CCharacterMgr::AddCharacter(CCharacter* pCharacter)
{
	switch (pCharacter->GetType())
	{
	case PC_TYPE:
	{
		EnterCriticalSection(&m_csPC);
		++m_curPlayChar;
		m_pPCSessionMap->Add((CPC*)pCharacter);
		LeaveCriticalSection(&m_csPC);
		return 1;
	}
	case NPC_TYPE:
	case NPC_MOB_TYPE:
	case NPC_EVT_TYPE:
	case NPC_PET_TYPE:
	case NPC_HO_TYPE:
	case NPC_MERSOL_TYPE:
	case NPC_ELEMENTAL_TYPE:
	case 13:  // 0x598521, 0x59be24: a kind of NPC no class here has
	{
		std::map<int, CNPC*>::iterator iter;
		iter = m_npcMap.find(pCharacter->GetAccountID());
		if (iter != m_npcMap.end())
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 1374, "AddCharacter(NPC) error in double AID : %d",
				pCharacter->GetAccountID());
			return 0;
		}

		m_npcMap[pCharacter->GetAccountID()] = (CNPC*)pCharacter;
		return 1;
	}
	case ITEM_TYPE:
	{
		std::map<unsigned long, CItem*>::iterator iter;
		iter = m_item.find(pCharacter->GetAccountID());
		if (iter != m_item.end())
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 1386, "AddCharacter(Item) error in double AID : %d",
				pCharacter->GetAccountID());
			m_item.erase(iter);
		}

		int x = 0;
		int y = 0;
		pCharacter->GetParameterValue(VAR_CURXPOS, x);
		pCharacter->GetParameterValue(VAR_CURYPOS, y);
		if (pCharacter->m_mapRes->AddCharacter(x, y, pCharacter) == 0)
			return 0;

		m_item[pCharacter->GetAccountID()] = (CItem*)pCharacter;
		return 1;
	}
	case SKILL_TYPE:
	{
		std::map<unsigned long, CSkill*>::iterator iter;
		iter = m_skill.find(pCharacter->GetAccountID());
		if (iter != m_skill.end())
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0x57c, "AddCharacter(Skill - %d) double AID : %d",
				((CSkill*)pCharacter)->GetSKID(), pCharacter->GetAccountID());
			m_skill.erase(iter);
		}

		if (pCharacter->m_mapRes->AddCharacter(((CSkill*)pCharacter)->GetxPos(), ((CSkill*)pCharacter)->GetyPos(),
				pCharacter) == 0)
			return 0;

		m_skill[pCharacter->GetAccountID()] = (CSkill*)pCharacter;
		return 1;
	}
	case STORE_ASSISTANT_TYPE:  // 0x598338
	{
		if (m_storeAssistant.insert(std::make_pair(pCharacter->GetAccountID(), (CStoreAssistant*)pCharacter)).second == false)
			return 0;
		int x = 0;
		int y = 0;
		pCharacter->GetParameterValue(VAR_CURXPOS, x);
		pCharacter->GetParameterValue(VAR_CURYPOS, y);
		pCharacter->m_mapRes->AddCharacter(x, y, pCharacter);
		return 0;  // as in the target; nobody looks
	}
	default:
		return 0;
	}
}

// OFFSET: 0x0059BDE9
// FUNCTION: fn_08801
void CCharacterMgr::RemoveCharacter(CCharacter* pCharacter)
{
	switch (pCharacter->GetType())
	{
	case PC_TYPE:
	{
		EnterCriticalSection(&m_csPC);
		--m_curPlayChar;
		CPC* pc = (CPC*)pCharacter;
		m_pPCIndexMap->Remove(pc);
		m_pPCSessionMap->Remove(pc->GetLoginKey());
		CAsyncStreamRecycleMgr::GetObj()->Free(pc->GetStream());
		pc->Reset();
		Free(pc);
		LeaveCriticalSection(&m_csPC);
		return;
	}
	case NPC_TYPE:
	case NPC_MOB_TYPE:
	case NPC_EVT_TYPE:
	case NPC_PET_TYPE:
	case NPC_HO_TYPE:
	case NPC_MERSOL_TYPE:
	case NPC_ELEMENTAL_TYPE:
	case 13:  // 0x598521, 0x59be24: a kind of NPC no class here has
	{
		std::map<int, CNPC*>::iterator iter;
		iter = m_npcMap.find(pCharacter->GetAccountID());
		if (iter == m_npcMap.end())
			return;

		if (((CNPC*)pCharacter)->m_characterInfo.job == JT_WARPNPC)
			RemoveWarpNpcList(pCharacter->m_mapRes, (CNPC*)pCharacter);

		Free(pCharacter);
		m_npcMap.erase(iter);
		return;
	}
	case ITEM_TYPE:
	{
		std::map<unsigned long, CItem*>::iterator iter;
		iter = m_item.find(pCharacter->GetAccountID());
		if (iter == m_item.end())
			break;

		iter->second->OnDisappear();
		Free(iter->second);
		m_item.erase(iter);
		break;
	}
	case SKILL_TYPE:
	{
		std::map<unsigned long, CSkill*>::iterator iter;
		iter = m_skill.find(pCharacter->GetAccountID());
		if (iter == m_skill.end())
			break;

		iter->second->OnDisappear();
		Free(iter->second);
		m_skill.erase(iter);
		break;
	}
	default:
		return;
	}
}


// OFFSET: 0x00599689
// FUNCTION: fn_08746
CPC* CCharacterMgr::FindCharacter(const char* characterName)
{
	return m_pPCSessionMap->Find(m_pPCIndexMap->FindByName(characterName));
}

// OFFSET: 0x005995F5
// FUNCTION: fn_08745
CCharacter* CCharacterMgr::FindCharacter(unsigned long AID, unsigned long Type)
{
	switch (Type)
	{
	case PC_TYPE:
		return SearchPCFromIndexInfo(AID);
	case NPC_TYPE:
		return FindNPCByAID(AID);
	case ITEM_TYPE:
		return SearchItem(AID);
	case SKILL_TYPE:
		return SearchSkill(AID);
	case STORE_ASSISTANT_TYPE:
		return FindStoreAssistant(AID);
	default:
	{
		CCharacter* ch = SearchSkill(AID);
		if (ch == NULL)
			ch = FindNPCByAID(AID);
		if (ch == NULL)
			ch = SearchItem(AID);
		if (ch == NULL)
			ch = SearchPCFromIndexInfo(AID);
		if (ch == NULL)
			ch = FindStoreAssistant(AID);
		return ch;
	}
	}
}

// OFFSET: 0x0059C089
// FUNCTION: fn_08806
CCharacter* CCharacterMgr::FindStoreAssistant(const unsigned long in_AID)
{
	std::map<unsigned long, CStoreAssistant*>::iterator iter;
	iter = m_storeAssistant.find(in_AID);
	if (m_storeAssistant.end() != iter)
		return iter->second;

	return NULL;
}

// OFFSET: 0x0059BFF5
// FUNCTION: fn_08803
CItem* CCharacterMgr::SearchItem(unsigned long ITAID)
{
	std::map<unsigned long, CItem*>::iterator iter;
	iter = m_item.find(ITAID);
	if (iter != m_item.end())
		return iter->second;

	return NULL;
}

// OFFSET: 0x0059C057
// FUNCTION: fn_08805
CSkill* CCharacterMgr::SearchSkill(unsigned long AID)
{
	std::map<unsigned long, CSkill*>::iterator iter;
	iter = m_skill.find(AID);
	if (iter != m_skill.end())
		return iter->second;

	return NULL;
}

__forceinline void CCharacterMgr::ImplGetSkill(const int in_xPos, const int in_yPos, std::vector<CSkill*>& io_List,
	CMapRes* in_cpMapRes, CCharacter* in_cpCharacter)
{
	if (in_cpMapRes == NULL)
		return;

	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, 15, &result);

	for (unsigned int k = 0; k < 4; ++k)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != SKILL_TYPE)
				continue;

			if (character == in_cpCharacter)
				continue;

			CSkill* skill = (CSkill*)character;
			if (skill->m_groupFlag & CSkill::GROUP_OWNER)
				continue;

			if (skill->IsMyArea(in_xPos, in_yPos))
				io_List.push_back(skill);
		}
	}
}

// OFFSET: 0x0059A064
// FUNCTION: fn_08769
CSkill* CCharacterMgr::GetSkill(int xPos, int yPos, CMapRes* mapRes)
{
	std::vector<CSkill*> list;
	ImplGetSkill(xPos, yPos, list, mapRes, NULL);
	return list.begin() == list.end() ? NULL : *list.begin();
}

// OFFSET: 0x00599F85
// FUNCTION: fn_08768
CSkill* CCharacterMgr::GetSkill(int skillID, int xPos, int yPos, CMapRes* mapRes)
{
	std::vector<CSkill*> list;
	ImplGetSkill(xPos, yPos, list, mapRes, NULL);
	for (std::vector<CSkill*>::iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		CSkill* skill = *iter;
		if (skillID == skill->GetSKID())
			return skill;
	}

	return NULL;
}

// ASB6 0x545430 (name ours): true when a skill in_SKID is so near that a new one with this radius would meet it
// OFFSET: 0x0059AB61
// FUNCTION: fn_08786
bool CCharacterMgr::IsSkillInRadius(CMapRes* in_cpMapRes, const int in_SKID, const int in_xPos, const int in_yPos,
	const int in_Radius) const
{
	if (in_cpMapRes == NULL)
		return false;

	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, 15, &result);

	for (unsigned int k = 0; k < 4; ++k)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != SKILL_TYPE)
				continue;

			CSkill* skill = (CSkill*)character;
			if (skill->m_groupFlag & CSkill::GROUP_OWNER)
				continue;
			if (in_SKID != skill->GetSKID())
				continue;

			const int xPos = skill->GetxPos();
			const int yPos = skill->GetyPos();
			const int range = skill->m_RadiusRange + in_Radius;
			if (abs(xPos - in_xPos) <= range && abs(yPos - in_yPos) <= range)
				return true;
		}
	}

	return false;
}
// OFFSET: 0x0059A3D8
// FUNCTION: fn_08775
CSkill* CCharacterMgr::GetSkillWithSKGroupUniqueID(const int in_myXpos, const int in_myYpos,
	const unsigned int in_SKGroupUniqueID, CMapRes* in_cpMapRes) const
{
	std::vector<CSkill*> list;
	if (in_cpMapRes != NULL)
	{
		NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
		in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_myXpos, in_myYpos, 15, &result);

		for (unsigned int k = 0; k < 4; ++k)
		{
			std::vector<CCharacter*>* section = result.section[k];
			if (section == NULL)
				continue;

			for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
			{
				CCharacter* character = *iter;
				if (character == NULL)
					continue;
				if (character->GetType() != SKILL_TYPE)
					continue;

				CSkill* skill = (CSkill*)character;
				if (skill->m_groupFlag & CSkill::GROUP_OWNER)
					continue;

				if (skill->IsMyArea(in_myXpos, in_myYpos))
					list.push_back(skill);
			}
		}
	}

	for (std::vector<CSkill*>::iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		CSkill* skill = *iter;
		if (skill->m_GroupUniqueID == in_SKGroupUniqueID)
			return skill;
	}

	return NULL;
}

// ASB6 0x5454fc (name ours): the skill object of a job that covers the cell
// OFFSET: 0x0059A2FB
// FUNCTION: fn_08774
CSkill* CCharacterMgr::GetSkillByJob(const int in_job, const int in_myXpos, const int in_myYpos,
	CMapRes* in_cpMapRes) const
{
	std::vector<CSkill*> list;
	if (in_cpMapRes != NULL)
	{
		NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
		in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_myXpos, in_myYpos, 15, &result);

		for (unsigned int k = 0; k < 4; ++k)
		{
			std::vector<CCharacter*>* section = result.section[k];
			if (section == NULL)
				continue;

			for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
			{
				CCharacter* character = *iter;
				if (character == NULL)
					continue;
				if (character->GetType() != SKILL_TYPE)
					continue;

				CSkill* skill = (CSkill*)character;
				if (skill->m_groupFlag & CSkill::GROUP_OWNER)
					continue;

				if (skill->IsMyArea(in_myXpos, in_myYpos))
					list.push_back(skill);
			}
		}
	}

	for (std::vector<CSkill*>::iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		CSkill* skill = *iter;
		const int job = skill->m_jobByte;
		if (in_job == job)
			return skill;
	}

	return NULL;
}

// OFFSET: 0x0059A132
// FUNCTION: fn_08770
int CCharacterMgr::GetSkillList(int xPos, int yPos, std::vector<CSkill*>& skList, CCharacter* exceptChar,
	CMapRes* mapRes)
{
	ImplGetSkill(xPos, yPos, skList, mapRes, exceptChar);
	return skList.begin() != skList.end();
}

// OFFSET: 0x0059973C
// FUNCTION: fn_08749
CPC* CCharacterMgr::FindPCByGID(unsigned long GID)
{
	return m_pPCSessionMap->Find(m_pPCIndexMap->FindByGID(GID));
}

// OFFSET: 0x00599707
// FUNCTION: fn_08748
CNPC* CCharacterMgr::FindNPCByAID(unsigned long AID)
{
	std::map<int, CNPC*>::iterator iter;
	iter = m_npcMap.find(AID);
	if (iter != m_npcMap.end())
		return iter->second;

	return NULL;
}

// OFFSET: 0x005996D7
// FUNCTION: fn_08747
CPC* CCharacterMgr::FindCharacterByIndex(const unsigned long in_AID, const int in_Index) const
{
	return m_pPCSessionMap->Find(m_pPCIndexMap->FindByAID(in_AID));
}

// OFFSET: 0x0059957F
// FUNCTION: fn_08743
CCharacter* CCharacterMgr::FastFindCharacter(unsigned long aID)
{
	CCharacter* ch;
	if (aID < 100000)
	{
		ch = InstanceCCharacterMgr()->FindCharacter(aID, NPC_TYPE);
		if (ch == NULL)
			ch = InstanceCCharacterMgr()->FindCharacter(aID, SKILL_TYPE);
	}
	else
	{
		ch = InstanceCCharacterMgr()->FindCharacter(aID, PC_TYPE);
	}

	return ch;
}

// OFFSET: 0x00599EB6
// FUNCTION: fn_08766
CPC* CCharacterMgr::GetOnePlayerInMap(const int in_MapID)
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		if (in_MapID == pc->GetMapID())
			return pc;
	}

	return NULL;
}

// OFFSET: 0x0059AED3
// FUNCTION: fn_08789
int CCharacterMgr::KickPlayerInMap(const int in_MapID)
{
	int PlayerCnt = 0;
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		if (in_MapID != pc->GetMapID())
			continue;

		++PlayerCnt;
		if (!pc->IsErrorClient())
			pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0x84a, 4, timeGetTime());
	}

	return PlayerCnt;
}

// ASB6's three take the map itself. 0x5459f7: marks the map's skills (ProcessAllCharacter removes them) and
// returns how many there still are
// OFFSET: 0x00599166
// FUNCTION: fn_08735
int CCharacterMgr::FinalDungeon_Skill(CMapRes* const in_cpMapRes)
{
	if (in_cpMapRes == NULL)
		return 0;

	int count = 0;
	for (std::map<unsigned long, CSkill*>::iterator iter = m_skill.begin(); iter != m_skill.end(); ++iter)
	{
		CSkill* cpSkill = iter->second;
		if (cpSkill == NULL || in_cpMapRes != cpSkill->m_mapRes)
			continue;
		++count;
		if (cpSkill->m_groupFlag == CSkill::GROUP_OWNER)  // 0x5991c5; never true, an owner has 9
			continue;
		if (cpSkill->GetErrorCount() < MAX_ERROR_TOLERANCE)
			cpSkill->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0x879, 4, timeGetTime());
	}

	return count;
}

// 0x545a6c: removes at most ten of the map's items and returns how many it removed
// OFFSET: 0x0059922F
// FUNCTION: fn_08738
int CCharacterMgr::FinalDungeon_Item(CMapRes* const in_cpMapRes)
{
	if (in_cpMapRes == NULL)
		return 0;

	std::vector<CItem*> DestroyObjectList;
	for (std::map<unsigned long, CItem*>::const_iterator iter = m_item.begin(); iter != m_item.end(); ++iter)
	{
		CItem* cpItem = iter->second;
		if (cpItem == NULL || in_cpMapRes != cpItem->m_mapRes)
			continue;

		DestroyObjectList.push_back(cpItem);
		if (DestroyObjectList.size() >= 10)
			break;
	}

	for (std::vector<CItem*>::iterator iter = DestroyObjectList.begin(); iter != DestroyObjectList.end(); ++iter)
		RemoveCharacter(*iter);

	return DestroyObjectList.size();
}

// 0x545b36: the same for the map's NPCs
// OFFSET: 0x005992FD
// FUNCTION: fn_08739
int CCharacterMgr::FinalDungeon_Npc(CMapRes* const in_cpMapRes)
{
	if (in_cpMapRes == NULL)
		return 0;

	std::vector<CNPC*> DestroyObjectList;
	for (std::map<int, CNPC*>::iterator iter = m_npcMap.begin(); iter != m_npcMap.end(); ++iter)
	{
		CNPC* cpNpc = iter->second;
		if (cpNpc == NULL || in_cpMapRes != cpNpc->m_mapRes)
			continue;

		DestroyObjectList.push_back(cpNpc);
		if (DestroyObjectList.size() >= 10)
			break;
	}

	for (std::vector<CNPC*>::iterator iter = DestroyObjectList.begin(); iter != DestroyObjectList.end(); ++iter)
	{
		g_npcSvr.FinalDungeonNpc((*iter)->GetAccountID());
		RemoveCharacter(*iter);
	}

	return DestroyObjectList.size();
}
void CCharacterMgr::FinalDungeon_Skill(const std::string in_mapName)
{
	if (in_mapName.size() == 0)
		return;

	std::vector<CSkill*> DestroySkillObjectList;
	std::map<unsigned long, CSkill*>::iterator iterSkill;
	for (iterSkill = m_skill.begin(); iterSkill != m_skill.end(); ++iterSkill)
	{
		CSkill* cpSkill = iterSkill->second;
		if (cpSkill == NULL || cpSkill->m_mapRes == NULL)
			continue;

		if (in_mapName == std::string(cpSkill->m_mapRes->m_mapName))
			DestroySkillObjectList.push_back(cpSkill);
	}

	for (std::vector<CSkill*>::iterator iter = DestroySkillObjectList.begin(); iter != DestroySkillObjectList.end();
		 ++iter)
		RemoveCharacter(*iter);
}

void CCharacterMgr::FinalDungeon_Item(const std::string in_mapName)
{
	if (in_mapName.size() == 0)
		return;

	std::vector<CItem*> DestroyObjectList;
	std::map<unsigned long, CItem*>::iterator iterItem;
	for (iterItem = m_item.begin(); iterItem != m_item.end(); ++iterItem)
	{
		CItem* cpItem = iterItem->second;
		if (cpItem == NULL || cpItem->m_mapRes == NULL)
			continue;

		if (in_mapName == std::string(cpItem->m_mapRes->m_mapName))
			DestroyObjectList.push_back(cpItem);
	}

	for (std::vector<CItem*>::iterator iter = DestroyObjectList.begin(); iter != DestroyObjectList.end(); ++iter)
		RemoveCharacter(*iter);
}

// OFFSET: 0x005993DD
// FUNCTION: fn_08740
int CCharacterMgr::FinalDungeon_NpcEvent(CMapRes* const in_cpMapRes)  // 0x545b25
{
	return g_npcSvr.FinalNpcEvent(in_cpMapRes);
}

void CCharacterMgr::FinalDungeon_Npc(const std::string in_mapName)
{
	if (in_mapName.size() == 0)
		return;

	std::vector<CNPC*> DestroyObjectList;
	std::map<int, CNPC*>::iterator iterNpc;
	for (iterNpc = m_npcMap.begin(); iterNpc != m_npcMap.end(); ++iterNpc)
	{
		CNPC* cpNpc = iterNpc->second;
		if (cpNpc == NULL || cpNpc->m_mapRes == NULL)
			continue;

		if (in_mapName == std::string(cpNpc->m_mapRes->m_mapName))
			DestroyObjectList.push_back(cpNpc);
	}

	for (std::vector<CNPC*>::iterator iter = DestroyObjectList.begin(); iter != DestroyObjectList.end(); ++iter)
	{
		g_npcSvr.FinalDungeonNpc((*iter)->GetAccountID());
		RemoveCharacter(*iter);
	}
}

// OFFSET: 0x0059BA45
// FUNCTION: fn_08798
void CCharacterMgr::ProcessAllCharacter()
{
	if (g_IsDisconnectAll == true || !C2InterServerClient::GetObj()->isAuth())
	{
		int NumPlayerValidCount = 0;
		int NumPlayerDisconnectCount = 0;
		for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
		{
			if (pc->AsyncMonopolyProcess())
				continue;

			if (pc->IsErrorClient())
			{
				OnDisconnect(pc);
				if (pc == NULL)
					++NumPlayerDisconnectCount;  // ASB7: never: 0x59bcd9 looks at the object it still has
			}
			else
			{
				if (pc->m_isValid)
					++NumPlayerValidCount;

				if (g_IsDisconnectAll == true)
					pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0xa36, 4, timeGetTime());
			}
		}

		m_curValidPlayChar = NumPlayerValidCount;
		m_curDisconnectCountPlayChar = NumPlayerDisconnectCount;
		return;
	}

	int NumPlayerValidCount = 0;
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		if (!CDumpAnalysisHelper::GetObj()->IsPCVirtualTable(pc))
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0xa4b,
				"[blreo] hm.... cpc class virtual function table pointer");
		if (pc->AsyncMonopolyProcess())
			continue;

		if (pc->IsErrorClient())
		{
			OnDisconnect(pc);
			continue;
		}

		if (pc->GetErrorCount() < 4 && pc->OnProcess() != -1)
			pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0xa63, 4, timeGetTime());

		if (pc->m_isValid == TRUE)
			++NumPlayerValidCount;
	}

	m_curValidPlayChar = NumPlayerValidCount;  // the number of the disconnected stays, 0x59bb32

	std::map<unsigned long, CSkill*>::const_iterator iterSkill = m_skill.begin();
	while (iterSkill != m_skill.end())
	{
		// a skill whose OnProcess fails is marked and leaves at the next round, as an NPC does
		CSkill* skill = iterSkill->second;
		if (skill == NULL)
			continue;  // as in the original: the loop stays at an empty entry (there is never one)
		if ((unsigned int)skill->GetErrorCount() >= MAX_ERROR_TOLERANCE)
		{
			skill->OnDisappear();
			Free(skill);
			iterSkill = m_skill.erase(iterSkill);
		}
		else
		{
			if (skill->OnProcess() != -1)
				skill->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0xaec, 4, timeGetTime());
			++iterSkill;
		}
	}

	std::map<unsigned long, CItem*>::const_iterator itemIter = m_item.begin();
	while (itemIter != m_item.end())
	{
		CItem* item = itemIter->second;
		if (item->OnProcess() != -1)
		{
			item->OnDisappear();
			Free(item);
			itemIter = m_item.erase(itemIter);
		}
		else
			++itemIter;
	}

	std::map<int, CNPC*>::const_iterator npcIter = m_npcMap.begin();
	while (npcIter != m_npcMap.end())
	{
		CNPC* npc = npcIter->second;
		if (npc->GetErrorCount() < MAX_ERROR_TOLERANCE)
		{
			npc->OnProcess();
			++npcIter;
		}
		else
		{
			Free(npc);
			npcIter = m_npcMap.erase(npcIter);
		}
	}
	std::map<unsigned long, CStoreAssistant*>::const_iterator assistantIter = m_storeAssistant.begin();
	while (assistantIter != m_storeAssistant.end())
	{
		CStoreAssistant* const assistant = assistantIter->second;
		if (assistant->OnProcess() != -1)
		{
			Free(assistant);
			assistantIter = m_storeAssistant.erase(assistantIter);
		}
		else
			++assistantIter;
	}
}

// OFFSET: 0x00599ABB
// FUNCTION: fn_08757
int CCharacterMgr::GetCurValidPlayChar()
{
	return m_curValidPlayChar;
}

int CCharacterMgr::GetCurDisconnectCountPlayChar()
{
	return m_curDisconnectCountPlayChar;
}

// OFFSET: 0x00599AB0
// FUNCTION: fn_08756
int CCharacterMgr::GetCurPlayChar()
{
	if (m_curPlayChar < 0)
		return 0;

	return m_curPlayChar;
}

// OFFSET: 0x00598A23
// FUNCTION: fn_08726
void CCharacterMgr::BroadCast(CBroadCastFunc& in_func)
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		if (pc->m_isValid && pc->IsSendable())
			in_func(pc);
	}
}

// OFFSET: 0x00598AD0
// FUNCTION: fn_08728
void CCharacterMgr::BroadCast(int len, char* buf)
{
	SendToAllPC(len, buf);
}

// OFFSET: 0x005989D8
// FUNCTION: fn_08725
void CCharacterMgr::SendToAllPC(int len, char* buf)
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		pc->Send(len, buf);
	}
}

// OFFSET: 0x00598A85
// FUNCTION: fn_08727
void CCharacterMgr::BroadCastExceptME(int len, char* buf, const char* ID)
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		pc->Send(len, buf);  // nobody is left out, 0x598a9c
	}
}

// OFFSET: 0x00598BD2
// FUNCTION: fn_08731
CItem* CCharacterMgr::CreateItem(CITP* itp, ITEM_INFO* itemInfo)
{
	if (itemInfo == NULL || itemInfo->mapRes == NULL || itemInfo->mapRes->m_asb6Unknown30 != 0
			|| !itemInfo->mapRes->IsValidPosition(itemInfo->xPos, itemInfo->yPos))
		return NULL;

	CItem* item = AllocItem();
	if (item == NULL || itp == NULL)
		return NULL;

	item->Init(itp, itemInfo);
	if (!AddCharacter(item))
	{
		Free(item);
		return NULL;
	}
	return item;
}

namespace
{
// OFFSET: 0x0059AC5D
// FUNCTION: fn_08788
int IsPossibleCreateSkill(const unsigned long in_AID, const unsigned int in_SKGroupUniqueID,
	const unsigned short in_SKID, const int in_SKLevel, const short in_x, const short in_y, CMapRes* const in_cpMapRes,
	unsigned long& io_ExpiredTime)
{
	const int closingState = in_cpMapRes->m_asb6Unknown30;
	if (closingState != 0)
		return FALSE;
	std::vector<CSkill*> list;
	InstanceCCharacterMgr()->GetSkillList(in_x, in_y, list, NULL, in_cpMapRes);

	for (std::vector<CSkill*>::iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		CSkill* skill = *iter;
		if (skill->m_mapRes != in_cpMapRes)
			break;

		unsigned short SKID = skill->GetSKID();
		if (SKID == SKID_SC_MAELSTROM && SK_SC_MAELSTROM::Suction(skill, in_AID, in_SKGroupUniqueID, in_SKID,
				in_SKLevel))
			return FALSE;

		switch (in_SKID)
		{
		case SKID_SA_VOLCANO:
		case SKID_SA_DELUGE:
		case SKID_SA_VIOLENTGALE:
		{
			CCharacter* master = skill->GetMasterCharacter();
			if (master == NULL)
				return TRUE;

			if (master->GetAccountID() != in_AID)
				return FALSE;

			if (SKID >= SKID_SA_VOLCANO && SKID <= SKID_SA_LANDPROTECTOR)
				return TRUE;

			return FALSE;
		}
		case SKID_MG_FIREWALL:
			if (SKID == SKID_SA_VIOLENTGALE)
			{
				const unsigned long remain = io_ExpiredTime - timeGetTime();
				io_ExpiredTime = timeGetTime() + remain * 3 / 2;
			}
			break;
		case SKID_WZ_ICEWALL:
			if (SKID == SKID_SA_VOLCANO)
				return FALSE;
			break;
		case SKID_PF_FOGWALL:
			if (SKID == SKID_SA_VIOLENTGALE || SKID == SKID_SA_VOLCANO)
				return FALSE;

			if (SKID == SKID_SA_DELUGE)
			{
				const unsigned long remain = io_ExpiredTime - timeGetTime();
				io_ExpiredTime = timeGetTime() + remain * 2;
			}
			break;
		case SKID_HW_GRAVITATION:
			if (!CSkill::IsIgnoreLANDPROTECTOR(SKID_HW_GRAVITATION))
				return FALSE;
			return TRUE;
		case SKID_SA_LANDPROTECTOR:
			if (CSkill::IsIgnoreLANDPROTECTOR(SKID))
				return TRUE;

			InstanceCCharacterMgr()->SendMsg(NULL, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			if (SKID != SKID_SA_LANDPROTECTOR)
				continue;

			{
				CCharacter* master = skill->GetMasterCharacter();
				if (master != NULL && master->GetAccountID() == in_AID)
					return TRUE;
			}
			return FALSE;
		case SKID_DE_WINDATTACK:
			if (SKID != 0)
				return FALSE;
			break;
		case SKID_GN_HELLS_PLANT:
			if (SKID_GN_HELLS_PLANT == SKID)
				return FALSE;
			break;
		case SKID_SJ_BOOKOFCREATINGSTAR:
			if (SKID_SJ_BOOKOFCREATINGSTAR == SKID)
				return FALSE;
			break;
		case SKID_NPC_HELLBURNING:
			if (SKID_NPC_HELLBURNING == SKID)
				return FALSE;
			break;
		default:
			if (CSkill::IsIgnoreLANDPROTECTOR(in_SKID))
				return TRUE;
			break;
		}

		if (SKID == SKID_SA_LANDPROTECTOR)
			return FALSE;
	}

	return TRUE;
}
}  // namespace

// ASB6 0x5462b4 (name ours): ends every skill of a group within 15 cells; a skill's AddErrorCnt ends it
// OFFSET: 0x005993EB
// FUNCTION: fn_08741
void CCharacterMgr::DestroySkillGroup(CMapRes* in_mapRes, int in_xPos, int in_yPos, int in_SKID,
                                      unsigned int in_SKGroupUniqueID)
{
	if (in_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	in_mapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, 15, &result);
	for (unsigned int k = 0; k < 4; ++k)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != SKILL_TYPE)
				continue;
			CSkill* skill = (CSkill*)character;
			if (skill->GetSKID() != in_SKID)
				continue;
			if (skill->m_GroupUniqueID != in_SKGroupUniqueID)
				continue;
			skill->SetExpireTime(0);  // 0x5993eb: ends at its next turn, no error is counted
		}
	}
}

// OFFSET: 0x00598DE1
// FUNCTION: fn_08733
CSkill* CCharacterMgr::CreateSkill3(const int in_Job, CMapRes* const in_cpMapRes, const int in_installXpos,
	const int in_installYpos, const unsigned int in_SKGroupUniqueID, const char in_RadiusRange,
	const unsigned long in_CreatorAID, unsigned long in_ExpiredTime, const short in_Level, const unsigned short in_SKID,
	const int in_par1, const int in_par2, const int in_cellflag, const std::string in_Name)
{
	return CreateSkill2(in_SKGroupUniqueID, in_installXpos, in_installYpos, in_cpMapRes, in_Job, in_CreatorAID,
		in_ExpiredTime, in_Level, in_SKID, in_par1, in_par2, in_cellflag, in_RadiusRange, in_Name);
}

bool IsCreatedRedCellBySkill(CMapRes* in_cpMapRes, int in_X, int in_Y);  // AmpLogonPermit.cpp
// OFFSET: 0x00598C3C
// FUNCTION: fn_08732
CSkill* CCharacterMgr::CreateSkill2(const unsigned int in_SKGroupUniqueID, const int in_installXpos,
	const int in_installYpos, CMapRes* const in_cpMapRes, const int in_Job, const unsigned long in_CreatorAID,
	unsigned long in_ExpiredTime, const short in_Level, const unsigned short in_SKID, const int in_par1,
	const int in_par2, const int in_cellflag, const char in_RadiusRange, const std::string in_Name)
{
	if (in_cpMapRes == NULL)
		return NULL;

	if (!in_cpMapRes->IsValidPosition(in_installXpos, in_installYpos))
		return NULL;

	if (in_cellflag == 0)
	{
		if (!in_cpMapRes->IsMovableCell(in_installXpos, in_installYpos))
		{
			if (in_SKID == SKID_WZ_ICEWALL || !IsCreatedRedCellBySkill(in_cpMapRes, in_installXpos, in_installYpos))
				return NULL;
		}

		int creatorXpos = in_installXpos;
		int creatorYpos = in_installYpos;
		CCharacter* creator = FastFindCharacter(in_CreatorAID);
	if (creator != NULL)
	{
		creator->GetParameterValue(VAR_CURXPOS, creatorXpos);
		creator->GetParameterValue(VAR_CURYPOS, creatorYpos);
	}

		if (!in_cpMapRes->IsDirectPath(creatorXpos, creatorYpos, in_installXpos, in_installYpos, 0))
			return NULL;
	}

	if (!IsPossibleCreateSkill(in_CreatorAID, in_SKGroupUniqueID, in_SKID, in_Level, in_installXpos, in_installYpos,
			in_cpMapRes, in_ExpiredTime))
		return NULL;

	CSkill* skill = AllocSkill(in_Name);
	if (skill != NULL)
	{
		skill->Init2(in_SKGroupUniqueID, in_installXpos, in_installYpos, in_cpMapRes, in_Job, in_CreatorAID,
			in_ExpiredTime, in_Level, in_SKID, in_par1, in_par2, in_RadiusRange, 0, 0);
		if (!AddCharacter(skill))
		{
			Free(skill);
			return NULL;
		}
		return skill;
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0xe76,
		"CreatorAID : %d, SKID : %d, Called Function : %s, AllocSkill fail", in_CreatorAID, in_SKID,
		"CCharacterMgr::CreateSkill2");
	return NULL;
}

// OFFSET: 0x00598E5B
// FUNCTION: fn_08734
CSkill* CCharacterMgr::CreateSkillGroup(const int in_xPos, const int in_yPos, CMapRes* const in_cpMapRes,
	const int in_Job, CCharacter* const in_cpCreator, unsigned long in_ExpiredTime, const short in_Level,
	const unsigned short in_SKID, const int in_Par1, const int in_Par2, const int in_IgnorePath,
	const std::vector<SKILL_CELL_OFFSET> in_Cells, const char in_RadiusRange, const int in_Option)
{
	if (in_cpMapRes == NULL || in_cpMapRes->m_asb6Unknown30 != 0)
		return NULL;

	CSkill* owner = AllocSkill();
	if (owner == NULL)
		return NULL;

	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	owner->Init2(group, in_xPos, in_yPos, in_cpMapRes, in_Job, in_cpCreator->GetAccountID(), 9999, in_Level, in_SKID,
		in_Par1, in_Par2, in_RadiusRange, 0, CSkill::GROUP_OWNER | CSkill::GROUP_UNSEEN);
	if (!AddCharacter(owner))
	{
		Free(owner);
		return NULL;
	}

	int creatorXpos = 0;
	int creatorYpos = 0;
	in_cpCreator->GetParameterValue(VAR_CURXPOS, creatorXpos);
	in_cpCreator->GetParameterValue(VAR_CURYPOS, creatorYpos);

	std::set<unsigned long> cells;
	for (std::vector<SKILL_CELL_OFFSET>::const_iterator iter = in_Cells.begin(); iter != in_Cells.end(); ++iter)
	{
		const int x = in_xPos + iter->x;
		const int y = in_yPos + iter->y;
		if (!in_cpMapRes->IsValidPosition(x, y))
			continue;
		if (in_IgnorePath == 0)
		{
			if (!in_cpMapRes->IsMovableCell(x, y))
				continue;
			if (!in_cpMapRes->IsDirectPath(creatorXpos, creatorYpos, x, y, 0))
				continue;
		}
		if (!IsPossibleCreateSkill(in_cpCreator->GetAccountID(), group, in_SKID, in_Level, x, y, in_cpMapRes,
				in_ExpiredTime))
			continue;

		CSkill* cell = AllocSkill();
		if (cell == NULL)
			continue;
		cell->Init2(group, x, y, in_cpMapRes, in_Job, in_cpCreator->GetAccountID(), in_ExpiredTime, in_Level, in_SKID,
			in_Par1, in_Par2, 0, owner->GetAccountID(), 6);
		if (!AddCharacter(cell))
		{
			Free(cell);
			continue;
		}
		cells.insert(cell->GetAccountID());

		if (in_Option & ADD_PC_PLAYING_SKILL)
		{
			if (in_cpCreator->GetType() == PC_TYPE)
				((CPC*)in_cpCreator)->m_pcSkill.AddPlayingSkill(cell->GetAccountID(), iter->x, iter->y);
		}
		else if (in_Option & ADD_NPC_PLAYING_SKILL)
		{
			if (in_cpCreator->GetType() == NPC_TYPE)
				((CNPC*)in_cpCreator)->m_npcSkill.AddPlayingSkill(cell->GetAccountID(), cell->GetSKID(), iter->x,
					iter->y);
		}
	}

	if (cells.empty())
	{
		RemoveCharacter(owner);
		return NULL;
	}

	owner->SetGroupCells(cells);
	return owner;
}


// FOLDED: fn_08734
CSkill* CCharacterMgr::CreateSkillGroup(const int in_xPos, const int in_yPos, CMapRes* const in_cpMapRes,
	const int in_Job, CCharacter* const in_cpCreator, unsigned long in_ExpiredTime, const short in_Level,
	const unsigned short in_SKID, const int in_Par1, const int in_Par2, const int in_IgnorePath,
	const std::vector<std::pair<short, short> > in_Cells, const char in_RadiusRange, const int in_Option)
{
	if (in_cpMapRes == NULL || in_cpMapRes->m_asb6Unknown30 != 0)
		return NULL;

	CSkill* owner = AllocSkill();
	if (owner == NULL)
		return NULL;

	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	owner->Init2(group, in_xPos, in_yPos, in_cpMapRes, in_Job, in_cpCreator->GetAccountID(), 9999, in_Level, in_SKID,
		in_Par1, in_Par2, in_RadiusRange, 0, CSkill::GROUP_OWNER | CSkill::GROUP_UNSEEN);
	if (!AddCharacter(owner))
	{
		Free(owner);
		return NULL;
	}

	int creatorXpos = 0;
	int creatorYpos = 0;
	in_cpCreator->GetParameterValue(VAR_CURXPOS, creatorXpos);
	in_cpCreator->GetParameterValue(VAR_CURYPOS, creatorYpos);

	std::set<unsigned long> cells;
	for (std::vector<std::pair<short, short> >::const_iterator iter = in_Cells.begin(); iter != in_Cells.end(); ++iter)
	{
		const int x = in_xPos + iter->first;
		const int y = in_yPos + iter->second;
		if (!in_cpMapRes->IsValidPosition(x, y))
			continue;
		if (in_IgnorePath == 0)
		{
			if (!in_cpMapRes->IsMovableCell(x, y))
				continue;
			if (!in_cpMapRes->IsDirectPath(creatorXpos, creatorYpos, x, y, 0))
				continue;
		}
		if (!IsPossibleCreateSkill(in_cpCreator->GetAccountID(), group, in_SKID, in_Level, x, y, in_cpMapRes,
				in_ExpiredTime))
			continue;

		CSkill* cell = AllocSkill();
		if (cell == NULL)
			continue;
		cell->Init2(group, x, y, in_cpMapRes, in_Job, in_cpCreator->GetAccountID(), in_ExpiredTime, in_Level, in_SKID,
			in_Par1, in_Par2, 0, owner->GetAccountID(), 6);
		if (!AddCharacter(cell))
		{
			Free(cell);
			continue;
		}
		cells.insert(cell->GetAccountID());

		if (in_Option & ADD_PC_PLAYING_SKILL)
		{
			if (in_cpCreator->GetType() == PC_TYPE)
				((CPC*)in_cpCreator)->m_pcSkill.AddPlayingSkill(cell->GetAccountID(), iter->first, iter->second);
		}
		else if (in_Option & ADD_NPC_PLAYING_SKILL)
		{
			if (in_cpCreator->GetType() == NPC_TYPE)
				((CNPC*)in_cpCreator)->m_npcSkill.AddPlayingSkill(cell->GetAccountID(), cell->GetSKID(), iter->first,
					iter->second);
		}
	}

	if (cells.empty())
	{
		RemoveCharacter(owner);
		return NULL;
	}

	owner->SetGroupCells(cells);
	return owner;
}

// 0x599b78, name ours: the cells of a fire wall as offsets from its middle, and how far they reach from it
// OFFSET: 0x00599B78
// FUNCTION: fn_08760
std::pair<int, std::vector<SKILL_CELL_OFFSET> > GetFireWallCells(short in_xPos, short in_yPos, int in_toX, int in_toY)
{
	const float slope = (float)((double)(float)(in_toY - (short)in_yPos) / ((double)(float)(in_toX - (short)in_xPos) + 0.0001));

	std::pair<int, std::vector<SKILL_CELL_OFFSET> > result;
	SKILL_CELL_OFFSET pos = { 0, 0 };
	result.second.push_back(pos);
	if (std::abs(slope) <= 0.3333333333333333)
	{
		pos.y = -1;
		result.second.push_back(pos);
		pos.y = 1;
		result.second.push_back(pos);
		result.first = 1;
	}
	else if (std::abs(slope) >= 3)
	{
		pos.x = -1;
		result.second.push_back(pos);
		pos.x = 1;
		result.second.push_back(pos);
		result.first = 1;
	}
	else
	{
		if (slope < 0)
		{
			pos.x = -1;
			pos.y = -1;
			result.second.push_back(pos);
			pos.x = 1;
			pos.y = 1;
			result.second.push_back(pos);
			pos.x = 0;
			pos.y = -1;
			result.second.push_back(pos);
			pos.x = 1;
			pos.y = 0;
			result.second.push_back(pos);
		}
		else
		{
			pos.x = 1;
			pos.y = -1;
			result.second.push_back(pos);
			pos.x = -1;
			pos.y = 1;
			result.second.push_back(pos);
			pos.x = 0;
			pos.y = -1;
			result.second.push_back(pos);
			pos.x = -1;
			pos.y = 0;
			result.second.push_back(pos);
		}
		result.first = 2;
	}
	return result;
}

// OFFSET: 0x00599D74
// FUNCTION: fn_08764
CItem* CCharacterMgr::GetNeighborhoodItem(short xPos, short yPos, short Range, CMapRes* mapRes)
{
	if (mapRes == NULL)
		return NULL;

	NEIGHBORHOOD_SECTION result = { NULL, NULL, NULL, NULL };
	mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, Range, &result);

	for (unsigned int k = 0; k < 4; ++k)
	{
		if (result.section[k] == NULL)
			continue;

		std::vector<CCharacter*>& section = *result.section[k];

		for (std::vector<CCharacter*>::iterator iter = section.begin(); iter != section.end(); ++iter)
		{
			CCharacter* character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != ITEM_TYPE)
				continue;

			CItem* item = (CItem*)character;
			int otherXPos = 0;
			int otherYPos = 0;
			item->GetParameterValue(VAR_CURXPOS, otherXPos);
			item->GetParameterValue(VAR_CURYPOS, otherYPos);
			if (abs(otherXPos - xPos) < Range && abs(otherYPos - yPos) < Range &&
				mapRes->IsDirectPath(xPos, yPos, otherXPos, otherYPos, 0))
				return item;
		}
	}

	return NULL;
}

// OFFSET: 0x0059C120
// FUNCTION: fn_08809
int CCharacterMgr::SendMsg(CCharacter* sender, unsigned long receiverID, unsigned long msgID, int par1, int par2,
	int par3 , MSGpar::CVar par4)
{
	CCharacter* receiver = FindCharacter(receiverID, 4);
	if (receiver != NULL)
		return receiver->OnMsg(sender, receiver, msgID, par1, par2, par3 , par4);

	return 1;
}

// OFFSET: 0x0059C0F5
// FUNCTION: fn_08808
int CCharacterMgr::SendMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2,
	int par3 , MSGpar::CVar par4)
{
	if (receiver != NULL)
		return receiver->OnMsg(sender, receiver, msgID, par1, par2, par3 , par4);

	return 1;
}

// OFFSET: 0x0059C18F
// FUNCTION: fn_08813
void CCharacterMgr::SendToNPCServer(int len, const char* buf)
{
	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_PACKET);
	msg.par1 = len;
	msg.par2 = (int)buf;
	msg.par3 = 0;
	g_npcSvr.SendMsg(0, 0, &msg);
}

// OFFSET: 0x0059C171
// FUNCTION: fn_08811
void CCharacterMgr::SendToHServer(int len, const char* buf)
{
	C2CharacterServerClient::GetObj()->Send(len, buf);
}

// OFFSET: 0x0059C180
// FUNCTION: fn_08812
void CCharacterMgr::SendToIServer(int len, const char* buf)
{
	C2InterServerClient::GetObj()->Send(len, buf);
}

// OFFSET: 0x005986C4
// FUNCTION: fn_08718
void CCharacterMgr::AddPCToIndexInfo(CPC* in_pPC)
{
	m_pPCIndexMap->Add(in_pPC);
}

// OFFSET: 0x0059C027
// FUNCTION: fn_08804
CCharacter* CCharacterMgr::SearchPCFromIndexInfo(unsigned long AID)
{
	return m_pPCSessionMap->Find(m_pPCIndexMap->FindByAID(AID));
}

// OFFSET: 0x0059A4B5
// FUNCTION: fn_08776
void CCharacterMgr::GetVar(unsigned long AID, CMsg* reqMsg, CMsg* ansMsg)
{
	CCharacter* ch = FindCharacter(AID, 4);
	if (ch == NULL)
		return;

	ansMsg->par1 = 0;
	switch (reqMsg->GetMsgID())
	{
	case 0:
		ansMsg->par1 = ch->GetParameterValue64((unsigned short)reqMsg->par1);  // 0x59a62c
		break;
	case 1:
		if (ch->GetType() != PC_TYPE)
			return;
		ansMsg->par1 = ((CPC*)ch)->GetItemCount((ITEMID)reqMsg->par1);
		break;
	case 2:
	{
		if (ch->GetType() != PC_TYPE)
			return;

		unsigned long loc = 0;
		switch (reqMsg->par1)
		{
		case 1: loc = LOCATION_HEAD; break;
		case 2: loc = LOCATION_BODY; break;
		case 3: loc = LOCATION_LARM; break;
		case 4: loc = LOCATION_RARM; break;
		case 5: loc = LOCATION_ROBE; break;
		case 6: loc = LOCATION_SHOES; break;
		case 7: loc = LOCATION_ACCESSORY1; break;
		case 8: loc = LOCATION_ACCESSORY2; break;
		case 10: loc = LOCATION_HEAD2; break;  // 0x59a649: nothing for 9
		case 11: loc = LOCATION_HEAD3; break;
		// the costume and shadow places
		case 20: loc = LOCATION_COSTUME_HEAD2; break;
		case 21: loc = LOCATION_COSTUME_HEAD3; break;
		case 22: loc = LOCATION_COSTUME_HEAD; break;
		case 23: loc = LOCATION_COSTUME_ROBE; break;
		case 30: loc = LOCATION_ARMOR_SHADOW; break;
		case 31: loc = LOCATION_WEAPON_SHADOW; break;
		case 32: loc = LOCATION_SHIELD_SHADOW; break;
		case 33: loc = LOCATION_SHOES_SHADOW; break;
		case 34: loc = LOCATION_R_ACCESSORY_SHADOW; break;
		case 35: loc = LOCATION_L_ACCESSORY_SHADOW; break;
		}

		IVItEquipItem* item = ((CPC*)ch)->GetEquipItem(loc);
		if (item == NULL)
			return;

		ansMsg->par1 = item->GetRefiningLevel();
		break;
	}
	}
}

// OFFSET: 0x0059A675
// FUNCTION: fn_08777
void CCharacterMgr::GetVarFromPC(unsigned long AID, CMsg* reqMsg, CMsg* ansMsg)
{
	CPC* pc = (CPC*)FindCharacter(AID, PC_TYPE);
	if (pc == NULL)
		return;

	switch (reqMsg->GetMsgID())
	{
	case 135:
		ansMsg->par1 = pc->m_pcSkill.GetSkillLevel((unsigned short)reqMsg->par1, TRUE);
		break;
	case 136:
		ansMsg->par1 = pc->GetCategoryFirstJob();
		break;
	case 382:
		ansMsg->par1 = pc->m_pcBattle.m_Mercenary.GetTotalSummonNum(reqMsg->par1);
		break;
	case 383:
		ansMsg->par1 = pc->m_pcBattle.m_Mercenary.GetFaith(reqMsg->par1);
		break;
	}
}

// OFFSET: 0x0059C0BE
// FUNCTION: fn_08807
void CCharacterMgr::SendCommand(unsigned long AID, CITZMsg* reqMsg)
{
	CCharacter* ch = FindCharacter(AID, PC_TYPE);
	if (ch == NULL)
	{
		ch = FindCharacter(AID, NPC_TYPE);
		if (ch == NULL)
			return;
	}

	ch->OnMsgFromItemServer(AID, reqMsg);
}

// OFFSET: 0x0059C154
// FUNCTION: fn_08810
void CCharacterMgr::SendMsgFromNPCServer(unsigned long senderAID, unsigned long receiverAID, CMsg* msg,
	unsigned long par1, unsigned long par2)
{
	CNpcEvt* npc = (CNpcEvt*)FindCharacter(receiverAID, NPC_TYPE);
	if (npc != NULL)
		npc->OnMsgFromNPCServer(senderAID, receiverAID, msg, par1, par2);
}

// OFFSET: 0x00599F04
// FUNCTION: fn_08767
int CCharacterMgr::GetPCCountIntheMap(char* mapName)
{
	if (mapName == NULL)
		return -1;

	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(mapName);
	if (mapRes == NULL)
		return -1;

	int mid = mapRes->m_mapID;
	int count = 0;
	int map_id = 0;
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		pc->GetParameterValue(VAR_MAPID, map_id);
		if (map_id == mid)
			++count;
	}

	return count;
}

// OFFSET: 0x0059AF54
// FUNCTION: fn_08790
void CCharacterMgr::Multicast(CMapRes* mapRes, int xPos, int yPos, int len, char* buf, int range)
{
	if (mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, range, &result);

	for (unsigned int k = 0; k < 4; ++k)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() != PC_TYPE)
				continue;

			int x = 0;
			int y = 0;
			character->GetParameterValue(VAR_CURXPOS, x);
			character->GetParameterValue(VAR_CURYPOS, y);
			if (abs(x - xPos) < range && abs(y - yPos) < range)
				InstanceCCharacterMgr()->SendMsg(NULL, character->GetAccountID(), CM_SEND_PACKET, len, (int)buf, 0,
					MSGpar::CVar());
		}
	}
}

// OFFSET: 0x00599B55
// FUNCTION: fn_08759
IVItEquipItem* CCharacterMgr::GetEquipItem(unsigned long AID, unsigned long loc)
{
	CPC* pc = (CPC*)FindCharacter(AID, PC_TYPE);
	if (pc != NULL)
		return pc->GetEquipItem(loc);

	return NULL;
}

// OFFSET: 0x00599A92
// FUNCTION: fn_08755
char* CCharacterMgr::GetCharName(unsigned long AID)
{
	CPC* pc = (CPC*)FindCharacter(AID, PC_TYPE);
	if (pc != NULL)
		return pc->m_characterInfo.characterName;

	return NULL;
}

// OFFSET: 0x00599D3A
// FUNCTION: fn_08761
char* CCharacterMgr::GetGuildName(unsigned long AID)
{
	CPC* pc = (CPC*)FindCharacter(AID, PC_TYPE);
	if (pc != NULL)
		return pc->GetGuildName();

	return NULL;
}

// OFFSET: 0x00598610
// FUNCTION: fn_08717
CNPC* CCharacterMgr::AddNPC(void* p, const unsigned long parentAID, const unsigned long parentGID)
{
	PACKET_NZ_NEWNPC* packet = (PACKET_NZ_NEWNPC*)p;
	CNPC* npc = AllocNPC(packet->npcType);
	if (npc == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\charactermgr.cpp", 0x10af, "AllocNPC NULL: name=%s, aid=%d, type=%d, map=%s %d %d",
			packet->NPCName, packet->NAID, packet->npcType, packet->mapName, packet->xPos, packet->yPos);
		return NULL;
	}

	npc->Init();
	if (!npc->m_npcUpdater.SetAccountID(packet->NAID))
	{
		Free(npc);
		return NULL;
	}

	if (!AddCharacter(npc))
	{
		Free(npc);
		return NULL;
	}

	npc->m_myParentAID = parentAID;
	npc->m_myParentGID = parentGID;
	if (npc->InitByPacket(p))
		return npc;

	RemoveCharacter(npc);
	return NULL;
}

// OFFSET: 0x005986D3
// FUNCTION: fn_08719
void CCharacterMgr::AddWarpNpcList(CMapRes* mapRes, CNPC* npc)
{
	if (mapRes == NULL || npc == NULL)
		return;

	m_WarpNPCList2nd[mapRes->GetID()].push_back(npc->GetAccountID());
}

// OFFSET: 0x0059BF89
// FUNCTION: fn_08802
void CCharacterMgr::RemoveWarpNpcList(CMapRes* mapRes, CNPC* npc)
{
	if (mapRes == NULL || npc == NULL)
		return;

	std::map<unsigned int, std::vector<unsigned int> >::iterator wnlIter = m_WarpNPCList2nd.find(mapRes->m_mapID);
	if (wnlIter == m_WarpNPCList2nd.end())
		return;

	std::vector<unsigned int>& list = wnlIter->second;
	std::vector<unsigned int>::iterator iter = std::find(list.begin(), list.end(), npc->GetAccountID());
	if (iter != list.end())
		list.erase(iter);
}

// OFFSET: 0x0059A6EE
// FUNCTION: fn_08778
std::vector<CNPC*> CCharacterMgr::GetWarpNpcList(CMapRes* mapRes) const
{
	if (mapRes == NULL)
		return std::vector<CNPC*>();
	std::map<unsigned int, std::vector<unsigned int> >::const_iterator iter = m_WarpNPCList2nd.find(mapRes->m_mapID);
	if (iter != m_WarpNPCList2nd.end())
	{
		std::vector<CNPC*> npclist;
		for (std::vector<unsigned int>::const_iterator aid = iter->second.begin(); aid != iter->second.end(); ++aid)
		{
			std::map<int, CNPC*>::const_iterator npc = m_npcMap.find(*aid);
			if (m_npcMap.end() != npc && npc->second->GetErrorCount() < MAX_ERROR_TOLERANCE)
				npclist.push_back(npc->second);
		}
		return npclist;
	}
	return std::vector<CNPC*>();
}

// OFFSET: 0x0059A1E0
// FUNCTION: fn_08771
std::vector<CSkill*> CCharacterMgr::GetSkillList(const CMyRect& in_Rect, CMapRes* in_cpMapRes, const CSkill* in_cpExcept) const
{
	std::vector<CSkill*> list;
	if (in_cpMapRes == NULL)
		return list;
	const int yPos = in_Rect.centerYpos();
	const int xPos = in_Rect.centerXpos();
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, 15, &sections);
	for (unsigned int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* const character = *it;
			if (character == NULL || character->GetType() != SKILL_TYPE || character == in_cpExcept)
				continue;
			CSkill* const skill = static_cast<CSkill*>(character);
			if ((skill->m_groupFlag & 1) == 0 && skill->IsIntersection(in_Rect))
				list.push_back(skill);
		}
	}
	return list;
}

// OFFSET: 0x00599ABF
// FUNCTION: fn_08758
short CCharacterMgr::GetDistance(CCharacter* src, CCharacter* dest)
{
	int pos1[3];
	int pos2[3];
	src->GetParameterValue(VAR_CURXPOS, pos1[0]);
	src->GetParameterValue(VAR_CURYPOS, pos1[1]);
	dest->GetParameterValue(VAR_CURXPOS, pos2[0]);
	dest->GetParameterValue(VAR_CURYPOS, pos2[1]);

	const int yDist = pos1[1] - pos2[1];
	const int xDist = pos1[0] - pos2[0];
	float d = (float)(xDist * xDist + yDist * yDist);
	return (short)sqrt(d);
}

// OFFSET: 0x0059976C
// FUNCTION: fn_08750
void CCharacterMgr::Flush(int mapID, int guildID, int target)
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		int map_id = 0;
		pc->GetParameterValue(VAR_MAPID, map_id);
		if (map_id != mapID)
			continue;

		int guild_id = 0;
		pc->GetParameterValue(VAR_GDID, guild_id);
		if ((guildID == 0 || guildID != guild_id) && (target == 0 || guild_id == target))
		{
			pc->m_pcClientUpdater.SetSendable(TRUE);
			pc->m_pcClientUpdater.ReStart(0);
		}
	}
}

// OFFSET: 0x00599481
// FUNCTION: fn_08742
void CCharacterMgr::ExpelOtherGuild(const int in_map_id, const int in_guild)
{
	CGuild* pGuild = g_ZGuildMgr.SearchGuild(in_guild);
	if (pGuild != NULL)
	{
		for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
		{
			int map_id = 0;
			pc->GetParameterValue(VAR_MAPID, map_id);
			if (map_id != in_map_id)
				continue;

			int guild_id = 0;
			pc->GetParameterValue(VAR_GDID, guild_id);
			if (in_guild != guild_id && pGuild->FindAllyGuild(guild_id) != 1)
				pc->m_pcClientUpdater.ReStart(0);
		}
	}
	else
	{
		for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
		{
			int map_id = 0;
			pc->GetParameterValue(VAR_MAPID, map_id);
			if (map_id == in_map_id)
				pc->m_pcClientUpdater.ReStart(0);
		}
	}
}

// OFFSET: 0x0059AA65
// FUNCTION: fn_08782
void CCharacterMgr::InitLotto()
{
	for (CPC* pc = m_pPCSessionMap->First(); pc != NULL; pc = m_pPCSessionMap->Next(pc->GetLoginKey()))
	{
		pc->ClearLottoNumbers();
	}
}

// OFFSET: 0x0059BD83
// FUNCTION: fn_08800
void CCharacterMgr::RegisterBossInMap(CNPC* npc)
{
	if (npc == NULL || npc->m_mapRes == NULL)
		return;

	const long mapID = npc->m_mapRes->m_mapID;
	if (FindBossInMap(mapID) != NULL)
		return;

	m_bossInMap[(int)mapID] = npc->GetAccountID();
	SendMsg(NULL, npc, CM_SET_BOSS_IN_MAP, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005995B7
// FUNCTION: fn_08744
CNPC* CCharacterMgr::FindBossInMap(int mapResID)
{
	std::map<int, int>::iterator iter = m_bossInMap.find(mapResID);
	if (iter == m_bossInMap.end())
		return NULL;

	return FindNPCByAID(iter->second);
}

// OFFSET: 0x00599E73
// FUNCTION: fn_08765
unsigned char CCharacterMgr::GetNpcType(unsigned long AID)
{
	if (AID == 0)
		return 0;

	std::map<int, CNPC*>::iterator iter;
	iter = m_npcMap.find(AID);
	if (iter == m_npcMap.end() || iter->second == NULL)
		return 0;

	return iter->second->m_npcType;
}

// OFFSET: 0x0059AABC
// FUNCTION: fn_08784
bool CCharacterMgr::InstantMapAdd(const int in_MapID, const CMapInfo& in_MapInfo)
{
	return CMapInfoMgr::GetObj()->InstantMapAdd2(in_MapInfo);
}

// OFFSET: 0x0059AAD1
// FUNCTION: fn_08785
void CCharacterMgr::InstantMapRemove(const int in_MapID, const std::string in_mapName)
{
	CMapInfoMgr::GetObj()->InstantMapRemove(in_mapName);

	std::map<unsigned int, std::vector<unsigned int> >::iterator iter;
	iter = m_WarpNPCList2nd.find(in_MapID);
	if (iter != m_WarpNPCList2nd.end())
		m_WarpNPCList2nd.erase(iter);
}

int CCharacterMgr::GetSkillObjCnt() const
{
	if (this == NULL)
		return 0;

	return m_skillMemoryPool.GetAllocSize();
}

// OFFSET: 0x0059A2E1
// FUNCTION: fn_08772
int CCharacterMgr::GetSkillObjCapacity() const
{
	if (this == NULL)
		return 0;

	return m_skillMemoryPool.GetCapacity();
}

// OFFSET: 0x00599D65
// FUNCTION: fn_08763
int CCharacterMgr::GetItemObjCnt() const
{
	if (this == NULL)
		return 0;

	return m_itemMemoryPool.GetAllocSize();
}

// OFFSET: 0x00599D5A
// FUNCTION: fn_08762
int CCharacterMgr::GetItemObjCapacity() const
{
	if (this == NULL)
		return 0;

	return m_itemMemoryPool.GetCapacity();
}

