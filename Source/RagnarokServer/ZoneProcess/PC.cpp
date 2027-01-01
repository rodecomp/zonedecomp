// each function checked against the base build's cut; the functions not here yet are listed in
#include "AegisChanges.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"
#include "CDynamicNpcMgr.h"
#include "CImitationInventory.h"
#include "InstantMapLib.h"
#include "TestTrace.h"
#include "ThreadText.h"
#include <numeric>
#include "CharacterMgr.h"
#include "CListPacket.h"
#include "PartyBookingPacket.h"
#include "ITP.h"
#include "IVItItem.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "CInstantVar.h"
#include "AmpLogonPermit.h"
#include "NCriticalErrorLog.h"
#include "MapRes.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "Client/C2StreamObject.h"
#include "ZoneProcessStuff.h"
#include "CBigMonster.h"
#include "MaxHpSp.h"
#include "MakerRankMgr.h"
#include "ZGuildMgr.h"
#include "NpcPet.h"
#include "ExpParameter.h"
#include "PCProperty.h"
#include "PCClientUpdater.h"
#include "fatsovector.h"
#include "PCItem.h"
#include "EFFECTIVE_INFO.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "GVar.h"
#include "MapTypeProperty.h"
#include "SkillTypeInfoMgr.h"
#include "PCPacketHandler.h"
#include "PCPacketHandlerPackets.h"
#include "ObjectRecycleMgr.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "PC_SKILL_INFO.h"
#include "MAPMOVE_MSG.h"
#include "PosInfo.h"
#include "ITPMgr.h"
#include "Inventory.h"
#include "CFontShopMgr.h"
#include "PCHireItemCtrl.h"
#include "CPubScheduler.h"
#include "Skill.h"
#include "SectionMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "AsyncDBWork/ChangeJobADBWork.h"
#include "AsyncDBWork/Skill3rdDeleteADBWork.h"
#include "AsyncDBWork/CInsertCoupleADBWork.h"
#include "AsyncDBWork/CInsertFamilyADBWork.h"
#include "AsyncDBWork/CDeleteCoupleADBWork.h"
#include "AsyncDBWork/SaveBattleFieldADBWork.h"
#include "AsyncDBWork/SaveStoreADBWork.h"
#include "AsyncDBWork/LoadStoreADBWork.h"
#include "AsyncDBWork/GuildStorageADBWorks.h"
#include "C2InterServerClient.h"
#include "AsyncDBWork/LoadCartADBWork.h"
#include "AsyncDBWork/TranscendentJobADBWork.h"
#include "AsyncDBWork/NAsyncDBWork.h"
#include "Skills/SK_KG_KYOMU.h"
#include "Skills/SK_NC_MADOGEAR.h"
#include "Skills/SK_BA_DISSONANCE.h"
#include "Skills/SK_RA_WUGRIDER.h"
#include "Skills/SK_NC_MAINFRAME.h"
#include "Skills/SK_WL_MARSHOFABYSS.h"
#include "Skills/SK_NC_MADOLICENCE.h"
#include "Skills/SK_NC_NEUTRALBARRIER.h"
#include "CPCFriendClass.h"
#include "CharSkill.h"
#include "BattleFieldMapRes.h"
#include "AgitMapRes.h"
#include "ZoneScript.h"
#include "MapResMgr.h"
#include "PKInfoMgr.h"
#include "PvPScoreDB.h"
#include "CMapInfoMgr.h"
#include "ServerInfo.h"
#include "NPC.h"
#include "NPCElemental.h"
#include "ActorFormula_CommonSupport.h"
#include "PCFormula_MagicSupport.h"
#include "EStateTypeInfoUpperExtended_Kagerou_Oboro.h"
#include "Skills/SK_LG_EXEEDBREAK.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "EStateTypeInfoCommon.h"
#include "PCStuff.h"
#include <new>
#include "AsyncDBWork/CLoadWarpInfoADBWork.h"
#include "StatpointPerLevel.h"
#include "ItemLog.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "LevelPenaltyMgr.h"
#include <algorithm>
#include "CCountSummonMgr.h"
#include "CRACE_INFO.h"
#include "Guild.h"
#include <algorithm>
#include <map>
#include <math.h>
#include <mmsystem.h>
#include <stddef.h>

#include "PACKET_ZC_USESKILL.h"
#define g_characterMgr (*CCharacterMgr::GetObj())

#include "NpcSvr.h"
#include "NpcHomun.h"
#include "ItemRandomOption/CItemRandomOptMgr.h"
#include "LapineBox/CLapineBoxMgr.h"
#include "UIDGenerator.h"
#include "CSmeltingSystem.h"
#include "MAKABLEITEM_INFO.h"
#include "CZNPC2Msg.h"
#include "SkillOperationAsb7.h"


#pragma pack(push, 1)
struct PACKET_ZC_MSG
{
	short PacketType;
	unsigned short msg;
};

struct PACKET_ZC_QUEST_NOTIFY_EFFECT
{
	short PacketType;
	unsigned long npcID;
	short xPos;
	short yPos;
	short effect;
	short type;
};
struct PACKET_ZC_PAR_CHANGE_USER
{
	short PacketType;
	unsigned long AID;
	short varID;
	int count;
};

struct PACKET_ZC_STATE_CHANGE3
{
	short PacketType;
	unsigned long AID;
	short bodyState;
	short healthState;
	int effectState;
	bool isPKModeON;
};

struct PACKET_ZC_PING
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_OPEN_EDITDLG
{
	short PacketType;
	unsigned long NAID;
};

struct PACKET_ZC_OPEN_EDITDLGSTR
{
	short PacketType;
	unsigned long NAID;
};

struct PACKET_ZC_SHOW_IMAGE2
{
	short PacketType;
	char imageName[64];
	unsigned char type;
};

struct PACKET_ZC_DELETE_ITEM_FROM_BODY
{
	short PacketType;
	short DeleteType;
	unsigned short Index;
	short Count;
};

struct PACKET_ZC_NOTIFY_CHAT_PARTY
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
};

struct PACKET_ZC_MVP
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_ACK_TOUSESKILL
{
	short PacketType;
	unsigned short SKID;
	int NUM;
	int ITID;  // 14 bytes in ASB7 (0x467054)
	bool result;
	unsigned char cause;
};

struct PACKET_ZC_EQUIP_ARROW
{
	short PacketType;
	unsigned short index;
};

struct PACKET_ZC_ACTION_FAILURE
{
	short PacketType;
	short errorCode;
};

struct PACKET_ZC_ATTACK_FAILURE_FOR_DISTANCE
{
	short PacketType;
	unsigned long targetAID;
	short targetXPos;
	short targetYPos;
	short xPos;
	short yPos;
	short currentAttRange;
};

struct PACKET_ZC_ATTACK_RANGE
{
	short PacketType;
	short currentAttRange;
};

struct PACKET_ZC_ITEM_THROW_ACK
{
	short PacketType;
	short Index;
	short count;
};

struct PACKET_ZC_PC_PURCHASE_RESULT
{
	short PacketType;
	unsigned char result;
};

struct PACKET_CZ_REQ_RANDOM_COMBINE_ITEM
{
	short PacketType;
	short PacketLength;
	int boxITID;
};

struct RANDOM_COMBINE_ITEM
{
	unsigned short index;
	unsigned short count;
};

struct PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM
{
	short PacketType;
	int boxITID;
	unsigned short index;
};

struct PACKET_ZC_ACK_LAPINE
{
	short PacketType;
	short result;
};

struct PACKET_ZC_RANDOM_UPGRADE_ITEM
{
	short PacketType;
	unsigned short index;
	short refiningLevel;
	EQUIPSLOTINFO slot;
	ITEM_RANDOM_OPTIONS randomOption;
};

struct PACKET_ZC_MSG_COLOR
{
	short PacketType;
	short msgID;
	int color;
};
#pragma pack(pop)


extern int g_isGameGuardOn;  // ZoneProcess.cpp
extern int g_ForeignCode;  // ZoneProcess.cpp
int IsSetting(unsigned int in_Kind);
  // ZoneProcess.cpp, no source


// OFFSET: 0x0044A72B
// FUNCTION: fn_02410
static bool IsBabyExpanded(short in_Job)  // 0x44a72b: the babies of the later jobs; name ours
{
	return in_Job == JT_DO_SUMMONER_B || (in_Job > 4221 && in_Job <= JT_REBELLION_B);
}

// OFFSET: 0x0044A753
// FUNCTION: fn_02411
bool IsBaby(short in_Job)
{
	if ((in_Job >= JT_NOVICE_B && in_Job <= JT_SUPERNOVICE_B) || in_Job == JT_SUPERNOVICE2_B)
		return true;
	if (in_Job >= JT_STAR_EMPEROR_B && in_Job <= JT_SOUL_REAPER_B)
		return true;
	return (in_Job >= JT_RUNE_KNIGHT_B && in_Job <= JT_SHADOW_CHASER_B) || IsBabyExpanded(in_Job);
}

// OFFSET: 0x00488E1D
// FUNCTION: fn_03937
inline int GetMaxStatusValue(short in_Job)
{
	if (in_Job >= JT_RUNE_KNIGHT && in_Job <= JT_MADOGEAR_B)
	{
		if (in_Job >= JT_RUNE_KNIGHT_B && in_Job <= JT_SHADOW_CHASER_B)
			return 117;
		return 130;
	}
	switch (in_Job)
	{
	case JT_SUPERNOVICE2:
	case JT_DO_SUMMONER:
		return 125;
	case JT_SUPERNOVICE2_B:
	case JT_DO_SUMMONER_B:
	case JT_KAGEROU_B:
	case JT_OBORO_B:
	case JT_REBELLION_B:
		return 108;
	case JT_KAGEROU:
	case JT_OBORO:
	case JT_REBELLION:
		return 130;
	case JT_NINJA_B:
	case JT_TAEKWON_B:
	case JT_STAR_B:
	case JT_LINKER_B:
	case JT_GUNSLINGER_B:
		return 99;
	}
	if (in_Job >= JT_STAR_EMPEROR_B && in_Job <= JT_SOUL_REAPER_B)
		return 108;
	if (in_Job >= JT_STAR_EMPEROR && in_Job <= JT_SOUL_REAPER_B)
		return 130;
	if (IsBaby(in_Job))
		return 80;
	return 99;
}

// CPC's layout (base build PDB)


// OFFSET: 0x0047D329
// FUNCTION: fn_03704
CharacterInfo::CharacterInfo()
{
}

// CPCBattle's destructor sits in PC.obj in the base build: the members' destructors only
// OFFSET: 0x0047E0C3
// FUNCTION: fn_03738
CPCBattle::~CPCBattle()
{
}



// OFFSET: 0x0048FA8F
// FUNCTION: fn_04076
int CPC::ModifyVariableSKcastingTM(const int in_SKID, const int in_CastingTM)
{
	return m_VariableSKcasingTMvar.Get(in_SKID, in_CastingTM);
}

// OFFSET: 0x004A1ECA
// FUNCTION: fn_04371
void CPC::VariableSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>& in_Item)
{
	if (in_Item.get() != NULL)
		m_VariableSKcasingTMvar.m_Amount.Add(in_Item);
}

// OFFSET: 0x004A1EF4
// FUNCTION: fn_04373
void CPC::VariableSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>& in_Item)
{
	if (in_Item.get() != NULL)
		m_VariableSKcasingTMvar.m_Permill.Add(in_Item);
}

// OFFSET: 0x004A1EE5
// FUNCTION: fn_04372
void CPC::VariableSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity& in_Identity)
{
	m_VariableSKcasingTMvar.m_Amount.Remove(in_Identity);
}

// OFFSET: 0x004A1F0F
// FUNCTION: fn_04374
void CPC::VariableSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity& in_Identity)
{
	m_VariableSKcasingTMvar.m_Permill.Remove(in_Identity);
}

// OFFSET: 0x0048FA81
// FUNCTION: fn_04075
int CPC::ModifyFixedSKcastingTM(const int in_SKID, const int in_CastingTM)
{
	return m_FixedSKcasingTMvar.Get(in_SKID, in_CastingTM);
}

// OFFSET: 0x00486C1C
// FUNCTION: fn_03850
void CPC::FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>& in_Item)
{
	if (in_Item.get() != NULL)
		m_FixedSKcasingTMvar.m_Amount.Add(in_Item);
}

// OFFSET: 0x00486C46
// FUNCTION: fn_03852
void CPC::FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>& in_Item)
{
	if (in_Item.get() != NULL)
		m_FixedSKcasingTMvar.m_Permill.Add(in_Item);
}

// OFFSET: 0x00486C37
// FUNCTION: fn_03851
void CPC::FixedSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity& in_Identity)
{
	m_FixedSKcasingTMvar.m_Amount.Remove(in_Identity);
}

// OFFSET: 0x00486C61
// FUNCTION: fn_03853
void CPC::FixedSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity& in_Identity)
{
	m_FixedSKcasingTMvar.m_Permill.Remove(in_Identity);
}

// OFFSET: 0x00487345
// FUNCTION: fn_03873
int CPC::GetAttackFinalDamage(ATTACK_INFO* in_Info)
{
	return GetAttackFinalDamage(in_Info->target, in_Info->position, in_Info->skillProperty, in_Info->plusATTPowerPercent,
		in_Info->plusATTSuccessPercent, in_Info->calculateType, in_Info->isRangeAttack, in_Info->SKID, in_Info->skLevel);
}

// OFFSET: 0x0049FE16
// FUNCTION: fn_04333
void CPC::SetOnShowEFST(int in_Value)
{
	m_characterInfo.virtue |= in_Value;
}

// OFFSET: 0x0049FE04
// FUNCTION: fn_04332
void CPC::SetOffShowEFST(int in_Value)
{
	m_characterInfo.virtue &= ~in_Value;
}

// OFFSET: 0x00487AB1
// FUNCTION: fn_03885
char CPC::GetCampID()
{
	return m_battleFieldInfo.campID;
}

// OFFSET: 0x0049F281
// FUNCTION: fn_04317
void CPC::SetCampID(char in_CampID)
{
	m_battleFieldInfo.campID = in_CampID;
}


// OFFSET: 0x004871E4
// FUNCTION: fn_03867
char* CPC::GetAccountName()
{
	return m_characterInfo.accountName;
}

// 0x45b65b
// OFFSET: 0x004A03DF
// FUNCTION: fn_04347
void CPC::SetAttackSpeed(const int in_ASPD)
{
	m_pcproperty->m_propertys.attackMotionTime = (200 - in_ASPD) * 10;
	NotifyParameter(VAR_ASPD, 0);
}

// OFFSET: 0x004871DD
// FUNCTION: fn_03866
unsigned long CPC::GetAccountID()
{
	return m_characterInfo.accountID;
}

// OFFSET: 0x00487CC1
// FUNCTION: fn_03890
unsigned long CPC::GetCharacterID()
{
	return m_characterInfo.characterID;
}

// OFFSET: 0x0048CDED
// FUNCTION: fn_04026
int CPC::IsLockOnMode()
{
	return m_characterInfo.IsLockOnMode;
}

// OFFSET: 0x0049FD0F
// FUNCTION: fn_04328
void CPC::SetLockOnMode(int in_Mode)
{
	m_characterInfo.IsLockOnMode = in_Mode;
}

// OFFSET: 0x0048B6B5
// FUNCTION: fn_03983
unsigned long CPC::GetTargetAID()
{
	return m_characterInfo.targetAID;
}

// OFFSET: 0x004A03CF
// FUNCTION: fn_04346
void CPC::SetTargetAID(unsigned long in_AID)
{
	m_characterInfo.targetAID = in_AID;
}

// OFFSET: 0x004812A1
// FUNCTION: fn_03796
void CPC::CancelLockOnMode()
{
	SetLockOnMode(FALSE);
	SetTargetAID(0);
}

// OFFSET: 0x0048D951
// FUNCTION: fn_04049
int CPC::IsRightProperty(int in_Property)
{
	return GetCurrentState() % 10 == in_Property;
}

// OFFSET: 0x0048C1B9
// FUNCTION: fn_03997
void CPC::InitTime()
{
	unsigned long now = timeGetTime();
	memset(&m_characterTimeInfo, 0, sizeof(m_characterTimeInfo));
	m_BodyStateValue = 0;
	m_BodyStateTime[0] = 0;
	m_BodyStateTime[1] = 0;
	m_BodyStateTime[2] = 0;
	for (int i = 0; i < 9; i++)
	{
		m_HealthStateTime[i][0] = 0;
		m_HealthStateTime[i][1] = 0;
		m_HealthStateValue[i] = 0;
	}
	m_characterTimeInfo.connectedTime = now;
	m_characterTimeInfo.lastPacketArrivedTime = now;
	m_characterTimeInfo.LastHPPlusTime = now;
	m_characterTimeInfo.LastSPPlusTime = now;
	m_characterTimeInfo.HPLastHealTime = now;
	m_characterTimeInfo.SPLastHealTime = now;
	m_characterTimeInfo.LastCharInfoSaveTime = now;
	m_characterTimeInfo.lastMannerTime = now;
	m_characterTimeInfo.lastPKMannerTime = now;
	m_characterTimeInfo.HSvrAliveTime = now;
	SetAttackLastTime(now);
	SetLastAttackedTime(now);
	m_gageRefreshTime = now;
	m_characterTimeInfo.SpeedMount = 100;
	m_emoticonTM.Init(now, 2250);
	m_invincibleInfo.erase(m_invincibleInfo.begin(), m_invincibleInfo.end());
	m_characterTimeInfo.ChangeSpeedTime = 0;
	m_characterTimeInfo.ChangeSpeed = 100;
}

// OFFSET: 0x0049F735
// FUNCTION: fn_04321
void CPC::SetEffectStateTimeInfo(unsigned long in_Time, int in_State)
{
	if (in_State == 0x1000 && in_Time == 9999)
		in_Time = 9000;
	m_effectStateTimeL[in_State] = timeGetTime() + in_Time;
	SetEffectState(in_State);
}

// OFFSET: 0x0049F1F3
// FUNCTION: fn_04316
void CPC::SetBodyStateTimeInfo(unsigned long in_Delay, unsigned long in_Duration, int in_State)
{
	if (m_BodyStateTime[1] == 9999 && m_characterPInfo.bodyState == in_State && in_Duration != 0)
		return;
	if (in_Duration == 0)
	{
		m_BodyStateTime[0] = 0;
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		SetBodyState((short)in_State);
		return;
	}
	m_BodyStateTime[0] = timeGetTime() + in_Delay;
	m_BodyStateTime[1] = in_Duration == 9999 ? 9999 : timeGetTime() + in_Duration;
	m_BodyStateValue = in_State;
	UpdateAchievement(this, ACHEVENT_GET_HANDICAP_STATE, 1, in_State);  // 0x49f275
}

// OFFSET: 0x0049FA3A
// FUNCTION: fn_04325
void CPC::SetInvincibleTimeInfo(unsigned long in_Time, int in_ID)
{
	m_invincibleInfo[in_ID] = timeGetTime() + in_Time;
}

// OFFSET: 0x004886FB
// FUNCTION: fn_03921
bool CPC::GetInvincibleTimeInfo(int in_ID)
{
	std::map<unsigned long, unsigned long>::iterator iter = m_invincibleInfo.find(in_ID);
	if (iter == m_invincibleInfo.end())
		return 0;
	if (iter->second < timeGetTime())
	{
		m_invincibleInfo.erase(iter);
		return 0;
	}
	return 1;
}

// OFFSET: 0x0048874F
// FUNCTION: fn_03922
int CPC::GetItemCount(ITEMID in_ITID)
{
	int count;
	m_pcitemInventoryMgr.GetJustBodyItemCount(in_ITID, count);
	return count;
}

// OFFSET: 0x004881F5
// FUNCTION: fn_03904
short CPC::GetDexValue()
{
	return GetDexPlusValue() + m_characterInfo.Dex;
}

// OFFSET: 0x0048B550
// FUNCTION: fn_03980
short CPC::GetStrValue()
{
	return GetStrPlusValue() + m_characterInfo.Str;
}

// OFFSET: 0x004886E7
// FUNCTION: fn_03920
short CPC::GetIntValue()
{
	return GetIntPlusValue() + m_characterInfo.Int;
}

// OFFSET: 0x0048885D
// FUNCTION: fn_03926
short CPC::GetLukValue()
{
	return GetLukPlusValue() + m_characterInfo.Luk;
}

// OFFSET: 0x00487220
// FUNCTION: fn_03870
short CPC::GetAgiValue()
{
	return GetAgiPlusValue() + m_characterInfo.Agi;
}

// OFFSET: 0x0048B79C
// FUNCTION: fn_03986
short CPC::GetVitValue()
{
	return GetVitPlusValue() + m_characterInfo.Vit;
}

// OFFSET: 0x00488132
// FUNCTION: fn_03898
short CPC::GetDefaultDexValue()
{
	int value = m_characterInfo.Dex;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x0048818C
// FUNCTION: fn_03901
short CPC::GetDefaultStrValue()
{
	int value = m_characterInfo.Str;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x00488150
// FUNCTION: fn_03899
short CPC::GetDefaultIntValue()
{
	int value = m_characterInfo.Int;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x0048816E
// FUNCTION: fn_03900
short CPC::GetDefaultLukValue()
{
	int value = m_characterInfo.Luk;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x00488114
// FUNCTION: fn_03897
short CPC::GetDefaultAgiValue()
{
	int value = m_characterInfo.Agi;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x004881AA
// FUNCTION: fn_03902
short CPC::GetDefaultVitValue()
{
	int value = m_characterInfo.Vit;
	int max = GetMaxStatusValue(m_characterInfo.job);
	if (value > max)
		return max;
	return value;
}

// OFFSET: 0x004881C8
// FUNCTION: fn_03903
short CPC::GetDexPlusValue()
{
	return m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_DEX) + m_characterInfo.ArcherDex
		+ m_characterInfo.DexAmount + m_plusStatusByJob.Dex;
}

// OFFSET: 0x0048B52A
// FUNCTION: fn_03979
short CPC::GetStrPlusValue()
{
	return m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_STR) + m_characterInfo.StrAmount + m_plusStatusByJob.Str;
}

// OFFSET: 0x004886C1
// FUNCTION: fn_03919
short CPC::GetIntPlusValue()
{
	return m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_INT) + m_characterInfo.IntAmount + m_plusStatusByJob.Int;
}

// OFFSET: 0x00488824
// FUNCTION: fn_03925
short CPC::GetLukPlusValue()
{
	return m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_LUK) + GetEffective(EFST_GLORIA, 0)
		+ m_characterInfo.LukAmount + m_plusStatusByJob.Luk;
}

// OFFSET: 0x0048B76C
// FUNCTION: fn_03985
short CPC::GetVitPlusValue()
{
	// +0x4b0 of CPCBattle (PC.h doesn't name it yet)
	short value = m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_VIT) + m_characterInfo.VitAmount + m_plusStatusByJob.Vit;
	value += m_pcBattle.m_optionInfo.plusStatusDEF;
	return value;
}

// OFFSET: 0x004871FA
// FUNCTION: fn_03869
short CPC::GetAgiPlusValue()
{
	return m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_AGI) + m_characterInfo.AgiAmount + m_plusStatusByJob.Agi;
}

// OFFSET: 0x00487921
// FUNCTION: fn_03881
int CPC::GetBodyItemCount(ITEMID in_ITID, int& out_Count)
{
	return m_pcitemInventoryMgr.GetBodyItemCount(in_ITID, out_Count);
}

// OFFSET: 0x00487930
// FUNCTION: fn_03882
int CPC::GetBodyItemWeight()
{
	return m_pcitemInventoryMgr.GetBodyItemWeight();
}

// OFFSET: 0x0048B283
// FUNCTION: fn_03968
int CPC::GetSP()
{
	return m_SPAmount;
}

// OFFSET: 0x0048B1A2
// FUNCTION: fn_03964
short CPC::GetRefiningAttPower(int in_Position)
{
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != NULL && weapon->GetType() == TYPE_BOW)
		return m_pcitemInventoryMgr.GetPlusPowerOfItem(VAR_PLUSATTREFININGPOWEROFITEM_RHAND);
	if (in_Position == 2)
		return m_pcitemInventoryMgr.GetPlusPowerOfItem(VAR_PLUSATTREFININGPOWEROFITEM_RHAND);
	if (in_Position == 32)
		return m_pcitemInventoryMgr.GetPlusPowerOfItem(VAR_PLUSATTREFININGPOWEROFITEM_LHAND);
	return 0;
}

// OFFSET: 0x0048AE89
// FUNCTION: fn_03958
int CPC::GetPlusAvoidableSucPerOnClient()
{
	// 0x48ae89: the Summoner jobs have a factor, 100 at most
	int value = (int)(m_characterInfo.tolerFactor * (float)(GetLukValue() / 10 + 1)
		+ (float)(m_fvars_PerfectDodge() / 10));
	return value > 100 ? 100 : value;
}

// OFFSET: 0x004A0F20
// FUNCTION: fn_04365
int CPC::UpdateBodyItemCount(ITEMID in_ITID, int in_Count, bool in_bNotify)
{
	return m_pcitemInventoryMgr.UpdateBodyItemCount(in_ITID, in_Count, in_Count < 0 ? 10 : 9, in_bNotify) != NULL;
}

// OFFSET: 0x004A0F4D
// FUNCTION: fn_04366
IVItItem* CPC::UpdateBodyItemCountByNPC(ITEMID in_ITID, int in_Count, bool in_bNotify)
{
	return m_pcitemInventoryMgr.UpdateBodyItemCount(in_ITID, in_Count, in_Count < 0 ? 17 : 16, in_bNotify);
}

// OFFSET: 0x00489A9A
// FUNCTION: fn_03948
CPacketHandler* CPC::GetPacketHandler()
{
	return &m_packetHandler;
}

// OFFSET: 0x0048B27C
// FUNCTION: fn_03967
unsigned long CPC::GetRoomID()
{
	return m_characterInfo.roomID;
}

// OFFSET: 0x0048D990
// FUNCTION: fn_04051
int CPC::IsSendable()
{
	return m_pcClientUpdater.IsSendable();
}

// OFFSET: 0x0048AE82
// FUNCTION: fn_03957
int CPC::GetPlusAttRange()
{
	return m_characterInfo.plusAttRange;
}

// OFFSET: 0x004812B6
// FUNCTION: fn_03797
void CPC::CancelMCStore()
{
	m_pcitemInventoryMgr.CancelMCStore();
}

// OFFSET: 0x00488562
// FUNCTION: fn_03917
CITP* CPC::GetITPEquipedWeapon()
{
	return m_pcitemInventoryMgr.GetITPEquipedWeapon();
}

// OFFSET: 0x00484BE5
// FUNCTION: fn_03827
int CPC::ConsumeItemForSkill(ITEMID in_ITID, int in_Count)
{
	switch ((int)in_ITID)
	{
	case 6146:
		if ((int)m_InstantVar(CInstantVar::NO_MADOGEARFUEL_CNT) > 0)  // 0x484c00: the magic gear's fuel
			return 1;
		break;
	case 715:
	case 716:
	case 717:
		if (m_characterInfo.noJamstone != 0 || GetEffective(EFST_INTOABYSS, 0) != 0 || GetEffective(EFST_SOULLINK, 0) == 9)
			return 1;
	}
	return ConsumeItem(in_ITID, in_Count, NULL, 1);
}

// OFFSET: 0x00494430
// FUNCTION: fn_04153
void CPC::OnDispatchClientRequest(Request* in_Request)
{
	m_pcitemInventoryMgr.OnDispatchClientRequest(in_Request);
}

// OFFSET: 0x004884D8
// FUNCTION: fn_03910
IVItEquipItem* CPC::GetEquipItem(unsigned long in_Loc)
{
	return m_pcitemInventoryMgr.GetEquipedItem(in_Loc);
}

// OFFSET: 0x00484B5B
// FUNCTION: fn_03825
int CPC::ConsumeItem(ITEMID in_ITID, int in_Count, IVItItem* in_Item, short in_Flag)
{
	if (in_Item == NULL)
	{
		in_Item = m_pcitemInventoryMgr.SearchItemByID(BODY, in_ITID);
		if (in_Item == NULL)
			return 0;
	}
	const int index = in_Item->m_index;
	if (m_pcitemInventoryMgr.DeleteItem(BODY, index, in_Count) != 0)
	{
		NotifyDeleteItemFromBody(index, in_Count, in_Flag);
		return 1;
	}
	return 0;
}

// OFFSET: 0x00494485
// FUNCTION: fn_04156
void CPC::OnEmotion(int in_Type)
{
	PACKET_ZC_EMOTION packet;
	packet.PacketType = HEADER_ZC_EMOTION;
	packet.GID = GetAccountID();
	packet.type = in_Type;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x0049076B
// FUNCTION: fn_04104
void CPC::NotifyUseSkill(unsigned short in_SKID, unsigned long in_targetAID, unsigned long in_srcAID, AEGIS_USESKILL_LEVEL in_level,
	bool in_bResult)
{
	PACKET_ZC_USESKILL packet;
	packet.PacketType = 0x9cb;
	packet.SKID = in_SKID;
	packet.targetAID = in_targetAID;
	packet.srcAID = in_srcAID;
	packet.result = in_bResult;
	packet.level = in_level;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x00484858
// FUNCTION: fn_03816
bool CPC::CheckZeny(int in_Zeny)
{
	return m_characterInfo.money >= in_Zeny ? true : false;
}

// OFFSET: 0x0048B1EA
// FUNCTION: fn_03965
char* CPC::GetRestartMapName()
{
	return m_characterInfo.restartMapName;
}

// OFFSET: 0x00488BCC
// FUNCTION: fn_03933
int CPC::GetMapLoadingFlag() const  // 0x488bcc, name ours
{
	return m_isMapLoading;
}

// OFFSET: 0x0049FDA4
// FUNCTION: fn_04330
void CPC::SetMapLoadingFlag(int in_Flag)
{
	m_invalidPacket = 0;
	m_isMapLoading = in_Flag;
	if (in_Flag == 1)
		m_MapLoadingTick = timeGetTime();
}

// OFFSET: 0x0048C99D
// FUNCTION: fn_04013
bool CPC::IsDeadState()
{
	if (GetState() == CHARACTER_STATE_DEAD && GetEffective(EFST_TRICKDEAD, 0) == 0)
		return true;
	return false;
}

// OFFSET: 0x0049ECED
// FUNCTION: fn_04305
void CPC::SendZCMsg(unsigned short in_MsgID)
{
	PACKET_ZC_MSG packet = { 0 };
	packet.PacketType = HEADER_ZC_MSG;
	packet.msg = in_MsgID;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049C643
// FUNCTION: fn_04235
void CPC::ParseDBFmtGuildStoreItemData(int in_Length, const unsigned char* in_pData)
{
	m_pcitemInventoryMgr.ParseDBFmtGuildStoreItemData(in_Length, in_pData);
}

// OFFSET: 0x0048849C
// FUNCTION: fn_03909
int CPC::GetEnableMaxNumSpirits(int in_Max)
{
	int level = m_pcSkill.GetSkillLevel(SKID_MO_CALLSPIRITS, 0);
	if (in_Max != 0 && level < in_Max)
		return in_Max;
	return GetInstantVar(CInstantVar::SR_RAISINGDRAGON_MAX_NUM_SPIRITS) + level;
}

// OFFSET: 0x0049EB1B
// FUNCTION: fn_04300
void CPC::SendQuestNotifyEffect(unsigned long in_NpcID, short in_xPos, short in_yPos, short in_Effect, short in_Type)
{
	PACKET_ZC_QUEST_NOTIFY_EFFECT packet;
	packet.PacketType = HEADER_ZC_QUEST_NOTIFY_EFFECT;
	packet.npcID = in_NpcID;
	packet.xPos = in_xPos;
	packet.yPos = in_yPos;
	packet.effect = in_Effect;
	packet.type = in_Type;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049F02E
// FUNCTION: fn_04312
bool CPC::SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess> in_Process)  // the result is not used
{
	if (m_AsyncMonopolyProcessPtr.get() != NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 32872, "async monopoly process error");
		return false;
	}
	m_AsyncMonopolyProcessPtr = in_Process;
	return true;
}

// OFFSET: 0x00487234
// FUNCTION: fn_03871
AsyncMonopolyProcess::enumType CPC::GetAsyncMonopolyProcessType() const
{
	if (m_AsyncMonopolyProcessPtr.get() != NULL)
		return (AsyncMonopolyProcess::enumType)m_AsyncMonopolyProcessPtr->GetType();
	return AsyncMonopolyProcess::TYPE_NONE;
}

// OFFSET: 0x0048B47D
// FUNCTION: fn_03975
void CPC::GetStoreItemDBFormat(CItemDBFmtBuffer& out_Buffer)
{
	m_pcitemInventoryMgr.GetStoreItemDBFormat(out_Buffer);
}

// OFFSET: 0x0049C652
// FUNCTION: fn_04236
void CPC::ParseDBFmtStoreItemData(int in_Length, const unsigned char* in_pData, int in_StoreNumber, const std::string in_StoreName)
{
	m_pcitemInventoryMgr.ParseDBFmtStoreItemData(in_Length, in_pData, in_StoreNumber, in_StoreName);
}

// OFFSET: 0x0049E600
// FUNCTION: fn_04283
IVItItem* CPC::SearchItemByUniqueIdentityNum(enumInventoryType in_Type, const __int64 in_UID)
{
	return m_pcitemInventoryMgr.SearchItemByUniqueIdentityNum(in_Type, in_UID);
}

// the base build's switch (a job in eax)
// OFFSET: 0x0048A8D8
// FUNCTION: fn_03955
inline int GetPlayer2rdJobCategory(int job)
{
	switch (job)
	{
	case JT_NOVICE:
	case JT_NOVICE_H:
	case JT_NOVICE_B:
		return JT_NOVICE;
	case JT_SWORDMAN:
	case JT_SWORDMAN_H:
	case JT_SWORDMAN_B:
		return JT_SWORDMAN;
	case JT_MAGICIAN:
	case JT_MAGICIAN_H:
	case JT_MAGICIAN_B:
		return JT_MAGICIAN;
	case JT_ARCHER:
	case JT_ARCHER_H:
	case JT_ARCHER_B:
		return JT_ARCHER;
	case JT_ACOLYTE:
	case JT_ACOLYTE_H:
	case JT_ACOLYTE_B:
		return JT_ACOLYTE;
	case JT_MERCHANT:
	case JT_MERCHANT_H:
	case JT_MERCHANT_B:
		return JT_MERCHANT;
	case JT_THIEF:
	case JT_THIEF_H:
	case JT_THIEF_B:
		return JT_THIEF;
	case JT_KNIGHT:
	case JT_KNIGHT_H:
	case JT_KNIGHT_B:
	case JT_RUNE_KNIGHT:
	case JT_RUNE_KNIGHT_H:
	case JT_RUNE_KNIGHT_B:
		return JT_KNIGHT;
	case JT_PRIEST:
	case JT_PRIEST_H:
	case JT_PRIEST_B:
	case JT_ARCHBISHOP:
	case JT_ARCHBISHOP_H:
	case JT_ARCHBISHOP_B:
		return JT_PRIEST;
	case JT_WIZARD:
	case JT_WIZARD_H:
	case JT_WIZARD_B:
	case JT_WARLOCK:
	case JT_WARLOCK_H:
	case JT_WARLOCK_B:
		return JT_WIZARD;
	case JT_BLACKSMITH:
	case JT_BLACKSMITH_H:
	case JT_BLACKSMITH_B:
	case JT_MECHANIC:
	case JT_MECHANIC_H:
	case JT_MECHANIC_B:
		return JT_BLACKSMITH;
	case JT_HUNTER:
	case JT_HUNTER_H:
	case JT_HUNTER_B:
	case JT_RANGER:
	case JT_RANGER_H:
	case JT_RANGER_B:
		return JT_HUNTER;
	case JT_ASSASSIN:
	case JT_ASSASSIN_H:
	case JT_ASSASSIN_B:
	case JT_GUILLOTINE_CROSS:
	case JT_GUILLOTINE_CROSS_H:
	case JT_GUILLOTINE_CROSS_B:
		return JT_ASSASSIN;
	case JT_CRUSADER:
	case JT_CRUSADER_H:
	case JT_CRUSADER_B:
	case JT_ROYAL_GUARD:
	case JT_ROYAL_GUARD_H:
	case JT_ROYAL_GUARD_B:
		return JT_CRUSADER;
	case JT_MONK:
	case JT_MONK_H:
	case JT_MONK_B:
	case JT_SURA:
	case JT_SURA_H:
	case JT_SURA_B:
		return JT_MONK;
	case JT_SAGE:
	case JT_SAGE_H:
	case JT_SAGE_B:
	case JT_SORCERER:
	case JT_SORCERER_H:
	case JT_SORCERER_B:
		return JT_SAGE;
	case JT_ROGUE:
	case JT_ROGUE_H:
	case JT_ROGUE_B:
	case JT_SHADOW_CHASER:
	case JT_SHADOW_CHASER_H:
	case JT_SHADOW_CHASER_B:
		return JT_ROGUE;
	case JT_ALCHEMIST:
	case JT_ALCHEMIST_H:
	case JT_ALCHEMIST_B:
	case JT_GENETIC:
	case JT_GENETIC_H:
	case JT_GENETIC_B:
		return JT_ALCHEMIST;
	case JT_BARD:
	case JT_BARD_H:
	case JT_BARD_B:
	case JT_MINSTREL:
	case JT_MINSTREL_H:
	case JT_MINSTREL_B:
		return JT_BARD;
	case JT_DANCER:
	case JT_DANCER_H:
	case JT_DANCER_B:
	case JT_WANDERER:
	case JT_WANDERER_H:
	case JT_WANDERER_B:
		return JT_DANCER;
	case JT_SUPERNOVICE:
	case JT_SUPERNOVICE_B:
	case JT_SUPERNOVICE2:
	case JT_SUPERNOVICE2_B:
		return 23;
	case JT_NINJA: case JT_KAGEROU: case JT_OBORO:
	case JT_NINJA_B: case JT_KAGEROU_B: case JT_OBORO_B:
		return JT_NINJA;
	case JT_GUNSLINGER: case JT_REBELLION:
	case JT_GUNSLINGER_B: case JT_REBELLION_B:
		return JT_GUNSLINGER;
	case JT_TAEKWON:
	case JT_TAEKWON_B:
		return JT_TAEKWON;
	case JT_STAR:
	case JT_STAR_B: case JT_STAR_EMPEROR: case JT_STAR_EMPEROR_B:
		return JT_STAR;
	case JT_LINKER:
	case JT_LINKER_B: case JT_SOUL_REAPER: case JT_SOUL_REAPER_B:
		return JT_LINKER;
	// 0x48a8d8: the babies of the expanded classes, and the last jobs of Taekwon's line

	}
	return job;
}


// CRACE_INFO::GetRaceInfo sits in PC.obj in the base build
// OFFSET: 0x0048B035
// FUNCTION: fn_03961
int CPC::GetRaceInfo(CCharacter* const in_cpTarget, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Option)
{
	int race;
	in_cpTarget->GetParameterValue(VAR_RACE, race);
	if (in_Field == CRACE_INFO::FIELD_RESISTBYRACE && in_cpTarget->GetType() == PC_TYPE)
	{
		// against any player a share of the resistance comes on top (Anti-Material Blast)
		int value = GetRaceInfo(race, CRACE_INFO::FIELD_RESISTBYRACE, in_Option);
		if (value > 0)
			value = (int)(m_asb6Fvar4c() * value / 100.0 + value);
		return value;
	}
	return GetRaceInfo(race, in_Field, in_Option);
}

// OFFSET: 0x0048B0B1
// FUNCTION: fn_03962
int CPC::GetRaceInfo(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Option)
{
	switch (in_Field)
	{
	case CRACE_INFO::FIELD_IGNOREDEFCOUNT: return m_fvarind_IgnoreDEFCount_Race(in_Race);
	case CRACE_INFO::FIELD_COMAPERCENT: return m_fvarind_ComaPercent_Race(in_Race);
	case CRACE_INFO::FIELD_SPAMOUNT_KILL: return m_fvarind_SPAmount_Kill_Race(in_Race);
	case CRACE_INFO::FIELD_PLUSDAMAGESELF: return m_fvarind_PlusDamageSelf_Race(in_Race);
	case CRACE_INFO::FIELD_PLUSEXPPERCENT: return m_fvarind_PlusEXPPercent_Race(in_Race);
	case CRACE_INFO::FIELD_PLUSCRIPERCENT: return m_fvarind_PlusCRIPercent_Race(in_Race);
	case CRACE_INFO::FIELD_PLUSMDAMAGEPERCENT: return m_fvarind_PlusMDamagePercent_Race(in_Race);
	case CRACE_INFO::FIELD_IGNOREMDEFPERCENT: return m_fvarind_IgnoreMDEFPercent_Race(in_Race);
	case CRACE_INFO::FIELD_IGNOREDEFPERCENT: return m_fvarind_IgnoreDEFPercent_Race(in_Race);
	case CRACE_INFO::FIELD_SPAMOUNT_ATTACK:
		if (in_Option > 1)
			break;
		return m_fvarind_SPAmount_Attack_Race[in_Option](in_Race);
	case CRACE_INFO::FIELD_PLUSBYRACE: return m_fvarind_PlusDamage_Race(in_Race);
	case CRACE_INFO::FIELD_RESISTBYRACE: return m_fvarind_Tolerance_Race(in_Race);
	}
	return 0;
}

// OFFSET: 0x00487CAF
// FUNCTION: fn_03888
int CPC::GetCategorySecondJob(const int in_job)
{
	return GetPlayer2rdJobCategory(in_job);
}

// OFFSET: 0x0049DEF4
// FUNCTION: fn_04268
void CPC::ResetCommandQueue()
{
	for (std::list<COMMAND_QUEUE>::iterator iter = m_commandQueue.begin(); iter != m_commandQueue.end(); ++iter)
		iter->executionTime = 0;
}

// OFFSET: 0x004859A1
// FUNCTION: fn_03841
void CPC::DisableAllCommand()
{
	DisableCommand(MULTIPLE_ATTACKED_IN);
	DisableCommand(ATTACKED_IN);
	DisableCommand(USE_SKILL_IN);
	DisableCommand(USE_GROUNDSKILL_IN);
	DisableCommand(SPEED_CHANGE_IN);
	DisableCommand(SPLASH_ATTACK_IN);
	DisableCommand(USE_OB_OBOROGENSOU_TRANSITION_ATK);
	DisableCommand(USE_EFST_IN);
	DisableCommand(IMPLICIT_ATTACKED_HP_IN);
	DisableCommand(IMPLICIT_ATTACKED_SP_IN);
	DisableCommand(IMPLICIT_SPLASH_ATTACK_HP_IN);
	DisableCommand(IMPLICIT_SPLASH_ATTACK_SP_IN);
	DisableCommand(KNUCKBACKED_IN);  // 0x485a12
	SetSpellCasting(0, 0);
}

// OFFSET: 0x0048C7AA
// FUNCTION: fn_04008
bool CPC::IsCancelCasting()
{
	if (IsSiegeMode() || IsItPossible(13) || IsBattleFieldMode())
		return true;
	if (m_characterInfo.noDispel == 0 && GetEffective(EFST_UNLIMITED_HUMMING_VOICE, 0) == 0)
		return true;
	if (GetEffective(EFST_TOXIN, 0) != 0)
		return true;
	return false;
}

// FOLDED: fn_01339
void CPC::DisableCommand(unsigned long in_CommandID)
{
	m_commandQueue.DisableCommand(in_CommandID);
}

COMMAND_QUEUE* CPC::SearchCommand(unsigned long in_CommandID)
{
	for (std::list<COMMAND_QUEUE>::iterator iter = m_commandQueue.begin(); iter != m_commandQueue.end(); ++iter)
	{
		if (iter->commandID == in_CommandID)
			return &*iter;
	}
	return NULL;
}

// 0x429e85 (one body with every function that answers no): which ground skills of an NPC tell the client their level: none.
bool IsGroundSkillLevelShown(int in_SKID)
{
	return false;
}

int CPC::GetEffectState()
{
	return m_characterPInfo.effectState;
}

short CPC::GetHealthState()
{
	return (short)m_characterPInfo.healthState;
}

short CPC::GetBodyState()
{
	return (short)m_characterPInfo.bodyState;
}

void CPC::ReduceSPByUseSkill(int in_SPCost)
{
	UpdateParameterValue(VAR_SP, -in_SPCost);
}

// OFFSET: 0x0048B476
// FUNCTION: fn_03974
unsigned long CPC::GetState()
{
	return m_pathInfo.m_moveInfo.state;
}

// OFFSET: 0x004A037E
// FUNCTION: fn_04345
void CPC::SetState(unsigned long in_State)
{
	switch (in_State)
	{
	case CHARACTER_STATE_STAND:
		ResetEffective(EFST_SIT, 0);
		break;
	case CHARACTER_STATE_SIT:
		SetEffective(EFST_SIT, 9999, 1, 0, 0, 0);
		break;
	}
	m_pathInfo.m_moveInfo.state = in_State;
}

// OFFSET: 0x004A0278
// FUNCTION: fn_04340
void CPC::SetRoomID(unsigned long in_RoomID)
{
	m_characterInfo.roomID = in_RoomID;
}

// OFFSET: 0x0048D340
// FUNCTION: fn_04037
int CPC::IsMyArea(CCharacter* in_ch, int in_Range)
{
	return m_pcClientUpdater.IsMyArea(in_ch, in_Range);
}

// OFFSET: 0x004944D2
// FUNCTION: fn_04158
void CPC::OnExecExchangeItem(int in_AID, __int64 in_ExchangeID)
{
	m_pcitemInventoryMgr.OnExecExchangeItem(in_AID, in_ExchangeID);
}

// OFFSET: 0x00487D11
// FUNCTION: fn_03893
short CPC::GetCurrentState()
{
	int state = GetEffective(EFST_ARMOR_PROPERTY, 0);
	if (state != 0)
		return state;
	if (GetBodyState() == BODYSTATE_FREEZING)
		return 21;
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE)
		return 22;
	return m_characterPInfo.currentProperty;
}

// OFFSET: 0x0049F3AC
// FUNCTION: fn_04319
void CPC::SetCurrentState(short in_State)
{
	m_characterPInfo.currentProperty = in_State;
	MultiCastStateInfo();
}

// OFFSET: 0x0049E198
// FUNCTION: fn_04271
void CPC::ResetExchangeItemInfo()
{
	m_exchangeItemInfo.AID = 0;
	m_exchangeItemInfo.isPermited = 0;
	m_exchangeItemInfo.isConcluded = 0;
	m_exchangeItemInfo.isExchanging = false;
}

// OFFSET: 0x00483178
// FUNCTION: fn_03812
void CPC::CheckSpecialState(unsigned long in_Time)
{
	if (!m_emoticonTM.CheckTimeout(in_Time))
		return;
	if (GetEffective(EFST_MAGICMUSHROOM, 0) != 0)
		OnEmotion(ET_SMILE);
	else if (GetEffective(EFST_OBLIVIONCURSE, 0) != 0)
		OnEmotion(ET_QUESTION);
	else if (GetEffective(EFST_SIREN, 0) != 0)
		OnEmotion(ET_THROB);
}

// OFFSET: 0x0048D29A
// FUNCTION: fn_04035
int CPC::IsMovableAround(int in_Range)
{
	if (m_mapRes == NULL)
		return 0;
	for (int dy = -in_Range; dy <= in_Range; dy++)
	{
		for (int dx = -in_Range; dx <= in_Range; dx++)
		{
			if (!m_mapRes->IsMovableCell(m_pathInfo.m_moveInfo.xPos + dx, m_pathInfo.m_moveInfo.yPos + dy))
				return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00482B03
// FUNCTION: fn_03810
void CPC::CheckMannerPoint()
{
	PACKET_ZC_PAR_CHANGE_USER packet;
	unsigned long now = timeGetTime();
	if (m_characterInfo.honor < 0 && now - m_characterTimeInfo.lastMannerTime > 60000)
	{
		m_characterTimeInfo.lastMannerTime = now;
		UpdateParameterValue(VAR_HONOR, 1);
		packet.PacketType = HEADER_ZC_PAR_CHANGE_USER;
		packet.AID = m_characterInfo.accountID;
		packet.varID = VAR_HONOR;
		packet.count = m_characterInfo.honor;
		MultiCast((char*)&packet, sizeof(packet));
	}
	if (m_characterInfo.PKhonor < 0 && now - m_characterTimeInfo.lastPKMannerTime > 120000)
	{
		m_characterTimeInfo.lastPKMannerTime = now;
		UpdateParameterValue(VAR_PKHONOR, 1);
		packet.PacketType = HEADER_ZC_PAR_CHANGE_USER;
		packet.AID = m_characterInfo.accountID;
		packet.varID = VAR_PKHONOR;
		packet.count = m_characterInfo.PKhonor;
		MultiCast((char*)&packet, sizeof(packet));
	}
}

// OFFSET: 0x0048FBAB
// FUNCTION: fn_04080
void CPC::MultiCastStateInfo()
{
	PACKET_ZC_STATE_CHANGE3 packet;
	packet.PacketType = HEADER_ZC_STATE_CHANGE3;
	packet.AID = m_characterInfo.accountID;
	packet.bodyState = m_characterPInfo.bodyState;
	packet.healthState = m_characterPInfo.healthState;
	packet.effectState = m_characterPInfo.effectState;
	packet.isPKModeON = IsPKModeON() != 0;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x00493595
// FUNCTION: fn_04139
void CPC::OnCheckPoint(__int64 in_Par)
{
	// in_Par: the check point's message (its map name at +0xe, its cell at +0xa)
	memcpy_s(m_characterInfo.restartMapName, sizeof(m_characterInfo.restartMapName), (char*)in_Par + 0xe, 16);
	m_characterInfo.sxPos = (short)(GetServerRandom(0, 20000) % 3) + *(short*)(in_Par + 0xa) - 1;
	m_characterInfo.syPos = (short)(GetServerRandom(0, 20000) % 3) + *(short*)(in_Par + 0xc) - 1;
}

// OFFSET: 0x00491B6D
// FUNCTION: fn_04119
void CPC::OnAddVirtue(int in_Virtue)
{
	UpdateParameterValue(VAR_VIRTUE, in_Virtue);
}

// OFFSET: 0x00487636
// FUNCTION: fn_03876
void CPC::GetAttackLastTime(long& out_Time)
{
	out_Time = m_characterTimeInfo.AttReqLastTime;
}

// OFFSET: 0x0049F08D
// FUNCTION: fn_04313
void CPC::SetAttackLastTime(long in_Time)
{
	m_characterTimeInfo.AttReqLastTime = in_Time;
}

// OFFSET: 0x0048876C
// FUNCTION: fn_03923
void CPC::GetLastAttackedTime(long& out_Time)
{
	out_Time = m_characterTimeInfo.LastAttackedTime;
}

// OFFSET: 0x0049FCFF
// FUNCTION: fn_04327
void CPC::SetLastAttackedTime(long in_Time)
{
	m_characterTimeInfo.LastAttackedTime = in_Time;
}

// OFFSET: 0x004944C5
// FUNCTION: fn_04157
void CPC::OnEnableItemMove(int in_Check)
{
	m_isItemMovable = TRUE;
}

// ASB6 0x43cae6: a function of its own
// OFFSET: 0x00488BBB
// FUNCTION: fn_03932
int CPC::GetMapID()
{
	if (m_mapRes != NULL)
		return m_mapRes->GetID();
	return 0;
}

#include <limits.h>

#include "CVarLenPacketPtr.h"
// ASB6 0x45b626: the NPC scripts' own switch beside m_isItemMovable, kept between 0 and 1
// OFFSET: 0x0049FDD0
// FUNCTION: fn_04331
void CPC::ChangeItemMoveCount(bool in_isEnable)
{
	if (in_isEnable)
	{
		if (++m_itemMoveCount > 1)
			m_itemMoveCount = 1;
	}
	else if (--m_itemMoveCount < 0)
		m_itemMoveCount = 0;
}

struct CEquipmentEffectFinder
{
	// INLINED
	CEquipmentEffectFinder(unsigned short in_Effect) : effect(in_Effect) {}
	// INLINED
	template <typename PAIR> bool operator()(const PAIR& in_Pair) const { return effect == in_Pair.second.effect; }

	/* 0000 */ unsigned short effect;
};

// OFFSET: 0x0048D96E
// FUNCTION: fn_04050
bool CPC::CEquipmentEffects::IsExist(unsigned short in_Effect)
{
	return m_map.end() != std::find_if(m_map.begin(), m_map.end(), CEquipmentEffectFinder(in_Effect));
}

// OFFSET: 0x0047F67B
// FUNCTION: fn_03762
bool CPC::CEquipmentEffects::Add(int in_Key, unsigned short in_Effect)
{
	bool isNew = false;
	std::map<int, EQUIPMENT_EFFECT>::iterator it = m_map.find(in_Key);
	if (m_map.end() != it)
	{
		it->second.count++;
	}
	else
	{
		if (!IsExist(in_Effect))
			isNew = true;
		m_map.insert(std::pair<const int, EQUIPMENT_EFFECT>(in_Key, EQUIPMENT_EFFECT(in_Effect)));
	}
	return isNew;
}

// OFFSET: 0x00484E0B
// FUNCTION: fn_03832
bool CPC::CEquipmentEffects::Remove(int in_Key, unsigned short in_Effect)
{
	bool isLast = false;
	std::map<int, EQUIPMENT_EFFECT>::iterator it = m_map.find(in_Key);
	if (it != m_map.end())
	{
		if (it->second.count > 1)
		{
			it->second.count--;
		}
		else
		{
			m_map.erase(it);
			if (!IsExist(in_Effect))
				isLast = true;
		}
	}
	return isLast;
}

// OFFSET: 0x0047F6EE
// FUNCTION: fn_03763
void CPC::AddEquipmentEffect(int in_Key, unsigned short in_Effect)
{
	if (m_equipmentEffects.Add(in_Key, in_Effect))
	{
		CVarLenPacketPtr<PACKET_ZC_EQUIPMENT_EFFECT, 100> packet;
		packet->PacketType = 0xa3b;
		packet->AID = m_characterInfo.accountID;
		packet->isOn = true;
		packet.add((unsigned char*)&in_Effect, sizeof(in_Effect));
		packet->PacketLength = (short)packet.size();
		Send(packet->PacketLength, packet);
		MultiCast(packet, packet->PacketLength);
	}
}

// OFFSET: 0x00484E67
// FUNCTION: fn_03833
void CPC::RemoveEquipmentEffect(int in_Key, unsigned short in_Effect)
{
	if (m_equipmentEffects.Remove(in_Key, in_Effect))
	{
		CVarLenPacketPtr<PACKET_ZC_EQUIPMENT_EFFECT, 100> packet;
		packet->PacketType = 0xa3b;
		packet->AID = m_characterInfo.accountID;
		packet->isOn = false;
		packet.add((unsigned char*)&in_Effect, sizeof(in_Effect));
		packet->PacketLength = (short)packet.size();
		Send(packet->PacketLength, packet);
		MultiCast(packet, packet->PacketLength);
	}
}

// OFFSET: 0x00494428
// FUNCTION: fn_04152
void CPC::OnDisableItemMove()
{
	m_isItemMovable = FALSE;
}

// OFFSET: 0x0048CD7D
// FUNCTION: fn_04025
int CPC::IsItemMovable()
{
	if (!m_pcClientUpdater.IsSendable())
		return FALSE;
	if (GetEffective(EFST_BERSERK, 0) > 0)
		return FALSE;
	if (GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return FALSE;
	if (GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x48cdbc
		return FALSE;
	if (m_fvarb_ItemMoveBlock())
		return FALSE;
	return m_itemMoveCount > 0 && m_isItemMovable;
}

// OFFSET: 0x0048D499
// FUNCTION: fn_04043
int CPC::IsPKModeON()
{
	return m_isPKModeON;
}

// OFFSET: 0x0048CEA9
// FUNCTION: fn_04029
int CPC::IsMCStoreOpen()
{
	return m_pcitemInventoryMgr.IsMCStoreOpen();
}

// OFFSET: 0x00490414
// FUNCTION: fn_04098
void CPC::NotifyMCStore(unsigned long in_AID)
{
	m_pcitemInventoryMgr.NotifyMCStore(in_AID);
}

// OFFSET: 0x00488109
// FUNCTION: fn_03896
int CPC::GetDamagedItemNum()
{
	return m_pcitemInventoryMgr.GetDamagedItemNum();
}

// OFFSET: 0x0049CACB
// FUNCTION: fn_04253
void CPC::RepairDamagedItem()
{
	m_pcitemInventoryMgr.RepairDamagedItem();
}

// OFFSET: 0x004884F6
// FUNCTION: fn_03912
int CPC::GetGDID()
{
	return m_characterInfo.GuildID;
}

// OFFSET: 0x004884E7
// FUNCTION: fn_03911
int CPC::GetEquipItemCount(ITEMID in_ITID, int& out_Count)
{
	return m_pcitemInventoryMgr.GetJustEquipItemCount(in_ITID, out_Count);
}

// OFFSET: 0x0048CEEB
// FUNCTION: fn_04032
bool CPC::IsMaxWeight(int in_ITID, int in_Count)
{
	return m_pcitemInventoryMgr.IsMaxWeight(in_ITID, in_Count);
}

// OFFSET: 0x0048CEDC
// FUNCTION: fn_04031
int CPC::IsMaxCount(int in_ITID, int in_Count)
{
	return m_pcitemInventoryMgr.CheckMaxItemCount(in_ITID, in_Count);
}

// OFFSET: 0x0048CD3E
// FUNCTION: fn_04023
int CPC::IsInventoryRemainCount(int in_ITID, int in_Count)
{
	return m_pcitemInventoryMgr.IsInventoryRemainCount(in_ITID, in_Count);
}

// OFFSET: 0x0048CEFA
// FUNCTION: fn_04033
bool CPC::IsMaxZeny(int in_Zeny)
{
	return m_characterInfo.money + in_Zeny < 0 ? true : false;
}

// OFFSET: 0x0047FF98
// FUNCTION: fn_03767
void CPC::AddGroupMember(unsigned long in_AID)
{
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == in_AID)
			return;
	}
	m_groupMember.push_back(in_AID);
}

// OFFSET: 0x00485058
// FUNCTION: fn_03836
void CPC::DeleteGroupMember(unsigned long in_AID)
{
	if (in_AID == m_characterInfo.accountID)
	{
		memset(m_characterInfo.partyID, 0, sizeof(m_characterInfo.partyID));
		ResetGroupMember();
		return;
	}
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == in_AID)
		{
			m_groupMember.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x0049E1B3
// FUNCTION: fn_04272
void CPC::ResetGroupMember()
{
	m_characterInfo.isGroupMaster = 0;
	m_characterInfo.GroupID = 0;
	m_groupMember.erase(m_groupMember.begin(), m_groupMember.end());
	if ((int)GetAccountID() != GetEffective(EFST_SOULUNITY, 2))  // 0x49e1b3: the soul unity of another player
		ResetEffective(EFST_SOULUNITY, 0);
}

// OFFSET: 0x0048D39D
// FUNCTION: fn_04039
int CPC::IsMyPartyMember(unsigned long in_AID)
{
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == in_AID)
			return 1;
	}
	return 0;
}

// OFFSET: 0x004884FD
// FUNCTION: fn_03913
unsigned long CPC::GetGroupIDIFexpShare()
{
	if (m_characterInfo.GroupExpOption == 1)
		return m_characterInfo.GroupID;
	return 0;
}

// OFFSET: 0x0049E7BD
// FUNCTION: fn_04289
void CPC::Send(int in_Len, const char* in_Buf)
{
	if (!IsSendable())
		return;
	m_lastSendTime = timeGetTime();
	m_asyncStream->Send(in_Len, in_Buf);
}

// FOLDED: fn_01344
bool CPC::IsStatusFixed() const
{
	return false;
}

// FOLDED: fn_00591
void CPC::OnMapMoved()
{
}

// OFFSET: 0x0049E7EB
// FUNCTION: fn_04290
void CPC::SendShieldInfo()
{
	const int shieldCount = (int)m_pcSkill.m_millenniumShieldList.size();
	const int vanguardCount = (int)m_pcSkill.m_forceOfVanguard.size();
#pragma pack(push, 1)
	struct SHIELD_PACKET
	{
		short PacketType;
		unsigned long AID;
		short num;
		short state;
	};
#pragma pack(pop)
	if (shieldCount <= 0 && vanguardCount <= 0)
	{
		if (GetEffective(EFST_DIMENSION2, 0) <= 0)
			return;
		SHIELD_PACKET packet = { 0 };
		packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
		packet.AID = m_characterInfo.accountID;
		packet.num = GetEffective(EFST_DIMENSION2, 1) > 0 ? 2 : 1;
		packet.state = 0;
		Send(sizeof(packet), (char*)&packet);
	}
	else
	{
		SHIELD_PACKET packet;
		packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
		packet.AID = m_characterInfo.accountID;
		packet.num = (short)(shieldCount > 0 ? shieldCount : vanguardCount);
		packet.state = 0;
		Send(sizeof(packet), (char*)&packet);
	}
}

// 0x49e78b
// OFFSET: 0x0049E78B
// FUNCTION: fn_04288
bool CPC::Send2(const unsigned char* in_pData, const int in_Len)
{
	if (!IsSendable())
		return false;
	m_lastSendTime = timeGetTime();
	return m_asyncStream->Send2(in_pData, in_Len);
}

// OFFSET: 0x00486C70
// FUNCTION: fn_03854
void CPC::ForceSend(int in_Len, char* in_Buf)
{
	m_lastSendTime = timeGetTime();
	m_asyncStream->Send(in_Len, in_Buf);
}

// OFFSET: 0x0049C715
// FUNCTION: fn_04239
void CPC::PingSend()
{
	PACKET_ZC_PING packet;
	packet.PacketType = HEADER_PING;
	packet.AID = GetAccountID();
	ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048793B
// FUNCTION: fn_03883
int CPC::GetBodyMaxItemWeight()
{
	int bonus = 0;
	switch (GetPureJob(m_characterInfo.job))
	{
	case JT_HUNTER:
	case JT_BARD:
	case JT_DANCER:
		bonus = 7000;
		break;
	case JT_MAGICIAN:
		bonus = 2000;
		break;
	case JT_BLACKSMITH:
	case JT_ALCHEMIST:
		bonus = 10000;
		break;
	case JT_ACOLYTE:
	case JT_THIEF:
	case JT_WIZARD:
	case JT_ASSASSIN:
	case JT_SAGE:
	case JT_ROGUE:
	case JT_LINKER:
		bonus = 4000;
		break;
	case JT_RUNE_KNIGHT:
	case JT_ROYAL_GUARD:
		bonus = 15000;
		break;
	case JT_MECHANIC:
		bonus = 18000;
		break;
	case JT_RANGER:
	case JT_GUILLOTINE_CROSS:
	case JT_MINSTREL:
	case JT_WANDERER:
	case JT_GENETIC:
		bonus = 12000;
		break;
	case JT_SWORDMAN:
	case JT_MERCHANT:
	case JT_KNIGHT:
	case JT_CRUSADER:
	case JT_GUNSLINGER:
	case JT_TAEKWON:
	case JT_STAR:
	case JT_SHADOW_CHASER:
	case JT_REBELLION:
	case JT_STAR_EMPEROR:
	case JT_SOUL_REAPER:
		bonus = 8000;
		break;
	case JT_ARCHER:
	case JT_PRIEST:
	case JT_MONK:
	case JT_NINJA:
	case JT_KAGEROU:
	case JT_OBORO:
		bonus = 6000;
		break;
	case JT_WARLOCK:
	case JT_ARCHBISHOP:
	case JT_SORCERER:
	case JT_SURA:
		bonus = 10000;
		break;
	}
	return m_characterInfo.Str * 300 + 20000 + m_pcSkill.GetPlusItemWeight() + bonus;
}

// OFFSET: 0x00487AB8
// FUNCTION: fn_03886
int CPC::GetCartMaxItemWeight()
{
	return GetEffective(EFST_GN_REMODELING_CART, 2) + 80000;
}

// OFFSET: 0x0048D4A0
// FUNCTION: fn_04044
int CPC::IsPetActive()
{
	return m_myPetID != 0;
}

// OFFSET: 0x004878CC
// FUNCTION: fn_03878
int CPC::GetAttackedMotionTime()
{
	int time = (200 - GetAgiValue()) * 4;
	if (time < 400)
		time = 400;
	return time;
}

// OFFSET: 0x0048CE4F
// FUNCTION: fn_04028
int CPC::IsLucky()
{
	int value = (int)(m_characterInfo.tolerFactor * (float)(GetLukValue() + 10) + (float)m_fvars_PerfectDodge());
	return GetServerRandom(0, 20000) % 1000 < (value > 1000 ? 1000 : value);  // 0x48ce4f
}

// OFFSET: 0x00487CD7
// FUNCTION: fn_03892
short CPC::GetCriticalSuccessValue()
{
	return m_characterInfo.criPercent / 10 + 1 + GetEffective(EFST_EXPLOSIONSPIRITS, 0) / 10 + GetLukValue() / 3;
}

// OFFSET: 0x0049443F
// FUNCTION: fn_04154
void CPC::OnDlgWrite(int in_NAID)
{
	PACKET_ZC_OPEN_EDITDLG packet;
	packet.PacketType = HEADER_ZC_OPEN_EDITDLG;
	packet.NAID = in_NAID;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00494462
// FUNCTION: fn_04155
void CPC::OnOpenDialogWriteStr(unsigned long in_NAID)
{
	PACKET_ZC_OPEN_EDITDLGSTR packet;
	packet.PacketType = HEADER_ZC_OPEN_EDITDLGSTR;
	packet.NAID = in_NAID;
	Send(sizeof(packet), (char*)&packet);
}

// FOLDED: fn_01372
void CPC::OnReqSeCashTabCode(int in_TabCode)
{
}

// FOLDED: fn_00632
void CPC::OnUnknownMsg43(int, __int64)
{
}

// FOLDED: fn_00632
void CPC::OnUnknownMsg47(int, int, int)
{
}

// FOLDED: fn_00632
void CPC::OnUnknownMsg95(int, int, int)
{
}

// FOLDED: fn_04155
void CPC::OnDlgWriteStr(unsigned long in_NAID)
{
	PACKET_ZC_OPEN_EDITDLGSTR packet;
	packet.PacketType = HEADER_ZC_OPEN_EDITDLGSTR;
	packet.NAID = in_NAID;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004989A9
// FUNCTION: fn_04210
void CPC::OnShowImage(int in_Type, int in_Image)
{
	PACKET_ZC_SHOW_IMAGE2 packet;
	packet.PacketType = HEADER_ZC_SHOW_IMAGE2;
	packet.type = in_Type;
	strncpy(packet.imageName, (const char*)in_Image, sizeof(packet.imageName));
	packet.imageName[sizeof(packet.imageName) - 1] = '\0';
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049F13C
// FUNCTION: fn_04315
void CPC::SetBodyState(short in_State)
{
	int state = in_State;
	if (m_characterPInfo.bodyState == state)
		return;
	ResetBodyStateImpl(m_characterPInfo.bodyState);
	if (in_State >= 1 && in_State <= 2)
		ResetEffective(EFST_LEXAETERNA, 0);
	if (GetEffective(EFST_BDPLAYING, 0) != 0 && (in_State == 1 || in_State == 2 || in_State == 3))
	{
		unsigned long partnerAID = m_pcSkill.m_partnerAID;
		OnMsg(NULL, this, CM_PLAYSKILL_CANCEL, 0, 0, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(NULL, partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0 , MSGpar::CVar());
	}
	m_characterPInfo.bodyState = state;
	SetBodyStateImpl(state);
	MultiCastStateInfo();
}

// OFFSET: 0x0048FF96
// FUNCTION: fn_04089
void CPC::NotifyDeleteItemFromBody(unsigned short in_Index, short in_Count, short in_Reason)
{
	PACKET_ZC_DELETE_ITEM_FROM_BODY packet;
	packet.PacketType = HEADER_ZC_DELETE_ITEM_FROM_BODY;
	packet.DeleteType = in_Reason;
	packet.Index = in_Index;
	packet.Count = in_Count;
	Send(sizeof(packet), (char*)&packet);
	m_pcitemInventoryMgr.RefreshItemWeight();
}

// OFFSET: 0x0048C969
// FUNCTION: fn_04012
int CPC::IsDamageMotionPossible()
{
	unsigned long time = m_characterTimeInfo.DamageNoMotionTime;
	if (time == 0)
		return 1;
	if (time == 9999 || timeGetTime() < m_characterTimeInfo.DamageNoMotionTime)
		return 0;
	m_characterTimeInfo.DamageNoMotionTime = 0;
	return 1;
}

// OFFSET: 0x004945C6
// FUNCTION: fn_04161
void CPC::OnGRIDUpdate(int in_Size, int in_Msg)
{
	m_characterInfo.GroupID = *(int*)(in_Msg + 6);
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_GROUPINFO_CHANGE, *(int*)(in_Msg + 10), 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00493555
// FUNCTION: fn_04138
void CPC::OnChatParty(int in_AID, int in_Length, int in_Text)
{
	PACKET_ZC_NOTIFY_CHAT_PARTY packet;
	packet.PacketType = HEADER_ZC_NOTIFY_CHAT_PARTY;
	packet.AID = in_AID;
	packet.PacketLength = in_Length + sizeof(packet);
	Send(sizeof(packet), (char*)&packet);
	Send(in_Length, (char*)in_Text);
}

// OFFSET: 0x0048FB74
// FUNCTION: fn_04079
void CPC::MultiCastMVP()
{
	PACKET_ZC_MVP packet;
	packet.PacketType = HEADER_ZC_MVP;
	packet.AID = m_characterInfo.accountID;
	ForceSend(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x004A04A1
// FUNCTION: fn_04352
void CPC::OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var)
{
	OnThirdJobSkillAttackToCharacter(in_SKID, in_TargetAID, in_pMsg, static_cast<int>(in_Var));
}

// OFFSET: 0x004A04AA
// FUNCTION: fn_04353
void CPC::OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var)
{
	OnThirdJobSkillOperateToCharacter(in_SKID, in_TargetAID, in_pMsg, static_cast<int>(in_Var));
}

// OFFSET: 0x004A04D5
// FUNCTION: fn_04355
void CPC::SkillUseAck(unsigned short in_SKID, unsigned short in_NUM, bool in_bResult, unsigned char in_Cause)
{
	if (in_Cause == 70)
		return;
	PACKET_ZC_ACK_TOUSESKILL packet;
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = in_SKID;
	packet.NUM = in_NUM;
	packet.result = in_bResult;
	packet.cause = in_Cause;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048C633
// FUNCTION: fn_04004
int CPC::IsAvoidable(int in_Race, int in_Class, int in_Level)
{
	return IsAvoidableImpl(in_Race, in_Class, true);
}

// OFFSET: 0x0048C789
// FUNCTION: fn_04007
int CPC::IsBadGuy()
{
	if (IsSetting(1) && m_characterInfo.honor < 0)
		return 1;
	return 0;
}

// OFFSET: 0x0048FED5
// FUNCTION: fn_04086
void CPC::NotifyArrowEquiped(unsigned short in_Index)
{
	PACKET_ZC_EQUIP_ARROW packet;
	packet.PacketType = HEADER_ZC_EQUIP_ARROW;
	packet.index = in_Index;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048FEB1
// FUNCTION: fn_04085
void CPC::NotifyActionFailure(unsigned long in_ErrorCode)
{
	PACKET_ZC_ACTION_FAILURE packet;
	packet.PacketType = HEADER_ZC_ACTION_FAILURE;
	packet.errorCode = (short)in_ErrorCode;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048B9B5
// FUNCTION: fn_03989
void CPC::HealStatus(int in_Flag)
{
	if ((in_Flag & 8) && GetEffective(EFST_ILLUSION, 0))
		ResetEffective(EFST_ILLUSION, 0);
	if (GetHealthState() != 0 && (in_Flag & GetHealthState()))
		ResetHealthState(in_Flag);
}

// OFFSET: 0x00498D0C
// FUNCTION: fn_04215
void CPC::OnStarPlaceRemember(int in_Index, int in_Unused1, int in_Unused2)
{
	if (m_mapRes != NULL)
	m_pcSkill.UpdateStarPlace(m_characterInfo.mapName, in_Index);
}

// OFFSET: 0x00497EED
// FUNCTION: fn_04191
void CPC::OnPlusAttRangeOnVulture(int in_SKID, int in_TargetID, int in_Range)
{
	m_characterInfo.plusAttRange = in_Range;
	NotifyAttackRange();
}

// OFFSET: 0x0048B2EF
// FUNCTION: fn_03972
int CPC::GetSpeed()
{
	int speed = m_characterInfo.plusCartspeed + m_characterInfo.speed;
	if (m_characterTimeInfo.SpeedMount != 100)
		speed = m_characterTimeInfo.SpeedMount * speed / 100;
	if (GetEffective(EFST_STEELBODY, 0))
		speed = 200;
	if (GetEffective(EFST_DEFENDER, 0) && speed < 200)
		speed = 200;
	if (m_characterTimeInfo.ChangeSpeedTime != 0 && m_characterTimeInfo.ChangeSpeed != 0)
		speed = (int)(speed * AEGIS_F7(100.0) / m_characterTimeInfo.ChangeSpeed);
	return speed;
}

// OFFSET: 0x00487CC8
// FUNCTION: fn_03891
int CPC::GetCountOfMyNameItem(int in_GID)
{
	return m_pcitemInventoryMgr.GetCountItemOfMyGID(in_GID);
}

// OFFSET: 0x004944ED
// FUNCTION: fn_04159
void CPC::OnFailureOfItemRef(int in_Loc)
{
	m_pcitemInventoryMgr.DestoryItemOnRefining(in_Loc);
}

// OFFSET: 0x00498E18
// FUNCTION: fn_04217
void CPC::OnSuccessOfItemRef(int in_Loc)
{
	m_pcitemInventoryMgr.UpgradeRefiningLevel(in_Loc, 1);
}

// OFFSET: 0x004A0A14
// FUNCTION: fn_04360
int CPC::SuccessRandomRefItem(int in_Loc, int in_Level)
{
	m_pcitemInventoryMgr.UpgradeRefiningLevel(in_Loc, in_Level);
	return 1;
}

// OFFSET: 0x0049D2AE
// FUNCTION: fn_04259
void CPC::ReqItemCompositionList(short in_CardIndex)
{
	m_pcitemInventoryMgr.ReqItemCompositionList(in_CardIndex);
	m_lastCardIndex = in_CardIndex;
}

// OFFSET: 0x00497981
// FUNCTION: fn_04182
void CPC::OnNotifyItemInfoInMCStore(int in_AID)
{
	m_pcitemInventoryMgr.NotifyItemInfoInMCStore(in_AID);
}

// OFFSET: 0x0049C8AB
// FUNCTION: fn_04244
void CPC::PurchaseItemFromMCStore(unsigned long in_AID, int in_Length, char* in_Buf, unsigned long in_UniqueID)
{
	m_pcitemInventoryMgr.PurchaseItemFromMCStore(in_AID, in_Length, in_Buf, in_UniqueID);
}

void CPC::SetLastOpenMailName(char* in_Name)
{
	memcpy_s(m_characterInfo.LastOpenMailFromName, sizeof(m_characterInfo.LastOpenMailFromName), in_Name, 24);
}

// OFFSET: 0x00493168
// FUNCTION: fn_04132
void CPC::OnChangePalette(int in_Type, int in_Value)
{
	switch (in_Type)
	{
	case 0:
		UpdateParameterValue(VAR_HEADPALETTE, in_Value);
		break;
	case 1:
		UpdateParameterValue(VAR_BODYPALETTE, in_Value);
		break;
	case 2:
		UpdateParameterValue(VAR_HEAD, in_Value);
		break;
	case 3:
		UpdateParameterValue(209, in_Value);  // the body style
		break;
	default:
		UpdateParameterValue(VAR_HEADPALETTE, in_Value);
		break;
	}
}

// OFFSET: 0x0048028C
// FUNCTION: fn_03774
void CPC::ApplyHealSkillPercent(__int64& io_Amount)
{
	int percent = m_pcBattle.m_optionInfo.healSkillPercent;
	if (percent != 0)
		io_Amount = io_Amount * percent / 100 + io_Amount;
}

// OFFSET: 0x0048022C
// FUNCTION: fn_03772
void CPC::AddTouchNPCList(unsigned long in_AID)
{
	m_touchNPCList.push_back(in_AID);
}

// OFFSET: 0x0048C950
// FUNCTION: fn_04011
int CPC::IsCrazyKiller()
{
	if (!IsSetting(2))
		return 0;
	return m_PKInfo.isCrazyKiller;
}

// OFFSET: 0x0048CBF5
// FUNCTION: fn_04019
int CPC::IsGiveExpToCrazyKiller()
{
	if (IsSetting(2) && m_PKInfo.expireTimeCheck == 0)
		return 1;
	return 0;
}

// OFFSET: 0x00482925
// FUNCTION: fn_03807
void CPC::CheckCommandQueue()
{
	std::vector<COMMAND_QUEUE> commands;
	int count = 0;
	std::list<COMMAND_QUEUE>::iterator iter = m_commandQueue.begin();
	while (iter != m_commandQueue.end())
	{
		COMMAND_QUEUE& command = *iter;
		if (command.executionTime == 0)
		{
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(iter);
			iter = next;
		}
		else if (command.executionTime <= timeGetTime())
		{
			commands.push_back(command);
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(iter);
			iter = next;
			if (++count > 5)
				break;
		}
		else
		{
			++iter;
		}
	}
	for (std::vector<COMMAND_QUEUE>::iterator it = commands.begin(); it != commands.end(); ++it)
		DispatchCommand((int)&*it);
}

// OFFSET: 0x00487245
// FUNCTION: fn_03872
double CPC::GetAttackDistance()
{
	if (0 < m_pcSkill.GetSkillLevel(SKID_SU_SOULATTACK, 0))  // 0x487245
	{
		static CSkillTypeInfo* cpSK_SU_SOULATTACK = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_SOULATTACK);
		return cpSK_SU_SOULATTACK->GetAttackRange(1);
	}
	double distance = (double)m_pcitemInventoryMgr.GetAttackDistance();
	CITP* weapon = m_pcitemInventoryMgr.GetITPEquipedWeapon();
	if (weapon != NULL && (weapon->GetClass() == WEAPONTYPE_BOW || weapon->GetType() == TYPE_GUN))
		distance += GetPlusAttRange();
	return distance;
}

// OFFSET: 0x0048BA7F
// FUNCTION: fn_03991
void CPC::InformAttFailureForDistance(unsigned long in_TargetAID, short in_xPos, short in_yPos)
{
	PACKET_ZC_ATTACK_FAILURE_FOR_DISTANCE packet;
	packet.PacketType = HEADER_ZC_ATTACK_FAILURE_FOR_DISTANCE;
	packet.targetAID = in_TargetAID;
	packet.currentAttRange = (short)GetAttackDistance();
	packet.targetXPos = in_xPos;
	packet.targetYPos = in_yPos;
	packet.xPos = (short)m_pathInfo.m_moveInfo.xPos;
	packet.yPos = (short)m_pathInfo.m_moveInfo.yPos;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048FEF9
// FUNCTION: fn_04087
void CPC::NotifyAttackRange()
{
	PACKET_ZC_ATTACK_RANGE packet;
	packet.PacketType = HEADER_ZC_ATTACK_RANGE;
	packet.currentAttRange = (short)GetAttackDistance();
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004822EA
// FUNCTION: fn_03803
void CPC::ChangePKMode(bool in_bOn)
{
	if (in_bOn)
	{
		m_isPKModeON = in_bOn;
		MultiCastStateInfo();
		return;
	}
	if (SearchCommand(PKMODE_OFF_IN) == NULL)
	{
		COMMAND_QUEUE command;
		command.commandID = PKMODE_OFF_IN;
		command.executionTime = timeGetTime() + 15000;
		command.sender = m_characterInfo.accountID;
		InsertCommand(&command);
	}
}

// OFFSET: 0x0048C58A
// FUNCTION: fn_04003
int CPC::IsAttackableRange(CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL)
		return 0;
	int xPos;
	int yPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	double range = GetAttackDistance() + 2.0;
	range = InstanceCBigMonster()->GetRadius(in_cpTarget) + range;
	int dy = m_pathInfo.m_moveInfo.yPos - yPos;
	int dx = m_pathInfo.m_moveInfo.xPos - xPos;
	if (sqrt((double)(dx * dx + dy * dy)) <= range)
		return 1;
	return 0;
}

// OFFSET: 0x0047F793
// FUNCTION: fn_03764
int CPC::AddExWhisperList(const char* in_Name)
{
	if (m_whisperExRegister.size() > 20)
		return 0;
	std::string name(in_Name);
	m_whisperExRegister[std::move(name)] = 1;
	return 1;
}

// OFFSET: 0x00484F0C
// FUNCTION: fn_03834
int CPC::DeleteExWhisperList(const char* in_Name)
{
	std::map<std::string, unsigned long>::iterator iter;
	if ((iter = m_whisperExRegister.find(in_Name)) != m_whisperExRegister.end())
	{
		m_whisperExRegister.erase(iter);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004A0415
// FUNCTION: fn_04349
void CPC::SettingWhisperState(int in_State)
{
	if (in_State != 0)
	{
		m_characterInfo.isWhisperAcceptable = in_State;
		m_whisperExRegister.erase(m_whisperExRegister.begin(), m_whisperExRegister.end());
	}
	else
		m_characterInfo.isWhisperAcceptable = 0;
}

// OFFSET: 0x0049E61B
// FUNCTION: fn_04284
int CPC::SearchWhisperList(const char* in_Name)
{
	std::map<std::string, unsigned long>::iterator iter;
	if ((iter = m_whisperExRegister.find(in_Name)) == m_whisperExRegister.end())
		return 0;
	return 1;
}

// OFFSET: 0x0048B945
// FUNCTION: fn_03988
void CPC::GetWhisperList(int& out_Length, char* out_Buf, int in_Unused)
{
	out_Length = 0;
	for (std::map<std::string, unsigned long>::const_iterator iter = m_whisperExRegister.begin();
		iter != m_whisperExRegister.end(); ++iter)
	{
		memcpy_s(out_Buf + out_Length, in_Unused - out_Length, iter->first.c_str(), 24);
		out_Length += 24;
		if (out_Length > 320)
		{
			m_whisperExRegister.erase(iter, m_whisperExRegister.end());
			return;
		}
	}
}

// OFFSET: 0x0048C17C
// FUNCTION: fn_03995
void CPC::InitEnemyInfo()
{
	m_enemyInfo.erase(m_enemyInfo.begin(), m_enemyInfo.end());
}

// OFFSET: 0x0048C2D4
// FUNCTION: fn_03999
void CPC::InsertEnemyInfo(ENEMY_INFO* in_Info)
{
	ENEMY_INFO* info = SearchEnemyInfo(in_Info->AID);
	if (info != NULL)
	{
		info->attackinglastTime = timeGetTime();
		UpdateEnemyInfo();
		return;
	}
	in_Info->attackinglastTime = timeGetTime();
	m_enemyInfo.push_back(*in_Info);
	UpdateEnemyInfo();
}

// OFFSET: 0x004A0F74
// FUNCTION: fn_04367
void CPC::UpdateEnemyInfo()
{
	unsigned long now = timeGetTime();
	std::vector<ENEMY_INFO>::iterator iter = m_enemyInfo.begin();
	while (iter != m_enemyInfo.end())
	{
		if (iter->attackinglastTime + 1800 < now)
			iter = m_enemyInfo.erase(iter);
		else
			++iter;
	}
}

// OFFSET: 0x0049E5D9
// FUNCTION: fn_04282
ENEMY_INFO* CPC::SearchEnemyInfo(unsigned long in_AID)
{
	for (std::vector<ENEMY_INFO>::iterator iter = m_enemyInfo.begin(); iter != m_enemyInfo.end(); ++iter)
	{
		if (iter->AID == in_AID)
			return &*iter;
	}
	return NULL;
}

// OFFSET: 0x00491DBE
// FUNCTION: fn_04122
void CPC::OnCM_KNOCKBACK(int in_xPos, int in_yPos, int in_Flag, bool in_bNotify)
{
	if (IsPushable(in_Flag))
		OnMoveStop(in_xPos, in_yPos, in_Flag, in_bNotify);
}

// OFFSET: 0x00504DC3
// FUNCTION: fn_05731
bool CPC::IsPushable(int in_Flag)
{
	if (m_pcBattle.m_optionInfo.neverKnockBack > 0 && !(in_Flag & 0x10))
		return false;
	if (m_mapRes == NULL)
		return false;
	if (IsItPossible(29) == 1 && !(in_Flag & 2))
		return false;
	if (GetState() == CHARACTER_STATE_DEAD)
		return false;
	return true;
}

// OFFSET: 0x0049C73E
// FUNCTION: fn_04240
void CPC::OnProcessEffectATK(CCharacter* in_cpTarget, int in_damage, int in_isRangeAttack, int in_flag, int in_unknown)
{
	if (m_mapRes != NULL)
		m_pcBattle.ProcessEffect_ATK(in_cpTarget, in_damage, in_isRangeAttack, in_flag, in_unknown);
}

// OFFSET: 0x0049E5A6
// FUNCTION: fn_04280
void CPC::ScriptTimeClear()
{
	m_scriptTimeMap.clear();
}

// OFFSET: 0x004A0288
// FUNCTION: fn_04341
void CPC::SetScriptTime(int in_ID)
{
	m_scriptTimeMap.erase(in_ID);
	m_scriptTimeMap.insert(std::map<int, unsigned long>::value_type(in_ID, timeGetTime()));
}

// OFFSET: 0x0048B2AC
// FUNCTION: fn_03970
int CPC::GetScriptTime(int in_ID)
{
	std::map<int, unsigned long>::iterator iter;
	iter = m_scriptTimeMap.find(in_ID);
	if (iter != m_scriptTimeMap.end())
		return iter->second;
	return -1;
}

// OFFSET: 0x00488BE7
// FUNCTION: fn_03935
int CPC::GetMaxHP()
{
	const int clevel = m_characterInfo.clevel;
	int base = g_maxHpSp.GetHp2(GetJob(), clevel);
	if (m_characterInfo.job == JT_TAEKWON && m_characterInfo.clevel >= 90
		&& (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		base *= 3;
	__int64 value = m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_VIT) + GetVitValue() * base / 100 + m_characterInfo.plusMaxHP + base;
	// 0x488be7: in 64 bits, and skill 267 has no part in it any more
	int percent = m_characterInfo.MHP_Percent;
	percent += m_charBuff2.GetParameterValue(VAR_MAXHPPERCENT);
	value = (__int64)(value * percent / 100.0);
	if (value <= 0)
		value = 1;
	return (int)value;
}

// OFFSET: 0x00488D24
// FUNCTION: fn_03936
short CPC::GetMaxSP()
{
	const int clevel = m_characterInfo.clevel;
	int base = g_maxHpSp.GetSp2(GetJob(), clevel);
	if (m_characterInfo.job == JT_TAEKWON && m_characterInfo.clevel >= 90
		&& (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		base *= 3;
	int value = m_pcitemInventoryMgr.GetStatusValueOfEquipedItem(VAR_INT) + GetIntValue() * base / 100 + m_characterInfo.plusMaxSP + base;
	return value * m_characterInfo.MSP_Percent / 100;  // 0x488d24
}

// OFFSET: 0x0048CCAE
// FUNCTION: fn_04021
int CPC::IsGuildMaster(int in_GDID)
{
	CGuild* guild = g_ZGuildMgr.SearchGuild(in_GDID);
	if (guild == NULL)
		return 0;
	return guild->IsMaster(GetCharacterID());
}

// OFFSET: 0x0048C33B
// FUNCTION: fn_04001
int CPC::IsAlly(unsigned long in_GDID)
{
	if (in_GDID != 0 && m_characterInfo.GuildID != 0)
	{
		CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
		if (guild != NULL)
			return guild->FindAllyGuild(in_GDID);
	}
	return 0;
}

// OFFSET: 0x0048D34F
// FUNCTION: fn_04038
int CPC::IsMyGuildMember(CCharacter* in_ch, int in_bAlly)
{
	if (m_characterInfo.GuildID != 0)
	{
		int GDID = 0;
		in_ch->GetParameterValue(VAR_GDID, GDID);
		if (m_characterInfo.GuildID == GDID)
			return 1;
		if (in_bAlly != 0 && IsAlly(GDID) != 0)
			return 1;
	}
	return 0;
}

// OFFSET: 0x00488510
// FUNCTION: fn_03914
char* CPC::GetGuildName()
{
	if (m_characterInfo.GuildID == 0)
		return NULL;
	CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild != NULL)
		return guild->GetGuildName();
	return NULL;
}

// OFFSET: 0x00487ACD
// FUNCTION: fn_03887
int CPC::GetCategoryFirstJob()
{
	int job = m_characterInfo.job;
	switch (job)
	{
	case JT_SWORDMAN: case JT_KNIGHT: case JT_CRUSADER: case JT_SWORDMAN_H: case JT_KNIGHT_H: case JT_CRUSADER_H: case JT_SWORDMAN_B: case JT_KNIGHT_B:
	case JT_CRUSADER_B: case JT_RUNE_KNIGHT: case JT_RUNE_KNIGHT_H: case JT_ROYAL_GUARD: case JT_ROYAL_GUARD_H: case JT_RUNE_KNIGHT_B: case JT_ROYAL_GUARD_B: case JT_DRAGON_KNIGHT: case JT_IMPERIAL_GUARD:
		return JT_SWORDMAN;
	case JT_MAGICIAN: case JT_WIZARD: case JT_SAGE: case JT_MAGICIAN_H: case JT_WIZARD_H: case JT_SAGE_H: case JT_MAGICIAN_B: case JT_WIZARD_B:
	case JT_SAGE_B: case JT_WARLOCK: case JT_WARLOCK_H: case JT_SORCERER: case JT_SORCERER_H: case JT_WARLOCK_B: case JT_SORCERER_B: case JT_ARCH_MAGE: case JT_ELEMENTAL_MASTER:
		return JT_MAGICIAN;
	case JT_ARCHER: case JT_HUNTER: case JT_BARD: case JT_DANCER: case JT_ARCHER_H: case JT_HUNTER_H: case JT_BARD_H: case JT_DANCER_H:
	case JT_ARCHER_B: case JT_HUNTER_B: case JT_BARD_B: case JT_DANCER_B: case JT_RANGER: case JT_RANGER_H: case JT_MINSTREL: case JT_WANDERER:
	case JT_MINSTREL_H: case JT_WANDERER_H: case JT_RANGER_B: case JT_MINSTREL_B: case JT_WANDERER_B: case JT_WINDHAWK: case JT_TROUBADOUR: case JT_TROUVERE:
		return JT_ARCHER;
	case JT_ACOLYTE: case JT_PRIEST: case JT_MONK: case JT_ACOLYTE_H: case JT_PRIEST_H: case JT_MONK_H: case JT_ACOLYTE_B: case JT_PRIEST_B:
	case JT_MONK_B: case JT_ARCHBISHOP: case JT_ARCHBISHOP_H: case JT_SURA: case JT_SURA_H: case JT_ARCHBISHOP_B: case JT_SURA_B: case JT_CARDINAL: case JT_INQUISITOR:
		return JT_ACOLYTE;
	case JT_MERCHANT: case JT_BLACKSMITH: case JT_ALCHEMIST: case JT_MERCHANT_H: case JT_BLACKSMITH_H: case JT_ALCHEMIST_H: case JT_MERCHANT_B: case JT_BLACKSMITH_B:
	case JT_ALCHEMIST_B: case JT_MECHANIC: case JT_MECHANIC_H: case JT_GENETIC: case JT_GENETIC_H: case JT_MECHANIC_B: case JT_GENETIC_B: case JT_MEISTER: case JT_BIOLO:
		return JT_MERCHANT;
	case JT_THIEF: case JT_ASSASSIN: case JT_ROGUE: case JT_THIEF_H: case JT_ASSASSIN_H: case JT_ROGUE_H: case JT_THIEF_B: case JT_ASSASSIN_B:
	case JT_ROGUE_B: case JT_GUILLOTINE_CROSS: case JT_GUILLOTINE_CROSS_H: case JT_SHADOW_CHASER: case JT_SHADOW_CHASER_H: case JT_GUILLOTINE_CROSS_B: case JT_SHADOW_CHASER_B: case JT_SHADOW_CROSS: case JT_ABYSS_CHASER:
		return JT_THIEF;
	case JT_TAEKWON: case JT_STAR: case JT_STAR2: case JT_LINKER: case JT_TAEKWON_B: case JT_STAR_B: case JT_LINKER_B: case JT_STAR_EMPEROR: case JT_SOUL_REAPER: case JT_STAR_EMPEROR_B: case JT_SOUL_REAPER_B:
		return JT_TAEKWON;
	// 0x487acd: the babies of the expanded classes count with them
	case JT_NINJA: case JT_KAGEROU: case JT_OBORO: case JT_NINJA_B: case JT_KAGEROU_B: case JT_OBORO_B:
		return JT_NINJA;
	case JT_GUNSLINGER: case JT_REBELLION: case JT_GUNSLINGER_B: case JT_REBELLION_B:
		return JT_GUNSLINGER;
	case JT_DO_SUMMONER: case JT_DO_SUMMONER_B:
		return JT_DO_SUMMONER;
	}
	return 0;
}

// 0x48ab55: with the babies of the expanded jobs; name ours
// OFFSET: 0x0048AB55
// FUNCTION: fn_03956
int GetPlayer3rdJobCategory(int job)
{
	switch (job)
	{
	case JT_NOVICE: case JT_NOVICE_H: case JT_NOVICE_B:
		return JT_NOVICE;
	case JT_SWORDMAN: case JT_SWORDMAN_H: case JT_SWORDMAN_B:
		return JT_SWORDMAN;
	case JT_MAGICIAN: case JT_MAGICIAN_H: case JT_MAGICIAN_B:
		return JT_MAGICIAN;
	case JT_ARCHER: case JT_ARCHER_H: case JT_ARCHER_B:
		return JT_ARCHER;
	case JT_ACOLYTE: case JT_ACOLYTE_H: case JT_ACOLYTE_B:
		return JT_ACOLYTE;
	case JT_MERCHANT: case JT_MERCHANT_H: case JT_MERCHANT_B:
		return JT_MERCHANT;
	case JT_THIEF: case JT_THIEF_H: case JT_THIEF_B:
		return JT_THIEF;
	case JT_KNIGHT: case JT_KNIGHT_H: case JT_KNIGHT_B:
		return JT_KNIGHT;
	case JT_PRIEST: case JT_PRIEST_H: case JT_PRIEST_B:
		return JT_PRIEST;
	case JT_WIZARD: case JT_WIZARD_H: case JT_WIZARD_B:
		return JT_WIZARD;
	case JT_BLACKSMITH: case JT_BLACKSMITH_H: case JT_BLACKSMITH_B:
		return JT_BLACKSMITH;
	case JT_HUNTER: case JT_HUNTER_H: case JT_HUNTER_B:
		return JT_HUNTER;
	case JT_ASSASSIN: case JT_ASSASSIN_H: case JT_ASSASSIN_B:
		return JT_ASSASSIN;
	case JT_CRUSADER: case JT_CRUSADER_H: case JT_CRUSADER_B:
		return JT_CRUSADER;
	case JT_MONK: case JT_MONK_H: case JT_MONK_B:
		return JT_MONK;
	case JT_SAGE: case JT_SAGE_H: case JT_SAGE_B:
		return JT_SAGE;
	case JT_ROGUE: case JT_ROGUE_H: case JT_ROGUE_B:
		return JT_ROGUE;
	case JT_ALCHEMIST: case JT_ALCHEMIST_H: case JT_ALCHEMIST_B:
		return JT_ALCHEMIST;
	case JT_BARD: case JT_BARD_H: case JT_BARD_B:
		return JT_BARD;
	case JT_DANCER: case JT_DANCER_H: case JT_DANCER_B:
		return JT_DANCER;
	case JT_SUPERNOVICE: case JT_SUPERNOVICE_B: case JT_SUPERNOVICE2: case JT_SUPERNOVICE2_B:
		return JT_SUPERNOVICE;
	case JT_NINJA: case JT_KAGEROU: case JT_OBORO: case JT_NINJA_B: case JT_KAGEROU_B: case JT_OBORO_B:
		return JT_NINJA;
	case JT_GUNSLINGER: case JT_REBELLION: case JT_GUNSLINGER_B: case JT_REBELLION_B:
		return JT_GUNSLINGER;
	case JT_TAEKWON: case JT_TAEKWON_B:
		return JT_TAEKWON;
	case JT_STAR: case JT_STAR_B:
		return JT_STAR;
	case JT_LINKER: case JT_LINKER_B:
		return JT_LINKER;
	case JT_STAR_EMPEROR: case JT_STAR_EMPEROR_B:
		return JT_STAR_EMPEROR;
	case JT_SOUL_REAPER: case JT_SOUL_REAPER_B:
		return JT_SOUL_REAPER;
	case JT_RUNE_KNIGHT: case JT_RUNE_KNIGHT_H: case JT_RUNE_KNIGHT_B:
		return JT_RUNE_KNIGHT;
	case JT_ARCHBISHOP: case JT_ARCHBISHOP_H: case JT_ARCHBISHOP_B:
		return JT_ARCHBISHOP;
	case JT_WARLOCK: case JT_WARLOCK_H: case JT_WARLOCK_B:
		return JT_WARLOCK;
	case JT_MECHANIC: case JT_MECHANIC_H: case JT_MECHANIC_B:
		return JT_MECHANIC;
	case JT_RANGER: case JT_RANGER_H: case JT_RANGER_B:
		return JT_RANGER;
	case JT_GUILLOTINE_CROSS: case JT_GUILLOTINE_CROSS_H: case JT_GUILLOTINE_CROSS_B:
		return JT_GUILLOTINE_CROSS;
	case JT_ROYAL_GUARD: case JT_ROYAL_GUARD_H: case JT_ROYAL_GUARD_B:
		return JT_ROYAL_GUARD;
	case JT_SURA: case JT_SURA_H: case JT_SURA_B:
		return JT_SURA;
	case JT_SORCERER: case JT_SORCERER_H: case JT_SORCERER_B:
		return JT_SORCERER;
	case JT_SHADOW_CHASER: case JT_SHADOW_CHASER_H: case JT_SHADOW_CHASER_B:
		return JT_SHADOW_CHASER;
	case JT_GENETIC: case JT_GENETIC_H: case JT_GENETIC_B:
		return JT_GENETIC;
	case JT_MINSTREL: case JT_MINSTREL_H: case JT_MINSTREL_B:
		return JT_MINSTREL;
	case JT_WANDERER: case JT_WANDERER_H: case JT_WANDERER_B:
		return JT_WANDERER;
	case JT_DO_SUMMONER: case JT_DO_SUMMONER_B:
		return JT_DO_SUMMONER;
	}
	return job;
}

// OFFSET: 0x00487CB8
// FUNCTION: fn_03889
int CPC::GetCategoryThirdJob(const int in_Job)
{
	return GetPlayer3rdJobCategory(in_Job);
}

// OFFSET: 0x004801AA
// FUNCTION: fn_03770
inline int CharacterInfo::AddMoney(int in_Money)
{
	if (money < 0)
		money = 0;
	if (in_Money >= 0)
	{
		if (money + in_Money >= 0)
			money = money + in_Money;
		else
			money = 0x7fffffff;
	}
	else if (money + in_Money < 0)
		money = 0;
	else
		return money = money + in_Money;
	return money;
}

// OFFSET: 0x0048514E
// FUNCTION: fn_03838
void CPC::DeleteMoney(int in_Money)
{
	m_characterInfo.AddMoney(-in_Money);
	if (in_Money > 0)
		NotifyParameter(VAR_MONEY, 0);
}
// OFFSET: 0x0048C314
// FUNCTION: fn_04000
bool CPC::IsAddableMoney(__int64 in_Money)
{
	if ((unsigned __int64)(m_characterInfo.money + in_Money) <= 0x7fffffff)
		return true;
	return false;
}

// OFFSET: 0x0048013B
// FUNCTION: fn_03769
void CPC::AddMoney(int in_Money)
{
	if (m_PersonalInfo.isPCBang == 1 && g_ForeignCode == 2 && m_PersonalInfo.PremiumType == 0
		&& m_characterInfo.money >= 50000)
		return;
	m_characterInfo.AddMoney(in_Money);
	NotifyParameter(VAR_MONEY, 0);
	if (in_Money > 0)
		UpdateAchievement(this, ACHEVENT_HAVE_MONEY, 1, m_characterInfo.money);  // 0x4801a0
}

// OFFSET: 0x00497C83
// FUNCTION: fn_04186
void CPC::OnNotifyPositionGuild(CCharacter* in_cpSender, int in_Len, int in_Buf, int in_MapID)
{
	if (in_MapID == m_characterInfo.mapID)
		Send(in_Len, (char*)in_Buf);
}

// OFFSET: 0x004968A6
// FUNCTION: fn_04173
void CPC::OnMVPExp(int in_Exp)
{
	AddExp(NULL, in_Exp);
	MultiCastMVP();
}

// OFFSET: 0x00489922
// FUNCTION: fn_03944
CNpcPet* CPC::GetMyPetObject()
{
	return m_myPetID != 0 ? (CNpcPet*)CCharacterMgr::GetObj()->FindCharacter(m_myPetID, NPC_TYPE) : NULL;
}

// OFFSET: 0x0049E89A
// FUNCTION: fn_04291
void CPC::SendMsgToPet(int in_Msg, int in_Par)
{
	CNpcPet* pet = GetMyPetObject();
	if (pet != NULL)
		pet->OnPetMsg(this, in_Msg, in_Par);
}

// OFFSET: 0x0049CAB3
// FUNCTION: fn_04252
void CPC::RenamePet(char* in_Name)
{
	CNpcPet* pet = GetMyPetObject();
	if (pet != NULL)
		pet->OnRenamePet(in_Name);
}

// OFFSET: 0x0049BE6C
// FUNCTION: fn_04226
void CPC::OnUseIncubator()
{
	m_useIncubator++;
	m_pcitemInventoryMgr.SendPetEggList();
}

// OFFSET: 0x0049C6AC
// FUNCTION: fn_04237
void CPC::PetAct(int in_Act)
{
	SendMsgToPet(4, in_Act);
}

// OFFSET: 0x0048D4AC
// FUNCTION: fn_04045
int CPC::IsPetWearable(ITEMID in_ITID)
{
	CNpcPet* pet = GetMyPetObject();
	if (pet == NULL)
		return 0;
	return pet->IsWearable(in_ITID);
}

// OFFSET: 0x0048A8C0
// FUNCTION: fn_03954
int CPC::GetPetRelationship()
{
	CNpcPet* pet = GetMyPetObject();
	if (pet == NULL)
		return 0;
	return pet->GetPetRG(pet->m_relationship);  // the pet's relationship value (NpcPet.h doesn't name it)
}

// OFFSET: 0x004903D6
// FUNCTION: fn_04097
void CPC::NotifyItemThrowed(short in_Index, short in_Count)
{
	PACKET_ZC_ITEM_THROW_ACK packet;
	packet.PacketType = HEADER_ZC_ITEM_THROW_ACK;
	packet.Index = in_Index;
	packet.count = in_Count;
	Send(sizeof(packet), (char*)&packet);
	m_pcitemInventoryMgr.RefreshItemWeight();
}

// OFFSET: 0x0048FA9D
// FUNCTION: fn_04077
void CPC::MoveItem(unsigned char in_Type, short in_Index, int in_Count)
{
	if (m_pcitemInventoryMgr.IsMCStoreOpen())
		return;
	if (IsItemMovable() && !m_pcitemInventoryMgr.IsOpenBuyingStore())
		m_pcitemInventoryMgr.MoveItem(in_Type, in_Index, in_Count);
}

// OFFSET: 0x004980E2
// FUNCTION: fn_04194
void CPC::OnReqItemListFromMCStore(unsigned long in_AID)
{
	if (m_pcitemInventoryMgr.IsMCStoreOpen() || m_pcitemInventoryMgr.IsOpenBuyingStore())
		return;
	CCharacterMgr::GetObj()->SendMsg(this, in_AID, CM_NOTIFY_ITEMINFO_INMCSTORE, m_characterInfo.accountID, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0049C877
// FUNCTION: fn_04243
void CPC::PurchaseItem(int in_Length, char* in_Buf)
{
	if (m_exchangeItemInfo.AID != 0)
	{
		PACKET_ZC_PC_PURCHASE_RESULT packet;
		packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
		packet.result = 5;
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	m_pcitemInventoryMgr.PurchaseItemR2(in_Length, in_Buf);
}

// OFFSET: 0x00496873
// FUNCTION: fn_04172
void CPC::OnItemIdentifySkill(int in_SKID, int in_TargetID, int in_SPCost)
{
	if (m_pcitemInventoryMgr.OnNotifyItemIdentifyList())
	{
		m_lockCounter++;
		UpdateParameterValue(VAR_SP, -in_SPCost);  // 0x496888: the cost itself
	}
}

// OFFSET: 0x0049D2D1
// FUNCTION: fn_04260
void CPC::ReqItemIdentify(short in_Index)
{
	if (m_lockCounter <= 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 19634, 4, timeGetTime());
		return;
	}
	m_lockCounter--;
	m_pcitemInventoryMgr.IdentifyItem(in_Index);
}

// OFFSET: 0x004986DB
// FUNCTION: fn_04204
void CPC::OnSgFriend(int in_Unused1, int in_Unused2, int in_Value)
{
	if (in_Value > 0)
		SetEffective(EFST_FRIEND, 9999, in_Value, 0, 0, 1);
}

// OFFSET: 0x004A012E
// FUNCTION: fn_04337
void CPC::SetPartnerInfo(unsigned long in_GID, const char* in_Name)
{
	m_marriageInfo.partnerGID = in_GID;
	memcpy_s(m_marriageInfo.partnerName, sizeof(m_marriageInfo.partnerName), in_Name, 24);
}

// OFFSET: 0x0049C638
// FUNCTION: fn_04234
void CPC::PCDataMoveToPVP()
{
	m_pcClientUpdater.PCDataMoveToPVP();
}

// OFFSET: 0x00496838
// FUNCTION: fn_04171
void CPC::OnIncCarry(int in_Weight)
{
	m_pcSkill.SetPlusItemWeight(in_Weight);
	m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, // VAR_MAXWEIGHT
		GetBodyMaxItemWeight());
	m_pcitemInventoryMgr.RefreshItemWeight();
}

// Star Gladiator's Comfort of the Stars: more weight on the maps he felt (one per SG_FEEL level)
// OFFSET: 0x0049670C
// FUNCTION: fn_04170
void CPC::OnIncCarry2(int, int, int in_Percent)
{
	int level = m_pcSkill.GetSkillLevel(SKID_SG_FEEL, TRUE);
	if (level > 0)
	{
		int maxWeight = 28000 + 300 * m_characterInfo.Str;
		int i = 0;
		for (std::deque<WARP_POSITION>::iterator it = m_pcSkill.m_warpInfo.begin();
			it != m_pcSkill.m_warpInfo.end() && i < level; ++it, ++i)
		{
			std::string mapName = it->mapName;
			if (mapName == m_characterInfo.mapName)
			{
				m_pcSkill.SetPlusItemWeight((int)(maxWeight * in_Percent * 0.1f));
				break;
			}
		}
	}
	m_pcitemInventoryMgr.RefreshItemWeight();
}

// OFFSET: 0x0048DAA8
// FUNCTION: fn_04055
int CPC::IsSitable()
{
	if (GetEffective(EFST_NOACTION, 0) || GetEffective(EFST_BDPLAYING, 0) || GetEffective(EFST_BLADESTOP, 0) || GetEffective(EFST_SITDOWN_FORCE, 0))
		return 0;
	short bodyState = GetBodyState();
	if (GetState() == CHARACTER_STATE_DEAD || GetEffective(EFST_ANKLESNARE, 0))
		return 0;
	if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN)
		return 0;
	if (m_pcSkill.m_spellCastingSKID != 0)
		return 0;
	return 1;
}

// OFFSET: 0x0048D57A
// FUNCTION: fn_04047
int CPC::IsPossibleToGetExp()
{
	if (IsSetting(2) && !IsSiegeMode() && !IsItPossible(11) && !IsBattleFieldMode() && m_PKInfo.noPointTime == 0)
		return 1;
	return 0;
}

// OFFSET: 0x0048CB85
// FUNCTION: fn_04018
int CPC::IsFirstJobORLowLevel()
{
	short job = m_characterInfo.job;
	if ((job >= JT_NOVICE && job <= JT_THIEF) || JT_TAEKWON == job || JT_NOVICE_B == job || JT_GUNSLINGER == job
		|| JT_NINJA == job)
	{
		if (IsSetting(2))
		{
			if (g_ForeignCode == 5)
			{
				if (m_characterInfo.clevel <= 70)
					return 1;
			}
			else if (m_characterInfo.clevel <= 60)
				return 1;
		}
		else if (m_characterInfo.clevel <= 50)
			return 1;
	}
	return 0;
}

// OFFSET: 0x00498626
// FUNCTION: fn_04203
void CPC::OnSgDevil(int in_Unused1, int in_Unused2, int in_Level)
{
	ResetEffective(EFST_DEVIL1, 0);
	if (m_characterInfo.joblevel >= 50 || JT_STAR_EMPEROR == m_characterInfo.job || JT_STAR_EMPEROR_B == m_characterInfo.job)
	{
		if (in_Level >= 10 && 0 < m_pcSkill.GetSkillLevel(SKID_SJ_PURIFY, 0))
			SetEffective(EFST_DEVIL1, 9999, 6, 0, 0, 1);
		else
			SetEffective(EFST_DEVIL1, 9999, in_Level + 1, 0, 0, 1);
	}
	UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x004883EF
// FUNCTION: fn_03908
PARAMVALUE CPC::GetEfst_PlusExp(unsigned short in_Type, PARAMVALUE in_Exp)
{
	int percent = 0;
	if (in_Type == 2)
	{
		percent += GetEffective(EFST_CASH_PLUSONLYJOBEXP, 0);
		percent += GetEffective(EFST_REWARD_PLUSONLYJOBEXP, 0);
		percent += GetEffective(EFST_PERIOD_PLUSJOBEXP, 0);
	}
	else if (1 == in_Type)
	{
		percent += GetEffective(EFST_PERIOD_PLUSEXP, 0);
		percent += GetEffective(1085, 0);
	}
	percent += GetEffective(EFST_CASH_PLUSEXP, 0);
	if (percent != 0)
		return percent * in_Exp / 100;
	return 0;
}

// OFFSET: 0x00489AA1
// FUNCTION: fn_03949
int CPC::GetParameterValue(unsigned short id, int& value)
{
	switch (id)
	{
	case VAR_MAXHPPERCENT: value = m_characterInfo.MHP_Percent; return 1;
	case VAR_CLEVEL: value = m_characterInfo.clevel; return 1;
	case VAR_SPPOINT: value = m_characterInfo.sppoint; return 1;
	case VAR_PLUSATTRANGE: value = m_characterInfo.plusAttRange; return 1;
	case VAR_STR: value = GetStrValue(); return 1;
	case VAR_AGI: value = GetAgiValue(); return 1;
	case VAR_VIT: value = GetVitValue(); return 1;
	case VAR_INT: value = GetIntValue(); return 1;
	case VAR_DEX: value = GetDexValue(); return 1;
	case VAR_LUK: value = GetLukValue(); return 1;
	case VAR_STANDARD_STR: value = m_characterInfo.Str; break;
	case VAR_STANDARD_AGI: value = m_characterInfo.Agi; break;
	case VAR_STANDARD_VIT: value = m_characterInfo.Vit; break;
	case VAR_STANDARD_INT: value = m_characterInfo.Int; break;
	case VAR_STANDARD_DEX: value = m_characterInfo.Dex; break;
	case VAR_STANDARD_LUK: value = m_characterInfo.Luk; break;
	case VAR_SPEED: value = GetSpeed(); return 1;
	case VAR_CHARACTERID: value = m_characterInfo.characterID; return 1;
	case VAR_EXP: value = m_characterInfo.exp; return 1;
	case VAR_JOBEXP: value = m_characterInfo.jobexp; return 1;
	case VAR_VIRTUE: value = m_characterInfo.virtue; return 1;
	case VAR_HONOR: value = m_characterInfo.honor; return 1;
	case VAR_HP: value = m_HPAmount; return 1;
	case VAR_MAXHP: value = GetMaxHP(); return 1;
	case VAR_SP: value = m_SPAmount; return 1;
	case VAR_MAXSP: value = GetMaxSP(); return 1;
	case VAR_POINT: value = m_characterInfo.jobpoint; return 1;
	case VAR_HAIRCOLOR: value = m_characterInfo.haircolor; return 1;
	case VAR_JOB: value = m_characterInfo.job; return 1;
	case VAR_HEAD: value = m_characterInfo.head; return 1;
	case VAR_WEAPON: value = m_characterInfo.weapon; return 1;
	case VAR_ACCESSORY: value = m_characterInfo.accessory; return 1;
	case VAR_MONEY: value = m_characterInfo.money; return 1;
	case VAR_SEX: value = m_characterInfo.sex; return 1;
	case VAR_ATTACKMT: value = GetAttackMotionTime(); return 1;
	case VAR_ATTACKEDMT: value = GetAttackedMotionTime(); return 1;
	case VAR_CURXPOS: value = m_pathInfo.m_moveInfo.xPos; return 1;
	case VAR_CURYPOS: value = m_pathInfo.m_moveInfo.yPos; return 1;
	case VAR_CURDIR: value = m_pathInfo.m_moveInfo.dir; break;
	case VAR_ITEMDEFPOWER: value = GetItemDef(1, 0); break;
	case VAR_STATUSDEFPOWER: value = GetStatusDef(); return 1;
	case VAR_MAGICITEMDEFPOWER: value = GetItemMagicDef(); return 1;
	case VAR_MAGICSTATUSDEFPOWER: value = GetStatusMagicDef(); return 1;
	case VAR_MAPID: value = m_characterInfo.mapID; return 1;
	case VAR_STATE: value = GetState(); return 1;
	case VAR_MOVEREQTIME: value = m_pathInfo.m_moveInfo.LastTime; return 1;
	case VAR_GROUPID: value = m_characterInfo.GroupID; return 1;
	case VAR_NV_BASIC: value = m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0); return 1;
	case VAR_BODYSTATE: value = GetBodyState(); return 1;
	case VAR_HEALTHSTATE: value = GetHealthState(); return 1;
	case VAR_CURRENTSTATE: value = GetCurrentState(); return 1;
	case VAR_EFFECTSTATE: value = GetEffectState(); return 1;
	case VAR_SIGHTRANGE: value = m_characterTimeInfo.SightRange; return 1;
	case VAR_SIGHTPLUSATTPOWER: value = m_characterTimeInfo.SightplusAttackPower; return 1;
	case VAR_STRAMOUNT: value = m_characterInfo.StrAmount; return 1;
	case VAR_AGIAMOUNT: value = m_characterInfo.AgiAmount; return 1;
	case VAR_VITAMOUNT: value = m_characterInfo.VitAmount; return 1;
	case VAR_INTAMOUNT: value = m_characterInfo.IntAmount; return 1;
	case VAR_DEXAMOUNT: value = m_characterInfo.DexAmount; return 1;
	case VAR_LUKAMOUNT: value = m_characterInfo.LukAmount; return 1;
	case VAR_SPEEDAMOUNT: value = m_characterTimeInfo.SpeedMount; return 1;
	case VAR_DISCOUNTPERCENT: value = m_pcSkill.GetDiscountPercent(); return 1;
	case VAR_AVOIDABLESUCCESSPERCENT: value = GetAvoidableSuccessPercent(); return 1;
	case VAR_PLUSDEFPOWERINACOLYTE: value = m_characterTimeInfo.PlusDefencePowerInAcolyte; return 1;
	case VAR_ISLUCKY: value = IsLucky(); return 1;
	case VAR_ACCESSORY2: value = m_characterInfo.accessory2; return 1;
	case VAR_ACCESSORY3: value = m_characterInfo.accessory3; return 1;
	case VAR_HEADPALETTE: value = m_characterInfo.headpalette; return 1;
	case VAR_BODYPALETTE: value = m_characterInfo.bodypalette; return 1;
	case 206: value = m_characterInfo.robe; return 1;
	case VAR_ISCARTON: value = GetEffective(EFST_ON_PUSH_CART, 0) != 0; return 1;
	case VAR_ATTACKPROPERTY: value = m_characterPInfo.attack; break;
	case VAR_STORMGUSTCNT: value = m_pcSkill.m_stormGustCnt; break;
	case VAR_GDID: value = m_characterInfo.GuildID; break;
	case VAR_JOBLEVEL: value = m_characterInfo.joblevel; break;
	case VAR_WEIGHT: value = GetBodyItemWeight(); break;
	case VAR_MAXWEIGHT: value = GetBodyMaxItemWeight(); break;
	case VAR_RACE:
		switch (m_characterInfo.job)
		{
		case JT_DO_SUMMONER:
		case JT_DO_SUMMONER_B: value = 11; break;
		default: value = 10; break;
		}
		break;
	case VAR_ISMAGICIMMUNE:
		value = m_characterInfo.magicImmune;
		if (value == 0)
		{
			int percent = m_charBuff2.m_immuneMagic.percent;
			if (percent != 0)
			{
				const int random = GetServerRandom(0, 20000) % 100;
				TestTrace(this, "ImmnueMagic_Percnet, Percent = %d, Random = %d", percent, random);
				if (random < percent)
					value = 1;
			}
		}
		break;
	case VAR_ISRIDING: value = m_pcSkill.GetSkillLevel(SKID_KN_RIDING, 0); break;
	case VAR_ISFALCON: value = m_pcSkill.GetSkillLevel(SKID_HT_FALCON, 0); break;
	case VAR_CPARTY: value = m_groupMember.size(); break;
	case 246:
		if (m_characterInfo.GroupID != 0 && m_characterInfo.isGroupMaster != 0)
			value = (int)m_InstantVar((CInstantVar::enumVAR)0x90);
		else
			value = 0;
		break;
	case VAR_ISMARRIED: value = m_marriageInfo.bMarried; break;
	case VAR_ISGUILD: value = m_characterInfo.GuildID != 0; break;
	case VAR_ISFALCONON: value = ((unsigned char)m_characterPInfo.effectState >> 4) & 1; return 1;
	case VAR_ISPECOON: value = ((unsigned char)m_characterPInfo.effectState >> 5) & 1; return 1;
	case VAR_ISPARTYMASTER: value = m_characterInfo.isGroupMaster; break;
	case VAR_SCALE: value = GetScale(); break;
	case VAR_ISGUILDMASTER: value = IsGuildMaster(m_characterInfo.GuildID); break;
	case VAR_BODYSTATENORMAL: value = GetBodyState() == BODYSTATE_NORMAL; break;
	case VAR_STONE: value = GetBodyState() == BODYSTATE_STONECURSE; break;
	case VAR_FREEZING: value = GetBodyState() == BODYSTATE_FREEZING; break;
	case VAR_STUN: value = GetBodyState() == BODYSTATE_STUN; break;
	case VAR_SLEEP: value = GetBodyState() == BODYSTATE_SLEEP; break;
	case VAR_UNDEAD: value = IsRightProperty(PROPERTY_UNDEAD) ? 1 : 0; break;
	case VAR_HEALTHSTATENORMAL: value = GetHealthState() == 0; break;
	case VAR_POISON: value = GetHealthState() & HEALTHSTATE_POISON; break;
	case VAR_CURSE: value = ((unsigned short)GetHealthState() >> 1) & 1; break;
	case VAR_SILENCE: value = ((unsigned short)GetHealthState() >> 2) & 1; break;
	case VAR_CONFUSION: value = ((unsigned short)GetHealthState() >> 3) & 1; break;
	case VAR_BLIND: value = ((unsigned short)GetHealthState() >> 4) & 1; break;
	case VAR_BLOODING: value = ((unsigned short)GetHealthState() >> 6) & 1; break;
	case VAR_BSPOINT: value = GetCategorySecondJob(m_characterInfo.job) == JT_BLACKSMITH ? m_makerRankPoint[0] : 0; break;
	case VAR_ACPOINT: value = GetCategorySecondJob(m_characterInfo.job) == JT_ALCHEMIST ? m_makerRankPoint[1] : 0; break;
	case VAR_BSRANK:
		value = GetCategorySecondJob(m_characterInfo.job) == JT_BLACKSMITH ? (*CMakerRankMgr::GetObj()).GetRankFromTop10(m_characterInfo.characterID, 0) : 0;
		break;
	case VAR_ACRANK:
		value = GetCategorySecondJob(m_characterInfo.job) == JT_ALCHEMIST ? (*CMakerRankMgr::GetObj()).GetRankFromTop10(m_characterInfo.characterID, 1) : 0;
		break;
	case 188: value = m_pcBattle.GetMagicATKPower(NULL, true); break;
	case VAR_CRITICALSUCCESSVALUE: value = m_characterInfo.criPercent; break;
	case 191: value = m_characterInfo.MDEFPercent; break;
	case VAR_UNKNOWN_02: value = m_pcproperty->m_propertys.statusMPowerReduce; break;
	case 201: value = m_pcitemInventoryMgr.m_cartItem.GetWeight(); break;
	case VAR_MAXEXP: value = g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job); break;
	case 208:
	{
		CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
		if (guild == NULL)
		{
			value = 0;
			return 1;
		}
		if (guild->GetPosStorageRight(guild->GetGuildPosID(GetCharacterID())) == 0)
		{
			value = 0;
			return 1;
		}
		value = GetGuildSkillLevel(SKID_GD_LAST);
		return 1;
	}
	case 209: value = m_characterInfo.bodyStyle; break;
	default:
		value = 0;
		return 0;
	}
	return 1;
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_SPRITE_CHANGE2
{
	short PacketType;
	unsigned long GID;
	unsigned char type;
	PARAMVALUE value;  // ASB7: 15 bytes, not 11
};
#pragma pack(pop)

void NotifyExp(CPC* in_cpPC, unsigned short in_VarID, PARAMVALUE in_Amount, CCharacter* in_cpSender);
}

// OFFSET: 0x0048A534
// FUNCTION: fn_03950
PARAMVALUE CPC::GetParameterValue64(unsigned short id)
{
	switch (id)
	{
	case VAR_EXP: return m_characterInfo.exp;
	case VAR_JOBEXP: return m_characterInfo.jobexp;
	case VAR_MAXHP: return GetMaxHP();
	case VAR_MAXEXP: return g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job);
	case VAR_ITEMDEFPOWER: return GetItemDef(1, 0);
	case VAR_STATUSDEFPOWER: return GetStatusDef();
	case VAR_MAGICITEMDEFPOWER: return GetItemMagicDef();
	case VAR_MAGICSTATUSDEFPOWER: return GetStatusMagicDef();
	case 188: return m_pcBattle.GetMagicATKPower(NULL, true);
	}
	int value = 0;
	GetParameterValue(id, value);
	return value;
}


// OFFSET: 0x004A1079
// FUNCTION: fn_04370
void CPC::UpdateParameterValue(unsigned short id, PARAMVALUE value)
{
	switch (id)
	{
	case VAR_CLEVEL:
		if (m_characterInfo.clevel + value < 0)
			m_characterInfo.clevel = 0;
		else
			m_characterInfo.clevel += value;
		m_pcClientUpdater.NotifyParameter(VAR_CLEVEL, m_characterInfo.clevel);
		break;
	case VAR_SPPOINT:
		if (m_characterInfo.sppoint + value < 0)
			m_characterInfo.sppoint = 0;
		else
			m_characterInfo.sppoint += value;
		m_pcClientUpdater.NotifyParameter(VAR_SPPOINT, m_characterInfo.sppoint);
		break;
	case VAR_STR:
		{
			const PARAMVALUE sum = m_characterInfo.Str + value;
			if (sum < 0)
				m_characterInfo.Str = 0;
			else
				m_characterInfo.Str += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
		break;
	case VAR_AGI:
		{
			const PARAMVALUE sum = m_characterInfo.Agi + value;
			if (sum < 0)
				m_characterInfo.Agi = 0;
			else
				m_characterInfo.Agi += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
		break;
	case VAR_VIT:
		{
			const PARAMVALUE sum = m_characterInfo.Vit + value;
			if (sum < 0)
				m_characterInfo.Vit = 0;
			else
				m_characterInfo.Vit += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
		break;
	case VAR_INT:
		{
			const PARAMVALUE sum = m_characterInfo.Int + value;
			if (sum < 0)
				m_characterInfo.Int = 0;
			else
				m_characterInfo.Int += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
		break;
	case VAR_DEX:
		{
			const PARAMVALUE sum = m_characterInfo.Dex + value;
			if (sum < 0)
				m_characterInfo.Dex = 0;
			else
				m_characterInfo.Dex += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
		break;
	case VAR_LUK:
		{
			const PARAMVALUE sum = m_characterInfo.Luk + value;
			if (sum < 0)
				m_characterInfo.Luk = 0;
			else
				m_characterInfo.Luk += value;
		}
		m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
		break;
	case VAR_PLUSATTRANGE:
		m_characterInfo.plusAttRange += value;
		NotifyAttackRange();
		break;
	case VAR_SPEED:
		if (m_characterInfo.speed + value < 0)
			m_characterInfo.speed = 0;
		else
			m_characterInfo.speed += value;
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		break;
	case VAR_VIRTUE:
		if (abs(m_characterInfo.virtue) >= 30000)
			break;
		m_characterInfo.virtue += value;
		m_pcClientUpdater.NotifyParameter(VAR_VIRTUE, m_characterInfo.virtue);
		break;
	case VAR_HONOR:
		m_characterInfo.honor += value;
		if (m_characterInfo.honor > 0)
			m_characterInfo.honor = 0;
		if (m_characterInfo.honor < -30000)
			m_characterInfo.honor = -30000;
		m_pcClientUpdater.NotifyParameter(VAR_HONOR, m_characterInfo.honor);
		break;
	case VAR_PKHONOR:
		m_characterInfo.PKhonor += value;
		if (m_characterInfo.PKhonor > 0)
			m_characterInfo.PKhonor = 0;
		if (m_characterInfo.PKhonor < -30000)
			m_characterInfo.PKhonor = -30000;
		m_pcClientUpdater.NotifyParameter(VAR_PKHONOR, m_characterInfo.PKhonor);
		break;
	case VAR_HP:
		m_HPAmount += value;
		OnChangedHP();
		break;
	case VAR_MAXHPAMOUNT:
		m_characterInfo.plusMaxHP += value;
		m_pcClientUpdater.NotifyParameter(VAR_MAXHP, GetMaxHP());
		break;
	case VAR_MAXHPPERCENT:
		m_characterInfo.MHP_Percent += value;
		m_pcClientUpdater.NotifyParameter(VAR_MAXHP, GetMaxHP());
		break;
	case VAR_HPACCELERATION:
		m_characterTimeInfo.HPAcceleration += value;
		break;
	case VAR_SP:
		if (GetEffective(EFST_MENTAL, 0) != 0 && value < 0)
		{
			if (m_characterInfo.money <= value * -20)
			{
				ResetEffective(EFST_MENTAL, 0);
				m_SPAmount += value;
				OnChangedSP();
			}
			else
			{
				m_characterInfo.AddMoney(value * 20);
				m_pcClientUpdater.NotifyLongParameter(VAR_MONEY, m_characterInfo.money);
			}
			break;
		}
		m_SPAmount += value;
		OnChangedSP();
		if (m_SPAmount == 0 && GetEffective(EFST_TENSIONRELAX, 0) != 0)
			ResetEffective(EFST_TENSIONRELAX, 0);
		break;
	case VAR_MAXSPAMOUNT:
		m_characterInfo.plusMaxSP += value;
		m_pcClientUpdater.NotifyParameter(VAR_MAXSP, GetMaxSP());
		break;
	case VAR_MAXSPPERCENT:
		m_characterInfo.MSP_Percent += value;
		m_pcClientUpdater.NotifyParameter(VAR_MAXSP, GetMaxSP());
		break;
	case VAR_SPACCELERATION:
		m_characterTimeInfo.SPAcceleration += value;
		break;
	case VAR_POINT:
		if (m_characterInfo.jobpoint + value < 0)
			m_characterInfo.jobpoint = 0;
		else
			m_characterInfo.jobpoint += value;
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
		break;
	case VAR_HAIRCOLOR:
		if (m_characterInfo.haircolor + value < 0)
			m_characterInfo.haircolor = 0;
		else
			m_characterInfo.haircolor += value;
		m_pcClientUpdater.NotifyParameter(VAR_HAIRCOLOR, m_characterInfo.haircolor);
		break;
	case VAR_JOB:
		ChangeJob(value);
		break;
	case VAR_HEAD:
	{
		m_characterInfo.head = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 1;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case 209:
	{
		m_characterInfo.bodyStyle = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet = {};
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 13;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_WEAPON:
	{
		m_characterInfo.weapon = value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_characterInfo.accountID;
		packet.type = 2;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_ACCESSORY:
	{
		m_characterInfo.accessory = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 3;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_ACCESSORY2:
	{
		m_characterInfo.accessory2 = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 4;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_ACCESSORY3:
	{
		m_characterInfo.accessory3 = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 5;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_HEADPALETTE:
	{
		m_characterInfo.headpalette = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 6;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_BODYPALETTE:
	{
		m_characterInfo.bodypalette = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet;
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 7;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_EXP:
		if (m_characterInfo.exp + value < 0)
		{
			value = -m_characterInfo.exp;
			m_characterInfo.exp = 0;
		}
		else
		{
			CNpcHomun* homun = m_pcBattle.GetMyHomun();
			if (homun != NULL)
			{
				const int homunExp = (int)(value * 0.1);
				CCharacterMgr::GetObj()->SendMsg(this, homun->GetAccountID(), 0x111, homunExp, 0, 0, MSGpar::CVar());
				value -= homunExp;
			}
			m_characterInfo.exp += value;
		}
		m_pcClientUpdater.NotifyLongParameter(VAR_EXP, m_characterInfo.exp);
		NotifyExp(this, VAR_EXP, value, NULL);
		break;
	case VAR_JOBEXP:
		if (m_characterInfo.jobexp + value < 0)
		{
			value = -m_characterInfo.jobexp;
			m_characterInfo.jobexp = 0;
		}
		else
			m_characterInfo.jobexp += value;
		m_pcClientUpdater.NotifyLongParameter(VAR_JOBEXP, m_characterInfo.jobexp);
		NotifyExp(this, VAR_JOBEXP, value, NULL);
		break;
	case VAR_MONEY:
		m_characterInfo.AddMoney(value);
		m_pcClientUpdater.NotifyLongParameter(VAR_MONEY, m_characterInfo.money);
		break;
	case VAR_DAMAGENOMOTIONTIME:
		m_characterTimeInfo.DamageNoMotionTime = value;
		break;
	case VAR_BODYSTATE:
		SetBodyState((short)value);
		break;
	case VAR_HEALTHSTATE:
		SetHealthState((short)value);
		break;
	case VAR_RESETHEALTHSTATE:
		ResetHealthState((short)value);
		break;
	case VAR_CURRENTSTATE:
		SetCurrentState((short)value);
		break;
	case VAR_EFFECTSTATE:
		SetEffectState(value);
		break;
	case VAR_SIGHTRANGE:
		m_characterTimeInfo.SightRange = value;
		break;
	case VAR_SIGHTPLUSATTPOWER:
		m_characterTimeInfo.SightplusAttackPower = value;
		break;
	case VAR_STRAMOUNT:
		m_characterInfo.StrAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
		break;
	case VAR_AGIAMOUNT:
		m_characterInfo.AgiAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
		break;
	case VAR_VITAMOUNT:
		m_characterInfo.VitAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
		break;
	case VAR_INTAMOUNT:
		m_characterInfo.IntAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
		break;
	case VAR_DEXAMOUNT:
		m_characterInfo.DexAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
		break;
	case VAR_LUKAMOUNT:
		m_characterInfo.LukAmount += (short)value;
		m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
		break;
	case VAR_SPEEDAMOUNT:
	{
		if (m_pcSkill.m_spellCastingSKID != 0)
		{
			int level = m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0);
			if (level != 0)
			{
				m_characterTimeInfo.SpeedMount = (35 - level) * 5;
				m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
				break;
			}
		}
		const int haste = GetMoveSlowValue() + GetMoveHasteValue1() + GetMoveHasteValue2();
		m_characterTimeInfo.SpeedMount = 100 - haste < 40 ? 40 : 100 - haste;
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		m_pcBattle.SetHomunSpeed();
		m_pcBattle.SetMercenarySpeed();
		break;
	}
	case VAR_PLUSDEFPOWERINACOLYTE:
		m_characterTimeInfo.PlusDefencePowerInAcolyte = value;
		break;
	case VAR_ATTACKPROPERTY:
		m_characterPInfo.attack = value;
		break;
	case VAR_STORMGUSTCNT:
		m_pcSkill.m_stormGustCnt += value;
		break;
	case VAR_GDID:
		m_characterInfo.GuildID = value;
		break;
	case VAR_RESETEFFECTIVE:
		ResetEffective(value, 0);
		break;
	case VAR_ARMORPROPERTY:
		m_characterPInfo.armor = value;
		break;
	case VAR_SHOES:
		m_characterInfo.shoes = value;
		break;
	case VAR_STATUSATTACKPOWER:
		UpdateStatusAttPower();
		NotifyParameter(VAR_STATUSATTACKPOWER, 0);
		break;
	case VAR_BASICAVOIDANCE:
		UpdateAvoidableSucPerOnClient();
		break;
	case VAR_HITSUCCESSVALUE:
		m_characterInfo.hitPercent += value;
		UpdateAttSucPercentOnClient();
		break;
	case VAR_BASICHIT:
		UpdateAttSucPercentOnClient();
		break;
	case VAR_MAGICATKPERCENT:
		m_characterInfo.extMagicAtkPercent += value;
		UpdateParameterValue(VAR_UNKNOWN_05, 0);
		UpdateParameterValue(VAR_UNKNOWN_03, 0);
		break;
	case VAR_PLUSASPD:
		m_characterInfo.plusAttackSpeed += value;
		UpdateAttackMotionTime();
		break;
	case VAR_ASPD:
		UpdateAttackMotionTime();
		break;
	case VAR_PLUSASPDPERCENT:
		m_charBuff2.UpdateParameterValue(VAR_PLUSASPDPERCENT, value);
		break;
	case VAR_CURDIR:
		m_pathInfo.m_moveInfo.dir = (char)value;
		break;
	case VAR_ATTPOWER:
		m_characterInfo.extAttPower += value;
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		break;
	case VAR_CHANGESPEED:
		if (value <= 0)
			value = 1;
		m_characterTimeInfo.ChangeSpeed = value;
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		break;
	case VAR_CHANGESPEEDTIME:
		if (value < 0)
			value = 0;
		m_characterTimeInfo.ChangeSpeedTime = value;
		break;
	case VAR_STATUSDEFPOWER:
		m_pcproperty->UpdateStatusDef();
		NotifyParameter(VAR_STATUSDEFPOWER, 0);
		break;
	case VAR_MAGICSTATUSDEFPOWER:
		m_pcproperty->UpdateStatusMagicDef();
		NotifyParameter(VAR_MAGICSTATUSDEFPOWER, 0);
		break;
	case VAR_CRITICALSUCCESSVALUE:
		m_pcproperty->UpdateCriticalSuccessValue();
		NotifyParameter(VAR_CRITICALSUCCESSVALUE, 0);
		break;
	case VAR_CRITICAL_DEF:
		m_pcproperty->UpdateCriticalDef();
		break;
	case VAR_UNKNOWN_01:
		m_pcproperty->UpdateItemAttPower();
		m_pcproperty->UpdateNotifyItemPower();
		NotifyParameter(VAR_UNKNOWN_01, 0);
		break;
	case VAR_UNKNOWN_05:
		m_pcproperty->UpdateItemMagicPower();
		m_pcproperty->UpdateNotifyItemMPower();
		NotifyParameter(VAR_UNKNOWN_05, 0);
		break;
	case VAR_UNKNOWN_02:
		m_pcproperty->UpdateStatusMagicPowerReduce();
		break;
	case VAR_UNKNOWN_03:
		m_pcproperty->UpdateStatusMagicPower();
		NotifyParameter(VAR_UNKNOWN_03, 0);
		break;
	case VAR_ITEMDEFPOWER:
		m_pcproperty->UpdateNotifyItemDef();
		NotifyParameter(VAR_ITEMDEFPOWER, 0);
		break;
	case VAR_MDEFPOWER:
		m_pcproperty->UpdateNotifyItemMDef();
		NotifyParameter(VAR_MDEFPOWER, 0);
		break;
	case 200:
		m_characterInfo.extAttMPower += value;
		UpdateParameterValue(VAR_UNKNOWN_05, 0);
		break;
	case 204:
	{
		m_characterInfo.m_Body = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet = {};
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 10;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case 205:
	{
		m_characterInfo.accessory2 = 0;
		m_characterInfo.accessory3 = 0;
		m_characterInfo.accessory = 0;
		m_characterInfo.m_Body = 0;
		m_characterInfo.robe = 0;
		PACKET_ZC_SPRITE_CHANGE2 packet = {};
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 11;
		packet.value = 0;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case 206:
	{
		m_characterInfo.robe = (short)value;
		PACKET_ZC_SPRITE_CHANGE2 packet = {};
		packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		packet.GID = m_pcClientUpdater.GetAccountID();
		packet.type = 12;
		packet.value = value;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case 212:
	{
		const PARAMVALUE percent = m_pcBattle.m_optionInfo.healSkillPercent + value;
		m_pcBattle.m_optionInfo.healSkillPercent = (short)(percent > 0 ? percent : 0);
		break;
	}
	}
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_EXP
{
	short PacketType;
	unsigned long AID;
	PARAMVALUE amount;  // ASB7: 0xacc, 18 bytes
	unsigned short varID;
	short expType;
};
#pragma pack(pop)

// OFFSET: 0x00490095
// FUNCTION: fn_04092
void NotifyExp(CPC* in_cpPC, unsigned short in_VarID, PARAMVALUE in_Amount, CCharacter* in_cpSender)
{
	if (1 == in_VarID)
	{
		if (in_cpPC->m_characterInfo.clevel >= GetMaxCharacterLevel(in_cpPC->m_characterInfo.job))
			in_Amount = 0;
	}
	else if (2 == in_VarID)
	{
		if (g_expParameter.GetNextJobExp((short)in_cpPC->m_characterInfo.joblevel, in_cpPC->m_characterInfo.job) >= MAX_JOB_EXP)
			in_Amount = 0;
	}
	PACKET_ZC_NOTIFY_EXP packet;
	packet.PacketType = 0xacc;
	packet.AID = in_cpPC->GetAccountID();
	packet.amount = in_Amount;
	packet.varID = in_VarID;
	packet.expType = (in_cpSender != NULL && in_cpSender->GetType() == NPC_EVT_TYPE) ? 1 : 0;
	in_cpPC->ForceSend(sizeof(packet), (char*)&packet);
}
}


// OFFSET: 0x0049345B
// FUNCTION: fn_04136
void CPC::OnChangedHP()
{
	if (m_HPAmount < 0)
		m_HPAmount.SetForceAmout(0);
	if (m_pcSkill.m_isSkillLoaded != 0 && m_pcitemInventoryMgr.m_bodyItemParsing == 0 && m_HPAmount > GetMaxHP())
	{
		const PARAMVALUE maxHP = GetMaxHP();
		m_HPAmount = (int)maxHP;
		if (GetEffective(EFST_TENSIONRELAX, 0) != 0)
			ResetEffective(EFST_TENSIONRELAX, 0);
	}
	m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
}

// OFFSET: 0x004934EC
// FUNCTION: fn_04137
void CPC::OnChangedSP()
{
	if (m_SPAmount < 0)
		m_SPAmount.SetForceAmout(0);
	if (m_pcSkill.m_isSkillLoaded != 0 && m_pcitemInventoryMgr.m_bodyItemParsing == 0 && m_SPAmount > GetMaxSP())
		m_SPAmount = GetMaxSP();
	m_pcClientUpdater.NotifyParameter(VAR_SP, m_SPAmount);
}

// OFFSET: 0x00489329
// FUNCTION: fn_03942
int CPC::GetMoveHasteValue2()
{
	if (GetEffectState() & EFFECTSTATE_MADOGEAR)  // 0x48932e
		return 25;
	if (GetEffective(EFST_BANDING_DEFENCE, 0) != 0)
		return 0;
	if (GetEffective(EFST_STAR2, 0) != 0)
		return GetEffective(EFST_STAR2, 0);
	if (GetEffective(EFST_DACCEL, 0) != 0)
		return GetEffective(EFST_DACCEL, 0);
	if ((GetEffectState() & EFFECTSTATE_WUGRIDER) != 0 && GetEffective(EFST_WUGRIDER, 0) != 0)
		return GetEffective(EFST_WUGRIDER, 0);
	int value = GetEffective(EFST_ALL_RIDING, 1);
	if (value != 0)
		return value;
	return GetEffective(EFST_RIDING, 0);
}

// OFFSET: 0x0048900D
// FUNCTION: fn_03941
int CPC::GetMoveHasteValue1()
{
	if (GetEffectState() & EFFECTSTATE_MADOGEAR)  // 0x48901d: in a Madogear only its acceleration counts
		return GetEffective(EFST_ACCELERATION, 0) != 0 ? 25 : 0;
	if (GetEffective(EFST_MARSHOFABYSS, 0) != 0)
		return 0;
	if (GetEffective(EFST_BANDING_DEFENCE, 0) != 0)
		return 0;

	fatsovector<int> values(20);
	values.push_back(GetEffective(EFST_INC_AGI, 0) != 0 ? 25 : 0);
	values.push_back(GetEffective(EFST_WINDWALK, 0));
	values.push_back(GetEffective(EFST_SWING, 0) != 0 ? 25 : 0);
	values.push_back(GetEffective(EFST_MOVHASTE_INFINITY, 0) > 25 ? 25 : GetEffective(EFST_MOVHASTE_INFINITY, 0));
	values.push_back(GetEffective(EFST_MOVHASTE_POTION, 0));
	values.push_back(GetEffective(EFST_CARTBOOST, 0));
	values.push_back(GetCategorySecondJob(m_characterInfo.job) == JT_ASSASSIN ? m_pcSkill.GetSkillLevel(SKID_TF_MISS, 1) : 0);
	values.push_back(GetEffective(EFST_CLOAKING, 2) == 0 ? GetEffective(EFST_CLOAKING, 0) - 100 : 0);
	values.push_back(GetEffective(EFST_BERSERK, 0) > 0 ? 30 : 0);
	values.push_back(GetEffective(EFST_RUN, 0));
	values.push_back(GetEffective(EFST_HLIF_AVOID, 0));
	values.push_back(GetEffective(EFST_MOVHASTE_HORSE, 0) != 0 ? 25 : 0);
	values.push_back(GetEffective(EFST_ACCELERATION, 0) != 0 ? 25 : 0);
	values.push_back(GetEffective(EFST_CLOAKINGEXCEED, 2));
	values.push_back(GetEffective(EFST_GN_CARTBOOST, 1));
	std::map<int, int>& hasteList = m_MspdHastePercentEfstList;
	for (std::map<int, int>::const_iterator it = hasteList.begin(); it != hasteList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	values.push_back(m_fvarm_Move_Speed_INC_Percent());
	return *std::max_element(values.begin(), values.end());
}

// OFFSET: 0x004831EC
// FUNCTION: fn_03813
void CPC::CheckStateChange()
{
	unsigned long now = timeGetTime();
	int state = GetState();
	int maxHP = GetMaxHP();
	int maxSP = GetMaxSP();

	if (GetEffective(EFST_BERSERK, 0) > 0 && state != 5)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 10000)
			goto checked;
		m_HPAmount += -5 * maxHP / 100;
		if (m_HPAmount < 100)
		{
			m_HPAmount = 100;
			ResetEffective(EFST_BERSERK, 0);
			SetEffective(EFST_BERSERK, 300000, -1, 0, 0, 0);
		}
		m_characterTimeInfo.HPLastHealTime = now;
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
	}
	else if ((m_characterPInfo.healthState & HEALTHSTATE_POISON) && GetEffective(EFST_SLOWPOISON, 0) == 0)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 1000)
			goto checked;
		if (m_HPAmount > maxHP * 25 / 100)
		{
			int damage = (int)(maxHP * 1.5f / 100.0f + 2.0f);
			if (damage >= m_HPAmount)  // 0x48334a: at least 1 HP is left
				damage = m_HPAmount - 1 > 0 ? m_HPAmount - 1 : 0;
			m_HPAmount += -damage;
		}
		m_characterTimeInfo.HPLastHealTime = now;
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
	}
	else if ((m_characterPInfo.healthState & HEALTHSTATE_HEAVYPOISON) && GetEffective(EFST_SLOWPOISON, 0) == 0)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 1000)
			goto checked;
		if (m_HPAmount > maxHP * 25 / 100)
		{
			int damage = maxHP * 2 / 100 + 4;
			if (damage >= m_HPAmount)  // 0x4833c4
				damage = m_HPAmount - 1 > 0 ? m_HPAmount - 1 : 0;
			m_HPAmount += -damage;
		}
		m_characterTimeInfo.HPLastHealTime = now;
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
	}
	else if ((m_characterPInfo.healthState & HEALTHSTATE_BLOODING) && state != 5)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 10000)
			goto checked;
		m_HPAmount += -GetServerRandom(200, 800);
		if (m_HPAmount < 0)
			m_pcClientUpdater.OnDead(0);
		m_characterTimeInfo.HPLastHealTime = now;
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
	}
	else if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE && state != 5)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 5000)
			goto checked;
		if (m_HPAmount > maxHP * 25 / 100)
			m_HPAmount += maxHP / -100;
		m_characterTimeInfo.HPLastHealTime = now;
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
	}
	else if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10 && state != 5)
	{
		if (now - m_characterTimeInfo.HPLastHealTime < 10000)
			goto checked;
		int hpLoss = GetEffective(EFST_GOSPEL, 0) <= 5 ? 30 : 45;
		int spLoss = GetEffective(EFST_GOSPEL, 0) <= 5 ? 20 : 35;
		UpdateParameterValue(VAR_HP, -hpLoss);
		UpdateParameterValue(VAR_SP, -spLoss);
		if (m_HPAmount < 100 || m_SPAmount == 0)
			ResetEffective(EFST_GOSPEL, 0);
		m_characterTimeInfo.HPLastHealTime = now;
	}
	else
	{
		int isSPHeal = 1;
		int weightPercent = m_pcitemInventoryMgr.GetBodyItemWeightByPercent();
		int multiplier = 1;
		if (maxHP == m_HPAmount)
			m_characterTimeInfo.LastHPPlusTime = now;
		if (maxSP == m_SPAmount)
			m_characterTimeInfo.LastSPPlusTime = now;
		if (GetCategorySecondJob(m_characterInfo.job) == JT_MONK)
		{
			if (state == 6)
				ApplyPlusHpSp(maxHP, maxSP, weightPercent);
			if (GetEffective(EFST_EXTREMITYFIST, 0) != 0)
				isSPHeal = 0;
			if (GetEffective(EFST_SOULLINK, 0) == 15)
				isSPHeal = 1;
		}
		else if (state == 6)
			ApplyPlusHpSp(maxHP, maxSP, weightPercent);

		if (state == 5 || (m_characterPInfo.effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_HIDING)) || GetEffective(EFST_BERSERK, 0) < 0 || GetEffective(EFST_STAR2, 0) != 0 || GetEffective(EFST_SATURDAY_NIGHT_FEVER, 0) != 0
			|| GetEffective(EFST_REBOUND, 0) != 0)
		{
			m_characterTimeInfo.HPLastHealTime = now;
			m_characterTimeInfo.LastHPPlusTime = now;
			m_characterTimeInfo.LastSPPlusTime = now;
			isSPHeal = 0;
		}
		else if (weightPercent >= CGVar::GetObj()->GetRecoverPenaltyOverweight())
		{
			if (GetEffective(EFST_TENSIONRELAX, 0) != 0)
				multiplier = 2;
			else
			{
				if (GetCategorySecondJob(m_characterInfo.job) != JT_MONK)
				{
					m_characterTimeInfo.LastHPPlusTime = now;
					m_characterTimeInfo.LastSPPlusTime = now;
				}
				m_characterTimeInfo.HPLastHealTime = now;
			}
			isSPHeal = 0;
		}
		else if (state == 0)
		{
			if (m_pcSkill.GetSkillLevel(SKID_SM_MOVINGRECOVERY, 0) <= 0 && GetEffective(EFST_GENTLETOUCH_REVITALIZE, 0) == 0)
				m_characterTimeInfo.HPLastHealTime = now;
			m_characterTimeInfo.LastHPPlusTime = now;
			m_characterTimeInfo.LastSPPlusTime = now;
		}

		int velocity = m_pcClientUpdater.GetHPHealVelocity();
		if (state == 0 && m_pcSkill.GetSkillLevel(SKID_SM_MOVINGRECOVERY, 0) >= 1)
			velocity *= 2;
		const int healTime = velocity * multiplier;
		if (now - m_characterTimeInfo.HPLastHealTime > (unsigned long)healTime)
		{
			m_characterTimeInfo.HPLastHealTime = now;
			m_characterTimeInfo.HPPartyNotifyTime = now;
			if (IsSetting(0))
			{
				if (maxHP > m_HPAmount)
				{
					float heal = GetVitValue() / 5 + max(1.0f, maxHP * 0.5f / 100.0f);
					heal += (int)(m_characterTimeInfo.HPAcceleration * heal / 100.0f);
					UpdateParameterValue(VAR_HP, (PARAMVALUE)max(0.0f, heal));
				}
				else
					BroadcastHP();
			}
			else if (m_HPAmount < maxHP)
				m_HPAmount += 1;
		}
		else if (now - m_characterTimeInfo.HPPartyNotifyTime > (unsigned long)healTime)
		{
			m_characterTimeInfo.HPPartyNotifyTime = now;
			BroadcastHP();
		}

		int hpTime = m_fvarPassiveSKHPRecovery.GetTime();
		if (GetEffective(EFST_TENSIONRELAX, 0) != 0 && multiplier == 1)
			hpTime /= 3;
		if (m_fvarPassiveSKHPRecovery.GetTime() != 0 && now - m_characterTimeInfo.LastHPPlusTime > (unsigned long)hpTime)
		{
			m_characterTimeInfo.LastHPPlusTime = now;
			int level = m_pcSkill.GetSkillLevel(SKID_SM_RECOVERY, 0);
			int plus = level * maxHP / 500;
			int amount = m_fvarPassiveSKHPRecovery.GetValue() + plus;
			NotifyRecoveryValue(5, amount, maxHP);
		}
		if (m_fvarPassiveSKSPRecovery.GetTime() != 0 && now - m_characterTimeInfo.LastSPPlusTime > m_fvarPassiveSKSPRecovery.GetTime())
		{
			m_characterTimeInfo.LastSPPlusTime = now;
			int level = m_pcSkill.GetSkillLevel(SKID_MG_SRECOVERY, 0);
			if (level == 0)
				level = m_pcSkill.GetSkillLevel(SKID_NJ_NINPOU, 0);
			int plus = 0;
			if (IsSetting(0))
				plus = level * maxSP / 500;
			int amount = m_fvarPassiveSKSPRecovery.GetValue() + plus;
			if (m_specialSP != 0)
			{
				amount *= 2;
				m_specialSP = 0;
			}
			NotifyRecoveryValue(7, amount, maxSP);
		}

		unsigned short spTime = 0;
		int spCost = 1;
		if (GetCategorySecondJob(m_characterInfo.job) != JT_NINJA && (m_characterPInfo.effectState & EFFECTSTATE_BURROW))
		{
			spTime = (m_pcSkill.GetSkillLevel(SKID_TF_HIDING, 0) + 4) * 1000;
		}
		else if (m_characterPInfo.effectState & EFFECTSTATE_HIDING)
		{
			if (GetEffective(EFST_INVISIBILITY, 0) == 0)
			{
			if (GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
			{
				spTime = 1000;
				spCost = GetEffective(EFST_CLOAKINGEXCEED, 1);
			}
			else
			{
			if (GetEffective(EFST_NEWMOON, 0) != 0)  // 0x483b12
			{
				spTime = 1000;
				spCost = 1;
			}
			else
			{
			spTime = (unsigned short)GetEffective(EFST_CHASEWALK, 2);
			if (spTime > 0)
			{
				spCost = GetEffective(EFST_CHASEWALK, 1);
				if (now - m_characterTimeInfo.SPLastHealTime > spTime)
				{
					if (GetEffective(EFST_SOULLINK, 0) == 17)
						SetEffective(EFST_CHASEWALK2, 300000, 1, 0, 0, 1);
					else
						SetEffective(EFST_CHASEWALK2, 30000, 1, 0, 0, 1);
				}
			}
			else
			{
				spTime = (unsigned short)g_skillTypeInfoMgr.SendMsg(NULL, SKID_AS_CLOAKING, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AS_CLOAKING, 0), 0, 0, MSGpar::CVar());
			}
			}
		}
			}
		}
		else
		{
			int value = GetEffective(EFST_MAXIMIZE, 0);
			if (value != 0)
				spTime = value * 1000;
			if (GetEffective(EFST_BDPLAYING, 0) != 0)
			{
				spTime = GetEffective(EFST_BDPLAYING, 0);
				if (GetEffective(EFST_MOON, 0) != 0)
					spCost = GetEffective(EFST_MOON, 0);
				if (GetEffective(EFST_LONGING, 0) != 0)
					spCost = GetEffective(EFST_LONGING, 0);
				if (GetEffective(EFST_HERMODE, 0) == 5)
					spCost = 5;
			}
		}
		if (spTime > 0)
		{
			if (now - m_characterTimeInfo.SPLastHealTime > spTime)
			{
				m_characterTimeInfo.SPLastHealTime = now;
				UpdateParameterValue(VAR_SP, -spCost);
				if (m_SPAmount == 0)
				{
					if (GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
						ResetEffective(EFST_CLOAKINGEXCEED, 0);
					if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
						ResetEffectState(EFFECTSTATE_BURROW);
					if (m_characterPInfo.effectState & EFFECTSTATE_HIDING)
						ResetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
					ResetEffective(EFST_MAXIMIZE, 0);
					if (GetEffective(EFST_BDPLAYING, 0) != 0)
					{
						CCharacterMgr::GetObj()->SendMsg(NULL, m_pcSkill.m_partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0, MSGpar::CVar());
						m_pcSkill.DestroyPlayingSkill();
					}
					if (GetEffective(EFST_TENSIONRELAX, 0) != 0)
						ResetEffective(EFST_TENSIONRELAX, 0);
				}
			}
		}
		else
		{
			if (isSPHeal != 0)
			{
			const int spVelocity = m_pcClientUpdater.GetSPHealVelocity();
			if (now - m_characterTimeInfo.SPLastHealTime > (unsigned long)spVelocity)
			{
				m_characterTimeInfo.SPLastHealTime = now;
				if (IsSetting(0))
				{
					if (maxSP > m_SPAmount)
					{
						int intValue = GetIntValue();
						int base = maxSP / 100 + 1;
						int plus = intValue / 6;
						int heal = (plus + base) * m_characterTimeInfo.SPAcceleration / 100;
						const int bonus = intValue >= 120 ? (intValue - 112) / 2 : 0;
						UpdateParameterValue(VAR_SP, max(0, bonus + heal + plus + base));
					}
				}
				else if (m_SPAmount < GetMaxSP())
					m_SPAmount += 1;
			}
			}
		}

		if (now - m_gageRefreshTime > 900)
		{
			m_gageRefreshTime = now;
			if (!IsSetting(0))
			{
				m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
				m_pcClientUpdater.NotifyParameter(VAR_SP, m_SPAmount);
			}
		}
	}

checked:
	m_pcBattle.ProcessItemHealRegularly();
	if (GetEffective(EFST_CLOAKING, 0) != 0)
	{
		if (IsMovableAround(1))
		{
			if (m_pcSkill.GetSkillLevel(SKID_AS_CLOAKING, 0) <= 2)
				ResetEffectState(EFFECTSTATE_HIDING);
			else
			{
				UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
				if (GetEffective(EFST_CLOAKING, 2) == 0)
					UpdateEffective(EFST_CLOAKING, 1, 2);
			}
		}
		else
		{
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			if (GetEffective(EFST_CLOAKING, 2) == 1)
				UpdateEffective(EFST_CLOAKING, -1, 2);
		}
	}

	const int saveMinutes = CGVar::GetObj()->m_character_data_save_interval_minute;
	if (saveMinutes * 60000 + GetServerRandom(1000, 20000) + m_characterTimeInfo.LastCharInfoSaveTime < now)
	{
		m_characterTimeInfo.LastCharInfoSaveTime = now;
		if (m_isValid == 1)
		{
			if (m_isGuildStoreOpen == true)
				AsyncSaveGuildStore(false);
			else
				AsyncSaveStore(false);
			CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
			if (cpDBWork != NULL)
			{
				cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_ANYTIME, GetAccountID(), GetCharacterID());
				GetDBInfo(2, cpDBWork->m_CharacterData.m_data);
				memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName), m_characterInfo.characterName, 24);
				GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
				cpDBWork->m_CharacterData.m_bActive = true;
				if (m_pcSkill.m_warpInfo.size() != 0)
					cpDBWork->m_WaprpInfoData.SetWarpInfo(m_pcSkill.m_warpInfo);
				m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
				cpDBWork->m_BodyItemData.m_bActive = true;
				if (m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
				{
					m_pcitemInventoryMgr.GetCartItemDBFormat(cpDBWork->m_CartItemData.m_ItemDBFmtBuffer);
					cpDBWork->m_CartItemData.m_bActive = true;
				}
				if (!NAsyncDBMgr::GetObj()->RequestWork(cpDBWork))
					CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
			}
		}
	}

	ProcessPKInfo();
	for (std::map<int, unsigned long>::iterator it = m_effectStateTimeL.begin(); it != m_effectStateTimeL.end(); )
	{
		if (now > it->second)
		{
			ResetEffectState(it->first);
			it = m_effectStateTimeL.erase(it);
		}
		else
			++it;
	}
	ProcessAllEffective();
	ProcessStatusAmount();

	if (m_characterPInfo.effectState & EFFECTSTATE_RUWACH)
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_AL_RUWACH;
		msg.actionType = ACTION_SKILL;
		msg.srcAID = 0;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		DetectHidingCharacter(m_characterTimeInfo.SightRange, &msg, m_characterTimeInfo.SightplusAttackPower, 0, 0);
	}
	if (m_characterPInfo.effectState & EFFECTSTATE_SIGHT)
		DetectHidingCharacter(m_characterTimeInfo.SightRange, NULL, 0, 0, 0);

	EFFECTIVE_INFO* info = GetEffectiveInfo(198);
	if (info != NULL)
	{
		MSG_TYPE2_THREEDWORD data;
		data.data1 = 1006;
		data.data2 = 1;
		data.data3 = 0;  // 0x4840a5
		SplashAttack(100, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, info->val[0], info->val[0], m_characterInfo.accountID, &data, info->val[1], 1);
	}

	long lastTime;
	GetAttackLastTime(lastTime);
	if (IsLockOnMode() && lastTime + GetAttackMotionTime() * 2 < now)
		m_packetHandler.LockOnAttack();

	if (m_BodyStateTime[0] != 0 && now > m_BodyStateTime[0])
	{
		m_BodyStateTime[0] = 0;
		if (state == 5)
		{
			m_BodyStateTime[1] = 0;
			m_BodyStateTime[2] = 0;
		}
		else
			SetBodyState((short)m_BodyStateValue);
	}
	if (m_BodyStateTime[1] != 0 && m_BodyStateTime[1] != 9999 && now > m_BodyStateTime[1])
	{
		m_BodyStateTime[1] = 0;
		m_BodyStateValue = 0;
		SetBodyState(BODYSTATE_NORMAL);
	}

	if (state != 5 && GetEffective(EFST_AUTOBERSERK, 0) != 0)
	{
		if (GetEffective(EFST_PROVOKE, 0) != 11)
		{
			if (m_HPAmount <= GetMaxHP() * 25 / 100)
				SetEffective(EFST_PROVOKE, 9999, 11, 0, 0, 0);
		}
		else if (m_HPAmount > GetMaxHP() * 25 / 100)
			ResetEffective(EFST_PROVOKE, 0);
	}
	if (GetEffective(EFST_ENERGYCOAT, 0) != 0 && m_SPAmount == 0)
		ResetEffective(EFST_ENERGYCOAT, 0);

	for (int i = 0; i < 9; ++i)
	{
		if (m_HealthStateTime[i][0] != 0 && now > m_HealthStateTime[i][0])
		{
			if (state == 5)
			{
				m_HealthStateTime[i][0] = 0;
				m_HealthStateTime[i][1] = 0;
				continue;
			}
			SetHealthState((unsigned short)m_HealthStateValue[i]);
			m_HealthStateTime[i][0] = 0;
		}
		if (m_HealthStateTime[i][1] != 0 && m_HealthStateTime[i][1] != 9999 && now > m_HealthStateTime[i][1])
		{
			ResetHealthState((unsigned short)(1 << i));
			m_HealthStateTime[i][1] = 0;
		}
	}

	m_pcBattle.CheckStateChange();
	CheckSpecialState(now);
	m_pcSkill.UpdateCharmsInfo();
	m_pcSkill.UpdateSpiritsInfo();
	CheckPalmStrike();
	if (state != 5)
		m_pcItem.CheckStateSpecialItem();
	m_pcSkill.UpdateMillenniumShield();
	m_pcSkill.UpdateForceOfVanguard();
	if (m_characterTimeInfo.ChangeSpeedTime != 0 && m_characterTimeInfo.ChangeSpeedTime < now)
	{
		UpdateParameterValue(VAR_CHANGESPEED, 100);
		UpdateParameterValue(VAR_CHANGESPEEDTIME, 0);
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
	}
	m_pcSkill.UpdateSoulsInfo();  // 0x48433b
}

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_MAPINFO
{
	short PacketType;
	short type;
};

#pragma pack(pop)

// CPCPacketHandler's first virtual function (its OnProcess, vt+0): PCPacketHandler.h doesn't declare its virtual functions
struct CPCPacketHandlerVt
{
	virtual int OnProcess();
};


// OFFSET: 0x0048E716
// FUNCTION: fn_04057
bool CPC::IsSkillEnable(int in_SKID, int in_Level , int in_xPos , int in_yPos)
{
	return IsSkillEnable(in_SKID, in_Level, NULL) != 0;
}

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(CPC* const in_cpPlayer, int in_SKID, int in_Count);
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(CPC* const in_cpPlayer, int in_SKID, int in_OtherSKID);


// OFFSET: 0x0048DB49
// FUNCTION: fn_04056
int CPC::IsSkillEnable(int SKID, int level, CCharacter* target)
{
	CITP* weapon = GetITPEquipedWeapon();
	int result = 1;
	int cause = USESKILL_FAIL;
	if (!IsSkillEnableMapProperty(SKID))
		return 0;

	int kyomu = GetEffective(EFST_KYOMU, 0);
	if (kyomu > 0)
	{
		static SK_KG_KYOMU* cpSK_KG_KYOMU = (SK_KG_KYOMU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KG_KYOMU);
		if (cpSK_KG_KYOMU->IsSuccessCastingSkill(kyomu))
		{
			SkillUseAck((unsigned short)SKID, 0, false, (unsigned char)cause);
			return 0;
		}
	}
	if (GetEffective(EFST_UNLUCKY, 0) != 0 && !ESTATE_UNLUCKY::UseSkill(this))
		return 0;
	if (!m_pcSkill.IsEndPostdelaySkill(SKID))
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
		return 0;
	}
	if (g_skillTypeInfoMgr.IsSkillCategory((unsigned short)SKID, 6) == 1)
	{
		if ((GetEffectState() & EFFECTSTATE_MADOGEAR) == 0)
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_MADOGEAR);
			return 0;
		}
	}
	else if ((GetEffectState() & EFFECTSTATE_MADOGEAR) != 0)
	{
		PC_SKILL_INFO* info = m_pcSkill.GetSkill((unsigned short)SKID, 0);
		if (info == NULL || (info->type != 2 && !SK_NC_MADOGEAR::IsSkillUseable(SKID)))
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_MADOGEAR_RIDE);
			return 0;
		}
	}
	if (target != NULL && (target->GetEffectState() & EFFECTSTATE_MADOGEAR) != 0 && !SK_NC_MADOGEAR::IsTarget(SKID))
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_TOTARGET);
		return 0;
	}
	CSkillTypeInfo* skillInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
	if (skillInfo == NULL)
	{
		SkillUseAck((unsigned short)SKID, 0, false, (unsigned char)cause);
		return 0;
	}
	if (skillInfo->GetType() == SKILLTYPE_TOCHARACTER && target != NULL && target->GetEffective(EFST_STEALTHFIELD, 0) != 0)
	{
		SkillUseAck((unsigned short)SKID, 0, false, (unsigned char)cause);
		return 0;
	}

	switch (SKID)
	{
	case SKID_RETURN_TO_ELDICASTES:
		if (GetEffective(EFST_RETURN_TO_ELDICASTES, 0) != 0)
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
			return 0;
		}
		break;
	case SKID_SM_MAGNUM:
		if (m_HPAmount <= g_skillTypeInfoMgr.SendMsg(NULL, SKID, SM_GETINFO_SKILL, level, 0, 0 , MSGpar::CVar()))
		{
			result = 0;
			cause = USESKILL_FAIL_HP_INSUFFICIENT;
		}
		break;
	case SKID_MG_FIREWALL:
		if (m_pcSkill.GetFireWallIndex() == -1)
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_SUMMON);
			return 0;
		}
		break;
	case SKID_AL_TELEPORT:
		if (m_pcSkill.GetSkillType((unsigned short)SKID) != 2 && !IsItPossible(1))
		{
			PACKET_ZC_NOTIFY_MAPINFO packet;
			packet.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
			packet.type = 0;
			Send(sizeof(packet), (char*)&packet);
			return 0;
		}
		break;
	case SKID_SM_ENDURE:
		if (!m_pcSkill.IsEndPostdelaySkill(8))
			result = 0;
		break;
	case SKID_AL_HOLYWATER:
		if (!IsUsableCellforWaterSkill(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos) || !m_pcSkill.IsMakableItemByItem(523))
			result = 0;
		break;
	case SKID_KN_TWOHANDQUICKEN:
		if (weapon == NULL)
			result = 0;
		else if (weapon->GetClass() != WEAPONTYPE_TWOHANDSWORD)
		{
			result = 0;
			cause = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_KN_BRANDISHSPEAR:
		if ((GetEffectState() & EFFECTSTATE_CHICKEN) == 0 && !DragonStuff::IsMount(GetEffectState(), DragonStuff::KINDMASK_ALL))
		{
			result = 0;
			break;
		}
	case SKID_KN_PIERCE:
	case SKID_KN_SPEARSTAB:
	case SKID_KN_SPEARBOOMERANG:
		if (weapon == NULL)
			result = 0;
		else
		{
			short weaponClass = weapon->GetClass();
			if (weaponClass != WEAPONTYPE_SPEAR && weaponClass != WEAPONTYPE_TWOHANDSPEAR)
			{
				result = 0;
				cause = USESKILL_FAIL_THIS_WEAPON;
			}
		}
		break;
	case SKID_WZ_WATERBALL:
	{
		if (m_mapRes == NULL)
		{
			result = 0;
			break;
		}
		if ((int)m_InstantVar((CInstantVar::enumVAR)40) > 0)
			break;
		int range = 0;
		int found = 0;
		if (level >= 4)
			range = 2;
		else if (level >= 2)
			range = 1;
		for (int i = -range; i <= range; ++i)
		{
			for (int j = -range; j <= range; ++j)
			{
				if (IsUsableCellforWaterSkill(m_pathInfo.m_moveInfo.xPos + j, m_pathInfo.m_moveInfo.yPos + i)
					&& m_mapRes->IsDirectPath(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_pathInfo.m_moveInfo.xPos + j, m_pathInfo.m_moveInfo.yPos + i, 0))
					found = 1;
			}
		}
		if (found != 0)
			break;
		result = 0;
		break;
	}
	case SKID_HT_BLITZBEAT:
	case SKID_HT_DETECTING:
	case SKID_HT_SPRINGTRAP:
		if ((GetEffectState() & EFFECTSTATE_BIRD) == 0)
			result = 0;
		break;
	case SKID_BS_ADRENALINE:
		if (weapon == NULL)
			result = 0;
		else
		{
			short weaponClass = weapon->GetClass();
			if (weaponClass != WEAPONTYPE_AXE && weaponClass != WEAPONTYPE_TWOHANDAXE && weaponClass != WEAPONTYPE_MACE && weaponClass != WEAPONTYPE_TWOHANDMACE)
			{
				result = 0;
				cause = USESKILL_FAIL_THIS_WEAPON;
			}
		}
		break;
	case SKID_WZ_QUAGMIRE:
		if (m_pcSkill.GetLimitedSkillNum(SKID_WZ_QUAGMIRE) >= 3)
			result = 0;
		break;
	case SKID_WZ_FIREPILLAR:
		if (m_pcSkill.GetLimitedSkillNum(SKID_WZ_FIREPILLAR) >= 5)
			result = 0;
		break;
	case SKID_AS_SONICBLOW:
	case SKID_AS_GRIMTOOTH:
		if ((SKID == SKID_AS_GRIMTOOTH && (GetEffectState() & EFFECTSTATE_BURROW) == 0) || weapon == NULL)
			result = 0;
		else if (weapon->GetClass() != WEAPONTYPE_CATARRH)
		{
			result = 0;
			cause = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_AC_MAKINGARROW:
	case SKID_TF_PICKSTONE:
		if (m_pcitemInventoryMgr.GetBodyItemWeightByPercent() >= CGVar::GetObj()->GetRecoverPenaltyOverweight())
			result = 0;
		break;
	case SKID_TF_THROWSTONE:
	{
		if (GetItemCount(7049) < 1)
			result = 0;
		break;
	}
	case SKID_MC_CARTREVOLUTION:
	case SKID_MC_CHANGECART:
	{
		int isCartOn;
		GetParameterValue(VAR_ISCARTON, isCartOn);
		if (m_pcSkill.GetSkillLevel(SKID_MC_PUSHCART, 1) < 1 || isCartOn == 0)
			result = 0;
		break;
	}
	case SKID_WE_MALE:
	{
		int amount;
		int maxAmount;
		GetParameterValue(VAR_HP, amount);
		GetParameterValue(VAR_MAXHP, maxAmount);
		if (amount * 100 / maxAmount <= 10)
			return 0;
		if (maxAmount >= 10)
			break;
#pragma pack(push, 1)
		struct { short PacketType; short MsgID; int Color; } packet = { 0x9cd, 0xb18, 0xff };
#pragma pack(pop)
		Send(sizeof(packet), (char*)&packet);
		return 0;
	}
	case SKID_WE_FEMALE:
	{
		int amount = 0;
		int maxAmount = 0;
		GetParameterValue(VAR_SP, amount);
		GetParameterValue(VAR_MAXSP, maxAmount);
		if (maxAmount <= 0)
			return 0;
		if (amount * 100 / maxAmount <= 10)
			return 0;
		if (maxAmount >= 10)
			break;
#pragma pack(push, 1)
		struct { short PacketType; short MsgID; int Color; } packet = { 0x9cd, 0xb19, 0xff };
#pragma pack(pop)
		Send(sizeof(packet), (char*)&packet);
		return 0;
	}
	case SKID_WE_CALLPARTNER:
		if (m_pcSkill.GetLimitedSkillNum(SKID_WE_CALLPARTNER) > 0)
			return 0;
		break;
	case SKID_WE_CALLPARENT:
	case SKID_WE_CALLBABY:
		if (m_pcSkill.GetLimitedSkillNum(SKID) > 0)
			return 0;
		break;
	case SKID_AL_WARP:
		break;
	case SKID_WZ_ICEWALL:
		break;
	case SKID_TF_BACKSLIDING:
		break;
	case SKID_BS_HAMMERFALL:
		if (weapon == NULL)
			result = 0;
		break;
	case SKID_BS_OVERTHRUST:
	case SKID_WS_OVERTHRUSTMAX:
		if (weapon == NULL)
			result = 0;
		break;
	case SKID_BS_ADRENALINE2:
		break;
	case SKID_KN_ONEHAND:
		if (GetEffective(EFST_SOULLINK, 0) != 7)
			result = 0;
		if (weapon == NULL)
			result = 0;
		else if (weapon->GetClass() != WEAPONTYPE_SWORD)
		{
			result = 0;
			cause = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_RG_CLOSECONFINE:
		if (target == NULL)
		{
			cause = USESKILL_FAIL;
			result = 0;
		}
		else
		if (!target->IsTarget(this, 1))
		{
			cause = USESKILL_FAIL_TOTARGET;
			result = 0;
		}
		break;
	case SKID_AC_DOUBLE:
	case SKID_AC_SHOWER:
	case SKID_AC_CHARGEARROW:
	case SKID_HT_POWER:
	case SKID_HT_PHANTASMIC:
		if (weapon == NULL)
			result = 0;
		else if (weapon->GetClass() != WEAPONTYPE_BOW)
		{
			result = 0;
			cause = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_AM_PHARMACY:
	case SKID_SA_CREATECON:
		break;
	case SKID_GS_ADJUSTMENT:
		if (GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0)
			result = 0;
		break;
	case SKID_GS_CRACKER:
		if (weapon == NULL || weapon->GetType() != TYPE_GUN)
		{
			cause = USESKILL_FAIL_THIS_WEAPON;
			result = 0;
		}
		else if (m_pcSkill.GetNumOfSpirits() < 1)
			result = 0;
		else
		{
			IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
			if (arrow != NULL && arrow->GetCount() >= 1)
				return 1;
			result = 0;
		}
		break;
	case SKID_GS_INCREASING:
		if (m_pcSkill.GetNumOfSpirits() < g_skillTypeInfoMgr.SendMsg(NULL, SKID, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar()))
			result = 0;
		break;
	case SKID_GS_DISARM:
		if (weapon != NULL && (weapon->GetClass() == WPCLASS_GUN_HANDGUN || weapon->GetClass() == WPCLASS_GUN_RIFLE))
		{
			if (m_pcitemInventoryMgr.GetEquipedArrow() != NULL)
				return 1;
			result = 0;
			break;
		}
		result = 0;
		cause = USESKILL_FAIL_THIS_WEAPON;
		break;
	case SKID_GS_DESPERADO:
		if (weapon != NULL && weapon->GetClass() == WPCLASS_GUN_HANDGUN)
		{
			IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
			if (arrow != NULL)
			{
				short need;
				switch (SKID)
				{
					need = 5;
					break;
				case SKID_GS_DESPERADO:
					need = 10;
					break;
				default:
					need = 1;
					break;
				}
				if (arrow->GetCount() >= need)
					return 1;
			}
			result = 0;
			break;
		}
		result = 0;
		cause = USESKILL_FAIL_THIS_WEAPON;
		break;
	case SKID_GS_GATLINGFEVER:
		if (weapon != NULL && weapon->GetClass() == WPCLASS_GUN_GATLING)
			return 1;
		result = 0;
		cause = USESKILL_FAIL_THIS_WEAPON;
		break;
	case SKID_NJ_HUUMA:
		if (weapon == NULL || weapon->GetClass() != WPCLASS_SYURIKEN)
		{
			result = 0;
			cause = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_NJ_ZENYNAGE:
		if (m_characterInfo.money < g_skillTypeInfoMgr.SendMsg(NULL, SKID, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar()))
		{
			result = 0;
			cause = USESKILL_FAIL_MONEY;
		}
		break;
	case SKID_NJ_SHADOWJUMP:
	case SKID_NJ_KIRIKAGE:
		if ((GetEffectState() & EFFECTSTATE_BURROW) == 0)
			result = 0;
		break;
	case SKID_NJ_KAENSIN:
	case SKID_NJ_BAKUENRYU:
		if (GetItemCount(7521) <= 0)
			result = 0;
		break;
	case SKID_NJ_SUITON:
	case SKID_NJ_HYOUSYOURAKU:
		if (GetItemCount(7522) <= 0)
			result = 0;
		break;
	case SKID_NJ_RAIGEKISAI:
	case SKID_NJ_KAMAITACHI:
		if (GetItemCount(7523) <= 0)
			result = 0;
		break;
	case SKID_NJ_ISSEN:
		if (GetEffective(EFST_NJ_NEN, 0) == 0 || m_HPAmount < 2)
			result = 0;
		break;
	case SKID_NJ_BUNSINJYUTSU:
		if (GetEffective(EFST_NJ_NEN, 0) == 0 || GetItemCount(7524) <= 0)
			result = 0;
		break;
	case SKID_TF_HIDING:
	case SKID_AS_CLOAKING:
	case SKID_KO_YAMIKUMO:
		if (GetEffective(EFST_WUGBITE, 0) != 0)
			result = 0;
		if (GetEffective(EFST_BODYPAINT, 0) != 0)
			result = 0;
		break;
	case SKID_ALL_ODINS_RECALL:
		if (IsItPossible(14))  // 0x48e657
			result = 0;
		break;
	default:
		if (!g_skillTypeInfoMgr.IsThirdSkill(SKID))
		{
			if (g_skillTypeInfoMgr.IsSkillCategory((unsigned short)SKID, 4))
				result = IsSkillEnable22_1(SKID, level, cause, target);
			else if (g_skillTypeInfoMgr.IsSkillCategory((unsigned short)SKID, 5))
				result = IsSkillEnable22_2(SKID, level, cause, target);
			else if (g_skillTypeInfoMgr.IsSpellConditionSkill(SKID))
				result = skillInfo->IsSpellConditionGratify(this, target, level, cause);
		}
		else
			result = skillInfo->IsSpellConditionGratify(this, target, level, cause);
		break;
	}

	if (result == 0)
		SkillUseAck((unsigned short)SKID, 0, false, (unsigned char)cause);
	return result;
}

// OFFSET: 0x00485A24
// FUNCTION: fn_03842
void CPC::DispatchCommand(__int64 in_Command)
{
	COMMAND_QUEUE* cmd = (COMMAND_QUEUE*)in_Command;
	switch (cmd->commandID)
	{
	case USE_SKILL_IN:
	{
		ResetEffectOfTargets(EFST_CURSEDCIRCLE_TARGET);
		ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
		OnUseSkill(cmd->par1, cmd->par2, cmd->par3, cmd->par4, 0);
		if (cmd->par1 != 2247)
			ResetEffective(EFST_CAMOUFLAGE, 0);
		m_magicTargetAID = 0;
		m_pcBattle.OnDoubleCasting(cmd->par1, cmd->par2, cmd->par3, cmd->par4);
		break;
	}
	case USE_GROUNDSKILL_IN:
	{
		ResetEffective(EFST_CAMOUFLAGE, 0);
		ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
		ResetEffectOfTargets(EFST_CURSEDCIRCLE_TARGET);
		OnUseGroundSkill(cmd->par1, cmd->par2, cmd->par3, cmd->par4, cmd->par5, cmd->par6);
		break;
	}
	case SPEED_CHANGE_IN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case PKMODE_OFF_IN:
		m_isPKModeON = 0;
		MultiCastStateInfo();
		break;
	case SPLASH_ATTACK_IN:
	{
		const int SKID = cmd->par1;
		if (SKID == 0)
		{
			MSG_TYPE2_THREEDWORD msg(0, cmd->par5, 0);
			SplashAttack(100, (short)cmd->par2, (short)cmd->par3, 0, m_characterInfo.splashRange, m_characterInfo.splashRange, cmd->par4, &msg, 100, 1);
		}
		else if (SKID == 318 || SKID == 326)
		{
			MSG_TYPE2_THREEDWORD msg(SKID, cmd->par5, 0);
			SplashAttack(0, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, 15, 15, cmd->sender, &msg, cmd->par2, 1);
		}
		break;
	}
	case TELEPORT_IN:
	{
		if (GetState() == CHARACTER_STATE_DEAD)
			break;
		if (cmd->par1 == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 6199, "TELEPORT_IN, MapName == NULL");
			break;
		}
		MAPMOVE_MSG move;
		strncpy(move.mapName, (char*)cmd->par1, 16);
		move.xPos = (short)cmd->par2;
		move.yPos = (short)cmd->par3;
		move.type = cmd->par4;
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
		break;
	}
	case KNUCKBACKED_IN:
		if (m_mapRes != NULL && m_mapRes->IsMovableCell(cmd->par2, cmd->par3))
			CCharacterMgr::GetObj()->SendMsg(this, cmd->par1, CM_KNOCKBACK, cmd->par2, cmd->par3, 1, MSGpar::CVar());
		break;
	case USE_AUTOSPELL_IN:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(cmd->par2, 4);
		if (target == NULL)
			break;
		if (m_mapRes != NULL && m_mapRes->IsItPossible(12))
			break;
		m_pcBattle.UseAutoSpell((unsigned short)cmd->par1, target, (short)cmd->par3, cmd->par7);
		break;
	}
	case USE_AUTOSPELL_GROUND_IN:
		if (m_mapRes != NULL && m_mapRes->IsItPossible(12))
			break;
		m_pcBattle.UseAutoSpellToGround((unsigned short)cmd->par1, (short)cmd->par2, (short)cmd->par3, (short)cmd->par4);
		break;
	case REQUEST_SIT_IN:
		m_packetHandler.RequestSit();
		break;
	case USE_OB_OBOROGENSOU_TRANSITION_ATK:
	{
		if (IsDeadState())
			break;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_OB_OBOROGENSOU_TRANSITION_ATK;
		msg.m_SKLevel = -1;
		msg.msgtype = 1;
		msg.skLevel = 1;
		msg.par1 = cmd->par1;
		msg.targetAID = cmd->par2;
		msg.m_Cell1 = 0;
		msg.m_Cell2 = 0;
		msg.actionType = ACTION_SKILL;
		msg.bSilenceSkill = true;
		msg.m_Kind = 0;
		SkillAttack(&msg, 100, 100, 0);
		break;
	}
	case IMPLICIT_ATTACKED_SP_IN:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(cmd->par2, 0);
		if (target == NULL)
			break;
		int effectState = 0;
		target->GetParameterValue(VAR_EFFECTSTATE, effectState);
		if (effectState & EFFECTSTATE_SPECIALHIDING)
			break;
		target->UpdateParameterValue(VAR_SP, -cmd->par1);
		break;
	}
	case 6:
	case 40:
	case MULTIPLE_ATTACKED_IN:
	case IMPLICIT_ATTACKED_HP_IN:
	{
		int bodyState;
		short vanguard;
		if (GetState() == CHARACTER_STATE_DEAD && GetEffective(EFST_TRICKDEAD, 0) == 0)
			goto progress;
		bodyState = GetBodyState();
		if (GetState() == CHARACTER_STATE_SIT)
		{
			SetState(1);
		}
		if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
			ResetEffectState(EFFECTSTATE_BURROW);
		if ((m_characterPInfo.effectState & EFFECTSTATE_HIDING) && GetEffective(EFST_INVISIBILITY, 0) == 0)
		{
			const int cloakingExceed = GetEffective(EFST_CLOAKINGEXCEED, 0);
			const int newMoon = GetEffective(EFST_NEWMOON, 0);
			if (cloakingExceed > 0)
			{
				if (cloakingExceed == 1)
					ResetEffective(EFST_CLOAKINGEXCEED, 0);
				else
					UpdateEffective(EFST_CLOAKINGEXCEED, -1, 0);
			}
			else if (newMoon > 0)
			{
				if (newMoon == 1)
					ResetEffective(EFST_NEWMOON, 0);
				else
					UpdateEffective(EFST_NEWMOON, -1, 0);
			}
			else
				ResetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
		}
		if (GetEffective(EFST_TENSIONRELAX, 0) != 0)
			ResetEffective(EFST_TENSIONRELAX, 0);
		if (IsDamageMotionPossible() && m_pathInfo.m_moveInfo.state == 0)
			m_pcClientUpdater.StopMove();
		switch (cmd->par6 % 10)
		{
		case 3:
			ResetEffective(EFST_COLD, 0);
			ResetEffective(EFST_THORNS_TRAP, 0);
			break;
		case 2:
			ResetEffective(EFST_MAGNETICFIELD, 0);
			break;
		}
		ResetEffective(EFST_CAMOUFLAGE, 0);
		ResetEffective(EFST_SUHIDE, 0);
		ResetEffective(EFST_SIREN, 0);
		ResetHandicapState(this, HANDICAPSTATE_DEEPSLEEP);
		if (GetEffectState() & EFFECTSTATE_MADOGEAR)
		{
			int heat = (cmd->par6 % 10 == 3) ? 3 : 1;
			EFFECTIVE_INFO* info = GetEffectiveInfo(372);
			if (info != NULL)
			{
				heat += GetEffective(EFST_OVERHEAT_LIMITPOINT, 1);
				if (heat > 999)
					heat = 999;
				info->val[0] = timeGetTime();
				info->val[1] = heat;
			}
			else
				SetEffective(EFST_OVERHEAT_LIMITPOINT, 9999, timeGetTime(), heat, 0, 0);
			if (heat >= 100 && GetEffective(EFST_OVERHEAT, 0) == 0 && heat >= SK_NC_MAINFRAME::GetExpireOverHeatLimitPoint(this))
				SetEffective(EFST_OVERHEAT, 9999, heat, 1, 0, 0);
		}
		vanguard = (short)GetEffective(EFST_FORCEOFVANGUARD, 2);
		if (vanguard != 0 && GetServerRandom(0, 20000) % 100 < vanguard)
			m_pcSkill.AddForceOfVanguard(SKID_NV_BASIC);
		if (GetEffective(EFST_CIRCLE_OF_FIRE_OPTION, 0) != 0)
			ESTATE_CIRCLE_OF_FIRE_OPTION::Operation(this, GetEffective(EFST_CIRCLE_OF_FIRE_OPTION, 1));
		const unsigned long damage = cmd->par1;
		const unsigned long hpBefore = (int)m_HPAmount;
		m_HPAmount += -(int)damage;
		if (GetEffective(EFST_BDPLAYING, 0) != 0 && damage >= (unsigned long)(GetMaxHP() / 4))
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pcSkill.m_partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0, MSGpar::CVar());
			m_pcSkill.DestroyPlayingSkill();
		}
		ResetEffective(EFST_MEIKYOUSISUI, 0);
		if (cmd->commandID != IMPLICIT_ATTACKED_HP_IN)
		{
			CCharacter* attacker = CCharacterMgr::GetObj()->FastFindCharacter(cmd->sender);
			CCharacterMgr::GetObj()->SendMsg(this, attacker, CM_PROCESSEFFECT_ATTACK, damage, cmd->par4, cmd->par3, MSGpar::CVar());
			if (attacker != NULL)
				m_pcBattle.ApplyEffect_ATKED(attacker, cmd->par4, (cmd->par3 >> 1) & 1, (unsigned short)cmd->par5, damage);
		}
		m_attackedEvent.Call(this);
		if (cmd->par5 == 0)
			m_normalAttackedEvent.Call(this);
		if (m_HPAmount <= 0)
		{
			if (GetCategorySecondJob(m_characterInfo.job) == JT_SUPERNOVICE && m_specialDeath != 0)
			{
				PARAMVALUE nextExp = g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job);
				PARAMVALUE exp = GetParameterValue64(VAR_EXP);
				const int percent = (int)((double)exp / (double)nextExp * 100.0);
				if (nextExp != 0 && percent >= 99)
				{
					int maxHP;
					GetParameterValue(VAR_MAXHP, maxHP);
					m_HPAmount = maxHP;
					m_specialDeath = 0;
					SetEffective(EFST_STEELBODY, 150000, 1, 0, 0, 0);
					NotifyUseSkill(SKID_MO_STEELBODY, m_characterInfo.accountID, m_characterInfo.accountID, 5, true);
				}
				else
				{
					CCharacter* const killer = CCharacterMgr::GetObj()->FastFindCharacter(cmd->sender);
					if (killer != NULL)
					{
						if (killer->GetType() != PC_TYPE)
						{
							int job = 0;
							killer->GetParameterValue(VAR_JOB, job);
							UpdateAchievement(this, ACHEVENT_HUNT2, 1, job);
						}
						else if (cmd->par5 > 0)
						{
							UpdateAchievement(this, ACHEVENT_KILL_BY_SKILL2, 1, cmd->par5);
							if (killer->GetType() == PC_TYPE)
							{
								UpdateAchievement(static_cast<CPC*>(killer), ACHEVENT_KILL_BY_SKILL, 1, cmd->par5);
								if (GetParameterValue64(VAR_MAXHP) <= hpBefore && hpBefore <= damage)
								{
									UpdateAchievement(static_cast<CPC*>(killer), ACHEVENT_KILL_BY_SKILL_AT_ONCE, 1);
									UpdateAchievement(this, ACHEVENT_KILL_BY_SKILL_AT_ONCE2, 1);
								}
							}
						}
					}
					m_pcClientUpdater.OnDead(cmd->sender);
				}
			}
			else
			{
				CCharacter* const killer = CCharacterMgr::GetObj()->FastFindCharacter(cmd->sender);
				if (killer != NULL)
				{
					if (killer->GetType() != PC_TYPE)
					{
						int job = 0;
						killer->GetParameterValue(VAR_JOB, job);
						UpdateAchievement(this, ACHEVENT_HUNT2, 1, job);
					}
					else if (cmd->par5 > 0)
					{
						UpdateAchievement(this, ACHEVENT_KILL_BY_SKILL2, 1, cmd->par5);
						if (killer->GetType() == PC_TYPE)
						{
							UpdateAchievement(static_cast<CPC*>(killer), ACHEVENT_KILL_BY_SKILL, 1, cmd->par5);
							int maxHP = 0;
							GetParameterValue(VAR_MAXHP, maxHP);
							if ((unsigned long)maxHP <= hpBefore && hpBefore <= damage)
							{
								UpdateAchievement(static_cast<CPC*>(killer), ACHEVENT_KILL_BY_SKILL_AT_ONCE, 1);
								UpdateAchievement(this, ACHEVENT_KILL_BY_SKILL_AT_ONCE2, 1);
							}
						}
					}
				}
				m_pcClientUpdater.OnDead(cmd->sender);
			}
			CCharacter* const killer = CCharacterMgr::GetObj()->FastFindCharacter(cmd->sender);
			if (killer != NULL && killer->GetType() == PC_TYPE)
				CCharacterMgr::GetObj()->SendMsg(this, cmd->sender, CM_PROCESSEFFECT_KILL, (int)this, cmd->par4, cmd->par5, MSGpar::CVar());
		}
		if (GetEffective(EFST_BERSERK, 0) > 0 && m_HPAmount <= 100)
		{
			ResetEffective(EFST_BERSERK, 0);
			SetEffective(EFST_BERSERK, 300000, -1, 0, 0, 0);
		}
		m_pcClientUpdater.NotifyParameter(VAR_HP, m_HPAmount);
		if (IsCancelCasting())
			CancelCasting(0);
		if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP)
			SetBodyStateTimeInfo(0, 0, 0);
		SetLastAttackedTime(timeGetTime());
		if (GetEffective(EFST_TRICKDEAD, 0) != 0)
		{
			SetState(1);
			ResetEffective(EFST_TRICKDEAD, 0);
		}
		if (GetEffective(EFST_ENDURE, 1) > 0)
		{
			if (cmd->sender < 100000)
			{
				m_effectiveList[1].val[1]--;
				if (m_effectiveList[1].val[1] == 0)
					ResetEffective(EFST_ENDURE, 0);
			}
		}
		else if (GetEffective(EFST_ENDURE_MDEF, 1) > 0 && cmd->sender < 100000)
		{
			m_effectiveList[315].val[1]--;
			if (m_effectiveList[315].val[1] == 0)
				ResetEffective(EFST_ENDURE_MDEF, 0);
		}
progress:
		if (m_isProgress == true)
			OnStopedProgress();
		break;
	}
	case IMPLICIT_SPLASH_ATTACK_HP_IN:
	case IMPLICIT_SPLASH_ATTACK_SP_IN:
		SplashImplicitAttack(cmd->par1, (short)cmd->par2, (short)cmd->par3, m_characterInfo.splashRange, cmd->par4, cmd->commandID == IMPLICIT_SPLASH_ATTACK_SP_IN);
		break;
	case USE_EFST_IN:
		SetEffective(cmd->par1, cmd->par2, cmd->par3, cmd->par4, cmd->par5, 0);
		break;
	case EFFECT_TARGET_ADD_IN:
		AddEffectTarget(cmd->par1, cmd->par2);
		break;
	case EFFECT_TARGET_REMOVE_IN:
		RemoveEffectTarget(cmd->par1, cmd->par2);
		break;
	case EFFECT_RESET_ALL_IN:
		ResetEffective(cmd->par1, 0);
		break;
	case EFFECT_RESET_IN:
	case EFFECT_RESET_MAPMOVE_IN:
	case EFFECT_RESET_UNKNOWN73_IN:
	case EFFECT_RESET_LEAVE_IN:
		ResetEffective(cmd->par1, 0);
		break;
	case 72:
		ResetEffectState(cmd->par1);
		break;
	}
}

void MG_THUNDERSTORM(CActor* in_cpCaster, int in_xPos, int in_yPos, int in_SKLevel, int in_SPCost);  // PC1st_Magician.cpp
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPC, int in_SKID, int in_ITID, int in_Count);
  // other unit

#pragma pack(push, 1)
struct PACKET_ZC_WARPLIST
{
	short PacketType;
	unsigned short SKID;
	char mapName[4][16];
};
#pragma pack(pop)

// 2005's skills set their own delay after use; the later zones do it for all of them (BeginSkillPostDelay).
// The cells of a ground skill are one group since then.
#define OWN_POSTDELAY(time)
#define NEW_SKILL_GROUP() CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc()

// 0x489945: how many old traps (item 1065) a trap costs
// OFFSET: 0x00489945
// FUNCTION: fn_03946
int CPC::GetOldTrapCountFromSkillID(int in_SKID)
{
	int count = 0;
	switch (in_SKID)
	{
	case SKID_HT_SKIDTRAP:
	case SKID_HT_LANDMINE:
	case SKID_HT_ANKLESNARE:
	case SKID_HT_SANDMAN:
	case SKID_HT_TALKIEBOX:
		count = 1;
		break;
	case SKID_HT_SHOCKWAVE:
	case SKID_HT_FLASHER:
	case SKID_HT_FREEZINGTRAP:
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
		count = 2;
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 37295, "Not registered SKID(%d) GetOldTrapCountFromSkillID GID(%d)", in_SKID, GetCharacterID());
		break;
	}
	return count;
}

// INLINED
static __forceinline bool IsTrapSKID(int in_SKID)
{
	switch (in_SKID)
	{
	case SKID_HT_SKIDTRAP:
	case SKID_HT_LANDMINE:
	case SKID_HT_ANKLESNARE:
	case SKID_HT_SHOCKWAVE:
	case SKID_HT_SANDMAN:
	case SKID_HT_FLASHER:
	case SKID_HT_FREEZINGTRAP:
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
		return true;
	}
	return false;
}

// INLINED
static __forceinline int GetTrapJobFromSKID(int in_SKID)
{
	int job = 0;
	switch (in_SKID)
	{
	case SKID_HT_SKIDTRAP: job = JT_TRAP_SKIDTRAP; break;
	case SKID_HT_LANDMINE: job = JT_TRAP_LANDMINE; break;
	case SKID_HT_ANKLESNARE: job = JT_TRAP_ANKLESNARE; break;
	case SKID_HT_SHOCKWAVE: job = JT_TRAP_SHOCKWAVE; break;
	case SKID_HT_SANDMAN: job = JT_TRAP_SANDMAN; break;
	case SKID_HT_FLASHER: job = JT_TRAP_FLASHER; break;
	case SKID_HT_FREEZINGTRAP: job = JT_TRAP_FREEZINGTRAP; break;
	case SKID_HT_BLASTMINE: job = JT_TRAP_BLASTMINE; break;
	case SKID_HT_CLAYMORETRAP: job = JT_TRAP_CLAYMORETRAP; break;
	}
	return job;
}

std::pair<int, std::vector<SKILL_CELL_OFFSET> > GetFireWallCells(short in_xPos, short in_yPos, int in_toX, int in_toY);
// OFFSET: 0x004945F0
// FUNCTION: fn_04162
void CPC::OnGroundSkill(int in_SKID, int in_Unused, int in_Par)
{
	MSG_TYPE5_SIXDWORD* data = (MSG_TYPE5_SIXDWORD*)in_Par;
	if (m_mapRes == NULL)
		return;
	const int msgX = (int)data->data1;
	const int msgY = (int)data->data2;
	const int msgSP = (int)data->data5;
	const int msgLevel = (int)data->data6;
	int useArrow = 0;

	switch (in_SKID)
	{
	case SKID_MG_FIREWALL:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		int index = m_pcSkill.GetFireWallIndex();
		const std::pair<int, std::vector<SKILL_CELL_OFFSET> > wallCells = GetFireWallCells((unsigned short)m_pathInfo.m_moveInfo.xPos,
			(unsigned short)m_pathInfo.m_moveInfo.yPos, msgX, msgY);
		CSkill* wall = CCharacterMgr::GetObj()->CreateSkillGroup(msgX, msgY, m_mapRes, 127, this,
			timeGetTime() + data->data4, (short)msgLevel, 18, msgLevel + 4, index, 1, wallCells.second, (char)wallCells.first, 0);
		if (wall != NULL)
			m_pcSkill.SetFireWallCount(index, (int)wall->m_groupCells.size());
		break;
	}
	case SKID_MG_THUNDERSTORM:
		MG_THUNDERSTORM(this, msgX, msgY, msgLevel, msgSP);
		break;
	case SKID_MG_SAFETYWALL:
	{
		CSkill* pneuma = g_characterMgr.GetSkillByJob(133, msgX, msgY, m_mapRes);
		CSkill* wall = g_characterMgr.GetSkillByJob(126, msgX, msgY, m_mapRes);
		if (pneuma != NULL || wall != NULL)
		{
			SkillUseAck(SKID_MG_SAFETYWALL, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		if (msgSP != 0 && !IsExistItem(717, 1, true))
		{
			SkillUseAck(SKID_MG_SAFETYWALL, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
			return;
		}
		int amount = GetMaxSP() + (m_characterInfo.Int + m_characterInfo.clevel) * 65 + msgLevel * 300;
		CSkill* skill = g_characterMgr.CreateSkill2(NEW_SKILL_GROUP(), msgX, msgY, m_mapRes, 126, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_MG_SAFETYWALL, data->data3, amount, 0, -1);
		if (skill != NULL && msgSP != 0)
			ConsumeJamstone(717, 1, msgSP);
		break;
	}
	case SKID_AL_PNEUMA:
	{
		for (int dx = -1; dx <= 1; ++dx)
		{
			for (int dy = -1; dy <= 1; ++dy)
			{
				CSkill* pneuma = g_characterMgr.GetSkillByJob(133, msgX + dx, msgY + dy, m_mapRes);
				CSkill* wall = g_characterMgr.GetSkillByJob(126, msgX + dx, msgY + dy, m_mapRes);
				CSkill* other = g_characterMgr.GetSkill(SKID_SA_LANDPROTECTOR, msgX + dx, msgY + dy, m_mapRes);
				if (pneuma != NULL || wall != NULL || other != NULL)
				{
					SkillUseAck(SKID_AL_PNEUMA, 0, false, USESKILL_FAIL);
					return;
				}
			}
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		int created = 0;
		unsigned int groupID = NEW_SKILL_GROUP();
		if (g_characterMgr.CreateSkill3(133, GetMapRes(), msgX, msgY, groupID, -1, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, 25, 10000, 0, 0) != NULL)
			created = 1;
		if (created == 0)
			return;
		break;
	}
	case SKID_AL_WARP:
	{
		if (m_pcSkill.m_warpCount >= 3 || GetCountInArea(msgX, msgY, 0, 1, 1, 0) > 0)
		{
			SkillUseAck(SKID_AL_WARP, 0, false, USESKILL_FAIL);
			return;
		}
		if (g_characterMgr.GetSkill(SKID_WE_CALLPARTNER, msgX, msgY, m_mapRes) != NULL
			|| CPCFriendClass::IsWarpNPCAround(msgX, msgY, 3, m_mapRes) == true
			)
		{
			SkillUseAck(SKID_AL_WARP, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		PACKET_ZC_WARPLIST packet;
		memset(&packet, 0, sizeof(packet));
		packet.PacketType = HEADER_ZC_WARPLIST;
		packet.SKID = SKID_AL_WARP;
		m_pcSkill.SetWarpXPos((short)msgX);
		m_pcSkill.SetWarpYPos((short)msgY);
		m_pcSkill.SetWarpExpireTime(data->data3);
		m_pcSkill.SetWarpSize(data->data4);
		WARPPORTAL_INFO info;
		int count = m_pcSkill.GetWarpInfo(&info);
		strncpy(packet.mapName[0], GetRestartMapName(), 16);
		for (int i = 0; i < count && i < msgLevel - 1; ++i)
			strncpy(packet.mapName[i + 1], info.mapName[i], 16);
		m_lockCounter++;
		Send(sizeof(packet), (char*)&packet);
		break;
	}
	case SKID_PR_BENEDICTIO:
	{
		if (!IsRightForm(SKID_PR_BENEDICTIO, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, msgSP))
		{
			SkillUseAck(SKID_PR_BENEDICTIO, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		const int power = (GetIntValue() + m_characterInfo.clevel) / 8 * (int)data->data3;
		MSG_TYPE2_THREEDWORD msg(SKID_PR_BENEDICTIO, msgLevel, 0);
		SplashAttack(power, (short)msgX, (short)msgY, 0, 1, 1, 0, &msg, data->data4, 1);
		break;
	}
	case SKID_PR_SANCTUARY:
	{
		if (msgSP != 0 && !ConsumeItemForSkill(717, 1))
		{
			SkillUseAck(SKID_PR_SANCTUARY, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -2; dx <= 2; ++dx)
		{
			for (int dy = -2; dy <= 2; ++dy)
			{
				if ((dx == -2 && dy == -2) || (dx == 2 && dy == -2) || (dx == -2 && dy == 2) || (dx == 2 && dy == 2))
					continue;
				g_characterMgr.CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 131, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_PR_SANCTUARY, 1, 0, 0, -1);
			}
		}
		m_pcSkill.m_sanctuaryCnt = g_skillTypeInfoMgr.SendMsg(NULL, SKID_PR_SANCTUARY, SM_GETINFO_SKILL, msgLevel, 0, 0 , MSGpar::CVar());
		break;
	}
	case SKID_PR_MAGNUS:
	{
		if (!ConsumeItemForSkill(717, 1))
		{
			SkillUseAck(SKID_PR_MAGNUS, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -3; dx <= 3; ++dx)
		{
			for (int dy = -3; dy <= 3; ++dy)
			{
				if ((dx == -3 && dy == -3) || (dx == 3 && dy == -3) || (dx == -3 && dy == 3) || (dx == 3 && dy == 3)
					|| (dx == -2 && dy == -3) || (dx == 2 && dy == -3) || (dx == -2 && dy == 3) || (dx == 2 && dy == 3)
					|| (dx == -3 && dy == -2) || (dx == 3 && dy == -2) || (dx == -3 && dy == 2) || (dx == 3 && dy == 2)
					|| (dx == -2 && dy == -2) || (dx == 2 && dy == -2) || (dx == -2 && dy == 2) || (dx == 2 && dy == 2))
					continue;
				g_characterMgr.CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 132, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_PR_MAGNUS, 1, 0, 0, -1);
			}
		}
		OWN_POSTDELAY(4000);
		break;
	}
	case SKID_WZ_FIREPILLAR:
		if (GetCountInArea(msgX, msgY, 1, 1, 1, 0) > 0)
		{
			SkillUseAck(SKID_WZ_FIREPILLAR, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		if (g_characterMgr.CreateSkill2(NEW_SKILL_GROUP(), msgX, msgY, m_mapRes, 135, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_WZ_FIREPILLAR, 1, 0, 0, -1) != NULL)
			m_pcSkill.SetLimitedSkill(SKID_WZ_FIREPILLAR, 1);
		OWN_POSTDELAY(1000);
		break;
	case SKID_WZ_METEOR:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int i = 0; i < data->data3; ++i)
			g_characterMgr.CreateSkill2(groupID, msgX + GetServerRandom(0, 20000) % 7 - 3, msgY + GetServerRandom(0, 20000) % 7 - 3, m_mapRes, 134, m_characterInfo.accountID, timeGetTime() + 10000, (short)msgLevel, SKID_WZ_METEOR, i + 1, 0, 0, -1);
		OWN_POSTDELAY((msgLevel / 2 + 2) * 1000);
		break;
	}
	case SKID_WZ_VERMILION:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -5; dx <= 5; ++dx)
			for (int dy = -5; dy <= 5; ++dy)
				CCharacterMgr::GetObj()->CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 134, m_characterInfo.accountID, timeGetTime() + 1000, (short)msgLevel, SKID_WZ_VERMILION, 1, 0, 0, -1);
		OWN_POSTDELAY(5000);
		break;
	}
	case SKID_WZ_HEAVENDRIVE:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -2; dx <= 2; ++dx)
			for (int dy = -2; dy <= 2; ++dy)
				g_characterMgr.CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 134, m_characterInfo.accountID, timeGetTime() + 200, (short)msgLevel, SKID_WZ_HEAVENDRIVE, 1, 0, 0, -1);
		OWN_POSTDELAY(1000);
		break;
	}
	case SKID_WZ_QUAGMIRE:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		int count = 0;
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -2; dx <= 2; ++dx)
		{
			for (int dy = -2; dy <= 2; ++dy)
			{
				if (g_characterMgr.CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 142, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_WZ_QUAGMIRE, 1, count, 0, -1) != NULL)
					count++;
			}
		}
		if (count != 0)
			m_pcSkill.SetLimitedSkill(SKID_WZ_QUAGMIRE, 1);
		break;
	}
	case SKID_WZ_STORMGUST:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int dx = -4; dx <= 4; ++dx)
			for (int dy = -4; dy <= 4; ++dy)
				g_characterMgr.CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 134, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_WZ_STORMGUST, 1, 0, 0, -1);
		OWN_POSTDELAY(5000);
		break;
	}
	case SKID_WZ_ICEWALL:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		PosInfo cells[5];
		GetIceWallNeighborCells((short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, msgX, msgY, 2, cells);
		int count = 0;
		unsigned int groupID = NEW_SKILL_GROUP();
		for (int i = 0; i < 5; ++i)
		{
			if (g_characterMgr.CreateSkill2(groupID, cells[i].x, cells[i].y, m_mapRes, 141, m_characterInfo.accountID, timeGetTime() + data->data3, (short)msgLevel, SKID_WZ_ICEWALL, data->data4, 0, 0, -1) != NULL)
				count++;
		}
		if (count == 0)
			return;
		break;
	}
	case SKID_AC_SHOWER:
	{
		if (m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			SkillUseAck(SKID_AC_SHOWER, 0, false, USESKILL_FAIL);
			return;
		}
		useArrow = 1;
		UpdateParameterValue(VAR_SP, -msgSP);
		MSG_TYPE2_THREEDWORD msg(0, 0, 0);
		msg.data1 = SKID_AC_SHOWER;
		msg.data2 = msgLevel;
		int range = 1;
		if (msgLevel >= 6)
			range = 2;
		SplashAttack(data->data3, (short)msgX, (short)msgY, 1, range, range, m_characterInfo.accountID, &msg, data->data3, 1);
		OWN_POSTDELAY(100);
		break;
	}
	case SKID_BS_HAMMERFALL:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		MSG_TYPE2_THREEDWORD msg(0, 0, 0);
		msg.data1 = 110;
		msg.data2 = msgLevel;
		SplashAttack(100, (short)msgX, (short)msgY, 0, 2, 2, m_characterInfo.accountID, &msg, data->data3, data->data4);
		break;
	}
	case SKID_HT_SKIDTRAP:
	case SKID_HT_LANDMINE:
	case SKID_HT_ANKLESNARE:
	case SKID_HT_SHOCKWAVE:
	case SKID_HT_SANDMAN:
	case SKID_HT_FLASHER:
	case SKID_HT_FREEZINGTRAP:
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
	{
		if (GetCountInArea(msgX, msgY, 1, 1, 1, 0) > 0)
		{
			SkillUseAck(LOWORD(in_SKID), 0, false, USESKILL_FAIL);
			return;
		}
		int itemID = 0;
		int count = GetOldTrapCountFromSkillID(in_SKID);
		if (count <= 0 || ConsumeItemForSkill(1065, count) != 1)
		{
			if (m_pcSkill.GetSkillLevel(SKID_RA_RESEARCHTRAP, 0) == 0 || ConsumeItemForSkill(7940, 1) != 1)
			{
				SkillUseAck(LOWORD(in_SKID), 0, false, USESKILL_FAIL);
				return;
			}
			count = 1;
			itemID = 7940;
		}
		else
			itemID = 1065;
		UpdateParameterValue(VAR_SP, -msgSP);
		int job = 0;
		if (IsTrapSKID(in_SKID))
			job = GetTrapJobFromSKID(in_SKID);
		int time = (int)data->data4;
		int percent = m_mapRes->GetPropertyTrapDurationPercent(in_SKID);
		if (percent != 100)
			time = percent * time / 100;
		CSkill* skill = g_characterMgr.CreateSkill2(NEW_SKILL_GROUP(), msgX, msgY, m_mapRes, job, m_characterInfo.accountID, timeGetTime() + time, (short)msgLevel, LOWORD(in_SKID), 3500, 0, 0, -1);
		if (skill != NULL)
			skill->SetInstantVar((CInstantVar::enumVAR)18, itemID);
		if (skill != NULL)
			skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMCOUNT, count);
		break;
	}
	case SKID_HT_DETECTING:
		UpdateParameterValue(VAR_SP, -msgSP);
		DetectHidingCharacter(3, NULL, 0, msgX - m_pathInfo.m_moveInfo.xPos, msgY - m_pathInfo.m_moveInfo.yPos);
		break;
	case SKID_DA_RUNNER:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_DA_ENERGY, 0) >= 2)
		{
			if (GetCountInArea(msgX, msgY, 1, 1, 1, 0) > 0)
			{
				SkillUseAck(SKID_DA_RUNNER, 0, false, USESKILL_FAIL);
				return;
			}
			const int time = (int)data->data4;
			CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), msgX, msgY, m_mapRes, 200, m_characterInfo.accountID, timeGetTime() + time, (short)msgLevel, SKID_DA_RUNNER, 1, 0, 0, -1);
		}
		break;
	case SKID_DA_TRANSFER:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_DA_ENERGY, 0) >= 2)
		{
			if (GetCountInArea(msgX, msgY, 1, 1, 1, 0) > 0)
			{
				SkillUseAck(SKID_DA_TRANSFER, 0, false, USESKILL_FAIL);
				return;
			}
			const int time = (int)data->data4;
			CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), msgX, msgY, m_mapRes, 201, m_characterInfo.accountID, timeGetTime() + time, (short)msgLevel, SKID_DA_TRANSFER, 1, 0, 0, -1);
		}
		break;
	case SKID_HT_TALKIEBOX:
	{
		int count = GetOldTrapCountFromSkillID(SKID_HT_TALKIEBOX);
		int itemID = 1065;
		if (count <= 0 || ConsumeItemForSkill(1065, 1) != 1)
		{
			if (m_pcSkill.GetSkillLevel(SKID_RA_RESEARCHTRAP, 0) == 0 || ConsumeItemForSkill(7940, 1) != 1)
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_HT_TALKIEBOX, 1065, 1);
				return;
			}
			count = 1;
			itemID = 7940;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		CSkill* skill = g_characterMgr.CreateSkill2(NEW_SKILL_GROUP(), msgX, msgY, m_mapRes, 153, m_characterInfo.accountID, timeGetTime() + data->data3, (short)msgLevel, SKID_HT_TALKIEBOX, 1, 0, 0, -1);
		if (skill != NULL)
		{
			skill->SetTalkBoxcontents(m_pcSkill.GetTalkBoxcontents());
			skill->SetInstantVar((CInstantVar::enumVAR)18, itemID);
			skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMCOUNT, count);
		}
		break;
	}
	case SKID_AS_VENOMDUST:
	{
		if (!ConsumeItemForSkill(716, 1))
		{
			SkillUseAck(SKID_MG_SAFETYWALL, 0, false, USESKILL_FAIL_REDJAMSTONE);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		unsigned int groupID = NEW_SKILL_GROUP();
		g_characterMgr.CreateSkill2(groupID, msgX, msgY, m_mapRes, 146, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_AS_VENOMDUST, 1, 0, 0, -1);
		for (int i = -1; i <= 1; i += 2)
		{
			g_characterMgr.CreateSkill2(groupID, msgX + i, msgY, m_mapRes, 146, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_AS_VENOMDUST, 1, 0, 0, -1);
			g_characterMgr.CreateSkill2(groupID, msgX, msgY + i, m_mapRes, 146, m_characterInfo.accountID, timeGetTime() + data->data4, (short)msgLevel, SKID_AS_VENOMDUST, 1, 0, 0, -1);
		}
		break;
	}
	case SKID_NJ_SUITON:
		m_pcBattle.SK_NJ_SuiTon(data);
		break;
	case SKID_NJ_HUUMA:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		const int value = (int)data->data3;
		MSG_TYPE2_THREEDWORD msg(525, msgLevel, 0);
		SplashAttack(value, (short)msgX, (short)msgY, 0, 1, 1, m_characterInfo.accountID, &msg, value, data->data4);
		break;
	}
	case SKID_NJ_SHADOWJUMP:
		m_pcBattle.SK_NJ_ShadowJump(data);
		break;
	case SKID_NJ_RAIGEKISAI:
	{
		if (ConsumeItem(7523, 1, NULL, 0) != 0)
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			int range = data->data3;
			unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int dx = -range; dx <= range; ++dx)
				for (int dy = -range; dy <= range; ++dy)
					CCharacterMgr::GetObj()->CreateSkill2(groupID, msgX + dx, msgY + dy, m_mapRes, 134, GetAccountID(), timeGetTime() + 250, (short)msgLevel, SKID_NJ_RAIGEKISAI, 1, 0, 0, -1);
		}
		else
		{
			SkillUseAck(SKID_NJ_RAIGEKISAI, 0, false, USESKILL_FAIL);
			return;
		}
		break;
	}
	}

	if (in_SKID != SKID_WZ_METEOR && in_SKID != 769)
		NotifyGroundSkillUsing(LOWORD(in_SKID), (short)msgLevel, (short)msgX, (short)msgY, timeGetTime());
	if (useArrow != 0)
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(1));
	BeginSkillPostDelay(LOWORD(in_SKID), msgLevel);
	m_pcBattle.CheckSkillSpecialOption(in_SKID, this, (short)msgX, (short)msgY);
}

// OFFSET: 0x00481608
// FUNCTION: fn_03801
void CPC::ChangeJob(int in_Job)
{
	if (m_characterInfo.sppoint != 0)
		return;
	if (!((in_Job >= 0 && in_Job <= 20) || (unsigned int)(in_Job - 4001) <= 299 || (unsigned int)(in_Job - 23) <= 2))
		return;

	switch (m_characterInfo.job)
	{
	case JT_KNIGHT:
		if (in_Job != JT_NOVICE_H && in_Job != JT_RUNE_KNIGHT)
			return;
		break;
	case JT_PRIEST:
		if (in_Job != JT_NOVICE_H && in_Job != JT_ARCHBISHOP)
			return;
		break;
	case JT_ASSASSIN:
		if (in_Job != JT_NOVICE_H && in_Job != JT_GUILLOTINE_CROSS)
			return;
		break;
	case JT_HUNTER:
		if (in_Job != JT_NOVICE_H && in_Job != JT_RANGER)
			return;
		break;
	case JT_WIZARD:
		if (in_Job != JT_NOVICE_H && in_Job != JT_WARLOCK)
			return;
		break;
	case JT_BLACKSMITH:
		if (in_Job != JT_NOVICE_H && in_Job != JT_MECHANIC)
			return;
		break;
	case JT_CRUSADER:
		if (in_Job != JT_NOVICE_H && in_Job != JT_ROYAL_GUARD)
			return;
		break;
	case JT_SAGE:
		if (in_Job != JT_NOVICE_H && in_Job != JT_SORCERER)
			return;
		break;
	case JT_BARD:
		if (in_Job != JT_NOVICE_H && in_Job != JT_MINSTREL)
			return;
		break;
	case JT_DANCER:
		if (in_Job != JT_NOVICE_H && in_Job != JT_WANDERER)
			return;
		break;
	case JT_MONK:
		if (in_Job != JT_NOVICE_H && in_Job != JT_SURA)
			return;
		break;
	case JT_ALCHEMIST:
		if (in_Job != JT_NOVICE_H && in_Job != JT_GENETIC)
			return;
		break;
	case JT_ROGUE:
		if (in_Job != JT_NOVICE_H && in_Job != JT_SHADOW_CHASER)
			return;
		break;
	case JT_NOVICE:
		if (in_Job > 6 && in_Job != JT_SUPERNOVICE && in_Job != JT_GUNSLINGER && in_Job != JT_NINJA && in_Job != JT_TAEKWON)
			return;
		break;
	case JT_SWORDMAN:
		if (in_Job != JT_KNIGHT && in_Job != JT_CRUSADER)
			return;
		break;
	case JT_MAGICIAN:
		if (in_Job != JT_WIZARD && in_Job != JT_SAGE)
			return;
		break;
	case JT_ARCHER:
		if (in_Job != JT_HUNTER && in_Job != JT_BARD && in_Job != JT_DANCER)
			return;
		break;
	case JT_ACOLYTE:
		if (in_Job != JT_PRIEST && in_Job != JT_MONK)
			return;
		break;
	case JT_MERCHANT:
		if (in_Job != JT_BLACKSMITH && in_Job != JT_ALCHEMIST)
			return;
		break;
	case JT_THIEF:
		if (in_Job != JT_ASSASSIN && in_Job != JT_ROGUE)
			return;
		break;
	case JT_NINJA:
		switch (m_characterInfo.sex)
		{
		case 1:
			if (in_Job != JT_KAGEROU)
				return;
			break;
		case 0:
			if (in_Job != JT_OBORO)
				return;
			break;
		}
		break;
	case JT_GUNSLINGER:
		if (in_Job != JT_REBELLION)
			return;
		break;
	case JT_KNIGHT_H:
		if (in_Job != JT_RUNE_KNIGHT_H)
			return;
		break;
	case JT_PRIEST_H:
		if (in_Job != JT_ARCHBISHOP_H)
			return;
		break;
	case JT_ASSASSIN_H:
		if (in_Job != JT_GUILLOTINE_CROSS_H)
			return;
		break;
	case JT_HUNTER_H:
		if (in_Job != JT_RANGER_H)
			return;
		break;
	case JT_WIZARD_H:
		if (in_Job != JT_WARLOCK_H)
			return;
		break;
	case JT_BLACKSMITH_H:
		if (in_Job != JT_MECHANIC_H)
			return;
		break;
	case JT_CRUSADER_H:
		if (in_Job != JT_ROYAL_GUARD_H)
			return;
		break;
	case JT_SAGE_H:
		if (in_Job != JT_SORCERER_H)
			return;
		break;
	case JT_BARD_H:
		if (in_Job != JT_MINSTREL_H)
			return;
		break;
	case JT_DANCER_H:
		if (in_Job != JT_WANDERER_H)
			return;
		break;
	case JT_MONK_H:
		if (in_Job != JT_SURA_H)
			return;
		break;
	case JT_ALCHEMIST_H:
		if (in_Job != JT_GENETIC_H)
			return;
		break;
	case JT_ROGUE_H:
		if (in_Job != JT_SHADOW_CHASER_H)
			return;
		break;
	case JT_NOVICE_B:
		if (in_Job <= 6)
			in_Job += 4023;
		else if (in_Job == JT_SUPERNOVICE)
			in_Job = JT_SUPERNOVICE_B;
		else if (in_Job == JT_NINJA)
			in_Job = JT_NINJA_B;
		else if (in_Job == JT_TAEKWON)
			in_Job = JT_TAEKWON_B;
		else if (in_Job == JT_GUNSLINGER)
			in_Job = JT_GUNSLINGER_B;
		else
			return;
		break;
	case JT_SWORDMAN_B:
		if (in_Job != JT_KNIGHT && in_Job != JT_CRUSADER)
			return;
		in_Job += 4023;
		break;
	case JT_MAGICIAN_B:
		if (in_Job != JT_WIZARD && in_Job != JT_SAGE)
			return;
		in_Job += 4023;
		break;
	case JT_ARCHER_B:
		if (in_Job != JT_HUNTER && in_Job != JT_BARD && in_Job != JT_DANCER)
			return;
		in_Job += 4023;
		break;
	case JT_ACOLYTE_B:
		if (in_Job != JT_PRIEST && in_Job != JT_MONK)
			return;
		in_Job += 4023;
		break;
	case JT_MERCHANT_B:
		if (in_Job != JT_BLACKSMITH && in_Job != JT_ALCHEMIST)
			return;
		in_Job += 4023;
		break;
	case JT_THIEF_B:
		if (in_Job != JT_ASSASSIN && in_Job != JT_ROGUE)
			return;
		in_Job += 4023;
		break;
	case JT_SUPERNOVICE_B:
		if (in_Job == JT_SUPERNOVICE2)
			in_Job = JT_SUPERNOVICE2_B;
	case JT_SUPERNOVICE2_B:
		if (in_Job == JT_SUPERNOVICE2)
			in_Job = JT_SUPERNOVICE2_B;
		if (in_Job != JT_SUPERNOVICE2_B)
			return;
		break;
	case JT_KNIGHT_B:
		if (in_Job == JT_RUNE_KNIGHT)
			in_Job = JT_RUNE_KNIGHT_B;
		if (in_Job != JT_RUNE_KNIGHT_B)
			return;
		break;
	case JT_WIZARD_B:
		if (in_Job == JT_WARLOCK)
			in_Job = JT_WARLOCK_B;
		if (in_Job != JT_WARLOCK_B)
			return;
		break;
	case JT_ASSASSIN_B:
		if (in_Job == JT_GUILLOTINE_CROSS)
			in_Job = JT_GUILLOTINE_CROSS_B;
		if (in_Job != JT_GUILLOTINE_CROSS_B)
			return;
		break;
	case JT_PRIEST_B:
		if (in_Job == JT_ARCHBISHOP)
			in_Job = JT_ARCHBISHOP_B;
		if (in_Job != JT_ARCHBISHOP_B)
			return;
		break;
	case JT_HUNTER_B:
		if (in_Job == JT_RANGER)
			in_Job = JT_RANGER_B;
		if (in_Job != JT_RANGER_B)
			return;
		break;
	case JT_BLACKSMITH_B:
		if (in_Job == JT_MECHANIC)
			in_Job = JT_MECHANIC_B;
		if (in_Job != JT_MECHANIC_B)
			return;
		break;
	case JT_CRUSADER_B:
		if (in_Job == JT_ROYAL_GUARD)
			in_Job = JT_ROYAL_GUARD_B;
		if (in_Job != JT_ROYAL_GUARD_B)
			return;
		break;
	case JT_SAGE_B:
		if (in_Job == JT_SORCERER)
			in_Job = JT_SORCERER_B;
		if (in_Job != JT_SORCERER_B)
			return;
		break;
	case JT_ROGUE_B:
		if (in_Job == JT_SHADOW_CHASER)
			in_Job = JT_SHADOW_CHASER_B;
		if (in_Job != JT_SHADOW_CHASER_B)
			return;
		break;
	case JT_MONK_B:
		if (in_Job == JT_SURA)
			in_Job = JT_SURA_B;
		if (in_Job != JT_SURA_B)
			return;
		break;
	case JT_DANCER_B:
		if (in_Job == JT_WANDERER)
			in_Job = JT_WANDERER_B;
		if (in_Job != JT_WANDERER_B)
			return;
		break;
	case JT_BARD_B:
		if (in_Job == JT_MINSTREL)
			in_Job = JT_MINSTREL_B;
		if (in_Job != JT_MINSTREL_B)
			return;
		break;
	case JT_ALCHEMIST_B:
		if (in_Job == JT_GENETIC)
			in_Job = JT_GENETIC_B;
		if (in_Job != JT_GENETIC_B)
			return;
		break;
	case JT_NINJA_B:
		if (in_Job != (m_characterInfo.sex == 1 ? JT_KAGEROU : JT_OBORO))
			return;
		if (in_Job == JT_KAGEROU)
			in_Job = JT_KAGEROU_B;
		else if (in_Job == JT_OBORO)
			in_Job = JT_OBORO_B;
		break;
	case JT_TAEKWON_B:
		if (in_Job == JT_STAR)
			in_Job = JT_STAR_B;
		else if (in_Job == JT_LINKER)
			in_Job = JT_LINKER_B;
		if (in_Job != JT_STAR_B && in_Job != JT_LINKER_B)
			return;
		break;
	case JT_GUNSLINGER_B:
		if (in_Job == JT_REBELLION)
			in_Job = JT_REBELLION_B;
		if (in_Job != JT_REBELLION_B)
			return;
		break;
	case JT_STAR:
		if (in_Job != JT_STAR_EMPEROR)
			return;
		break;
	case JT_STAR_B:
		if (in_Job == JT_STAR_EMPEROR)
			in_Job = JT_STAR_EMPEROR_B;
		if (in_Job != JT_STAR_EMPEROR_B)
			return;
		break;
	case JT_LINKER:
		if (in_Job != JT_SOUL_REAPER)
			return;
		break;
	case JT_LINKER_B:
		if (in_Job == JT_SOUL_REAPER)
			in_Job = JT_SOUL_REAPER_B;
		if (in_Job != JT_SOUL_REAPER_B)
			return;
		break;
	case JT_RUNE_KNIGHT_H:
		if (in_Job != JT_DRAGON_KNIGHT)
			return;
		break;
	case JT_WARLOCK_H:
		if (in_Job != JT_ARCH_MAGE)
			return;
		break;
	case JT_RANGER_H:
		if (in_Job != JT_WINDHAWK)
			return;
		break;
	case JT_ARCHBISHOP_H:
		if (in_Job != JT_CARDINAL)
			return;
		break;
	case JT_MECHANIC_H:
		if (in_Job != JT_MEISTER)
			return;
		break;
	case JT_GUILLOTINE_CROSS_H:
		if (in_Job != JT_SHADOW_CROSS)
			return;
		break;
	case JT_ROYAL_GUARD_H:
		if (in_Job != JT_IMPERIAL_GUARD)
			return;
		break;
	case JT_SORCERER_H:
		if (in_Job != JT_ELEMENTAL_MASTER)
			return;
		break;
	case JT_MINSTREL_H:
		if (in_Job != JT_TROUBADOUR)
			return;
		break;
	case JT_WANDERER_H:
		if (in_Job != JT_TROUVERE)
			return;
		break;
	case JT_SURA_H:
		if (in_Job != JT_INQUISITOR)
			return;
		break;
	case JT_GENETIC_H:
		if (in_Job != JT_BIOLO)
			return;
		break;
	case JT_SHADOW_CHASER_H:
		if (in_Job != JT_ABYSS_CHASER)
			return;
		break;
	case JT_RUNE_KNIGHT:
	case JT_WARLOCK:
	case JT_RANGER:
	case JT_ARCHBISHOP:
	case JT_MECHANIC:
	case JT_GUILLOTINE_CROSS:
	case JT_ROYAL_GUARD:
	case JT_SORCERER:
	case JT_MINSTREL:
	case JT_WANDERER:
	case JT_SURA:
	case JT_GENETIC:
	case JT_SHADOW_CHASER:
		return;
	}

	ResetEffective(EFST_ALL_RIDING, 0);
	m_pcitemInventoryMgr.ResetSwapEquip();  // 0x481b94
	NAsyncDBWork* work;
	if (in_Job == JT_NOVICE_H)
		work = new (std::nothrow) CTranscendentJobADBWork(GetAccountID(), GetCharacterID());
	else
		work = new (std::nothrow) CChangeJobADBWork(GetAccountID(), GetCharacterID(), in_Job, m_characterInfo.joblevel);
	if (work == NULL)
		return;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		delete work;
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// OFFSET: 0x00482BE8
// FUNCTION: fn_03811
void CPC::CheckMove()
{
	int state = m_pathInfo.m_moveInfo.state;
	if ((state != 0 && state != 3) || m_mapRes == NULL || m_sectionList == NULL)
		return;
	if (state == 0)
	{
		unsigned long now = timeGetTime();
		float fx;
		float fy;
		int dir;
		int cell = m_pathInfo.GetPos(GetSpeed(), now, fx, fy, dir);
		if (cell == -2)
			return;
		int x;
		int subX;
		TransformFloatPosCellPos(fx, x, subX);
		int y;
		int subY;
		TransformFloatPosCellPos(fy, y, subY);
		if (x != m_pathInfo.m_moveInfo.xPos || y != m_pathInfo.m_moveInfo.yPos)
		{
			if (GetEffective(EFST_RUN, 0) != 0)
			{
				if (m_pathInfo.m_moveInfo.dir != dir || !m_mapRes->IsMovableCell((int)fx, (int)fy)
					|| !m_mapRes->IsEmptyPos(m_characterInfo.accountID, x, y))
				{
					SetEffective(EFST_TING, 100, 1, 0, 0, 1);
					ResetEffective(EFST_RUN, 0);
					PosInfo pushed;
					GetPushedPosition2(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_pathInfo.m_moveInfo.dir, 3, pushed);
					CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, pushed.x, pushed.y, 1, MSGpar::CVar());
					return;
				}
			}
			else if (GetEffective(EFST_WUGDASH, 0) != 0)
			{
				if (m_pathInfo.m_moveInfo.dir != dir || !m_mapRes->IsMovableCell((int)fx, (int)fy))
				{
					ResetEffective(EFST_WUGDASH, 1);
					CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, MSGpar::CVar());
					return;
				}
				CCharacter* blocker = GetCharacterInPos(x, y);
				if (blocker != NULL)
				{
					ResetEffective(EFST_WUGDASH, 1);
					CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, MSGpar::CVar());
					return;
				}
			}
			else if (GetEffective(EFST_PROPERTYWALK, 0) != 0)
				SO_PROPERTYWALK_InstallActor(x, y);

			if (!m_mapRes->IsMovableCell((int)fx, (int)fy))
			{
				m_pcClientUpdater.NotifyStopMove(false);
				return;
			}
			if (GetEffective(EFST_BDPLAYING, 0) != 0 && GetEffective(EFST_LONGING, 0) == 0)
				m_pcSkill.SetPosPlayingSkill(x, y);
			if (GetEffective(EFST_SG_WARM, 0) != 0 || GetEffective(EFST_DAURA, 0) != 0 || GetEffective(EFST_NEUTRALBARRIER_MASTER, 0) != 0)
				m_pcSkill.SetPosPlayingSkill(x, y);
			else if (GetEffective(EFST_STEALTHFIELD_MASTER, 0) != 0 || GetEffective(EFST_BANDING, 0) != 0)
				m_pcSkill.SetPosPlayingSkill(x, y);
			const unsigned long swallowerAID = GetEffective(EFST_MARIONETTE, 0);
			CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(swallowerAID, 0);
			if (other != NULL)
			{
				if (!IsMyArea(other, 7))
					other->ResetEffective(EFST_MARIONETTE_MASTER, 0);
			}
			else
			{
				const unsigned long swallowedAID = GetEffective(EFST_MARIONETTE_MASTER, 0);
				other = CCharacterMgr::GetObj()->FindCharacter(swallowedAID, 0);
				if (other != NULL && !IsMyArea(other, 7))
					ResetEffective(EFST_MARIONETTE_MASTER, 0);
			}
			std::vector<CCharacter*>* from = m_mapRes->GetSectionByCellPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
			std::vector<CCharacter*>* to = m_mapRes->GetSectionByCellPos(x, y);
			if (from != to && !m_mapRes->MoveCharacter(from, to, this))
				return;
			m_pathInfo.m_moveInfo.xPos = x;
			m_pathInfo.m_moveInfo.yPos = y;
			if (IsInitingState())
				m_loadingCompleteTime = 0;
			ResetEffective(EFST_ROLLINGCUTTER, 0);
		}
		m_pathInfo.m_moveInfo.dir = (char)dir;
		if (cell != -1)
			m_pathInfo.SetStartCellNumber(cell);
		else
		{
			int ex = m_pathInfo.m_moveInfo.xPos;
			int ey = m_pathInfo.m_moveInfo.yPos;
			m_pathInfo.m_moveInfo.dir = (char)dir;
			if (GetEffective(EFST_RUN, 0) != 0)
			{
				if (!MoveForward(m_characterInfo.accountID, ex, ey, dir, 5, 0))
				{
					SetEffective(EFST_TING, 100, 1, 0, 0, 1);
					ResetEffective(EFST_RUN, 0);
					PosInfo pushed;
					GetPushedPosition2(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, dir, 3, pushed);
					CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, pushed.x, pushed.y, 1, MSGpar::CVar());
					return;
				}
			}
			else if (GetEffective(EFST_WUGDASH, 0) != 0)
			{
				if (!MoveForward(m_characterInfo.accountID, ex, ey, dir, 5, 0))
				{
					ResetEffective(EFST_WUGDASH, 1);
					CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, MSGpar::CVar());
					return;
				}
			}
			else
			{
				m_pathInfo.m_moveInfo.state = 1;
				m_pathInfo.SetStartCellNumber(0);
				if (!m_mapRes->GetEmptyPosition(m_characterInfo.accountID, ex, ey))
				{
					PACKET_CZ_REQUEST_MOVE move;
					move.PacketType = HEADER_CZ_REQUEST_MOVE;
					move.dest[0] = (unsigned char)(ex >> 2);
					move.dest[1] = (unsigned char)((ey >> 4) & 0x3f | ex << 6);
					move.dest[2] = (unsigned char)(ey << 4 | dir & 0xf);
					m_packetHandler.OnMove(&move);
					return;
				}
			}
		}
	}
	if (m_characterInfo.isSendable != 0)
	{
		NotifyInfoToSection();
		if (m_pathInfo.m_moveInfo.state == 3)
			m_pathInfo.m_moveInfo.state = 1;
	}
}

// The skills a bard or dancer may use while playing a song (Wanderer/Minstrel lesson 5: their own songs too)
// OFFSET: 0x0048EDDD
// FUNCTION: fn_04060
bool IsSkillUseable_When_EFST_BDPLAYING(CPC* in_cpPC, unsigned short in_SKID)
{
	if (in_cpPC->m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0) >= 5)
	{
		switch (in_SKID)
		{
		case SKID_WA_SWING_DANCE:
		case SKID_WA_SYMPHONY_OF_LOVER:
		case SKID_WA_MOONLIT_SERENADE:
		case SKID_MI_RUSH_WINDMILL:
		case SKID_MI_ECHOSONG:
		case SKID_MI_HARMONIZE:
		case SKID_WM_METALICSOUND:
		case SKID_WM_REVERBERATION:
		case SKID_WM_REVERBERATION_MELEE:
		case SKID_WM_REVERBERATION_MAGIC:
		case SKID_WM_DOMINION_IMPULSE:
		case SKID_WM_SEVERE_RAINSTORM:
		case SKID_WM_POEMOFNETHERWORLD:
		case SKID_WM_VOICEOFSIREN:
		case SKID_WM_DEADHILLHERE:
		case SKID_WM_LULLABY_DEEPSLEEP:
		case SKID_WM_SIRCLEOFNATURE:
		case SKID_WM_RANDOMIZESPELL:
		case SKID_WM_GLOOMYDAY:
		case SKID_WM_GREAT_ECHO:
		case SKID_WM_SONG_OF_MANA:
		case SKID_WM_DANCE_WITH_WUG:
		case SKID_WM_SOUND_OF_DESTRUCTION:
		case SKID_WM_SATURDAY_NIGHT_FEVER:
		case SKID_WM_LERADS_DEW:
		case SKID_WM_MELODYOFSINK:
		case SKID_WM_BEYOND_OF_WARCRY:
		case SKID_WM_UNLIMITED_HUMMING_VOICE:
		case SKID_WM_FRIGG_SONG:
			return true;
		}
	}
	return false;
}

// The food buff an item's stat gives (in_Type: the cash shop's stronger kind)
// OFFSET: 0x00488209
// FUNCTION: fn_03905
unsigned short GetEFSTFoodByParam(unsigned short in_Param, int in_Type)
{
	switch (in_Param)
	{
	case VAR_STR:
		if (in_Type)
			return 271;
		return 241;
	case VAR_AGI:
		if (in_Type)
			return 272;
		return 242;
	case VAR_VIT:
		if (in_Type)
			return 273;
		return 243;
	case VAR_INT:
		if (in_Type)
			return 275;
		return 245;
	case VAR_DEX:
		if (in_Type)
			return 274;
		return 244;
	case VAR_LUK:
		if (in_Type)
			return 276;
		return 246;
	case VAR_CRITICALSUCCESSVALUE: return 249;
	case VAR_BASICAVOIDANCE: return 247;
	case VAR_BASICHIT: return 248;
	}
	return 0;
}

// OFFSET: 0x0047F2A4
// FUNCTION: fn_03760
void CPC::ActSkillToChar_SpATK(int in_SKID, int in_TargetAID, int in_Par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)in_Par;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_TargetAID);
	if (target == NULL)
	{
		SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	UpdateParameterValue(VAR_SP, -data->data4);
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);

	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_SKID;
	msg.targetAID = in_TargetAID;
	msg.m_SKLevel = (unsigned short)data->data5;
	msg.skLevel = (unsigned short)data->data5;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)pos.x;
	msg.m_Cell2 = (short)pos.y;
	msg.msgtype = 1;
	msg.actionType = ACTION_SKILL;
	msg.par1 = -30000;
	int result = SkillAttack(&msg, 100, 100, 0);

	switch (in_SKID)
	{
	case SKID_SM_MAGNUM:
	{
		UpdateParameterValue(VAR_HP, -g_skillTypeInfoMgr.SendMsg(NULL, SKID_SM_MAGNUM, SM_GETINFO_SKILL, msg.m_SKLevel, 0, 0, MSGpar::CVar()));
		MSG_TYPE2_THREEDWORD info(msg.SKID, msg.m_SKLevel, 0);
		result += SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, 2,
			1, m_characterInfo.accountID, &info, data->data2, 1);
		break;
	}
	case SKID_KN_BRANDISHSPEAR:
	{
		CITP* weapon = GetITPEquipedWeapon();
		if (weapon == NULL)
		{
			SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
			break;
		}
		int weaponClass = weapon->GetClass();
		if (weaponClass != WEAPONTYPE_SPEAR && weaponClass != WEAPONTYPE_TWOHANDSPEAR)
		{
			SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
			break;
		}
		MSG_TYPE1_TWODWORD two;
		two.data1 = 57;
		two.data2 = msg.m_SKLevel;
		SplashAttack2(data->data1, pos, 1, 2, data->data2, &two, 1, 100, NULL);
		SetEffective(EFST_NOEQUIPWEAPON, 1000, 1, 0, 0, 0);
		break;
	}
	case SKID_KN_SPEARSTAB:
	{
		SplashAttack3(data->data1, pos, 1, SKID_KN_SPEARSTAB, msg.m_SKLevel, data->data2, 1);  // 0x47f523
		break;
	}
	case SKID_MC_CARTREVOLUTION:
	{
		MSG_TYPE2_THREEDWORD info(msg.SKID, msg.m_SKLevel, 0);
		result += SplashAttack(data->data1, (short)pos.x, (short)pos.y, 1, 1, 1, m_characterInfo.accountID, &info,
			data->data1, 1);
		break;
	}
	case SKID_AS_GRIMTOOTH:
	{
		MSG_TYPE2_THREEDWORD info(msg.SKID, msg.m_SKLevel, 0);
		result += SplashAttack(data->data1, (short)pos.x, (short)pos.y, 0, 1, 1, m_characterInfo.accountID, &info,
			data->data2, 1);
		break;
	}
	case SKID_NJ_KAMAITACHI:
	{
		ConsumeItem(7523, 1, NULL, 0);
		int percent = data->data1;
		percent += (m_pcSkill.m_spiritsType == 4 ? (int)m_pcSkill.m_charmsTime.size() : 0) * 10;
		MSG_TYPE1_TWODWORD two;
		two.data1 = 542;
		two.data2 = msg.m_SKLevel;
		if (!SplashAttack2(percent, pos, 0, 1, data->data2, &two, 1, 100, NULL))
		{
			msg.par1 = 0;
			msg.msgtype = 0;
			msg.actionType = ACTION_SPLASH;
			result += SkillAttack(&msg, percent, 100, 0);
		}
		else
			++result;
		break;
	}
	default:
		if (GetCharSkill()->AttSkillToChar(this, target, in_SKID, data, &msg) == -1)
			++result;
		break;
	}

	BeginSkillPostDelay((unsigned short)in_SKID, msg.m_SKLevel);
	if (result > 0)
		m_pcBattle.CheckSkillSpecialOption(in_SKID, target, 0, 0);
}

// OFFSET: 0x004A0527
// FUNCTION: fn_04356
static bool IsSkillUseBlocked(bool in_isBlocked, int in_SKID)  // 0x4a0527, name ours: the block leaves these two skills usable
{
	switch (in_SKID)
	{
	case SKID_SU_HIDE:
	case SKID_CG_SPECIALSINGER:
		return false;
	}
	return in_isBlocked;
}
// OFFSET: 0x0048E822
// FUNCTION: fn_04059
int CPC::IsSkillUsable(unsigned short SKID)
{
	if (IsBadGuy())
		return 0;
	if (m_mapRes == NULL)
		return 0;
	if (m_isProgress == true)
		return 0;
	if (IsItPossible(12))
		return 0;
	if (m_mapRes->IsPropertyBlockSkill(SKID, GetType()) == true)
	{
		PACKET_ZC_NOTIFY_MAPINFO packet;
		packet.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
		packet.type = 2;
		Send(sizeof(packet), (char*)&packet);
		return 0;
	}
	if (GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x48e8a4
		return 0;
	if (GetEffective(EFST_OBLIVIONCURSE, 0) != 0)
		return 0;
	if (GetEffective(EFST_STASIS, 0) != 0)
	{
		if (g_skillTypeInfoMgr.GetSkillPattern(SKID) == 0)
			return 0;
		if (g_skillTypeInfoMgr.GetSkillPattern(SKID) == 2)
			return 0;
	}
	if (GetEffectState() & EFFECTSTATE_WUGRIDER)
	{
		if (GetEffective(EFST_WUGDASH, 0) != 0)
		{
			if (SKID != SKID_RA_WUGDASH)
				return 0;
		}
		else if (GetEffective(EFST_WUGRIDER, 0) != 0 && !SK_RA_WUGRIDER::IsSkillUseable(SKID))
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL_CONDITION);
			return 0;
		}
	}
	if ((int)m_InstantVar((CInstantVar::enumVAR)6) > 0 || IsSkillUseBlocked(m_fvarb_SkillUseBlock(), SKID))
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL_CONDITION);
		return 0;
	}
	if (GetEffective(EFST_POSTDELAY, 0) != 0)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
		return 0;
	}
	if (m_pcitemInventoryMgr.GetBodyItemWeightByPercent() >= 90)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL_WEIGHTOVER);
		return 0;
	}
	if (m_lockCounter > 0 || m_eventNo > 0)
	{
		SendZCMsg(MSI_BUSY);
		return 0;
	}
	if (GetEffective(EFST_ROKISWEIL, 0) != 0)
		return 0;
	if (GetEffective(EFST_CRYSTAL, 0) != 0)
		return 0;
	if (GetEffective(EFST_STEELBODY, 0) != 0)
		return 0;
	if (GetEffective(EFST_BLADESTOP, 0) != 0)
	{
		short level = m_pcSkill.GetSkillLevel(SKID_MO_BLADESTOP, 0);
		switch (SKID)
		{
		case SKID_MO_EXTREMITYFIST:
			if (level != 5)
				return 0;
			break;
		case SKID_MO_CHAINCOMBO:
			if (level < 4)
				return 0;
			break;
		case SKID_MO_INVESTIGATE:
			if (level < 3)
				return 0;
			break;
		case SKID_MO_FINGEROFFENSIVE:
			if (level < 2)
				return 0;
			break;
		default:
			return 0;
		}
	}
	if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10 && SKID != SKID_PA_GOSPEL)
		return 0;
	if (GetEffective(EFST_BERSERK, 0) > 0)
		return 0;
	int state = GetState();
	if ((state == 5 && GetEffective(EFST_TRICKDEAD, 0) == 0) || state == 6
		|| m_characterPInfo.bodyState == BODYSTATE_FREEZING || m_characterPInfo.bodyState == BODYSTATE_STONECURSE_ING || m_characterPInfo.bodyState == BODYSTATE_STONECURSE
		|| m_characterPInfo.bodyState == BODYSTATE_SLEEP || m_characterPInfo.bodyState == BODYSTATE_STUN || m_characterPInfo.bodyState == BODYSTATE_IMPRISON
		|| GetRoomID() != 0 || (GetHealthState() & HEALTHSTATE_SILENCE))
	{
		if (SKID != SKID_SR_GENTLETOUCH_CURE)
			return 0;
		if (m_characterPInfo.bodyState != BODYSTATE_FREEZING && m_characterPInfo.bodyState != BODYSTATE_STONECURSE && m_characterPInfo.bodyState != BODYSTATE_STUN)
			return 0;
	}
	if (m_pcSkill.m_spellCastingSKID != 0 && SKID != SKID_SA_CASTCANCEL && SKID != SKID_SO_SPELLFIST)  // m_spellCastingSKID
		return 0;
	if (GetEffective(EFST_LONGING, 0) != 0)
	{
		if (g_skillTypeInfoMgr.IsSkillCategory(SKID, 2))
			return 0;
	}
	else if (GetEffective(EFST_BDPLAYING, 0) != 0 && !IsSkillUseable_When_EFST_BDPLAYING(this, SKID))
		return 0;
	if (GetEffective(EFST_MARIONETTE_MASTER, 0) != 0 && SKID != SKID_CG_MARIONETTE)
		return 0;
	if (GetEffective(EFST_CHASEWALK, 0) != 0 && SKID != SKID_ST_CHASEWALK)
		return 0;
	if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
	{
		switch (SKID)
		{
		case SKID_RG_RAID:
		case SKID_TF_HIDING:
		case SKID_AS_CLOAKING:
		case SKID_AS_GRIMTOOTH:
		case SKID_NJ_SHADOWJUMP:
		case SKID_NJ_KIRIKAGE:
		case SKID_DE_SLASH:
		case SKID_GC_CLOAKINGEXCEED:
		case SKID_KO_YAMIKUMO:
			break;
		default:
			return 0;
		}
	}
	if (SKID != SKID_NV_TRICKDEAD && GetEffective(EFST_TRICKDEAD, 0) != 0)
		return 0;
	if (SKID != SKID_TK_STORMKICK && GetEffective(EFST_STORMKICK_READY, 0) != 0)
		ResetEffective(EFST_STORMKICK_READY, 0);
	if (SKID != SKID_TK_DOWNKICK && GetEffective(EFST_DOWNKICK_READY, 0) != 0)
		ResetEffective(EFST_DOWNKICK_READY, 0);
	if (SKID != SKID_TK_TURNKICK && GetEffective(EFST_TURNKICK_READY, 0) != 0)
		ResetEffective(EFST_TURNKICK_READY, 0);
	if (SKID != SKID_TK_COUNTER && GetEffective(EFST_COUNTER_READY, 0) != 0)
		ResetEffective(EFST_COUNTER_READY, 0);
	if (IsInitingState())
		m_loadingCompleteTime = 0;
	if (GetEffectState() & EFFECTSTATE_MARRIED)
		return 0;
	if (GetEffectState() & (EFFECTSTATE_SANTA | EFFECTSTATE_SUMMER | EFFECTSTATE_HANBOK))
		return 0;
	if (GetEffectState() & EFFECTSTATE_TRANSFORM)
		return 0;
	if (GetEffective(EFST_HERMODE, 0) != 0)
		return 0;
	return 1;
}


// OFFSET: 0x0049F3C2
// FUNCTION: fn_04320
void CPC::SetEffectState(int state)
{
	switch (state)
	{
	case EFFECTSTATE_DRAGON:
	case EFFECTSTATE_DRAGON2:
	case EFFECTSTATE_DRAGON3:
	case EFFECTSTATE_DRAGON4:
	case EFFECTSTATE_DRAGON5:
	{
		const int level = m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0);
		int value = 0;
		g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RK_DRAGONTRAINING, 10010, level, value);
		OnIncCarry(value * 10);
		SetEffective(EFST_RIDING, 9999, 25, 0, 0, 0);
		TestTrace(this, "Dragon Riding On");
		break;
	}
	case EFFECTSTATE_BURROW:
	case EFFECTSTATE_HIDING:
		if (GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
			return;
		break;
	case EFFECTSTATE_BIRD:
		if (GetCategorySecondJob(m_characterInfo.job) != JT_HUNTER)
			return;
		if (m_pcSkill.GetSkillLevel(SKID_HT_FALCON, 0) > 0)
			break;
		return;
	case EFFECTSTATE_CHICKEN:
	{
		const int secondJob = GetCategorySecondJob(m_characterInfo.job);
		if (secondJob != JT_KNIGHT && secondJob != JT_CRUSADER)
			return;
		if (m_pcSkill.GetSkillLevel(SKID_KN_RIDING, 0) > 0)
			break;
		return;
	}
	case EFFECTSTATE_SANTA:
		m_characterPInfo.effectState &= ~(EFFECTSTATE_SUMMER | EFFECTSTATE_HANBOK);
		ResetEffective(EFST_DRESS_UP, 0);  // 0x49f41e, as the two below
		break;
	case EFFECTSTATE_SUMMER:
		m_characterPInfo.effectState &= ~(EFFECTSTATE_SANTA | EFFECTSTATE_HANBOK);
		ResetEffective(EFST_DRESS_UP, 0);
		break;
	case EFFECTSTATE_HANBOK:
		m_characterPInfo.effectState &= ~(EFFECTSTATE_SANTA | EFFECTSTATE_SUMMER);
		ResetEffective(EFST_DRESS_UP, 0);
		break;
	case EFFECTSTATE_MADOGEAR:
		// 0x49f575: the Mado carries 1500 more and heals faster; instant variable 0x81 says that it was added
		if ((int)m_InstantVar((CInstantVar::enumVAR)0x81) == 0)  // the low 32 bits: 0x49f3c2
		{
			UpdateParameterValue(VAR_HPACCELERATION, 50);
			m_fvars_MaxItemWeight_INC_Amount.Set(13002, 15000);
			m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, GetBodyMaxItemWeight());
			m_pcitemInventoryMgr.RefreshItemWeight();
			m_InstantVar((CInstantVar::enumVAR)0x81, 1);
		}
		if ((m_characterPInfo.effectState & EFFECTSTATE_MADOGEAR) == 0)
			ResetAllEffective(9);
		m_characterPInfo.effectState |= EFFECTSTATE_MADOGEAR;
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	}

	if (state == 0x20)
	{
		OnIncCarry(10000);
		SetEffective(EFST_RIDING, 9999, 25, 0, 0, 0);
	}
	else if (state == 0x10)
	{
		SetEffective(EFST_FALCON, 9999, 1, 0, 0, 0);
	}
	if (state == 0x8000)
	{
		SetEffective(EFST_STAR2, 9999, 25, 0, 0, 0);
	}
	if (state == 0)
	{
		m_characterPInfo.effectState &= 0xffffdff8;
		ResetEffective(EFST_HIDING, 0);
		ResetEffective(EFST_CLOAKING, 0);
		ResetEffective(EFST_CHASEWALK, 0);
		ResetEffective(EFST_CLOAKINGEXCEED, 0);
	}
	else
	{
		m_characterPInfo.effectState |= state;
	}
	MultiCastStateInfo();
	if (state == 0x10000 || state == 0x40000 || state == 0x8000000)
		m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);  // base: type 0 (job sprite), value = job
	if (state == 0x1000)
	{
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);  // base: type 0 (job sprite), value = job
	}
}

// OFFSET: 0x0049DF1A
// FUNCTION: fn_04270
void CPC::ResetEffectState(int state)
{
	m_characterPInfo.effectState &= ~state;
	if (state & 4)
	{
		ResetEffective(EFST_CLOAKING, 0);
		ResetEffective(EFST_CHASEWALK, 0);
		ResetEffective(EFST_CLOAKINGEXCEED, 0);
		ResetEffective(EFST_NEWMOON, 0);  // 0x49df65
	}
	switch (state)
	{
	case EFFECTSTATE_CHICKEN:
		OnIncCarry(0);
		ResetEffective(EFST_RIDING, 0);
		break;
	case EFFECTSTATE_DRAGON:
	case EFFECTSTATE_DRAGON2:
	case EFFECTSTATE_DRAGON3:
	case EFFECTSTATE_DRAGON4:
	case EFFECTSTATE_DRAGON5:
		OnIncCarry(0);
		ResetEffective(EFST_RIDING, 0);
		TestTrace(this, "Dragon Riding Off");
		break;
	case EFFECTSTATE_STAR2:
		ResetEffective(EFST_STAR2, 0);
		break;
	case EFFECTSTATE_BIRD:
		ResetEffective(EFST_FALCON, 0);
		break;
	case EFFECTSTATE_BURROW:
		ResetEffective(EFST_HIDING, 0);
		break;
	case EFFECTSTATE_WUGRIDER:
		ResetEffective(EFST_WUGRIDER, 0);
		ResetEffective(EFST_WUGDASH, 0);
		break;
	case EFFECTSTATE_MADOGEAR:
	{
		if ((int)m_InstantVar((CInstantVar::enumVAR)0x81) > 0)  // 0x49e038
		{
			UpdateParameterValue(VAR_HPACCELERATION, -50);
			m_fvars_MaxItemWeight_INC_Amount.Reset(13002);
			m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, GetBodyMaxItemWeight());
			m_pcitemInventoryMgr.RefreshItemWeight();
			m_InstantVar((CInstantVar::enumVAR)0x81, 0);
		}
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetAllEffective(9);
		IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow != NULL && arrow->GetCount() > 0)
		{
			CITP* itp = g_itpMgr.GetITP(arrow->m_ID);
			if (itp != NULL && 19 == itp->GetType())
			{
				Request request;
				request.par1 = arrow->GetIndex();
				request.SetID(12);
				OnDispatchClientRequest(&request);
			}
		}
		break;
	}
	}
	MultiCastStateInfo();
	if (state == 0x10000 || state == 0x40000 || state == 0x8000000)
		m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);  // base: type 0 (job sprite), value = job
	if (state == 0x1000)
	{
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);  // base: type 0 (job sprite), value = job
	}
	if (state == 0x8000)
		m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);  // base: type 0 (job sprite), value = job
}

namespace HELP_HEALTHSTATE
{
std::vector<int> GetMyHealthStateList(const int in_HealthState);  // other unit
}
int GetIndexFromBitFlag(int in_Flag);
  // other unit

// OFFSET: 0x0049F829
// FUNCTION: fn_04323
void CPC::SetHealthState(short state)
{
	if (state == 0)
	{
		if (m_characterPInfo.healthState & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON))
			m_pcBattle.ResetDEFPercentInfo(-1);
		if (m_characterPInfo.healthState & HEALTHSTATE_CURSE)
		{
			m_pcBattle.ResetATKPercentInfo(-2);
			ResetStatusAmount(SKID_NPC_CURSEATTACK, 0);
		}
		if (m_characterPInfo.healthState & HEALTHSTATE_BLOODING)
			ResetEffective(EFST_BLOODING, 0);
		m_characterPInfo.healthState &= HEALTHSTATE_ANGELUS;
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
		MultiCastStateInfo();
		return;
	}
	UpdateAchievement(this, ACHEVENT_GET_HANDICAP_STATE, 1, state);  // 0x49f8bd
	m_characterPInfo.healthState |= state;
	switch (state)
	{
	case HEALTHSTATE_HEAVYPOISON:
		UpdateParameterValue(VAR_HP, GetMaxHP() * -15 / 100);
	case HEALTHSTATE_POISON:
	{
		const int percent = 100 - GetVitValue();
		m_pcBattle.SetDEFPercentInfo(-1, percent * 300, -25);
		break;
	}
	case HEALTHSTATE_CURSE:
	{
		int luk;
		GetParameterValue(VAR_LUK, luk);
		m_pcBattle.SetATKPercentInfo(-2, 9999, -25);
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_LUK_CHANGE, -luk, 9999, 181, MSGpar::CVar());
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		if (GetAccountID() == GetEffective(EFST_SOULUNITY, 2))
		{
			ResetEffectOfTargets(EFST_SOULUNITY);
			ResetEffective(EFST_SOULUNITY, 0);
		}
		break;
	}
	case HEALTHSTATE_SILENCE:
		if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10)
			ResetEffective(EFST_GOSPEL, 0);
		if (GetAccountID() == GetEffective(EFST_SOULUNITY, 2))
		{
			ResetEffectOfTargets(EFST_SOULUNITY);
			ResetEffective(EFST_SOULUNITY, 0);
		}
		break;
	case HEALTHSTATE_BLIND:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
		break;
	case HEALTHSTATE_FEAR:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
		break;
	}
	MultiCastStateInfo();
}

// OFFSET: 0x0049E210
// FUNCTION: fn_04273
void CPC::ResetHealthState(short state)
{
	m_characterPInfo.healthState &= ~(int)state;
	std::vector<int> list = HELP_HEALTHSTATE::GetMyHealthStateList(state);
	for (std::vector<int>::iterator it = list.begin(); it != list.end(); ++it)
	{
		int index = GetIndexFromBitFlag(*it);
		m_HealthStateTime[index][0] = 0;
		m_HealthStateTime[index][1] = 0;
	}
	if (state & 1)
		m_pcBattle.ResetDEFPercentInfo(-1);
	if (state & 2)
	{
		m_pcBattle.ResetATKPercentInfo(-2);
		ResetStatusAmount(SKID_NPC_CURSEATTACK, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	}
	if (state & 0x10)
	{
		if (GetEffective(EFST_FOGWALL, 0) != 0)
			UpdateEffective(EFST_FOGWALL, 1, 0);
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
	}
	if (state & 0x40)
		ResetEffective(EFST_BLOODING, 0);
	if (state & 0x100)
	{
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
	}
	if (state & 0x40)
		ResetEffective(EFST_BLOODING, 0);
	MultiCastStateInfo();
}

// OFFSET: 0x0048CF0D
// FUNCTION: fn_04034
int CPC::IsMovable()
{
	if (GetEffective(EFST_NOACTION, 0) != 0 || GetEffective(EFST_AUTOCOUNTER, 0) != 0)
		return 0;
	if (GetEffective(EFST_BDPLAYING, 0) != 0 && (int)m_pcSkill.m_partnerAID != 0 && GetEffective(EFST_LONGING, 0) == 0)
		return 0;
	if (GetEffective(EFST_BLADESTOP, 0) != 0 || GetEffective(EFST_COMBOATTACK, 0) != 0 || GetEffective(EFST_STOP, 0) != 0 || GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
		return 0;
	if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10)
		return 0;
	if (GetEffective(EFST_BASILICA, 0) != 0 && GetEffective(EFST_BASILICA, 0) <= 5)
		return 0;
	if (GetEffective(EFST_SPIDERWEB, 0) != 0)
		return 0;
	if (GetEffective(EFST_HERMODE, 0) == 5 || (int)m_InstantVar((CInstantVar::enumVAR)5) > 0)
		return 0;
	if (GetEffective(EFST_DEATHBOUND, 0) != 0 || GetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0) != 0 || GetEffective(EFST_ELECTRICSHOCKER, 0) != 0 || GetEffective(EFST_WUGBITE, 0) != 0)
		return 0;
	if (GetEffective(EFST_CAMOUFLAGE, 0) != 0 && GetEffective(EFST_CAMOUFLAGE, 0) <= 2)
		return 0;
	if (GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x48d0e5
		return 0;
	if (m_fvarb_MoveBlock())
		return 0;
	if (GetEffective(EFST_DISABLEMOVE, 0) != 0 || GetEffective(EFST_CRYSTAL, 0) != 0 || GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return 0;
	int state = GetState();
	if (state == 5 || state == 6)
		return 0;
	int bodyState = m_characterPInfo.bodyState;
	if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN || bodyState == BODYSTATE_IMPRISON)
		return 0;
	if (m_pcitemInventoryMgr.m_BuyingStore.m_isStoreOpen != 0)
		return 0;
	if (IsMailWriting() || m_isLapineBoxOpen || m_isStylingShopOpen == true)  // 0x48d1ac
		return 0;
	if (GetRoomID() != 0 || IsMCStoreOpen() || GetEffective(EFST_ANKLESNARE, 0) != 0)
		return 0;
	const int casting = m_pcSkill.m_spellCastingSKID;
	if (casting != 0 && (g_skillTypeInfoMgr.IsGuildSkill(casting) || (m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0) == 0 && casting != 2316)))
		return 0;
	if (g_skillTypeInfoMgr.IsGuildSkill(m_pcSkill.m_spellCastingSKID) && m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0) == 0)
		return 0;
	if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
	{
		if (m_pcSkill.GetSkillLevel(SKID_RG_TUNNELDRIVE, 0) >= 1)
			return 1;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0048C36B
// FUNCTION: fn_04002
int CPC::IsAttackable(unsigned short SKID)
{
	if ((GetEffectState() & EFFECTSTATE_WUGRIDER) && !SK_RA_WUGRIDER::IsSkillUseable(SKID))
		return 0;
	if (m_pcBattle.m_isReflectedMAGIC != 0)
		return 1;
	if (m_pcitemInventoryMgr.GetBodyItemWeightByPercent() >= 90 || GetEffective(EFST_NOACTION, 0) != 0 || GetEffective(EFST_BLADESTOP, 0) != 0)
		return 0;
	if (GetEffective(EFST_LONGING, 0) != 0)
	{
		if (SKID != 0 && g_skillTypeInfoMgr.IsSkillCategory(SKID, 2))
			return 0;
	}
	else if (GetEffective(EFST_BDPLAYING, 0) != 0 && !IsSkillUseable_When_EFST_BDPLAYING(this, SKID))
		return 0;
	if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10)
		return 0;
	if (GetEffective(EFST_BASILICA, 0) != 0 || GetEffective(EFST_CHASEWALK, 0) != 0 || GetEffective(EFST_CRYSTAL, 0) != 0)
		return 0;
	short bodyState = GetBodyState();
	if (bodyState == BODYSTATE_STONECURSE_ING || bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN || bodyState == BODYSTATE_IMPRISON)
		return 0;
	if (GetRoomID() != 0 || IsMCStoreOpen() || m_pcitemInventoryMgr.m_BuyingStore.m_isStoreOpen != 0)
		return 0;
	switch (SKID)
	{
	case SKID_AS_GRIMTOOTH:
	case SKID_RG_RAID:
	case SKID_NJ_KIRIKAGE:
	case SKID_DE_SLASH:
		break;
	default:
		if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
			return 0;
	}
	if (IsInitingState())
		m_loadingCompleteTime = 0;
	if (GetEffectState() & EFFECTSTATE_MARRIED)
		return 0;
	if (GetEffectState() & (EFFECTSTATE_SANTA | EFFECTSTATE_SUMMER | EFFECTSTATE_HANBOK))
		return 0;
	if (GetEffectState() & EFFECTSTATE_TRANSFORM)
		return 0;
	return 1;
}

// OFFSET: 0x0048743F
// FUNCTION: fn_03875
int CPC::GetAttackHasteValue2()
{
	fatsovector<int> values(20);
	values.push_back(GetEffective(EFST_TWOHANDQUICKEN, 0));
	values.push_back(GetEffective(EFST_SPEARQUICKEN, 0) != 0 ? 30 : 0);
	values.push_back(GetEffective(EFST_ONEHANDQUICKEN, 0));
	values.push_back(GetEffective(EFST_ADRENALINE, 0));
	values.push_back(GetEffective(EFST_ADRENALINE2, 0));
	values.push_back(GetEffective(EFST_STAR_COMFORT, 0) + GetEffective(EFST_DEVIL1, 0));
	values.push_back(GetEffective(EFST_GS_MADNESSCANCEL, 0));
	values.push_back(GetEffective(EFST_PSPEED, 0));
	values.push_back(GetEffective(EFST_SWING, 1));
	values.push_back(GetEffective(EFST_DANCE_WITH_WUG, 2));
	values.push_back(GetEffective(EFST_BERSERK, 0) > 0 ? 30 : 0);
	std::map<int, int>& hasteList = m_AspdHastePercentEfstList;
	for (std::map<int, int>::const_iterator it = hasteList.begin(); it != hasteList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	return *std::max_element(values.begin(), values.end());
}

// OFFSET: 0x00487648
// FUNCTION: fn_03877
int CPC::GetAttackSlowValue()
{
	std::vector<int> values(11);
	values.push_back(-GetEffective(EFST_DONTFORGETME, 0));
	values.push_back(GetEffective(EFST_STEELBODY, 0) != 0 ? -25 : 0);
	int value = 0;
	int quagmire = GetEffective(EFST_JOINTBEAT, 0);
	if (quagmire & 2)
		value = -25;
	if (quagmire & 4)
		value -= 10;
	values.push_back(value);
	values.push_back(GetEffective(EFST_SLOWDOWN, 0) != 0 ? -75 : 0);
	values.push_back(-GetEffective(EFST_GRAVITATION, 0));
	values.push_back(-GetEffective(EFST_LONGING, 1));
	values.push_back(-GetEffective(EFST_HALLUCINATIONWALK_POSTDELAY, 0));
	values.push_back(GetEffective(EFST_PARALYSE, 0) != 0 ? -10 : 0);
	values.push_back(GetEffective(EFST_FROSTMISTY, 0) != 0 ? -30 : 0);
	values.push_back(GetEffective(EFST_NPC_ICEEXPLO, 0) != 0 ? -30 : 0);
	values.push_back(-GetEffective(EFST_BODYPAINT, 0));
	values.push_back(-GetEffective(EFST_INVISIBILITY, 1));
	values.push_back(-GetEffective(EFST_GROOMY, 1));
	values.push_back(-GetEffective(EFST_GLOOMYDAY, 2));
	std::map<int, int>& slowList = m_AspdSlowPercentEfstList;
	for (std::map<int, int>::const_iterator it = slowList.begin(); it != slowList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	return *std::min_element(values.begin(), values.end());
}

// OFFSET: 0x004893EA
// FUNCTION: fn_03943
int CPC::GetMoveSlowValue()
{
	if ((m_characterPInfo.effectState & EFFECTSTATE_BURROW) && m_pcSkill.GetSkillLevel(SKID_RG_TUNNELDRIVE, 0) >= 1)
		return g_skillTypeInfoMgr.SendMsg(NULL, SKID_RG_TUNNELDRIVE, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_RG_TUNNELDRIVE, 0), 0, 0, MSGpar::CVar());
	int chaseWalk = GetEffective(EFST_CHASEWALK, 0);
	if (chaseWalk > 0)
		return chaseWalk;
	if (GetEffectState() & EFFECTSTATE_MADOGEAR)  // 0x489459: in the Mado Gear nothing else counts
		return -SK_NC_MADOLICENCE::GetMoveSlowPercent(m_pcSkill.GetSkillLevel(SKID_NC_MADOLICENCE, 0));

	std::vector<int> values(22);
	values.push_back(GetEffective(EFST_DEC_AGI, 0) != 0 ? -25 : 0);
	values.push_back(GetEffective(EFST_LAZINESS, 0) != 0 ? -25 : 0);
	values.push_back(GetEffective(EFST_BDPLAYING, 1));
	values.push_back(GetEffective(EFST_QUAGMIRE, 0));
	values.push_back(-GetEffective(EFST_DONTFORGETME, 1));
	values.push_back((m_characterPInfo.healthState & HEALTHSTATE_CURSE) ? -300 : 0);
	values.push_back(GetEffective(EFST_CHASEWALK, 0));
	values.push_back((GetEffectState() & EFFECTSTATE_MARRIED) ? -100 : 0);
	int value = 0;
	int quagmire = GetEffective(EFST_JOINTBEAT, 0);
	if (quagmire & 1)
		value = -50;
	if (quagmire & 4)
		value -= 30;
	values.push_back(value);
	values.push_back(GetEffective(EFST_CLOAKING, 2) == 1 ? GetEffective(EFST_CLOAKING, 1) - 100 : 0);
	values.push_back(GetEffective(EFST_SLOWDOWN, 0) != 0 ? -75 : 0);
	values.push_back(-GetEffective(EFST_MOVESLOW_POTION, 0));
	values.push_back(GetEffective(EFST_GS_GATLINGFEVER, 1));
	values.push_back(-GetEffective(EFST_LONGING, 1));
	values.push_back(GetEffective(EFST_NJ_SUITON, 0));
	values.push_back(-GetEffective(EFST_HALLUCINATIONWALK_POSTDELAY, 0));
	values.push_back(GetEffective(EFST_PARALYSE, 0) != 0 ? -10 : 0);
	values.push_back(GetEffective(EFST_FROSTMISTY, 0) != 0 ? -70 : 0);
	values.push_back(-SK_WL_MARSHOFABYSS::GetMoveSlowPercent(GetEffective(EFST_MARSHOFABYSS, 0)));
	values.push_back(GetEffective(EFST_NPC_ICEEXPLO, 0) != 0 ? -70 : 0);
	unsigned short level = (unsigned short)GetEffective(EFST_CAMOUFLAGE, 0);
	if ((short)level > 2)
	{
		int percent = 0;
		if (g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RA_CAMOUFLAGE, 10010, level, percent))
			values.push_back(-percent);
	}
	values.push_back(GetEffective(EFST_STEALTHFIELD_MASTER, 0) != 0 ? -20 : 0);
	values.push_back(GetEffective(EFST_STOMACHACHE, 0) != 0 ? -50 : 0);
	if (m_pcSkill.m_spellCastingSKID == 2316)  // m_spellCastingSKID
	{
		static SK_LG_EXEEDBREAK* cp_SK_LG_EXEEDBREAK = (SK_LG_EXEEDBREAK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_EXEEDBREAK);
		values.push_back(-cp_SK_LG_EXEEDBREAK->GetReduceCastingPercent(m_pcSkill.m_spellCastingSKLevel));
	}
	std::map<int, int>& slowList = m_MspdSlowPercentEfstList;
	for (std::map<int, int>::const_iterator it = slowList.begin(); it != slowList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	values.push_back(-m_fvarm_Move_Speed_DEC_Percent());
	return *std::min_element(values.begin(), values.end());
}

// OFFSET: 0x00496330
// FUNCTION: fn_04166
void CPC::OnHealByPercent(int in_Type, int in_Percent)
{
	switch (in_Type)
	{
	case 5:
	{
		int amount;
		int hp;
		int maxHP;
		if (in_Percent >= 0)
		{
			if (in_Percent > 100)
				in_Percent = 100;
			GetParameterValue(VAR_HP, hp);
			GetParameterValue(VAR_MAXHP, maxHP);
			amount = (maxHP - hp) * in_Percent / 100;
		}
		else
		{
			GetParameterValue(VAR_MAXHP, maxHP);
			if (in_Percent == -100)
			{
				COMMAND_QUEUE command;
				command.commandID = ATTACKED_IN;
				command.executionTime = timeGetTime();
				command.par1 = maxHP * 2;
				InsertCommand(&command);
				return;
			}
			amount = maxHP * in_Percent / 100;
		}
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
		return;
	}
	case 7:
	{
		int amount;
		int sp;
		int maxSP;
		if (in_Percent >= 0)
		{
			if (in_Percent > 100)
				in_Percent = 100;
			GetParameterValue(VAR_SP, sp);
			GetParameterValue(VAR_MAXSP, maxSP);
			amount = (maxSP - sp) * in_Percent / 100;
		}
		else
		{
			GetParameterValue(VAR_MAXSP, maxSP);
			amount = maxSP * in_Percent / 100;
		}
		UpdateParameterValue(VAR_SP, amount);
		return;
	}
	case 27:
		if (in_Percent > 0)
		{
			if (IsRightProperty(PROPERTY_UNDEAD))
				return;
			SetBodyStateTimeInfo(0, in_Percent, 1);
		}
		else
			SetBodyStateTimeInfo(0, 0, 0);
		return;
	case 29:
		if (GetBodyState() == BODYSTATE_FREEZING)
			return;
		if (GetBodyState() != BODYSTATE_NORMAL)
			return;
		if (in_Percent > 0)
		{
			if (IsRightProperty(PROPERTY_UNDEAD))
				return;
			SetBodyStateTimeInfo(0, in_Percent, 2);
		}
		else
			SetBodyStateTimeInfo(0, 0, 0);
		return;
	case 175:
		SetBodyStateTimeInfo(0, 0, 0);
		return;
	case 177:
		if (GetBodyState() == BODYSTATE_STUN)
			return;
		if (in_Percent > 0)
			SetBodyStateTimeInfo(0, in_Percent, 3);
		else
			SetBodyStateTimeInfo(0, 0, 0);
		return;
	case 178:
		if (GetBodyState() == BODYSTATE_SLEEP)
			return;
		if (in_Percent > 0)
			SetBodyStateTimeInfo(0, in_Percent, 4);
		else
			SetBodyStateTimeInfo(0, 0, 0);
		return;
	case 176:
		SetHealthStateTimeInfo(0, 0, 0);
		return;
	case 26:
		if ((GetHealthState() & HEALTHSTATE_POISON) || (char)GetHealthState() < 0)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 1);
		else
			ResetHealthState(1);
		return;
	case 28:
		if (GetHealthState() & HEALTHSTATE_CURSE)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 2);
		else
			ResetHealthState(2);
		return;
	case 30:
		if (GetHealthState() & HEALTHSTATE_SILENCE)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 4);
		else
			ResetHealthState(4);
		return;
	case 31:
		if (GetHealthState() & HEALTHSTATE_CONFUSION)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 8);
		else
			ResetHealthState(8);
		return;
	case 180:
		if (GetHealthState() & HEALTHSTATE_BLIND)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 0x10);
		else
			ResetHealthState(0x10);
		return;
	case 181:
		if (GetHealthState() & HEALTHSTATE_BLOODING)
			return;
		if (in_Percent > 0)
			SetHealthStateTimeInfo(0, in_Percent, 0x40);
		else
			ResetHealthState(0x40);
		return;
	}
}

// OFFSET: 0x00487D52
// FUNCTION: fn_03894
void CPC::GetDBInfo(int in_Type, CHARINFO_TO_CHARACTERDB& out_Info)
{
	out_Info.exp = m_characterInfo.exp;
	out_Info.GuildID = m_characterInfo.GuildID;
	out_Info.hp = m_HPAmount;
	out_Info.maxhp = (short)g_maxHpSp.GetHp2(GetJob(), GetLevel());
	out_Info.sp = (short)m_SPAmount;
	out_Info.maxsp = (short)g_maxHpSp.GetSp2(GetJob(), GetLevel());
	out_Info.xPos = (short)m_pathInfo.m_moveInfo.xPos;
	out_Info.yPos = (short)m_pathInfo.m_moveInfo.yPos;
	out_Info.speed = (short)m_characterInfo.speed;
	out_Info.money = m_characterInfo.money;
	out_Info.jobexp = m_characterInfo.jobexp;
	out_Info.virtue = m_characterInfo.neverDie;
	out_Info.honor = m_characterInfo.honor;
	out_Info.haircolor = m_characterInfo.haircolor;
	out_Info.joblevel = m_characterInfo.joblevel;
	out_Info.bodystate = m_characterPInfo.bodyState;
	out_Info.healthstate = (GetHealthState() & HEALTHSTATE_ANGELUS) != 0 ? m_characterPInfo.healthState & ~HEALTHSTATE_ANGELUS : m_characterPInfo.healthState;
	out_Info.effectstate = GetEffectState();
	if (out_Info.effectstate & 1)
		out_Info.effectstate &= ~1;
	if (out_Info.effectstate & 2)
		out_Info.effectstate &= ~2;
	if (out_Info.effectstate & 4)
		out_Info.effectstate &= ~4;
	out_Info.effectstate &= ~0x4000;
	if (out_Info.effectstate & 0x2000)
		out_Info.effectstate &= ~0x2000;
	if (out_Info.effectstate & 0x800)
		out_Info.effectstate &= ~0x800;
	out_Info.sxPos = m_characterInfo.sxPos;
	out_Info.syPos = m_characterInfo.syPos;
	char* restartMapName = GetRestartMapName();
	memcpy_s(out_Info.restartMapName, 16, restartMapName, 16);
	if (GetEffective(EFST_CRYSTAL, 0) != 0)
	{
		if (out_Info.effectstate & 0x40)
			out_Info.effectstate &= ~0x40;
		memcpy_s(out_Info.mapname, 16, restartMapName, 16);
		out_Info.xPos = m_characterInfo.sxPos;
		out_Info.yPos = m_characterInfo.syPos;
	}
	else if (in_Type != 3 && IsItPossible(5))
	{
		memcpy_s(out_Info.mapname, 16, restartMapName, 16);
		out_Info.xPos = m_characterInfo.sxPos;
		out_Info.yPos = m_characterInfo.syPos;
	}
	else
		memcpy_s(out_Info.mapname, 16, m_characterInfo.mapName, 16);
	out_Info.job = m_characterInfo.job;
	out_Info.clevel = m_characterInfo.clevel;
	out_Info.sppoint = m_characterInfo.sppoint;
	out_Info.jobpoint = m_characterInfo.jobpoint;
	out_Info.Agi = m_characterInfo.Agi;
	out_Info.Vit = m_characterInfo.Vit;
	out_Info.Dex = m_characterInfo.Dex;
	out_Info.Int = m_characterInfo.Int;
	out_Info.Str = m_characterInfo.Str;
	out_Info.Luk = m_characterInfo.Luk;
	out_Info.headpalette = m_characterInfo.headpalette;
	out_Info.bodypalette = m_characterInfo.bodypalette;
	out_Info.accessory2 = m_characterInfo.accessory2;
	out_Info.accessory3 = m_characterInfo.accessory3;
	out_Info.cookMastery = m_characterInfo.cookMastery;
	out_Info.head = m_characterInfo.head;
	out_Info.body = m_characterInfo.bodyStyle;
	out_Info.weapon = 0;
	out_Info.accessory = m_characterInfo.accessory;
	out_Info.robe = m_characterInfo.robe;
	out_Info.chrSlotChange = m_characterInfo.m_nChrSlotChangeCnt;
	out_Info.charNameChangeCnt = m_characterInfo.m_nCharNameChangeCnt;
	out_Info.Party.Config = m_characterInfo.Party;
	out_Info.bOpenEquipmentWin = m_characterInfo.bOpenEquipmentWin;
	out_Info.font = CFontShopMgr::GetObj()->GetValidFont(this, m_characterInfo.font);
	unsigned long checksum = m_characterInfo.characterID ^ out_Info.money ^ 0x294029;
	memcpy_s(out_Info.ZenyCheckSum, 4, &checksum, 4);
	out_Info.bCallConfig = m_characterInfo.bCallConfig;
	if (InstantMap::IsInstantMap(m_characterInfo.mapName))
		out_Info.memorialZSID = g_serverInfo.GetLocalServerID();
	else
		out_Info.memorialZSID = 0;
	out_Info.bPetAutoFeeding = m_characterInfo.bPetAutoFeeding;
	out_Info.bHomunAutoFeeding = m_characterInfo.bHomunAutoFeeding;
}


#pragma pack(push, 1)
struct PACKET_ZC_HIGHJUMP
{
	short PacketType;
	unsigned long AID;
	short xPos;
	short yPos;
};
#pragma pack(pop)

__forceinline void CPC::NotifyUpdateInfoToNeighbors()
{
	std::vector<ClientCache*>& list = m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		ClientCache* cache = *it;
		CPC* other = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, PC_TYPE);
		if (other != NULL && other->m_characterTimeInfo.connectedTime == cache->ConnectedTime && other->m_pcClientUpdater.IsSendable())
			m_pcClientUpdater.NotifyUpdateInfo(other);
	}
}
// OFFSET: 0x004976ED
// FUNCTION: fn_04180
void CPC::OnMoveStop(int in_xPos, int in_yPos, int in_Flag, bool in_bNotify)
{
	if (m_mapRes == NULL)
		return;
	if (IsItPossible(29) == 1 && (in_Flag & 2) == 0)
		return;
	if (GetState() == CHARACTER_STATE_DEAD)
		return;
	if (in_Flag & 1)
	{
		std::vector<CCharacter*>* from = m_mapRes->GetSectionByCellPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
		std::vector<CCharacter*>* to = m_mapRes->GetSectionByCellPos(in_xPos, in_yPos);
		if (from != to && !m_mapRes->MoveCharacter(from, to, this))
			return;
		NotifyInfoToSection();
		if ((in_Flag & 8) == 0)
		{
			PACKET_ZC_HIGHJUMP packet;
			packet.PacketType = HEADER_ZC_HIGHJUMP;
			packet.AID = m_characterInfo.accountID;
			packet.xPos = (short)in_xPos;
			packet.yPos = (short)in_yPos;
			Send(sizeof(packet), (char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
		}
	}
	if (m_pathInfo.m_moveInfo.xPos != in_xPos || m_pathInfo.m_moveInfo.yPos != in_yPos)  // 0x4976ed: the Doram's stoop
		ResetEffective(EFST_SU_STOOP, 0);
	SetState(1);
	m_pathInfo.Reset();
	m_pathInfo.m_moveInfo.xPos = in_xPos;
	m_pathInfo.m_moveInfo.yPos = in_yPos;
	m_pathInfo.m_moveInfo.dxPos = in_xPos;
	m_pathInfo.m_moveInfo.dyPos = in_yPos;
	NotifyInfoToSection();
	NotifyUpdateInfoToNeighbors();
	if ((in_Flag & 4) == 0)
		m_pcClientUpdater.NotifyStopMove(in_bNotify);
	if (GetEffective(EFST_SG_WARM, 0) != 0 || GetEffective(EFST_DAURA, 0) != 0)
		m_pcSkill.SetPosPlayingSkill(in_xPos, in_yPos);
}

// OFFSET: 0x0049BC8A
// FUNCTION: fn_04224
void CPC::OnUseGroundSkill(int in_SKID, int in_xPos, int in_yPos, int in_Level, int in_Par, int in_Dir)
{
	if (in_SKID == m_pcSkill.m_spellCastingSKID)  // m_spellCastingSKID
		SetSpellCasting(0, 0);
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (info == NULL || info->GetType() != SKILLTYPE_TOGROUND)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 16817, 4, timeGetTime());
		return;
	}
	MSG_TYPE1_TWODWORD pos;
	pos.data1 = in_xPos;
	pos.data2 = in_yPos;
	PC_SKILL_INFO* skill = m_pcSkill.GetSkill((unsigned short)in_SKID, 0);
	if (skill != NULL)
	{
		switch (skill->type)
		{
		case 3:
			g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, 0, (int)&pos, MSGpar::CVar());
			skill->type = 0;
			return;
		case 2:
			g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, 0, (int)&pos, MSGpar::CVar());
			m_pcSkill.DeleteSkill((unsigned short)in_SKID, 1);
			return;
		}
	}
	if (IsFailStartUseSkill() == true)
		return;
	g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, in_Par, (int)&pos, MSGpar::PutInt(in_Dir));
}

// OFFSET: 0x00497F02
// FUNCTION: fn_04192
int CPC::OnProcess()
{
	unsigned long now = timeGetTime();
	if (m_isValid == 0)
	{
		if (m_characterTimeInfo.connectedTime + 30000 < now || m_characterTimeInfo.lastPacketArrivedTime + 30000 < now)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 1429, 4, timeGetTime());
			return 0;
		}
	}
	else if (m_characterTimeInfo.lastPacketArrivedTime + 300000 < now)
	{
		if (m_dwErrorCount == 0)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 1438, "int CPC::OnProcess() \xc0\xce\xc1\xf5\xbd\xc3\xb0\xa3\xc3\xca\xb0\xfa AID=%d,GID=%d", GetAccountID(), GetCharacterID());
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 1445, 4, timeGetTime());
		return 0;
	}
	if (((CPCPacketHandlerVt*)&m_packetHandler)->OnProcess() != -1)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 1452, 4, timeGetTime());
		return 0;
	}
	CheckTouchNPCList();
	if (m_pcClientUpdater.IsSendable() && m_pcClientUpdater.m_disconnectType != 1)
	{
		CheckCommandQueue();
		CheckMove();
		CheckStateChange();
		CheckMannerPoint();
		CheckGuildPassiveSkill();
		m_HireItemCtrl.Process();
	}
	if (GetLastSendTime() != 0 && GetLastSendTime() + 10000 <= timeGetTime())
		PingSend();
	m_PubScheduler.Process(now, this);
	if (m_isValid != 0)
	{
		CActor::Process();
		m_achievementMgr.Process();
	}
	return -1;
}

// OFFSET: 0x0049BEB6
// FUNCTION: fn_04228
void CPC::OnUseSkill(int in_SKID, int in_TargetAID, int in_Level, int in_Par , int)
{
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (info == NULL || info->GetType() == SKILLTYPE_TOGROUND)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 16696, 4, timeGetTime());
		return;
	}
	if (in_SKID != SKID_SA_CASTCANCEL && in_SKID != SKID_SO_SPELLFIST && in_SKID == m_pcSkill.m_spellCastingSKID)
	{
		for (std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin(); it != m_commandQueue.end(); ++it)
		{
			if (it->executionTime == 0)
				continue;
			if (it->commandID == USE_SKILL_IN && it->par1 == (unsigned long)in_SKID)
				goto queued;
		}
		SetSpellCasting(0, 0);
queued:;
	}
	if (g_skillTypeInfoMgr.IsGuildSkill(in_SKID) && in_SKID != SKID_GD_ITEMEMERGENCYCALL)
	{
		g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, 0, 0 , MSGpar::CVar());
		return;
	}
	PC_SKILL_INFO* skill = m_pcSkill.GetSkill((unsigned short)in_SKID, 0);
	if (skill != NULL)
	{
		switch (skill->type)
		{
		case 2:
			g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, in_TargetAID, 0 , MSGpar::CVar());
			m_pcSkill.DeleteSkill((unsigned short)in_SKID, 1);
			return;
		case 3:
			g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, in_TargetAID, 0 , MSGpar::CVar());
			skill->type = 0;
			return;
		}
	}
	if (info->GetType() == SKILLTYPE_TOCHARACTER)
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target != NULL && target->GetEffective(EFST_FOGWALL, 0) != 0 && GetServerRandom(0, 20000) % 100 < 75)
			return;
	}
	if (IsFailStartUseSkill() == true)
		return;
	g_skillTypeInfoMgr.SendMsg(this, in_SKID, SM_USE_SKILL, in_Level, in_TargetAID, in_Par , MSGpar::CVar());
}

// OFFSET: 0x004812D8
// FUNCTION: fn_03799
void CPC::CartOff()
{
	if (IsThirdJob())
	{
		switch (GetCategoryThirdJob())
		{
		case JT_RUNE_KNIGHT:
			if (DragonStuff::IsMount(GetEffectState(), DragonStuff::KINDMASK_ALL))
			{
				const int level = m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0);
				int value = 0;
				g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RK_DRAGONTRAINING, 10010, level, value);
				const int maxWeight = max(GetBodyMaxItemWeight() - value * 10, 1);
				if (m_pcitemInventoryMgr.GetBodyItemWeight() * 100 / maxWeight >= 90)
					return;
				DragonStuff::Dismount(this);
				m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
				return;
			}
			break;
		case JT_RANGER:
			if (GetEffectState() & EFFECTSTATE_WUG)
			{
				ResetEffectState(EFFECTSTATE_WUG);
				return;
			}
			break;
		case JT_MECHANIC:
			if (GetEffectState() & EFFECTSTATE_MADOGEAR)
			{
				ResetEffectState(EFFECTSTATE_MADOGEAR);
				return;
			}
			break;
		}
	}
	m_pcitemInventoryMgr.CloseCart();
	m_characterInfo.plusCartspeed = 0;
	switch (GetCategorySecondJob(m_characterInfo.job))
	{
	case JT_NOVICE:
		ResetEffectState(EFFECTSTATE_CHICKEN);
	case JT_HUNTER:
		ResetEffectState(EFFECTSTATE_BIRD);
		break;
	case JT_MERCHANT:
	case JT_BLACKSMITH:
	case JT_ALCHEMIST:
	case JT_SUPERNOVICE:
	case JT_SUPERNOVICE2:
	{
		ResetEffective(EFST_ON_PUSH_CART, 0);
		struct PACKET_ZC_CARTOFF { short PacketType; } packet;
		packet.PacketType = HEADER_ZC_CARTOFF;
		Send(sizeof(packet), (char*)&packet);
		break;
	}
	case JT_KNIGHT:
	case JT_CRUSADER:
		if (GetEffectState() & EFFECTSTATE_CHICKEN)
		{
			const int maxWeight = max(GetBodyMaxItemWeight() - 10000, 1);
			if (m_pcitemInventoryMgr.GetBodyItemWeight() * 100 / maxWeight >= 90)
				return;
		}
		ResetEffectState(EFFECTSTATE_CHICKEN);
		break;
	}
	m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
}

short CPC::GetAttackCount(bool& out_bFearBreeze)
{
	out_bFearBreeze = false;
	short percent = 0;
	CITP* weapon = m_pcitemInventoryMgr.GetITPEquipedWeapon();
	if (weapon != NULL)
	{
		short level = m_pcSkill.GetSkillLevel(SKID_TF_DOUBLE, 0);
		if (level >= 1)
		{
			if (m_pcSkill.GetSkillType(SKID_TF_DOUBLE) == 0)
			{
				if (weapon->GetClass() == WEAPONTYPE_SHORTSWORD)
					percent = (short)g_skillTypeInfoMgr.SendMsg(this, SKID_TF_DOUBLE, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
			}
			else
				percent = (short)g_skillTypeInfoMgr.SendMsg(this, SKID_TF_DOUBLE, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
		}
		level = m_pcSkill.GetSkillLevel(SKID_GS_CHAINACTION, 0);
		if (level >= 1 && weapon->GetClass() == WPCLASS_GUN_HANDGUN)
			percent += (short)g_skillTypeInfoMgr.SendMsg(this, SKID_GS_CHAINACTION, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
	}
	int count = RA_FEARBREEZE_AttackCount();
	if (count != 0)
	{
		out_bFearBreeze = true;
		return (short)count;
	}
	if (GetServerRandom(0, 20000) % 100 < percent)
		return 2;
	return 1;
}

// OFFSET: 0x00498FC1
// FUNCTION: fn_04219
void CPC::OnTeleportCharacter(int in_MapName, int in_Unused1, int in_Unused2)
{
	if (GetState() == CHARACTER_STATE_DEAD)
		return;
	char mapName[16];
	strncpy(mapName, (char*)in_MapName, 16);
	mapName[15] = '\0';
	if (GetEffective(EFST_STOP, 0) != 0)
		ResetEffective(EFST_STOP, 0);
	if (strncmp(mapName, "Random", 16) == 0)
	{
		if (m_mapRes != NULL)
		{
			int xPos = m_pathInfo.m_moveInfo.xPos;
			int yPos = m_pathInfo.m_moveInfo.yPos;
			m_mapRes->GetRandomPosExceptWarp(xPos, yPos);
			MAPMOVE_MSG move;
			strncpy(move.mapName, m_characterInfo.mapName, 16);
			move.xPos = (short)xPos;
			move.yPos = (short)yPos;
			move.type = 0;
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
		}
	}
	else
	{
		char* restartMapName = GetRestartMapName();
		if (strncmp(mapName, restartMapName, 16) == 0)
		{
			MAPMOVE_MSG move;
			strncpy(move.mapName, restartMapName, 16);
			move.xPos = m_characterInfo.sxPos;
			move.yPos = m_characterInfo.syPos;
			move.type = 0;
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
		}
	}
	ResetEffective(EFST_BASILICA, 0);
}

// OFFSET: 0x0048517D
// FUNCTION: fn_03839
bool CPC::DetectAndReleaseHidingState(CCharacter* in_ch)
{
	bool result = false;
	int state;
	in_ch->GetParameterValue(VAR_EFFECTSTATE, state);
	if (state & 2)
	{
		result = true;
		CCharacterMgr::GetObj()->SendMsg(NULL, in_ch, CM_RESET_EFFECTSTATE, 2, 0, 0, MSGpar::CVar());
	}
	if (state & 4)
	{
		if (in_ch->GetEffective(EFST_CHASEWALK, 0) == 0 && in_ch->GetEffective(EFST_INVISIBILITY, 0) == 0)
		{
			result = true;
			CCharacterMgr::GetObj()->SendMsg(NULL, in_ch, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
		}
		if (in_ch->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
		{
			result = true;
			in_ch->ResetEffective(EFST_CLOAKINGEXCEED, 0);
		}
	}
	if (in_ch->GetEffective(EFST_CAMOUFLAGE, 0) != 0)
	{
		result = true;
		in_ch->ResetEffective(EFST_CAMOUFLAGE, 0);
	}
	if (in_ch->GetType() == PC_TYPE && in_ch->GetEffective(EFST_SHADOWFORM, 0) != 0 && GetEffective(EFST_PERIOD_TIME_CHECK_DETECT_SKILL, 0) == 0)
	{
		SetEffective(EFST_PERIOD_TIME_CHECK_DETECT_SKILL, 2000, 1, 0, 0, 0);
		int percent = (10 - in_ch->GetInstantVar((CInstantVar::enumVAR)75)) * 10;
		if (GetServerRandom(0, 20000) % 100 < percent)
		{
			in_ch->ResetEffective(EFST_SHADOWFORM, 0);
			in_ch->ResetEffective(EFST_PERIOD_TIME_CHECK_DETECT_SKILL, 0);
			in_ch->SetEffective(EFST_TETANY, 1000, 1, 0, 0, 0);
		}
	}
	return result;
}

// 0x48cc16
// OFFSET: 0x0048CC16
// FUNCTION: fn_04020
bool CPC::IsGroundEffective(int in_Index, int& out_SKID, bool& out_bFlag)
{
	out_SKID = 0;
	out_bFlag = false;
	switch (in_Index)
	{
	case EFST_QUAGMIRE:
		if (!m_pcClientUpdater.IsSendable())
			return false;
		out_SKID = SKID_WZ_QUAGMIRE;
		break;
	case EFST_SPIDERWEB: out_SKID = SKID_PF_SPIDERWEB; break;
	case EFST_LONGING: out_SKID = GetEffective(EFST_LONGING, 2); break;
	case EFST_HERMODE: out_SKID = SKID_CG_HERMODE; break;
	case EFST_NJ_SUITON:
		if (!m_pcClientUpdater.IsSendable())
			return false;
		out_SKID = SKID_NJ_SUITON;
		break;
	case EFST_EPICLESIS: out_SKID = SKID_AB_EPICLESIS; break;
	default:
		return CActor::IsGroundEffective(in_Index, out_SKID, out_bFlag);
	}
	return true;
}

// OFFSET: 0x00498218
// FUNCTION: fn_04198
void CPC::OnResetStat()
{
	m_pcitemInventoryMgr.m_equipedItem.EndAllItemEffects();
	m_characterInfo.jobpoint = (short)g_statpointPerLevel.GetStatpointPerLevel(m_characterInfo.clevel);
	const short job = m_characterInfo.job;
	if ((job >= JT_NOVICE_H && job <= JT_DANCER_H) || (job >= JT_RUNE_KNIGHT_H && job <= JT_GUILLOTINE_CROSS_H) || (job >= JT_ROYAL_GUARD_H && job <= JT_SHADOW_CHASER_H))
		m_characterInfo.jobpoint += 100 - (short)g_statpointPerLevel.GetStatpointPerLevel(1);
	m_characterInfo.Str = 1;
	m_characterInfo.Agi = 1;
	m_characterInfo.Int = 1;
	m_characterInfo.Dex = 1;
	m_characterInfo.Vit = 1;
	m_characterInfo.Luk = 1;
	m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
	m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
	m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
	m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
	m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
	m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
	m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, GetBodyMaxItemWeight());
	OnStandardStatChange(17);
	OnStandardStatChange(13);
	OnStandardStatChange(16);
	OnStandardStatChange(18);
	OnStandardStatChange(14);
	OnStandardStatChange(15);
	AsyncSaveCharacterInfo(7);
	m_pcitemInventoryMgr.m_equipedItem.StartAllItemEffects();
}

#pragma pack(push, 1)
struct PACKET_ZC_FASTMOVE
{
	short PacketType;
	unsigned long AID;
	short targetXpos;
	short targetYpos;
};
#pragma pack(pop)

// OFFSET: 0x00497526
// FUNCTION: fn_04179
void CPC::OnMoveFast(int in_xPos, int in_yPos, int in_Dir)  // 0x497526
{
	if (m_mapRes == NULL)
		return;
	if (GetState() == CHARACTER_STATE_DEAD)
		return;
	std::vector<CCharacter*>* from = m_mapRes->GetSectionByCellPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
	std::vector<CCharacter*>* to = m_mapRes->GetSectionByCellPos(in_xPos, in_yPos);
	if (from != to && !m_mapRes->MoveCharacter(from, to, this))
		return;
	NotifyInfoToSection();
	m_pathInfo.m_moveInfo.state = 1;
	m_pathInfo.Reset();
	m_pathInfo.m_moveInfo.xPos = in_xPos;
	m_pathInfo.m_moveInfo.yPos = in_yPos;
	m_pathInfo.m_moveInfo.dxPos = in_xPos;
	m_pathInfo.m_moveInfo.dyPos = in_yPos;
	m_pathInfo.m_moveInfo.dir = (unsigned char)in_Dir;
	if (GetEffective(EFST_SG_WARM, 0) != 0 || GetEffective(EFST_DAURA, 0) != 0)
		m_pcSkill.SetPosPlayingSkill(in_xPos, in_yPos);
	PACKET_ZC_FASTMOVE packet = { 0 };
	packet.PacketType = HEADER_ZC_FASTMOVE;
	packet.AID = GetAccountID();
	packet.targetXpos = (short)m_pathInfo.m_moveInfo.xPos;
	packet.targetYpos = (short)m_pathInfo.m_moveInfo.yPos;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
	NotifyInfoToSection();
	NotifyUpdateInfoToNeighbors();
}

extern CItemLog g_itemLog;
  // ItemLog.cpp's

#pragma pack(push, 1)
struct PACKET_ZC_USE_ITEM_ACK2
{
	short PacketType;
	unsigned short index;
	ITEMID id;
	unsigned long AID;
	short count;
	bool result;
};
#pragma pack(pop)

// INLINED
static __forceinline bool UseInsuranceItem(CPC* in_pPC)
{
	IVItItem* item = in_pPC->m_pcitemInventoryMgr.SearchItemByID(0, 6413);
	if (item != NULL && 0 < item->GetCount())
	{
		unsigned short index = item->GetIndex();
		const short count = item->GetCount();
		if (in_pPC->m_pcitemInventoryMgr.DeleteItem(0, index, 1))
		{
			PACKET_ZC_USE_ITEM_ACK2 packet;
			packet.PacketType = HEADER_ZC_USE_ITEM_ACK2;
			packet.index = index;
			packet.AID = in_pPC->GetAccountID();
			packet.result = true;
			packet.count = (short)(count - 1);
			packet.id = 6413;
			in_pPC->Send(sizeof(packet), (char*)&packet);
			in_pPC->SendZCMsg(MSI_NOTIFY_NEO_INSURANCE_ITEM_USE);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_USEITEM, in_pPC, NULL, item, 0, 1, 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			return true;
		}
	}
	return false;
}

// OFFSET: 0x0048F84D
// FUNCTION: fn_04074
void CPC::ModifyExpByDeathPenalty(PARAMVALUE& io_Exp, PARAMVALUE& io_JobExp)
{
	PARAMVALUE exp = m_characterInfo.exp;
	PARAMVALUE jobExp = m_characterInfo.jobexp;
	if (GetEffective(EFST_CASH_DEATHPENALTY, 0) != 0)
	{
		ResetEffective(EFST_CASH_DEATHPENALTY, 0);
		io_Exp = 0;
		io_JobExp = 0;
		return;
	}
	if ((io_Exp > 0 || io_JobExp > 0) && UseInsuranceItem(this))
	{
		io_Exp = 0;
		io_JobExp = 0;
		return;
	}
	UpdateParameterValue(VAR_EXP, -io_Exp);
	UpdateParameterValue(VAR_JOBEXP, -io_JobExp);
	io_Exp = exp - m_characterInfo.exp;
	io_JobExp = jobExp - m_characterInfo.jobexp;
}

// OFFSET: 0x00497D47
// FUNCTION: fn_04190
void CPC::OnPartyCall()
{
	if (m_mapRes == NULL)
		return;
	if (!IsItPossible(1))
	{
		SendZCMsg(MSI_IMPOSSIBLE_TELEPORT_AREA);
		return;
	}
	MAPMOVE_MSG move;
	int xPos = m_pathInfo.m_moveInfo.xPos;
	int yPos = m_pathInfo.m_moveInfo.yPos;
	m_mapRes->GetRandomPosExceptWarp(xPos, yPos);
	if (!isPartyMaster())
		SendZCMsg(MSI_CANNOT_PARTYCALL);
	else
	{
		int count = 0;
		for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
		{
			CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
			if (member == NULL || this == member || member->m_mapRes != m_mapRes)
				continue;
			if (member->IsDeadState() || !member->IsSendable() || member->GetMapLoadingFlag())
				continue;
			int x = xPos;
			int y = yPos;
			m_mapRes->GetRandomPosByRange(x, y, 3, 3, 0);
			move.Set(m_characterInfo.mapName, x, y, 0);
			CCharacterMgr::GetObj()->SendMsg(NULL, member, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
			count++;
		}
		if (count == 0)
			SendZCMsg(MSI_NO_PARTYMEM_ON_THISMAP);
	}
	move.Set(m_characterInfo.mapName, xPos, yPos, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
}

// ASB6 0x443013 (name ours): the player's and the world's experience factor
// OFFSET: 0x00480244
// FUNCTION: fn_03773
PARAMVALUE CPC::ApplyExpFactor(PARAMVALUE in_Exp)
{
	int factor = m_PersonalInfo.ExpFactor + CGVar::GetObj()->GetWorldExp();
	return (PARAMVALUE)(factor / CGVar::GetObj()->GetDenominatorData() * in_Exp);
}

// OFFSET: 0x0047FDBB
// FUNCTION: fn_03766
void CPC::AddExp(CCharacter* in_cpSender, PARAMVALUE in_Exp)
{
	if (m_PersonalInfo.isPCBang == 1 && g_ForeignCode == 2 && m_PersonalInfo.PremiumType == 0 && m_characterInfo.clevel >= 30)
		return;
	PARAMVALUE exp = (PARAMVALUE)(CLevelPenaltyMgr::GetObj()->GetExpRatio(m_characterInfo.clevel, in_cpSender) * in_Exp);
	PARAMVALUE baseExp = exp;
	if (exp > 0)
	{
		if (in_cpSender != NULL && in_cpSender->GetType() == NPC_MOB_TYPE)
		{
			int percent = GetRaceInfo(in_cpSender, CRACE_INFO::FIELD_PLUSEXPPERCENT, 0);
			if (percent != 0)
				exp += percent * exp / 100;
			if (IsCrazyKiller())
				exp *= 2;
		}
		exp = ApplyExpFactor(exp);
		if (0 != exp)
			exp += GetEfst_PlusExp(1, baseExp);
		if (m_characterInfo.GuildID != 0)
		{
			CGuild* myGuild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
			if (myGuild != NULL)
			{
			const PARAMVALUE guildExp = myGuild->GetServiceExp(m_characterInfo.characterID, exp);
				g_ZGuildMgr.AddGuildExp(m_characterInfo.GuildID, m_characterInfo.characterID, (int)guildExp);
				exp -= guildExp;
			}
		}
		UpdateParameterValue(VAR_EXP, exp);
	}
	else
	{
		if (m_characterInfo.exp + exp < 0)
		{
			exp = -m_characterInfo.exp;  // the client is told what was really lost
			m_characterInfo.exp = 0;
		}
		else
		m_characterInfo.exp += exp;
		m_pcClientUpdater.NotifyLongParameter(VAR_EXP, m_characterInfo.exp);
		NotifyExp(this, VAR_EXP, exp, in_cpSender);
	}
}

// OFFSET: 0x0048E72F
// FUNCTION: fn_04058
int CPC::IsSkillEnableMapProperty(int in_SKID)
{
	int isEnable = 1;
	if (IsItPossible(13))
	{
		switch (in_SKID)
		{
		case SKID_SM_ENDURE:
		case SKID_AL_WARP:
		case SKID_AL_CURE:
		case SKID_TF_HIDING:
		case SKID_WZ_ICEWALL:
		case SKID_AS_CLOAKING:
		case SKID_MO_BODYRELOCATION:
		case SKID_LK_CONCENTRATION:
		case SKID_LK_BERSERK:
		case SKID_ST_CHASEWALK:
		case SKID_CG_MOONLIT:
		case SKID_KO_YAMIKUMO:
			SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
			return 0;
		}
	}
	if (m_mapRes != NULL && m_mapRes->IsPropertyBlockSkill(in_SKID, GetType()) == true)
	{
		SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
		return 0;
	}
	switch (in_SKID)
	{
	case SKID_RG_INTIMIDATE:
		if (!IsItPossible(1))
			isEnable = 0;
		break;
	case SKID_BS_GREED:
		if (m_mapRes != NULL && (m_mapRes->m_mapType == MAPTYPE_VILLAGE || m_mapRes->m_mapType == MAPTYPE_VILLAGE_IN))
			isEnable = 0;
		break;
	}
	if (isEnable == 0)
		SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
	return isEnable;
}

// OFFSET: 0x00487372
// FUNCTION: fn_03874
int CPC::GetAttackHasteValue1()
{
	std::vector<int> values;
	if (GetEffective(EFST_ATTHASTE_INFINITY, 0) != 0)
		values.push_back(GetEffective(EFST_ATTHASTE_INFINITY, 0));
	else if (GetEffective(EFST_ATTHASTE_POTION3, 0) != 0)
		values.push_back(GetEffective(EFST_ATTHASTE_POTION3, 0));
	else if (GetEffective(EFST_ATTHASTE_POTION2, 0) != 0)
		values.push_back(GetEffective(EFST_ATTHASTE_POTION2, 0));
	else if (GetEffective(EFST_ATTHASTE_POTION1, 0) != 0)
		values.push_back(GetEffective(EFST_ATTHASTE_POTION1, 0));
	values.push_back(GetEffective(EFST_ATTHASTE_CASH, 0));
	return std::accumulate(values.begin(), values.end(), 0);
}

// OFFSET: 0x0047FFC7
// FUNCTION: fn_03768
void CPC::AddJobExp(CCharacter* in_cpSender, PARAMVALUE in_Exp)
{
	if (m_PersonalInfo.isPCBang == 1 && g_ForeignCode == 2 && m_PersonalInfo.PremiumType == 0
		&& (m_characterInfo.joblevel >= 30 || m_characterInfo.clevel >= 30))
		return;
	PARAMVALUE exp = (PARAMVALUE)(CLevelPenaltyMgr::GetObj()->GetExpRatio(m_characterInfo.clevel, in_cpSender) * in_Exp);
	PARAMVALUE baseExp = exp;
	if (in_cpSender != NULL && in_cpSender->GetType() == NPC_MOB_TYPE)
	{
		int percent = GetRaceInfo(in_cpSender, CRACE_INFO::FIELD_PLUSEXPPERCENT, 0);
		if (percent != 0)
			exp += percent * exp / 100;
		if (IsCrazyKiller())
			exp *= 2;
	}
	exp = ApplyExpFactor(exp);
	if (0 != exp)
		exp += GetEfst_PlusExp(2, baseExp);
	m_characterInfo.jobexp += exp;
	if (m_characterInfo.jobexp >= MAX_JOB_EXP)
		m_characterInfo.jobexp = MAX_JOB_EXP - 1;
	m_pcClientUpdater.NotifyLongParameter(VAR_JOBEXP, m_characterInfo.jobexp);
	NotifyExp(this, VAR_JOBEXP, exp, in_cpSender);
}

// OFFSET: 0x00482A2F
// FUNCTION: fn_03809
void CPC::CheckGuildPassiveSkill()
{
	if (m_mapRes == NULL || !IsGuildMaster(m_characterInfo.GuildID) || (int)m_pcSkill.m_GDMasterParamList.size() == 0)
		return;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 2, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL || ch == this || ch->GetType() != PC_TYPE)
				continue;
			if (IsMyArea(ch, 2) && IsMyGuildMember(ch, 0))
				m_pcSkill.ApplyGDPassiveSkill((CPC*)ch);
		}
	}
}

int CPC::GetFireWallNeighborCells(short x, short y, int toX, int toY, int* out)
{
	float slope = (float)(toY - y) / ((float)(toX - x) + 0.0001);
	if (fabs(slope) <= 0.3333333333333333)
	{
		out[0] = toX;
		out[1] = toY - 1;
		out[2] = toX;
		out[3] = toY + 1;
		return 2;
	}
	if (fabs(slope) >= 3.0)
	{
		out[0] = toX - 1;
		out[1] = toY;
		out[2] = toX + 1;
		out[3] = toY;
		return 2;
	}
	if (slope < 0.0f)
	{
		out[0] = toX - 1;
		out[1] = toY - 1;
		out[2] = toX + 1;
		out[3] = toY + 1;
		out[4] = toX;
		out[5] = toY - 1;
		out[6] = toX + 1;
		out[7] = toY;
		return 4;
	}
	else
	{
		out[0] = toX + 1;
		out[1] = toY - 1;
		out[2] = toX - 1;
		out[3] = toY + 1;
		out[4] = toX;
		out[5] = toY - 1;
		out[6] = toX - 1;
		out[7] = toY;
		return 4;
	}
}

// OFFSET: 0x0048856D
// FUNCTION: fn_03918
void CPC::GetIceWallNeighborCells(short x, short y, int toX, int toY, int in_Half, PosInfo* out)
{
	int stepX = (x - toX > 0) ? 1 : -1;
	int stepY = (y - toY > 0) ? 1 : -1;
	float slope = (float)(toY - y) / ((float)(toX - x) + 0.0001);
	const int half = in_Half;  // before ASB7 2, whatever in_Half says
	int n = 0;
	if (fabsf(slope) <= 0.3333333333333333)
	{
		for (int i = -half; i <= half; i++)
		{
			out[n].x = toX;
			out[n].y = toY + i * stepX;
			n++;
		}
	}
	else if (fabsf(slope) >= 3.0)
	{
		for (int i = -half; i <= half; i++)
		{
			out[n].x = toX + i * stepY;
			out[n].y = toY;
			n++;
		}
	}
	else
	{
		for (int i = -half; i <= half; i++)
		{
			out[n].x = toX - i * stepX;
			out[n].y = toY + i * stepY;
			n++;
		}
	}
}

// OFFSET: 0x004905F0
// FUNCTION: fn_04103
void CPC::NotifyStatusAmount(unsigned short in_VarID, int in_Amount)
{
	switch (in_VarID)
	{
	case VAR_STR:
		m_characterInfo.StrAmount += (short)in_Amount;
		break;
	case VAR_AGI:
		m_characterInfo.AgiAmount += (short)in_Amount;
		break;
	case VAR_VIT:
		m_characterInfo.VitAmount += (short)in_Amount;
		break;
	case VAR_INT:
		m_characterInfo.IntAmount += (short)in_Amount;
		break;
	case VAR_DEX:
		m_characterInfo.DexAmount += (short)in_Amount;
		break;
	case VAR_LUK:
		m_characterInfo.LukAmount += (short)in_Amount;
		break;
	case VAR_CRITICALSUCCESSVALUE:
		m_characterInfo.criPercent += in_Amount;
		UpdateParameterValue(in_VarID, 0);
		NotifyParameter(in_VarID, GetCriticalSuccessValue());
		return;
	case VAR_PLUSDEFPOWER:
		m_pcBattle.m_optionInfo.plusStatusDEF += (short)in_Amount;  // m_optionInfo.plusStatusDEF
		NotifyParameter(VAR_VIT, 0);
		return;
	case VAR_BASICHIT:
		m_characterInfo.hitPercent += in_Amount;
		UpdateParameterValue(in_VarID, 0);
		return;
	case VAR_BASICAVOIDANCE:
		m_characterInfo.extDodgePercent += in_Amount;
		UpdateParameterValue(in_VarID, 0);
		return;
	case VAR_MDEFPOWER:
		m_characterInfo.extMagicDefPower += in_Amount;
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		return;
	case VAR_ATTPOWER:
		m_characterInfo.extAttPower += in_Amount;
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		return;
	case 200:
		m_characterInfo.extAttMPower += in_Amount;
		break;
	case VAR_PLUSASPDPERCENT:
		UpdateParameterValue(VAR_PLUSASPDPERCENT, in_Amount);  // 0x4906f0
		break;
	default:
		return;
	}
	NotifyParameter(in_VarID, 0);
}

// OFFSET: 0x0048B7B0
// FUNCTION: fn_03987
int CPC::GetWeaponProperty(int in_Position, int in_bArrow)
{
	if (GetEffective(EFST_INVISIBILITY, 0) != 0)
		return 8;
	std::pair<bool, int> property = m_fvarh_ATK_Property();
	if (property.first)
		return property.second;
	if (m_characterPInfo.attack != 0)
		return m_characterPInfo.attack;
	if (GetEffective(EFST_ASPERSIO, 0) != 0 || GetEffective(EFST_ENCHANTPOISON, 0) != 0 || GetEffective(EFST_WEAPONPROPERTY, 0) != 0)
		return m_characterPInfo.attack;
	if (in_Position == 2)
	{
		CITP* weapon = GetITPEquipedWeapon();
		if (weapon != NULL)
		{
			unsigned short type = weapon->GetType();
			if (type == TYPE_BOW || type == TYPE_GUN || in_bArrow != 0)
			{
				IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
				if (arrow != NULL)
				{
					CITP* itp = g_itpMgr.GetITP(arrow->m_ID);
					if (itp != NULL)
						return itp->GetProperty();
				}
			}
			// 0x48b8a1: the random option WeaponAttribute goes before the weapon's own property
			IVItEquipItem* weaponItem = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
			if (weaponItem == NULL)
				return m_characterPInfo.attack;
			if (weaponItem->HasRandomOption() && GetInstantVar(CInstantVar::WEAPON_ATTRIBUTE) > 0)
				return GetInstantVar(CInstantVar::WEAPON_ATTRIBUTE);
			return weapon->GetProperty();
		}
		return m_characterPInfo.attack;
	}
	IVItEquipItem* item = m_pcitemInventoryMgr.GetEquipedItem(in_Position);  // base: the slot is in_Position, not a fixed 64
	if (item != NULL)
	{
		CITP* itp = g_itpMgr.GetITP(((IVItItem*)item)->m_ID);
		if (itp != NULL && itp->GetType() == TYPE_WEAPON)
		{
			// 0x48b90f
			if (item->HasRandomOption() && GetInstantVar(CInstantVar::WEAPON_ATTRIBUTE_LEFT) > 0)
				return GetInstantVar(CInstantVar::WEAPON_ATTRIBUTE_LEFT);
			return itp->GetProperty();
		}
	}
	return m_characterPInfo.attack;
}

// OFFSET: 0x0048C64A
// FUNCTION: fn_04005
bool CPC::IsAvoidableImpl(int in_Range, int in_Type, bool in_bFlag)
{
	if (GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x48c64a
		return true;
	if (m_asb6Fvar400())
		return true;
	if (m_pathInfo.m_moveInfo.state == 5)
		return true;
	if (in_bFlag == true && (m_characterPInfo.effectState & EFFECTSTATE_SPECIALHIDING))
		return true;
	if (GetEffective(EFST_NOACTION, 0) != 0)
		return false;
	if (in_Type == 1)
		return false;
	if (m_characterPInfo.effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_HIDING))
	{
		if (GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
			return true;
		if (GetEffective(EFST_NEWMOON, 0) != 0)
			return true;
		if (in_Range != 4 && in_Range != 6)
			return true;
	}
	if (GetEffective(EFST_CAMOUFLAGE, 0) != 0 && in_Range != 4 && in_Range != 6)
		return true;
	if (GetCategorySecondJob(m_characterInfo.job) != 17 || m_pathInfo.m_moveInfo.state != 6)
		return false;
	if (IsRightForm(SKID_RG_GANGSTER, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_pcSkill.GetSkillLevel(SKID_RG_GANGSTER, 0) >= 1))
		return true;
	return false;
}

#pragma pack(push, 1)
struct PACKET_ZC_RESURRECTION
{
	short PacketType;
	unsigned long AID;
	short type;
};
#pragma pack(pop)

// OFFSET: 0x0049839E
// FUNCTION: fn_04199
void CPC::OnResurrection(int in_Percent, int in_SKID)
{
	if (GetEffective(EFST_TRICKDEAD, 0) != 0 || GetEffective(EFST_HELLPOWER, 0) != 0)
		return;
	SetState(1);
	if (in_SKID == SKID_WM_DEADHILLHERE)
	{
		int sp = 0;
		GetParameterValue(VAR_SP, sp);
		UpdateParameterValue(VAR_HP, sp > 0 ? sp : 1);
		UpdateParameterValue(VAR_SP, -(int)(sp * (in_Percent / 100.0)));
	}
	else if (in_SKID == SKID_GM_WIDE_RESURRECTION)  // back with everything
	{
		UpdateParameterValue(VAR_HP, GetMaxHP());
		UpdateParameterValue(VAR_SP, GetMaxSP());
	}
	else
		UpdateParameterValue(VAR_HP, GetMaxHP() * in_Percent / 100);
	if (m_characterInfo.reinCarnation != 0)
	{
		UpdateParameterValue(VAR_HP, GetMaxHP());
		UpdateParameterValue(VAR_SP, GetMaxSP());
	}
	PACKET_ZC_RESURRECTION packet;
	packet.PacketType = HEADER_ZC_RESURRECTION;
	packet.AID = m_characterInfo.accountID;
	packet.type = 0;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
	m_loadingCompleteTime = timeGetTime();
}

// OFFSET: 0x0048F34F
// FUNCTION: fn_04069
void CPC::KnuckBack(CCharacter* in_cpTarget, short in_Distance, int in_Delay, short in_Flag)
{
	if (in_Distance == 0)
		return;
	if (this != in_cpTarget && in_cpTarget->GetType() == PC_TYPE && ((CPC*)in_cpTarget)->m_pcBattle.m_optionInfo.neverKnockBack > 0)
		return;
	unsigned long AID = in_cpTarget->GetAccountID();
	PosInfo myPos;
	myPos.x = m_pathInfo.m_moveInfo.xPos;
	myPos.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo targetPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, targetPos.y);
	PosInfo result;
	if (in_Flag == 1)
	{
		GetPushedPosition(myPos, targetPos, in_Distance, result);
	}
	else
	{
		GetPushedPosition(targetPos, myPos, in_Distance, result);
		AID = GetAccountID();
	}
	COMMAND_QUEUE command;
	command.commandID = KNUCKBACKED_IN;
	command.executionTime = timeGetTime() + in_Delay;
	command.sender = m_characterInfo.accountID;
	command.par1 = AID;
	command.par2 = result.x;
	command.par3 = result.y;
	InsertCommand(&command);
}

// OFFSET: 0x0049375B
// FUNCTION: fn_04144
void CPC::OnDamageEquipment(int in_Location)
{
	IVItEquipItem* item = NULL;
	switch (in_Location)
	{
	case LOCATION_HEAD2:
	{
		if (GetEffective(EFST_PROTECTHELM, 0) != 0)
			return;
		item = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_HEAD2);
		if (item == NULL)
			return;
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL || itp->IsDamagable())
			return;
		break;
	}
	case LOCATION_LARM:
	{
		if (GetEffective(EFST_PROTECTSHIELD, 0) != 0)
			return;
		item = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (item == NULL)
			return;
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL || itp->GetType() != TYPE_ARMOR || itp->IsDamagable())
			return;
		break;
	}
	default:
		return;
	}
	item->m_isDamaged = true;
	m_pcitemInventoryMgr.NotifyEquipItemInfo(item->GetIndex(), true, item->GetRefiningLevel(), item->m_slotInfo, *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption);
	m_pcitemInventoryMgr.TakeOffEquip(in_Location);
	if (in_Location == LOCATION_LARM)
		CheckWeaponState();
}

#pragma pack(push, 1)
struct PACKET_ZC_GROUP_LIST
{
	short PacketType;
	short PacketLength;
	char groupName[24];
};

struct GROUPMEMBER_INFO
{
	unsigned long AID;
	char characterName[24];
	char mapName[16];
	unsigned char role;
	unsigned char state;
	short job;  // names after 0xabd's order
	short level;
};
#pragma pack(pop)

// OFFSET: 0x0049622C
// FUNCTION: fn_04164
void CPC::OnGroupList(int in_Length, int in_Data, int in_GroupName)
{
	PACKET_ZC_GROUP_LIST packet;
	packet.PacketType = 0xa44;  // members with job and level
	packet.PacketLength = (short)(in_Length + sizeof(packet));
	memcpy_s(packet.groupName, sizeof(packet.groupName), (void*)in_GroupName, 24);
	memcpy_s(m_characterInfo.partyID, sizeof(m_characterInfo.partyID), (void*)in_GroupName, 24);
	for (int i = 0; i < in_Length; )
	{
		GROUPMEMBER_INFO info;
		memcpy_s(&info, sizeof(info), (char*)in_Data + i, sizeof(info));
		if (info.state == 0)
			AddGroupMember(info.AID);
		if (m_characterInfo.accountID == info.AID && info.role == 0)
			m_characterInfo.isGroupMaster = 1;
		i += sizeof(GROUPMEMBER_INFO);
		if (i > 1000)
			break;
	}
	ForceSend(sizeof(packet), (char*)&packet);
	ForceSend(in_Length, (char*)in_Data);
}

namespace SkillStuff
{
// OFFSET: 0x004517BA
// FUNCTION: fn_02578
inline const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range)
{
	std::vector<CCharacter*> result;
	if (in_cpMapRes == NULL)
		return result;

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, in_Range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] == NULL)
			continue;
		std::vector<CCharacter*>* section = sections.section[i];

		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* ch = *iter;
			if (ch == NULL)
				continue;

			int xPos = 0;
			int yPos = 0;
			ch->GetParameterValue(VAR_CURXPOS, xPos);
			ch->GetParameterValue(VAR_CURYPOS, yPos);
			if (abs(in_xPos - xPos) > InstanceCBigMonster()->GetRadius(ch) + in_Range)
				continue;
			if (abs(in_yPos - yPos) > InstanceCBigMonster()->GetRadius(ch) + in_Range)
				continue;
			result.push_back(ch);
		}
	}
	return result;
}
}  // namespace SkillStuff

namespace
{
// OFFSET: 0x0048B6BC
// FUNCTION: fn_03984
const std::vector<CCharacter*> GetTrapSplashTargetList(CPC* in_cpPlayer, const std::vector<CCharacter*>& in_List)
{
	std::vector<CCharacter*> result;
	for (std::vector<CCharacter*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		CCharacter* ch = *iter;
		if (ch->GetType() == SKILL_TYPE)
		{
			if (static_cast<CSkill*>(ch)->m_property & 1)  // CSkill: a trap
			{
				ch->UpdateParameterValue(VAR_JOB, 140);
				static_cast<CSkill*>(ch)->SetExpireTime(1500);
			}
			if (SKID_WZ_ICEWALL == static_cast<CSkill*>(ch)->GetSKID())
				result.push_back(ch);
		}
		else if (ch->IsActor() == true && ch->IsTarget(in_cpPlayer, 6))
		{
			result.push_back(ch);
		}
	}
	return result;
}

struct HT_TRAPSPLASHoperation : public SkillStuff::Operation_BT_V2
{
	// OFFSET: 0x0047EE39
	// FUNCTION: fn_03750
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)m_SKID;
		msg.m_SKLevel = (unsigned short)m_SKLevel;
		msg.skLevel = (unsigned short)m_SKLevel;
		msg.m_Cell1 = (short)m_xPos;
		msg.m_Cell2 = (short)m_yPos;
		msg.m_HitCount = 1;
		msg.msgtype = 1;
		msg.actionType = ACTION_SPLASH;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.par1 = (__int64)((double)(m_Damage * CActorFormula_CommonSupport(m_cpPlayer).GetFinalDamageATKPercent_AfterApplyTargetMDEF(in_cpTarget, 0x7b)) / 100.0);
		static_cast<CActor*>(m_cpPlayer)->SkillAttack(&msg, 100, 100, 0);
	}
	HT_TRAPSPLASHoperation(CPC* in_cpPlayer, int in_SKID, int in_SKLevel, __int64 in_Damage, int in_xPos, int in_yPos)
		: m_cpPlayer(in_cpPlayer), m_SKID(in_SKID), m_SKLevel(in_SKLevel), m_Damage(in_Damage), m_xPos(in_xPos),
		  m_yPos(in_yPos)
	{
	}
private:
	CPC* m_cpPlayer;
	int m_SKID;
	int m_SKLevel;
	__int64 m_Damage;
	int m_xPos;
	int m_yPos;
};

#pragma pack(push, 1)
struct PACKET_ZC_TALKBOX_CHATCONTENTS
{
	short PacketType;
	unsigned long AID;
	char contents[80];
};
#pragma pack(pop)

}
  // namespace


// The later zones fill in the attack's message once for all skills, 2005's in every skill that hits.
// 2005's zone has no message of its own for a pushed target.
#define OWN_ATTACKMSG()
#define PUSH_TARGET CM_KNOCKBACK

// OFFSET: 0x004992F4
// FUNCTION: fn_04222
void CPC::OnTouchedSkillObject(int in_AID, int in_Par, int in_c)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)in_Par;
	const int skillAID = (int)data->data1;
	const int skillLevel = (int)data->data2;
	const int skillID = (int)data->data3;
	int xPos = data->data4 >> 16;
	int yPos = data->data4 & 0xffff;
	CCharacter* target = g_characterMgr.FastFindCharacter(in_AID);
	if (target == NULL)
		return;
	if (m_mapRes == NULL || target->GetMapRes() == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 12419, "CPC::OnTouchedSkillObject, MapRes NULL, SKID(%d)\n", skillID);
		return;
	}
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return;
	if (g_skillTypeInfoMgr.GetSkillPattern((unsigned short)skillID) == 2)
	{
		int magicImmune;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, magicImmune);
		if (magicImmune != 0)
			return;
	}
	int targetType = target->GetType();
	if (targetType == PC_TYPE)
	{
		int effective = EFST_BASILICA;
		effective = target->GetEffective(effective, 0);
		if (effective != 0)
			return;
	}
	if (target->GetEffective(EFST_HOVERING, 0) != 0 && g_skillTypeInfoMgr.IsSkillCategory((unsigned short)skillID, 7))
		return;

	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)skillID;
	msg.targetAID = in_AID;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = (short)skillLevel;
	msg.skLevel = (short)skillLevel;
	msg.srcAID = skillAID;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;

	switch (skillID)
	{
	case SKID_KO_MAKIBISHI:
		CPCFriendClass::KO_MAKIBISHI_OnTouched(this, target, skillLevel, skillAID, xPos, yPos);
		return;
	case SKID_KO_ZENKAI:
		CPCFriendClass::KO_ZENKAI_OnTouched(this, target, skillAID);
		return;
	case SKID_MG_FIREWALL:
	{
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		int dir;
		target->GetParameterValue(VAR_CURDIR, dir);
		if (!target->IsRightProperty(PROPERTY_FIRE) && !target->IsRightProperty(PROPERTY_UNDEAD))
		{
			PosInfo pushedPos;
			GetPushedPosition2(targetPos.x, targetPos.y, dir, 2, pushedPos);
			msg.m_Cell1 = (short)pushedPos.x;
			msg.m_Cell2 = (short)pushedPos.y;
			if (SkillAttack(&msg, 50, 100, 0))
				g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushedPos.x, pushedPos.y, in_c , MSGpar::CVar());
		}
		else
		{
			target->UpdateParameterValue(VAR_DAMAGENOMOTIONTIME, timeGetTime() + 2000);
			msg.m_Cell1 = (short)targetPos.x;
			msg.m_Cell2 = (short)targetPos.y;
			SkillAttack(&msg, 50, 100, 0);
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_DE_WAVE:
		if (!target->IsTarget(this, 0))
			return;
		{
			const int energy = GetEffective(EFST_DENERGY, 0);
			SkillAttack(&msg, ((msg.m_SKLevel + 5) * 5 + energy) * 10, 100, 0);
		}
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	case SKID_DE_AURA:
		if (!target->IsTarget(this, 0))
			return;
		if (GetServerRandom(0, 20000) % 50 != 0)
			return;
		if (GetServerRandom(0, 20000) % 2 == 0)
			SkillAttack(&msg, 100, 100, 0);
		else
			SetHandicapState(HEALTH_SILENCE, target, 1000, 1000, 0, 0, 0);
		return;
	case SKID_DE_WINDATTACK:
	{
		if (!target->IsTarget(this, 0))
			return;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		int dir;
		target->GetParameterValue(VAR_CURDIR, dir);
		target->UpdateParameterValue(VAR_DAMAGENOMOTIONTIME, timeGetTime() + 2000);
		msg.m_Cell1 = (short)targetPos.x;
		msg.m_Cell2 = (short)targetPos.y;
		SkillAttack(&msg, 100, 100, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_DE_WATERATTACK:
		if (!target->IsTarget(this, 0))
			return;
		SkillAttack(&msg, msg.m_SKLevel * 100, 100, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	case SKID_DA_RUNNER:
		if (targetType != PC_TYPE)
			return;
		target->SetEffective(EFST_RUN, 9999, 60, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 100, 0, 0, MSGpar::CVar());
		return;
	case SKID_DA_TRANSFER:
	{
		if (targetType != PC_TYPE)
			return;
		CPC* pc = static_cast<CPC*>(target);
		if (IsItPossible(1))
		{
			int x = pc->m_pathInfo.m_moveInfo.xPos;
			int y = pc->m_pathInfo.m_moveInfo.yPos;
			char dir = pc->m_pathInfo.m_moveInfo.dir;
			if (!MoveForward(pc->m_characterInfo.accountID, x, y, dir, dir % 2 == 0 ? 5 : 3, 1))
				return;
			pc->NotifyUseSkill(SKID_TK_HIGHJUMP, pc->m_characterInfo.accountID, pc->m_characterInfo.accountID, 5, true);
			pc->OnMoveStop(x, y, 7, false);
		}
		else
		{
			if (!target->IsTarget(this, 0))
				return;
			target->ResetEffective(EFST_KAITE, 0);
			target->ResetEffective(EFST_BLESSING, 0);
			target->ResetEffective(EFST_INC_AGI, 0);
		}
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 100, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_MG_THUNDERSTORM:
	{
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		msg.m_HitCount = (short)skillLevel;
		const int percent = 100 + (GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 25 : 0);
		SkillAttack(&msg, percent, 100, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_PR_SANCTUARY:
	{
		int job = 0;
		target->GetParameterValue(VAR_JOB, job);
		if (job == JT_EMPELIUM)
		{
			g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 10000, skillID, 0 , MSGpar::CVar());
			return;
		}
		if ((target->GetEffectState() & EFFECTSTATE_MADOGEAR) != 0)
			return;
		if (target->GetType() == NPC_ELEMENTAL_TYPE)
		{
			g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 10000, skillID, 0 , MSGpar::CVar());
			return;
		}
		int race = 0;
		__int64 heal;
		if (skillLevel >= 7)
			heal = 777;
		else
			heal = skillLevel * 100;
		target->GetParameterValue(VAR_RACE, race);
		int targetClass;
		target->GetParameterValue(VAR_CLASS, targetClass);
		if (targetClass != 4)
		{
			if (!target->IsRightProperty(PROPERTY_UNDEAD) && race != RACETYPE_DEVIL)
			{
				if (m_pcSkill.m_sanctuaryCnt > 0 && target->GetEffective(EFST_BERSERK, 0) <= 0)
				{
					ApplyHealSkillPercent(heal);
					target->GetModifiedHealAmount(heal);
					if (target->GetEffective(EFST_AKAITSUKI, 0) != 0)
					{
						AKAITSUKIOperation(target, heal, SKID_PR_SANCTUARY, skillLevel);
					}
					else
					{
						int hp = 0;
						int maxHP = 0;
						target->GetParameterValue(VAR_HP, hp);
						target->GetParameterValue(VAR_MAXHP, maxHP);
						if (hp < maxHP)
						{
							g_characterMgr.SendMsg(this, target, CM_HEAL_HP, heal, 0, 0 , MSGpar::CVar());
							NotifyUseSkill(SKID_AL_HEAL, in_AID, skillAID, (AEGIS_USESKILL_LEVEL)heal, true);
							target->GetParameterValue(VAR_HP, hp);
							if (hp >= maxHP)
								--m_pcSkill.m_sanctuaryCnt;
						}
					}
				}
			}
			else
			{
				PosInfo skillPos;
				skillPos.x = xPos;
				skillPos.y = yPos;
				PosInfo targetPos;
				target->GetParameterValue(VAR_CURXPOS, targetPos.x);
				target->GetParameterValue(VAR_CURYPOS, targetPos.y);
				PosInfo pushedPos;
				GetPushedPosition(skillPos, targetPos, 2, pushedPos);
		OWN_ATTACKMSG();
				msg.SKID = SKID_AL_HEAL;
				msg.m_Cell1 = (short)pushedPos.x;
				msg.m_Cell2 = (short)pushedPos.y;
				msg.par1 = heal / 2;
				msg.msgtype = 1;
				if (SkillAttack(&msg, 100, 100, 0))
				{
					g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushedPos.x, pushedPos.y, in_c , MSGpar::CVar());
					m_pcSkill.m_sanctuaryCnt -= 2;
				}
			}
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 1000, skillID, 0 , MSGpar::CVar());
		return;
	}
	case SKID_PR_MAGNUS:
	{
		if (!target->IsTarget(this, 0))
			return;
		int race;
		target->GetParameterValue(VAR_RACE, race);
		int percent = 100;
		if (target->IsRightProperty(PROPERTY_DARKNESS) || target->IsRightProperty(PROPERTY_UNDEAD) || race == RACETYPE_DEVIL || race == RACETYPE_UNDEAD)
			percent = 130;
		OWN_ATTACKMSG();
		msg.m_HitCount = (short)skillLevel;
		msg.m_Cell1 = (short)xPos;
		msg.m_Cell2 = (short)yPos;
		SkillAttack(&msg, percent, 100, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 3000, skillID, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_FIREPILLAR:
	{
		if (!target->IsTarget(this, 0))
			return;
		const int atk = m_pcBattle.GetMagicATKPower(target, true);
		int percent = CPCFormula_MagicSupport(this).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, 80);
		int damage = GetMagicAttackModifiedPower(target, percent, 100, 80, (atk / 5 + 50) * (skillLevel + 2));
		MSG_TYPE2_THREEDWORD info(80, skillLevel, 0);
		int range = (skillLevel >= 6) + 1;
		SplashAttack(damage, (short)xPos, (short)yPos, 0, range, range, skillAID, &info, damage, skillLevel + 2);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 136, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_METEOR:
	{
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		msg.m_HitCount = (short)((skillLevel - 1) / 2 + 1);
		const int percent = 125 + (GetEffective(EFST_FIRE_INSIGNIA, 0) == 3 ? 25 : 0);
		if (SkillAttack(&msg, percent, 100, 0))
			SetHandicapState(BODY_STUN, target, msg.m_SKLevel * 30, 0, 0, 0, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_VERMILION:
	{
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		msg.m_HitCount = 20;
		msg.m_Flag = 1;
		const int percent = msg.m_SKLevel * 100 + 400 + (GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 25 : 0);
		if (SkillAttack(&msg, percent, 100, 0))
			SetHandicapState(HEALTH_BLIND, target, (msg.m_SKLevel + 2) * 50, 0, 0, 0, 0);
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 1000, skillID, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_WATERBALL:
	{
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		msg.actionType = ACTION_SKILL;
		msg.srcAID = 0;
		const int percent = msg.m_SKLevel * 30 + 100 + (GetEffective(EFST_WATER_INSIGNIA, 0) == 3 ? 25 : 0);
		SkillAttack(&msg, percent, 100, 0);
		return;
	}
	case SKID_WZ_FROSTNOVA:
	{
		if (!target->IsTarget(this, 0))
			return;
		int bodyState;
		target->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_FREEZING)
			return;
		OWN_ATTACKMSG();
		msg.m_SKLevel = -1;
		const int percent = (skillLevel + 10) * 10 + (GetEffective(EFST_WATER_INSIGNIA, 0) == 3 ? 25 : 0);
		SkillAttack(&msg, percent, 100, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		int rate = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0 , MSGpar::CVar());
		int time = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL1, skillLevel, 0, 0 , MSGpar::CVar());
		SetHandicapState(BODY_FREEZING, target, rate, GetAttackMotionTime() + 100, time, 1, 0);
		return;
	}
	case SKID_WZ_STORMGUST:
	{
		if (!target->IsTarget(this, 0))
			return;
		int bodyState;
		target->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_FREEZING)
			return;
		PosInfo skillPos;
		skillPos.x = xPos;
		skillPos.y = yPos;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pushedPos;
		GetPushedPosition(skillPos, targetPos, 2, pushedPos);
		OWN_ATTACKMSG();
		msg.m_Cell1 = (short)pushedPos.x;
		msg.m_Cell2 = (short)pushedPos.y;
		const int percent = msg.m_SKLevel * 50 + 70 + (GetEffective(EFST_WATER_INSIGNIA, 0) == 3 ? 25 : 0);
		if (SkillAttack(&msg, percent, 100, 0))
		{
			g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushedPos.x, pushedPos.y, in_c , MSGpar::CVar());
			if (!target->IsRightProperty(PROPERTY_UNDEAD))
			{
				int targetClass;
				target->GetParameterValue(VAR_CLASS, targetClass);
				if (targetClass != 1)
					SetHandicapState(BODY_FREEZING, target, (15 - skillLevel) * 50, 0, 0, 1, 0);
			}
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 450, skillID, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_HEAVENDRIVE:
	{
		target->ResetEffective(EFST_SV_ROOTTWIST, 0);
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		msg.m_HitCount = (short)skillLevel;
		const int percent = (GetEffective(EFST_EARTH_INSIGNIA, 0) == 3 ? 25 : 0) + 125;
		SkillAttack(&msg, percent, 100, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 500, skillID, 0 , MSGpar::CVar());
		return;
	}
	case SKID_WZ_QUAGMIRE:
	{
		if (!target->IsTarget(this, 5))
			return;
		int effective = EFST_QUAGMIRE;
		effective = target->GetEffective(effective, 0);
		if (effective != 0)
			return;
		int agi;
		int dex;
		target->GetParameterValue(VAR_AGI, agi);
		target->GetParameterValue(VAR_DEX, dex);
		int amount = skillLevel * 10;
		if (target->GetType() == PC_TYPE)
			amount /= 2;
		if (target->GetType() == PC_TYPE)
		{
			if (amount > agi / 4)
				agi = -(agi / 4);
			else
				agi = -amount;
			if (amount > dex / 4)
				dex = -(dex / 4);
			else
				dex = -amount;
		}
		else
		{
			if (amount > agi / 2)
				agi = -(agi / 2);
			else
				agi = -amount;
			if (amount > dex / 2)
				dex = -(dex / 2);
			else
				dex = -amount;
		}
		if (targetType == NPC_MOB_TYPE)
		{
			g_characterMgr.SendMsg(this, target, CM_AGI_CHANGE, agi, skillLevel * 5000, 92 , MSGpar::CVar());
			g_characterMgr.SendMsg(this, target, CM_DEX_CHANGE, dex, skillLevel * 5000, 92 , MSGpar::CVar());
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, 8, skillLevel * 5000, -50 , MSGpar::CVar());
		}
		else
		{
			g_characterMgr.SendMsg(this, target, CM_AGI_CHANGE, agi, 9999, 92 , MSGpar::CVar());
			g_characterMgr.SendMsg(this, target, CM_DEX_CHANGE, dex, 9999, 92 , MSGpar::CVar());
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, 8, 9999, -50 , MSGpar::CVar());
		}
		return;
	}
	case SKID_HT_SKIDTRAP:
	{
		if (!target->IsTarget(this, 4))
			return;
		PosInfo skillPos;
		skillPos.x = xPos;
		skillPos.y = yPos;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pushedPos;
		GetPushedPosition(skillPos, targetPos, skillLevel + 5, pushedPos);
		g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushedPos.x, pushedPos.y, in_c , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		if (target->GetType() == NPC_MOB_TYPE)
			static_cast<CNPC*>(target)->SetCurrentFSMState(0);
		target->SetEffective(EFST_DISABLEMOVE, 3000, 1, 0, 0, 0);
		return;
	}
	case SKID_HT_LANDMINE:
	{
		if (!target->IsTarget(this, 4))
			return;
		OWN_ATTACKMSG();
		int damage = (int)((m_characterInfo.clevel / AEGIS_F7(100.0) + AEGIS_F7(3.0)) * (GetDexValue() * msg.skLevel) * (GetIntValue() / AEGIS_F7(35.0) + AEGIS_F7(1.0)));
		msg.par1 = GetServerRandom((int)(damage * 0.9), (int)(damage * 1.1f));
		msg.par1 += (int)m_InstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK);
		CActorFormula_CommonSupport support(this);
		msg.par1 = (__int64)((double)((__int64)support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, 116) * msg.par1) / 100.0);
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, 0);
		SetHandicapState(BODY_STUN, target, 100, 1000, 0, 0, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_ANKLESNARE:
	{
		if (!target->IsTarget(this, 4))
			return;
		int time = skillLevel * 4000;
		int minTime = (m_characterInfo.clevel + 100) * 30;
		if (targetType == NPC_MOB_TYPE)
		{
			int targetClass;
			target->GetParameterValue(VAR_CLASS, targetClass);
			if (targetClass == 1)
				time /= 5;
		}
		int agi;
		target->GetParameterValue(VAR_AGI, agi);
		time += agi * time / -200;
		if (time < minTime)
			time = minTime;
		g_characterMgr.SendMsg(this, target, CM_MOVE_STOP, xPos, yPos, in_c , MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, 45, time, 1 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, time, 0, 0 , MSGpar::CVar());
		CSkill* trap = static_cast<CSkill*>(g_characterMgr.FindCharacter(skillAID, SKILL_TYPE));
		if (trap == NULL)
			return;
		trap->m_targetAID = in_AID;
		trap->m_trapState = TRAP_RUNNING;
		trap->NotifyUpdateSkillInfo();
		return;
	}
	case SKID_HT_SHOCKWAVE:
	{
		if (!target->IsTarget(this, 4))
			return;
		int percent = skillLevel * 15 + 5;
		int maxSP;
		target->GetParameterValue(VAR_MAXSP, maxSP);
		target->UpdateParameterValue(VAR_SP, maxSP * percent / -100);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_SANDMAN:
	{
		if (target->GetAccountID() != skillAID && !target->IsTarget(this, 4))
			return;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		MSG_TYPE2_THREEDWORD info(skillID, skillLevel, 0);
		SplashAttack(0, (short)targetPos.x, (short)targetPos.y, 0, 2, 2, skillAID, &info, (skillLevel + 4) * 100, 1);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_FLASHER:
	{
		if (!target->IsTarget(this, 4))
			return;
		if (targetType == NPC_MOB_TYPE)
		{
			int targetClass;
			int race;
			target->GetParameterValue(VAR_CLASS, targetClass);
			target->GetParameterValue(VAR_RACE, race);
			if (targetClass == 1 && race == RACETYPE_PLANT)
				return;
		}
		SetHandicapState(HEALTH_BLIND, target, 1000, 1000, 0, 0, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_FREEZINGTRAP:
	{
		if (!target->IsTarget(this, 4))
			return;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		MSG_TYPE2_THREEDWORD info(skillID, skillLevel, 0);
		SplashAttack(100, (short)targetPos.x, (short)targetPos.y, 0, 1, 1, skillAID, &info, skillLevel * 3000, 1);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_BLASTMINE:
	{
		if (!target->IsTarget(this, 6))
			return;
		const std::vector<CCharacter*> actors = GetTrapSplashTargetList(this,
			SkillStuff::GetNeighborCharacterList(m_mapRes, xPos, yPos, 1));
		int count = (int)actors.size();
		if (count != 0)
		{
			const int dex = GetDexValue();
			const float base = (m_characterInfo.clevel / AEGIS_F7(100.0) + AEGIS_F7(3.0)) * (msg.skLevel * dex);
			int damage = (int)(base * (GetIntValue() / AEGIS_F7(35.0) + AEGIS_F7(1.0)));
			damage = GetServerRandom((int)(damage * 0.9), (int)(damage * 1.1f));
			damage += m_InstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK);
			damage = (damage * count * 8 / 100 + damage) / count;
			HT_TRAPSPLASHoperation operation(this, skillID, skillLevel, damage, xPos, yPos);
			SkillStuff::ForEachActor(actors, operation);
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_CLAYMORETRAP:
	{
		if (!target->IsTarget(this, 6))
			return;
		const std::vector<CCharacter*> actors = GetTrapSplashTargetList(this,
			SkillStuff::GetNeighborCharacterList(m_mapRes, xPos, yPos, 2));
		int count = (int)actors.size();
		if (count != 0)
		{
			float base = (m_characterInfo.clevel / AEGIS_F7(100.0) + AEGIS_F7(3.0)) * (msg.skLevel * GetDexValue());
			int damage = (int)(base * (GetIntValue() / AEGIS_F7(35.0) + AEGIS_F7(1.0)));
			damage = GetServerRandom((int)(damage * 0.9), (int)(damage * 1.1f));
			damage += m_InstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK);
			damage = (damage * count * 8 / 100 + damage) / count;
			HT_TRAPSPLASHoperation operation(this, skillID, skillLevel, damage, xPos, yPos);
			SkillStuff::ForEachActor(actors, operation);
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_HT_TALKIEBOX:
	{
		CSkill* box = static_cast<CSkill*>(g_characterMgr.FindCharacter(skillAID, SKILL_TYPE));
		if (box == NULL)
			return;
		PACKET_ZC_TALKBOX_CHATCONTENTS packet;
		packet.PacketType = HEADER_ZC_TALKBOX_CHATCONTENTS;
		packet.AID = skillAID;
		char* contents = box->GetTalkBoxcontents();
		if (contents != NULL)
		{
			memcpy_s(packet.contents, sizeof(packet.contents), contents, 80);
			box->MultiCast((char*)&packet, sizeof(packet));
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, 19, 140, 0 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 5000, 0, 0 , MSGpar::CVar());
		return;
	}
	case SKID_AS_VENOMDUST:
		if (!target->IsTarget(this, 0))
			return;
		SetHandicapState(HEALTH_POISON, target, 1000, 0, 0, 0, 0);
		return;
	case SKID_SG_SUN_WARM:
	case SKID_SG_MOON_WARM:
	case SKID_SG_STAR_WARM:
		if (!target->IsTarget(this, 0))
			return;
		if (targetType == NPC_MOB_TYPE)
		{
			int targetClass;
			target->GetParameterValue(VAR_CLASS, targetClass);
			if (targetClass == 1 && GetServerRandom(0, 20000) % 5 > 0)
				return;
			if (GetSP() > 2)
			{
				UpdateParameterValue(VAR_SP, -2);
				PosInfo targetPos;
				target->GetParameterValue(VAR_CURXPOS, targetPos.x);
				target->GetParameterValue(VAR_CURYPOS, targetPos.y);
				int dir;
				target->GetParameterValue(VAR_CURDIR, dir);
				PosInfo pushedPos;
				OWN_ATTACKMSG();
				GetPushedPosition2(targetPos.x, targetPos.y, dir, GetServerRandom(0, 3) + 2, pushedPos);
				msg.m_Cell1 = (short)pushedPos.x;
				msg.m_Cell2 = (short)pushedPos.y;
				if (!SkillAttack(&msg, 100, 100, 0))
					return;
				g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushedPos.x, pushedPos.y, in_c , MSGpar::CVar());
			}
			else
			{
				m_pcSkill.DestroyPlayingSkill();
				ResetEffective(EFST_SG_SUN_WARM, 0);
				ResetEffective(EFST_SG_MOON_WARM, 0);
				ResetEffective(EFST_SG_STAR_WARM, 0);
				ResetEffective(EFST_SG_WARM, 0);
			}
		}
		else if (targetType == PC_TYPE)
		{
			if (target->GetEffective(EFST_DA_EARPLUG, 0) != 0)
			{
				if (GetSP() > 4)
				{
					UpdateParameterValue(VAR_SP, -4);
				}
				else
				{
					m_pcSkill.DestroyPlayingSkill();
					ResetEffective(EFST_SG_SUN_WARM, 0);
					ResetEffective(EFST_SG_MOON_WARM, 0);
					ResetEffective(EFST_SG_STAR_WARM, 0);
					ResetEffective(EFST_SG_WARM, 0);
				}
			}
			target->UpdateParameterValue(VAR_SP, -10);
		}
		return;
	case SKID_GS_DESPERADO:
		if (!target->IsTarget(this, 0))
			return;
		OWN_ATTACKMSG();
		{
			const int percent = g_skillTypeInfoMgr.SendMsg(this, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
			msg.srcAID = GetAccountID();
			CCharacter* bullet = CCharacterMgr::GetObj()->FindCharacter(skillAID, SKILL_TYPE);
			if (bullet != NULL)
			{
				const int bonus = bullet->GetInstantVar(CInstantVar::GS_DESPERADO_BONUS);
				if (bonus > 0)
				{
					m_pcBattle.SetDamagePercent_SKID(SKID_GS_DESPERADO, bonus, 1);
					SkillAttack(&msg, percent, 100, 0);
					m_pcBattle.SetDamagePercent_SKID(SKID_GS_DESPERADO, -bonus, 1);
				}
				else
				{
					SkillAttack(&msg, percent, 100, 0);
				}
			}
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		return;
	case SKID_GS_GROUNDDRIFT:
		CPCFriendClass::GS_GROUNDDRIFT_OnTouched(xPos, yPos, this, skillAID, skillLevel, data->data5);
		return;
	case SKID_NJ_TATAMIGAESHI:
		if (!target->IsTarget(this, 0))
			return;
		{
			const int percent = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
			if (SkillAttack(&msg, percent, 100, 0))
				KnuckBack(target, 5, 250, 1);
		}
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	case SKID_NJ_KAENSIN:
	{
		if (!target->IsTarget(this, 0))
			return;
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
		int spirits = m_pcSkill.m_spiritsType == 3 ? (int)m_pcSkill.m_charmsTime.size() : 0;
		SkillAttack(&msg, percent + spirits * 10, 100, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 100, skillID, 0, MSGpar::CVar());
		return;
	}
	case SKID_NJ_BAKUENRYU:
	{
		if (!target->IsTarget(this, 0))
			return;
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
		percent += (m_pcSkill.m_spiritsType == 3 ? (int)m_pcSkill.m_charmsTime.size() : 0) * 15;
		msg.m_HitCount = (short)g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL1, skillLevel, 0, 0, MSGpar::CVar());
		msg.m_Flag = 1;
		SkillAttack(&msg, percent, 100, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_NJ_SUITON:
	{
		if (!target->IsTarget(this, 5))
			return;
		int effective = EFST_NJ_SUITON;
		effective = target->GetEffective(effective, 0);
		if (effective != 0)
			return;
		if (target->GetEffective(EFST_REFRESH, 0) != 0)
			return;
		int job = 0;
		target->GetParameterValue(VAR_JOB, job);
		if (GetPureJob(job) == JT_NINJA || GetPureJob(job) == JT_KAGEROU || GetPureJob(job) == JT_OBORO)
			return;
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_MOVE_STOP, xPos, yPos, in_c, MSGpar::CVar());
		int a = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
		int b = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL1, skillLevel, 0, 0, MSGpar::CVar());
		if (targetType == NPC_MOB_TYPE)
			target->SetEffective(EFST_NJ_SUITON, skillLevel * 5000, -b, -a, 0, 1);
		else
			target->SetEffective(EFST_NJ_SUITON, 9999, -b, -a, 0, 1);
		return;
	}
	case SKID_NJ_HYOUSYOURAKU:
	{
		if (!target->IsTarget(this, 0))
			return;
		int bodyState;
		target->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_FREEZING)
			return;
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
		percent += (m_pcSkill.m_spiritsType == 1 ? (int)m_pcSkill.m_charmsTime.size() : 0) * 25;
		int rate = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL1, skillLevel, 0, 0, MSGpar::CVar());
		int time = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL2, skillLevel, 0, 0, MSGpar::CVar());
		if (!SkillAttack(&msg, percent, 100, 0))
			return;
		SetHandicapState(BODY_FREEZING, target, rate, GetAttackMotionTime(), time, 1, 0);
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_NJ_RAIGEKISAI:
	{
		if (!target->IsTarget(this, 0))
			return;
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, skillID, SM_GETINFO_SKILL, skillLevel, 0, 0, MSGpar::CVar());
		percent += (m_pcSkill.m_spiritsType == 4 ? (int)m_pcSkill.m_charmsTime.size() : 0) * 15;
		if (GetEffective(EFST_SOULLINK, 0) == 25)
		{
			UpdateParameterValue(VAR_SP, -64);
			SkillAttack(&msg, percent * 3, 100, 0);
		}
		else
		{
			SkillAttack(&msg, percent, 100, 0);
		}
		CCharacterMgr::GetObj()->SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_GC_POISONSMOKE:
	{
		if (!target->IsTarget(this, 0))
			return;
		if (GetServerRandom(0, 20000) % 100 >= 50)
			return;
		int level = data->data5;
		if (!target->IsActor())
			return;
		static_cast<CActor*>(target)->SetEffective_POISONINGWEAPON(level, this, 0);
		return;
	}
	case SKID_AB_EPICLESIS:
		AB_EPICLESIS_OnTouched(target, skillLevel);
		return;
	case SKID_WL_EARTHSTRAIN:
		WL_EARTHSTRAIN_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_RA_ELECTRICSHOCKER:
		RA_ELECTRICSHOCKER_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_CLUSTERBOMB:
		RA_CLUSTERBOMB_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_MAGENTATRAP:
		RA_MAGENTATRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_COBALTTRAP:
		RA_COBALTTRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_MAIZETRAP:
		RA_MAIZETRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_VERDURETRAP:
		RA_VERDURETRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_FIRINGTRAP:
		RA_FIRINGTRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_RA_ICEBOUNDTRAP:
		RA_ICEBOUNDTRAP_OnTouched(target, skillAID, xPos, yPos, (short)skillLevel);
		return;
	case SKID_NC_NEUTRALBARRIER:
		target->SetEffective(EFST_NEUTRALBARRIER, 9999, skillLevel, SK_NC_NEUTRALBARRIER::GetIncDEForMDEFpercent(skillLevel), 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 1000, skillID, 0, MSGpar::CVar());
		return;
	case SKID_NC_STEALTHFIELD:
	{
		const int targetJob = (int)target->GetParameterValue64(VAR_JOB);
		if (targetJob == 1288 || targetJob == 20269)
			return;
		if (target->GetEffective(EFST_STEALTHFIELD_MASTER, 0) != 0)
		{
			ResetEffective(EFST_STEALTHFIELD_MASTER, 0);
			target->ResetEffective(EFST_STEALTHFIELD_MASTER, 0);
			return;
		}
		int ownerAID = target->GetEffective(EFST_STEALTHFIELD, 1);
		if (ownerAID != 0 && ownerAID != (int)GetAccountID())
		{
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_RESETEFFECTIVE, 380, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(this, ownerAID, CM_RESETEFFECTIVE, 380, 0, 0, MSGpar::CVar());
			return;
		}
		target->SetEffective(EFST_STEALTHFIELD, 9999, skillLevel, GetAccountID(), 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 1000, skillID, 0, MSGpar::CVar());
		return;
	}
	case SKID_SC_MANHOLE:
		SC_MANHOLE_OnTouched(target, skillLevel, skillAID, xPos, yPos);
		return;
	case SKID_SC_DIMENSIONDOOR:
		SC_DIMENSIONDOOR_OnTouched(target);
		return;
	case SKID_SC_CHAOSPANIC:
		SC_CHAOSPANIC_OnTouched(target, skillLevel);
		return;
	case SKID_SC_BLOODYLUST:
		SC_BLOODYLUST_OnTouched(target, skillLevel);
		return;
	case SKID_LG_BANDING:
		LG_BANDING_OnTouched(target, (short)skillLevel);
		return;
	case SKID_WM_REVERBERATION:
		WM_REVERBERATION_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_WM_POEMOFNETHERWORLD:
		WM_POEMOFNETHERWORLD_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_SO_FIREWALK:
	case SKID_SO_ELECTRICWALK:
		SO_PROPERTYWALK_OnTouched(target, skillID, (short)skillLevel, xPos, yPos, skillAID);
		return;
	case SKID_SO_PSYCHIC_WAVE:
		SO_PSYCHIC_WAVE_OnTouched(target, msg);
		return;
	case SKID_SO_CLOUD_KILL:
		SO_CLOUD_KILL_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_SO_WARMER:
		SO_WARMER_OnTouched(target, skillLevel);
		return;
	case SKID_SO_VACUUM_EXTREME:
		SO_VACUUM_EXTREME_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_GN_THORNS_TRAP:
		GN_THORNS_TRAP_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_GN_WALLOFTHORN:
		GN_WALLOFTHORN_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_GN_DEMONIC_FIRE:
		GN_DEMONIC_FIRE_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_GN_FIRE_EXPANSION_SMOKE_POWDER:
		GN_FIRE_EXPANSION_SMOKE_POWDER_OnTouched(target, skillLevel);
		return;
	case SKID_GN_FIRE_EXPANSION_TEAR_GAS:
		GN_FIRE_EXPANSION_TEAR_GAS_OnTouched(target, skillLevel);
		return;
	case SKID_GN_HELLS_PLANT:
		GN_HELLS_PLANT_OnTouched(target, skillLevel, skillAID);
		return;
	case SKID_SO_FIRE_INSIGNIA:
		SO_FIRE_INSIGNIA_OnTouched(target, skillLevel);
		return;
	case SKID_SO_WATER_INSIGNIA:
		SO_WATER_INSIGNIA_OnTouched(target, skillLevel);
		return;
	case SKID_SO_WIND_INSIGNIA:
		SO_WIND_INSIGNIA_OnTouched(target, skillLevel);
		return;
	case SKID_SO_EARTH_INSIGNIA:
		SO_EARTH_INSIGNIA_OnTouched(target, skillLevel);
		return;
	case SKID_RL_B_TRAP:
		CPCFriendClass::RL_B_TRAP_OnTouched(this, target, skillLevel);
		return;
	case SKID_RL_FIRE_RAIN:
		CPCFriendClass::RL_FIRE_RAIN_OnTouched(this, target, skillLevel);
		return;
	case SKID_SJ_BOOKOFCREATINGSTAR:
		CPCFriendClass::SJ_BOOKOFCREATINGSTAR_OnTouched(this, target, skillLevel, skillAID, xPos, yPos);
		return;
	case SKID_NC_MAGMA_ERUPTION:
		CPCFriendClass::NC_MAGMA_ERUPTION_OnTouched(this, skillAID, xPos, yPos, target, skillLevel);
		return;
	case SKID_SU_CN_POWDERING:
		CPCFriendClass::SU_CN_POWDERING_OnTouched(this, target, skillAID, skillLevel);
		return;
	case SKID_SU_CN_METEOR:
	case SKID_SU_CN_METEOR2:
		CPCFriendClass::SU_CN_METEOR_OnTouched(this, target, skillAID, skillLevel, xPos, yPos, skillID == SKID_SU_CN_METEOR2);
		return;
	case SKID_SU_NYANGGRASS:
		CPCFriendClass::SU_NYANGGRASS_OnTouched(this, target);
		return;
	default:
		if (g_skillTypeInfoMgr.IsSkillCategory((unsigned short)skillID, 4))
			OnTouchedSkillObj22_1(target, data, in_c);
		else if (g_skillTypeInfoMgr.IsSkillCategory((unsigned short)skillID, 5))
			OnTouchedSkillObj22_2(target, data, in_c);
		return;
	}
}

extern int g_Free_Server;

namespace
{
// OFFSET: 0x00486941
// FUNCTION: fn_03846
std::pair<int, int> EXCEPTION_IsTarget_CheckMonsterOwner(CPC* in_cpPlayer, CNPC* in_cpMonster, unsigned long in_Flag)
{
	const unsigned long creatorAID = in_cpMonster->GetMyCreatorPCAID();
	if (creatorAID != 0 && CCharacterMgr::GetObj()->FindCharacter(creatorAID, PC_TYPE) == NULL)
		return std::pair<int, int>(1, 0);
	if (in_cpMonster->m_myParentAID != 0)
	{
		CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_cpMonster->m_myParentAID, NPC_TYPE);
		if (owner != NULL && owner->GetType() == NPC_HO_TYPE)
			return std::pair<int, int>(1, in_cpPlayer->IsTarget(owner, in_Flag));
	}
	return std::pair<int, int>(0, 0);
}
}
  // namespace

__forceinline bool IsMyGuildTarget(CPC* in_pc, CCharacter* in_cpTarget)
{
	unsigned long GDID = 0;
	in_cpTarget->GetParameterValue(VAR_GDID, (int&)GDID);
	if (in_pc->m_characterInfo.GuildID == GDID)
		return true;
	if (in_pc->IsAlly(GDID))
		return true;
	return false;
}
// OFFSET: 0x0048EFA4
// FUNCTION: fn_04063
int CPC::IsTarget(CCharacter* in_cpTarget, unsigned long in_Flag)
{
	if (IsInitingState() || GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return 0;
	if (GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x48efde
		return 0;
	if (in_cpTarget == NULL)
		return 0;
	if (GetEffective(EFST_MANHOLE, 0) != 0 || in_cpTarget->GetEffective(EFST_MANHOLE, 0) != 0)
		return 0;

	int isEnemy;
	if (IsTargetInBattleField(in_cpTarget, in_Flag, isEnemy) == true)
		return isEnemy;

	switch (in_cpTarget->GetType())
	{
	case PC_TYPE:
		if (in_cpTarget->GetEffective(EFST_SIREN, 1) == (int)GetAccountID())
			return 0;
		break;
	case NPC_MOB_TYPE:
	{
		if (in_cpTarget->GetEffective(EFST_SIREN, 1) == (int)GetAccountID())
			return 0;
		std::pair<int, int> result = EXCEPTION_IsTarget_CheckMonsterOwner(this, static_cast<CNPC*>(in_cpTarget), in_Flag);
		if (result.first == 1)
			return result.second;
		if (m_characterInfo.GuildID == 0)
			return 1;
		if (IsMyGuildTarget(this, in_cpTarget))
			return 0;
		return 1;
	}
	case NPC_HO_TYPE:
	case NPC_ELEMENTAL_TYPE:
		in_cpTarget = static_cast<CNPC*>(in_cpTarget)->GetMyOwner();  // the rest checks the owner
		if (in_cpTarget == NULL)
			return 0;
		if (this == in_cpTarget)
			return 0;
		break;
	case NPC_MERSOL_TYPE:
		in_cpTarget = static_cast<CNPC*>(in_cpTarget)->GetMyOwner();
		if (in_cpTarget == NULL)
			return 0;
		break;
	}

	if (m_mapRes == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x571a, "CPC :: IsTarget => GetMapRes() == NULL");
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 22299, 4, timeGetTime());
		return 0;
	}

	if (m_mapRes->m_mapType == MAPTYPE_PORINGBATTLE)
	{
		if (IsMyPartyMember(in_cpTarget->GetAccountID()))
			return 0;
		return 1;
	}
	{
		if (!IsItPossible(0))
			return 0;
		int job = 0;
		int level = 1;
		in_cpTarget->GetParameterValue(VAR_JOB, job);
		in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
		if (m_mapRes == NULL)
			return 0;
		if ((g_Free_Server == 0 || !CGVar::GetObj()->IsFreeServerAlwaysPKInAgitMap())
			&& m_mapRes->IsAgit() == true && static_cast<CAgitMapRes*>(m_mapRes)->IsPKTime() == 0)  // the siege isn't on
			return 0;
		if (IsItPossible(10))
		{
			if (IsFirstJobORLowLevel() == 1)
				return 0;
			if (in_cpTarget->GetType() == PC_TYPE && static_cast<CPC*>(in_cpTarget)->IsFirstJobORLowLevel() == 1)
				return 0;
		}
		if (IsItPossible(11))
		{
			if (IsMyPartyMember(in_cpTarget->GetAccountID()))
				return 0;
			return 1;
		}
		{
			if (in_Flag & 4)
				return 1;
			if (IsItPossible(7) && IsMyPartyMember(in_cpTarget->GetAccountID()))
				return 0;
			if (!IsItPossible(8) || m_characterInfo.GuildID == 0)
				return 1;
			if (IsMyGuildTarget(this, in_cpTarget))
				return 0;
			return 1;
		}
	}
}
// INLINED

static inline BOOL IsPlayingWeapon(int in_Job, int in_WeaponClass)  // name ours
{
	if (in_Job == JT_BARD)
		return in_WeaponClass == 13;
	if (in_Job != JT_DANCER)
		return TRUE;
	if (in_WeaponClass == 14)
		return TRUE;
	return FALSE;
}

static inline bool IsKnuckleOrBook(unsigned short in_WeaponType)  // name ours
{
	return in_WeaponType == 8 || in_WeaponType == 15;
}

// OFFSET: 0x004843D2
// FUNCTION: fn_03815
void CPC::CheckWeaponState()
{
	CITP* weapon = GetITPEquipedWeapon();
	short weaponType = -1;
	int weaponClass = 0;
	if (weapon != NULL)
	{
		weaponClass = weapon->GetClass();
		weaponType = (unsigned short)weapon->GetType();
	}

	if (GetEffective(EFST_TWOHANDQUICKEN, 0) != 0 && weaponClass != WEAPONTYPE_TWOHANDSWORD)
		ResetEffective(EFST_TWOHANDQUICKEN, 0);
	if (GetEffective(EFST_ONEHANDQUICKEN, 0) != 0 && weaponClass != WEAPONTYPE_SWORD)
		ResetEffective(EFST_ONEHANDQUICKEN, 0);
	if (GetEffective(EFST_STRUP, 0) != 0 && weaponClass != WEAPONTYPE_NONE)
		ResetEffective(EFST_STRUP, 0);
	if (GetEffective(EFST_ADRENALINE2, 0) != 0 && IsKnuckleOrBook(weaponType))
		ResetEffective(EFST_ADRENALINE2, 0);
	if (GetEffective(EFST_DA_FIRSTSLOT, 0) != 0)
		ResetEffective(EFST_DA_FIRSTSLOT, 0);
	if (GetEffective(EFST_DA_HEADDEF, 0) != 0)
		ResetEffective(EFST_DA_HEADDEF, 0);
	if (GetEffective(EFST_DA_EARPLUG, 0) != 0)
		ResetEffective(EFST_DA_EARPLUG, 0);
	if ((GetEffective(EFST_ADRENALINE, 0) != 0 || GetEffective(EFST_OVERTHRUST, 0) != 0) && weaponClass != WEAPONTYPE_AXE && weaponClass != WEAPONTYPE_TWOHANDAXE
		&& weaponClass != WEAPONTYPE_MACE && weaponClass != WEAPONTYPE_TWOHANDMACE)
		ResetEffective(EFST_ADRENALINE, 0);
	if (GetEffective(EFST_BDPLAYING, 0) != 0)
	{
		if (!IsPlayingWeapon(GetCategorySecondJob(m_characterInfo.job), weaponClass))
		{
			const unsigned long partnerAID = m_pcSkill.GetPartnerAID();
			g_characterMgr.SendMsg(NULL, partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0 , MSGpar::CVar());
			m_pcSkill.DestroyPlayingSkill();
		}
	}
	if (GetEffective(EFST_SPEARQUICKEN, 0) != 0 && weaponClass != WEAPONTYPE_SPEAR && weaponClass != WEAPONTYPE_TWOHANDSPEAR)
		ResetEffective(EFST_SPEARQUICKEN, 0);

	IVItEquipItem* shield = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
	CITP* itp;
	if (shield == NULL || (itp = g_itpMgr.GetITP(shield->m_ID)) == NULL || itp->GetType() != TYPE_ARMOR)
	{
		if (GetEffective(EFST_AUTOGUARD, 0) != 0)
			ResetEffective(EFST_AUTOGUARD, 0);
		if (GetEffective(EFST_REFLECTSHIELD, 0) != 0)
			ResetEffective(EFST_REFLECTSHIELD, 0);
		if (GetEffective(EFST_DEFENDER, 0) != 0)
			ResetEffective(EFST_DEFENDER, 0);
		if (GetEffective(EFST_LG_REFLECTDAMAGE, 0) != 0)
			ResetEffective(EFST_LG_REFLECTDAMAGE, 0);
	}

	if (GetEffective(EFST_PARRYING, 0) != 0 && weaponClass != WEAPONTYPE_TWOHANDSWORD)
		ResetEffective(EFST_PARRYING, 0);
	if (GetEffective(EFST_TENSIONRELAX, 0) != 0)
		ResetEffective(EFST_TENSIONRELAX, 0);
	if (GetEffective(EFST_OVERTHRUSTMAX, 0) != 0)
		ResetEffective(EFST_OVERTHRUSTMAX, 0);
	if (GetEffective(EFST_EXEEDBREAK, 0) != 0)
		ResetEffective(EFST_EXEEDBREAK, 0);
	if (GetEffective(EFST_GS_GATLINGFEVER, 0) != 0 && weaponClass != WPCLASS_GUN_GATLING)
		ResetEffective(EFST_GS_GATLINGFEVER, 0);

	int level = GetEffective(EFST_CONCENTRATION, 0);
	if (level != 0)
	{
		ResetStatusAmount(SKID_AC_CONCENTRATION, 0);
		std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(EFST_CONCENTRATION);
		int remain = iter->second.time - timeGetTime();
		g_characterMgr.SendMsg(this, this, CM_DEX_CHANGE,
			(int)((GetDexValue() - m_characterInfo.DexAmount) * (level + 2) / 100.0), remain, 45 , MSGpar::CVar());
		g_characterMgr.SendMsg(this, this, CM_AGI_CHANGE,
			(int)((GetAgiValue() - m_characterInfo.AgiAmount) * (level + 2) / 100.0), remain, 45 , MSGpar::CVar());
	}
	UpdateParameterValue(VAR_ASPD, 0);
	UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
}

// OFFSET: 0x0048D5BE
// FUNCTION: fn_04048
int CPC::IsRightForm(int in_SKID, int in_xPos, int in_yPos, int in_SPCost)
{
	if (m_mapRes == NULL)
		return 0;

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(in_xPos, in_yPos, 1, &sections);
	int count = 0;
	CPC* partner[2];
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CPC* other = static_cast<CPC*>(*iter);
			if (other == NULL || other == this || other->GetType() != PC_TYPE)
				continue;

			int category = GetCategorySecondJob(other->m_characterInfo.job);
			int xPos;
			int yPos;
			other->GetParameterValue(VAR_CURXPOS, xPos);
			other->GetParameterValue(VAR_CURYPOS, yPos);
			switch (in_SKID)
			{
			case SKID_NV_BASIC:
				if (in_xPos - xPos == 0 && in_yPos - yPos == 0)
					return 1;
				break;
			case SKID_PR_BENEDICTIO:
				if ((category == 4 || category == 8 || category == 15)
					&& (in_xPos - 1 == xPos && in_yPos == yPos || in_xPos + 1 == xPos && in_yPos == yPos))
					partner[count++] = other;
				if (count >= 2)
				{
					int sp = in_SPCost / 2;
					if (partner[0]->GetSP() < sp)
						return 0;
					if (partner[1]->GetSP() < sp)
						return 0;
					partner[0]->UpdateParameterValue(VAR_SP, -sp);
					partner[1]->UpdateParameterValue(VAR_SP, -sp);
					return 1;
				}
				break;
			case SKID_RG_GANGSTER:
				if (category == 17)
				{
					int state;
					other->GetParameterValue(VAR_STATE, state);
					if (state == 6 && abs(in_xPos - xPos) <= 1 && abs(in_yPos - yPos) <= 1)
					{
						if (in_SPCost == 0 && other->m_pcSkill.GetSkillLevel(SKID_RG_GANGSTER, 0) < 1)
							return 0;
						return 1;
					}
				}
				break;
			case SKID_CG_MOONLIT:
				if (IsMyPartyMember(other->GetAccountID()))
				{
					int myCategory = GetCategorySecondJob(m_characterInfo.job);
					if ((myCategory == 19 && category == 20 || myCategory == 20 && category == 19)
						&& other->IsSkillUsable((unsigned short)in_SKID)
						&& other->m_pcSkill.GetSkillLevel((unsigned short)in_SKID, 0) >= 1
						&& abs(in_xPos - xPos) <= 1 && abs(in_yPos - yPos) <= 1)
					{
						m_pcSkill.m_partnerAID = other->GetAccountID();  // m_partnerAID
						return 1;
					}
				}
				break;
			case SKID_TK_HPTIME:
				if (g_skillTypeInfoMgr.IsAvailableJob((short)category, 422))
				{
					int state;
					other->GetParameterValue(VAR_STATE, state);
					if (state == 6 && abs(in_xPos - xPos) <= 1 && abs(in_yPos - yPos) <= 1)
						return 1;
				}
				break;
			case SKID_DA_ENERGY:
				if (in_xPos - xPos == 3 && in_yPos - yPos == 0)
					++count;
				else if (in_xPos - xPos == 0 && in_yPos - yPos == 3)
					++count;
				else if (in_xPos - xPos == -3 && in_yPos - yPos == 0)
					++count;
				else if (in_xPos - xPos == 0 && in_yPos - yPos == -3)
					++count;
				else
					count = 0;
				if (count == 4)
					return 1;
				break;
			}
		}
	}
	return 0;
}

// OFFSET: 0x00481E88
// FUNCTION: fn_03802
void CPC::ChangeJobAfter(int in_Job, int in_SKID, int in_Data)
{
	DisableAllCommand();
	m_pcitemInventoryMgr.TakeOffAllEquip();
	m_pcBattle.RestHomun(1);
	CheckWeaponState();
	m_characterInfo.job = (short)in_Job;
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CLevelUPJobChangeLogDB"));
	CLevelUPJobChangeLogDB* levelLogDB = static_cast<CLevelUPJobChangeLogDB*>(logWork.get());
	if (levelLogDB != NULL)
	{
		const char* mapName = GetMapRes() != NULL ? GetMapRes()->GetName() : "unknown";
		levelLogDB->SetLevelUPJobChangeLog(GetAccountID(), GetCharacterID(), CLevelUPJobChangeLogDB::TYPE_JOBCHANGE,
			m_characterInfo.clevel, m_characterInfo.joblevel, m_characterInfo.job, m_characterInfo.exp, mapName,
			m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}

	PACKET_ZC_SPRITE_CHANGE2 packet;
	packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
	packet.GID = m_pcClientUpdater.GetAccountID();
	packet.type = 0;
	packet.value = in_Job;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));

	m_characterInfo.joblevel = 1;
	m_characterInfo.jobexp = 0;
	m_pcClientUpdater.NotifyParameter(VAR_JOBLEVEL, m_characterInfo.joblevel);
	m_pcClientUpdater.NotifyLongParameter(VAR_JOBEXP, m_characterInfo.jobexp);
	m_pcClientUpdater.NotifyLongParameter(VAR_MAXJOBEXP,
		g_expParameter.GetNextJobExp((short)m_characterInfo.joblevel, m_characterInfo.job));
	m_pcClientUpdater.NotifyParameter(VAR_MAXHP, GetMaxHP());
	m_pcClientUpdater.NotifyParameter(VAR_MAXSP, GetMaxSP());
	if (m_characterInfo.job == JT_NOVICE_H)
	{
		m_characterInfo.clevel = 1;
		m_pcClientUpdater.NotifyParameter(VAR_CLEVEL, 1);
		m_characterInfo.exp = 0;
		m_pcClientUpdater.NotifyLongParameter(VAR_EXP, m_characterInfo.exp);
		m_pcClientUpdater.NotifyLongParameter(VAR_MAXEXP, g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job));
		m_pcSkill.Init(true);
		m_pcSkill.SetMyOwner(this);
		OnResetStat();
		m_pcClientUpdater.NotifyStatuePlusInfo();
		ResetEffectState(EFFECTSTATE_SANTA);
		ResetEffectState(EFFECTSTATE_SUMMER);
		ResetEffectState(EFFECTSTATE_HANBOK);
		ResetEffective(EFST_DRESS_UP, 0);  // 0x482147
		ResetEffectState(EFFECTSTATE_MARRIED);
	}
	if (m_characterInfo.job == JT_STAR)
		m_pcSkill.UpdateStarPlace("", 100);
	g_skillTypeInfoMgr.AddSkill(this, m_characterInfo.job);
	if (in_SKID > 0)
	{
		PC_SKILL_INFO info;
		info.level = 0;
		info.type = 0;
		info.bDBupdateWhenLogout = false;
		info.Data = in_Data;
		m_pcSkill.AddSkill((unsigned short)in_SKID, &info, NULL, false);
	}
	m_pcSkill.NotifyAllSkillInfo();
	if (10 != m_characterInfo.job && 18 != m_characterInfo.job)
	{
		int category = GetCategorySecondJob(m_characterInfo.job);
		if (category == 10 || category == 18)
			(*CMakerRankMgr::GetObj()).GetMakerRank(m_characterInfo.characterID, m_makerRankPoint, category);
	}
#pragma pack(push, 1)
	struct PACKET_ZI_JOB_CHANGE  // 0x2a86
	{
		short PacketType;
		unsigned long GID;
		unsigned long AID;
		short job;
	} jobPacket = { 0 };
#pragma pack(pop)
	jobPacket.PacketType = HEADER_ZI_JOB_CHANGE;
	jobPacket.AID = GetAccountID();
	jobPacket.GID = GetCharacterID();
	jobPacket.job = (short)in_Job;
	C2InterServerClient::GetObj()->Send(sizeof(jobPacket), (const char*)&jobPacket);
	UpdateAchievement(this, ACHEVENT_CHANGE_JOB, 1, in_Job);  // 0x48228b
	NotifyLevelToParty();
}

extern CItemList g_weaponItemList;
extern CItemList g_metalItemList;


// OFFSET: 0x00497AC6
// FUNCTION: fn_04184
void CPC::OnNotifyMakableWeaponItemList()
{
	if (m_lockCounter > 0 || m_eventNo != 0)
	{
		SendZCMsg(MSI_BUSY);
		return;
	}

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		short PacketLength;
	} packet;
	struct
	{
		ITEMID ITID;
		ITEMID material[3];
	} item;
#pragma pack(pop)
	char buffer[1024];
	packet.PacketType = HEADER_ZC_MAKABLEITEMLIST;
	short length = 0;
	int index = 0;
	int ITID = g_weaponItemList.GetNth(index);
	while (ITID != -1)
	{
		if (m_pcSkill.IsMakableItemBySkill((ITEMID)ITID) && m_pcSkill.IsMakableItemByItem((ITEMID)ITID))
		{
			item.ITID = (ITEMID)ITID;
			memcpy_s(buffer + length, sizeof(buffer) - length, &item, sizeof(item));
			length += sizeof(item);
			if (length > 1000)
			{
				length -= sizeof(item);
				break;
			}
		}
		++index;
		ITID = g_weaponItemList.GetNth(index);
	}
	packet.PacketLength = length + 4;
	Send(4, (char*)&packet);
	Send(length, buffer);
	if (length > 0)
	{
		m_makingItemFlag = 1;
		OnDisableItemMove();
		++m_lockCounter;
	}
}

// OFFSET: 0x00497990
// FUNCTION: fn_04183
void CPC::OnNotifyMakableMetalItemList()
{
	if (m_lockCounter > 0 || m_eventNo != 0)
	{
		SendZCMsg(MSI_BUSY);
		return;
	}

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		short PacketLength;
	} packet;
	struct
	{
		ITEMID ITID;
		ITEMID material[3];
	} item;
#pragma pack(pop)
	char buffer[1024];
	packet.PacketType = HEADER_ZC_MAKABLEITEMLIST;
	short length = 0;
	int index = 0;
	for (int ITID = g_metalItemList.GetNth(index); ITID != -1; ITID = g_metalItemList.GetNth(++index))
	{
		if (m_pcSkill.IsMakableItemBySkill((ITEMID)ITID) && m_pcSkill.IsMakableItemByItem((ITEMID)ITID))
		{
			item.ITID = (ITEMID)ITID;
			memcpy_s(buffer + length, sizeof(buffer) - length, &item, sizeof(item));
			length += sizeof(item);
			if (length > 1000)
			{
				length -= sizeof(item);
				break;
			}
		}
	}
	packet.PacketLength = length + 4;
	Send(4, (char*)&packet);
	Send(length, buffer);
	if (length > 0)
	{
		m_makingItemFlag = 1;
		OnDisableItemMove();
		++m_lockCounter;
	}
}

extern int g_deadExpPenalty;
extern int g_deadEquipItemPenalty;
int IsSetting(unsigned int in_Kind);
  // ZoneProcess.cpp, no source

// OFFSET: 0x00493974
// FUNCTION: fn_04147
void CPC::OnDead(unsigned long in_KillerAID, int& out_Result)
{
	__assume(this != 0);
	if (GetEffectState() & EFFECTSTATE_MADOGEAR)
		ResetEffectState(EFFECTSTATE_MADOGEAR);
	m_pcSkill.ResetForceOfVanguard();
	std::map<unsigned long, PalmStrikeInfo>& palmstrikeList = m_palmstrikeList;
	palmstrikeList.erase(palmstrikeList.begin(), palmstrikeList.end());
	m_lockCounter -= m_lockCounter;
	SetBodyStateTimeInfo(0, 0, 0);
	SetHealthStateTimeInfo(0, 0, 0);
	m_pcSkill.m_stormGustCnt = 0;  // m_stormGustCnt
	ResetAllEffective(0);
	CancelLockOnMode();
	OnEnableItemMove(0);
	CancelCasting(1);
	SendMsgToPet(3, 0);
	m_pcBattle.RestHomun(0);
	ClearDevotionList();
	NotifyDevotionList();
	m_pcSkill.ResetSpirits();
	m_pcSkill.ResetCharms();
	CCharacterMgr::GetObj()->SendMsg(NULL, m_pcSkill.m_partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0,
		MSGpar::CVar());  // m_partnerAID
	m_pcSkill.DestroyPlayingSkill();

	if (GetEffective(EFST_AUTOSPELL, 0) != 0)
	{
		std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(65);
		if (iter != m_effectiveList.end() && iter->second.time != 9999)
			ResetEffective(EFST_AUTOSPELL, 0);
	}
	int wasDead = m_characterInfo.neverDie;
	m_characterInfo.neverDie = 1;
	if (m_characterInfo.joblevel >= 70 && wasDead == 0 || GetPureJob(m_characterInfo.job) == JT_SUPERNOVICE2 && wasDead == 0)
		m_pcClientUpdater.NotifyStatuePlusInfo();

	CPC* killer = NULL;
	int isPKUpdated = 0;
	if (GetCategorySecondJob(m_characterInfo.job) != 0 && IsItPossible(4) && GetEffective(EFST_PROTECTEXP, 0) == 0)
	{
		int rate = g_deadExpPenalty;
		if (IsItPossible(4) && IsItPossible(10))
		{
			if (in_KillerAID >= 100000)
			{
				if (IsSetting(2))
					rate = rand() % 3 + 3;
				else
					rate = rand() % 6 + 5;
				if (in_KillerAID != GetAccountID() && !IsFirstJobORLowLevel())
				{
					killer = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_KillerAID, PC_TYPE));
					isPKUpdated = UpdatePKInfo(killer, this);
				}
			}
			else
			{
				if (IsSetting(2))
					rate = rand() % 3 + 1;
				else
					rate = rand() % 5 + 1;
			}
		}

		PARAMVALUE nextExp = g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job);
		PARAMVALUE nextJobExp = g_expParameter.GetNextJobExp((short)m_characterInfo.joblevel, m_characterInfo.job);
		PARAMVALUE expLoss;
		if (m_characterInfo.clevel == 99 && !::IsThirdJob(m_characterInfo.job))
		{
			expLoss = 0;
		}
		else
		{
			PARAMVALUE loss = nextExp * rate / 100;
			if (loss < 0)
				loss = (PARAMVALUE)((double)nextExp * rate / 100.0);
			expLoss = (PARAMVALUE)((m_PersonalInfo.DeathFactor + CGVar::GetObj()->GetWorldDeath()) / CGVar::GetObj()->GetDenominatorData() * loss);
			if (expLoss < 0)
				expLoss = 0;
		}
		PARAMVALUE jobExpLoss;
		if (nextJobExp == MAX_JOB_EXP)
			jobExpLoss = 0;
		else
			jobExpLoss = nextJobExp * rate / 100;
		jobExpLoss = (PARAMVALUE)((m_PersonalInfo.DeathFactor + CGVar::GetObj()->GetWorldDeath()) / CGVar::GetObj()->GetDenominatorData() * jobExpLoss);
		if (jobExpLoss < 0)
			jobExpLoss = 0;
		ModifyExpByDeathPenalty(expLoss, jobExpLoss);
		if (killer != NULL && killer->IsCrazyKiller() && isPKUpdated)
		{
			killer->AddExp(killer, expLoss);
			killer->AddJobExp(killer, jobExpLoss);
		}
	}

	if (in_KillerAID >= 100000)
	{
		int isPossible = m_mapRes != NULL ? m_mapRes->IsItPossible(31) : 0;
		if (isPossible != 0)
		{
			if (killer != NULL || (killer = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_KillerAID, PC_TYPE))) != NULL)
				CCharacterMgr::GetObj()->SendMsg(NULL, killer, CM_CREATE_ITEMOFOTHERGID, isPossible, 1, GetCharacterID(), MSGpar::CVar());
		}
	}

	if (IsBattleFieldMode())
	{
		CBattleFieldMapRes* battleField = static_cast<CBattleFieldMapRes*>(m_mapRes);
		if (battleField->IsPKPoint())
		{
			CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(in_KillerAID, 4);
			if (other != NULL)
				battleField->UpdateCampPoint(other->GetCampID(), 1);
		}
		battleField->DeleteAliveMember(GetCampID(), GetAccountID());
	}

	if (AutoGoToTown() == 1)
		out_Result = 1;

	if (m_characterInfo.clevel > 30 && IsItPossible(3)
		&& !g_zoneScript.CheckAccount((this)->GetAccountName(), (this)->GetAccountID(), 4))
		m_pcitemInventoryMgr.DeadPenaltyInEquip(g_deadEquipItemPenalty);

	if (IsItPossible(17))
	{
		if (IsItPossible(10))  // 0x493f22: ends here, before the achievements and the group's notice
			return;
		if (in_KillerAID > 100000)
			CCharacterMgr::GetObj()->SendMsg(this, in_KillerAID, CM_PVP_PLUS_POINT, 1, 0, 0, MSGpar::CVar());
		UpdatePVPWinPoint(-5);
	}

	if (m_mapRes != NULL)
	{
		if (!m_mapRes->IsAgit() && IsItPossible(0) && GetAccountID() != in_KillerAID)
		{
			if (killer == NULL)
				killer = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_KillerAID, PC_TYPE));
			if (killer != NULL)
				UpdateAchievement(killer, ACHEVENT_PVP_KILL, 1);
		}
		if (m_mapRes->isInstantMap() == true)
			UpdateAchievement(this, ACHEVENT_DEAD_IN_MDUNGEON, 1);
	}
	if (m_mapRes != NULL && m_mapRes->isInstantMap())
	{
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CALLEVENT);
		msg.par1 = 0xf;
		g_npcSvr.SendMsg(GetAccountID(), m_mapRes->FindEventNpc(0x280d), &msg);
	}
	CCountSummonMgr::GetObj()->PlayerDead(GetMapID(), m_pathInfo.m_moveInfo.xPos,
		m_pathInfo.m_moveInfo.yPos);
	NotifyDeadToGroup(m_characterInfo.accountID, true);
	ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
	ResetAllEffectTargets();
}

// OFFSET: 0x004848CD
// FUNCTION: fn_03819
void CPC::ResetShownNpcs()
{
	m_shownNpcs.clear();
}

// OFFSET: 0x0048FF2C
// FUNCTION: fn_04088
void CPC::NotifyDeadToGroup(unsigned long in_AID, bool in_isDead)
{
	if (m_characterInfo.GroupID == 0)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_GROUP_ISALIVE  // 0xab2
	{
		short PacketType;
		unsigned long AID;
		unsigned char isDead;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0xab2;
	packet.AID = in_AID;
	packet.isDead = in_isDead;
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		if (*it == packet.AID)
			continue;
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE));
		if (member != NULL)
			member->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0047F65D
// FUNCTION: fn_03761
void CPC::CGivenEfstList::Add(int in_EfstID, CCharacter* in_pTarget)
{
	push_back(std::make_pair(in_EfstID, in_pTarget));
}

// OFFSET: 0x0049C9E5
// FUNCTION: fn_04248
void CPC::CGivenEfstList::Remove(int in_EfstID, CCharacter* in_pTarget)
{
	iterator it = std::find_if(begin(), end(), [&](const value_type& given)
	{
		return in_EfstID == given.first && in_pTarget == given.second;
	});
	if (it != end())
		erase(it);
}

// OFFSET: 0x004A2DD8
// FUNCTION: fn_04425
void CPC::CGivenEfstList::Reset()
{
	// a copy: the states' ends send CM_REMOVE_GIVEN_EFST
	std::vector<std::pair<int, CCharacter*> > given;
	for (std::vector<std::pair<int, CCharacter*> >::iterator it = begin(); it != end(); ++it)
	{
		CCharacter* cpCh = it->second;
		if (cpCh != NULL)
			given.push_back(std::make_pair(it->first, cpCh));
	}
	clear();
	for (std::vector<std::pair<int, CCharacter*> >::iterator it = given.begin(); it != given.end(); ++it)
		it->second->ResetEffective(it->first, 0);
}

extern __int64 g_KillerExpireTime;


// OFFSET: 0x0049FE27
// FUNCTION: fn_04334
void CPC::SetPKInfo(int in_Win, int in_Lose, char* in_KillName, char* in_KilledName, int in_isCrazyKiller)
{
	m_PKInfo.WinPoint += in_Win;
	m_PKInfo.LosePoint += in_Lose;
	if (in_Lose != 0)
	{
		SYSTEMTIME systemTime;
		GetLocalTime(&systemTime);
		SystemTimeToFileTime(&systemTime, &m_PKInfo.KilledTime);
		__int64 expireTime = ((__int64)m_PKInfo.KilledTime.dwHighDateTime << 32) + m_PKInfo.KilledTime.dwLowDateTime + g_KillerExpireTime;
		m_PKInfo.KilledTime.dwHighDateTime = (unsigned long)(expireTime >> 32);
		m_PKInfo.KilledTime.dwLowDateTime = (unsigned long)expireTime;
		m_PKInfo.expireTimeCheck = timeGetTime() + (unsigned long)(g_KillerExpireTime / 10000);
		(*CMakerRankMgr::GetObj()).UpdateMakerRank(this, KILLER_VERSION, -in_Lose, m_makerRankPoint);
	}
	if (in_Win != 0)
	{
		m_PKInfo.noPointTime = timeGetTime() + 3600000;
		if (in_isCrazyKiller == 0)
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_NOTIFY_MANNER_POINT_GIVEN, 1, 5, 0 , MSGpar::CVar());
		(*CMakerRankMgr::GetObj()).UpdateMakerRank(this, KILLER_VERSION, in_Win, m_makerRankPoint);
	}
	if (in_KillName != NULL)
		memcpy_s(m_PKInfo.KillName, 24, in_KillName, 24);
	if (in_KilledName != NULL)
		memcpy_s(m_PKInfo.KilledName, 24, in_KilledName, 24);
	SetKillerSystem();
	NotifyPKInfo();
	if (m_PKInfo.lastCheckTime == 0)  // lastCheckTime
		m_PKInfo.lastCheckTime = timeGetTime();
}

// OFFSET: 0x0049FA6B
// FUNCTION: fn_04326
void CPC::SetKillerSystem()
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_CRAZYKILLER
	{
		short PacketType;
		unsigned long AID;
		int isCrazyKiller;
	} packet;
#pragma pack(pop)
	if (!IsSetting(2))
		return;

	// PKInfo: 0x4c isCrazyKiller, 0x50 the second stage of it
	if (m_PKInfo.WinPoint - m_PKInfo.LosePoint >= 100)
	{
		if (m_PKInfo.isCrazyKiller == 0)
		{
			m_PKInfo.isCrazyKiller = 1;
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_STR, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_AGI, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_VIT, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_INT, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_DEX, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_LUK, 9999, 3);
			m_pcBattle.SetATKPercentInfo(1, 9999, 10);
			m_pcBattle.SetMATKPercentInfo(1, 9999, 10);
			packet.PacketType = HEADER_ZC_NOTIFY_CRAZYKILLER;
			packet.AID = GetAccountID();
			packet.isCrazyKiller = 1;
			Send(sizeof(packet), (char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
		}
		if (m_PKInfo.WinPoint - m_PKInfo.LosePoint >= 400)
		{
			if (m_PKInfo.isKingCrazyKiller == 0)
			{
				m_PKInfo.isKingCrazyKiller = 1;
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_STR, 9999, 5);
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_AGI, 9999, 5);
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_VIT, 9999, 5);
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_INT, 9999, 5);
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_DEX, 9999, 5);
				OnChangeStatusAmount(SKID_NV_BASIC, VAR_LUK, 9999, 5);
			}
		}
		else if (m_PKInfo.isKingCrazyKiller == 1)
		{
			m_PKInfo.isKingCrazyKiller = 0;
			ResetStatusAmount(SKID_NV_BASIC, 0);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_STR, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_AGI, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_VIT, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_INT, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_DEX, 9999, 3);
			OnChangeStatusAmount(SKID_NV_BASIC, VAR_LUK, 9999, 3);
		}
	}
	else
	{
		if (m_PKInfo.isCrazyKiller != 0)
		{
			ResetStatusAmount(SKID_NV_BASIC, 0);
			m_pcBattle.ResetATKPercentInfo(1);
			m_pcBattle.ResetMATKPercentInfo(1);
			packet.PacketType = HEADER_ZC_NOTIFY_CRAZYKILLER;
			packet.AID = GetAccountID();
			packet.isCrazyKiller = 0;
			Send(sizeof(packet), (char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
		}
		m_PKInfo.isCrazyKiller = 0;
	}
}

// OFFSET: 0x004904AD
// FUNCTION: fn_04100
void CPC::NotifyPKInfo()
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_PKINFO
	{
		short PacketType;
		int winPoint;
		int losePoint;
		char killName[24];
		char killedName[24];
		FILETIME expireTime;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_PKINFO;
	packet.winPoint = m_PKInfo.WinPoint;
	packet.losePoint = m_PKInfo.LosePoint;
	memcpy_s(packet.killName, sizeof(packet.killName), m_PKInfo.KillName, 24);
	memcpy_s(packet.killedName, sizeof(packet.killedName), m_PKInfo.KilledName, 24);
	memcpy_s(&packet.expireTime, sizeof(packet.expireTime), &m_PKInfo.KilledTime, 8);
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004A1044
// FUNCTION: fn_04369
void CPC::UpdatePVPWinPoint(int in_Point)
{
	m_pvpWinPoint += in_Point;
	InstanceCMapResMgr()->UpdateWinPoint(m_mapRes, GetAccountID(), m_pvpWinPoint);
}


// OFFSET: 0x00484877
// FUNCTION: fn_03818
void CPC::ClearDevotionList()
{
	std::list<unsigned long>::iterator iter = m_devotionList.begin();
	while (iter != m_devotionList.end())
	{
		unsigned long AID = *iter;
		iter = m_devotionList.erase(iter);
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(AID, PC_TYPE);
		if (ch != NULL)
			ch->ResetEffective(EFST_DEVOTION, 0);  // 0x4848b7
	}
	m_devotionList.clear();
}

// OFFSET: 0x00480E63
// FUNCTION: fn_03789
bool CPC::AutoGoToTown()
{
	int limit = IsItPossible(33);
	if (limit != 0)
	{
		if (++m_characterInfo.deadCount < limit)
			return false;
		m_characterInfo.deadCount = 0;
		m_pvpWinPoint = 5;
		InstanceCMapResMgr()->DeleteWinPoint(m_mapRes, GetAccountID());
#pragma pack(push, 1)
		struct PACKET_ZC_NOTIFY_VANISH
		{
			short PacketType;
			unsigned long GID;
			unsigned char type;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_NOTIFY_VANISH;
		packet.GID = GetAccountID();
		packet.type = 0;
		MultiCast((char*)&packet, sizeof(packet) , 25);
		MulticastEffect(4);
		return true;
	}
	return false;
}

// OFFSET: 0x004A0FBC
// FUNCTION: fn_04368
int CPC::UpdatePKInfo(CPC* in_cpKiller, CPC* in_cpVictim)
{
	if (!IsSetting(2) || in_cpKiller == NULL || in_cpVictim == NULL)
		return 0;
	int win = 0;
	int lose = 0;
	if (in_cpVictim->IsGiveExpToCrazyKiller() && in_cpKiller->IsPossibleToGetExp())
	{
		win = 1;
		lose = 5;
	}
	in_cpKiller->SetPKInfo(win, 0, in_cpVictim->m_characterInfo.characterName, NULL, in_cpVictim->IsCrazyKiller());  // base asks the victim both times
	in_cpVictim->SetPKInfo(0, lose, NULL, in_cpKiller->m_characterInfo.characterName, in_cpVictim->IsCrazyKiller());
	return win;
}

// OFFSET: 0x0048FCAA
// FUNCTION: fn_04082
void CPC::MulticastEffect(int in_Effect)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_EFFECT
	{
		short PacketType;
		unsigned long AID;
		int effectID;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_EFFECT;
	packet.AID = GetAccountID();
	packet.effectID = in_Effect;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_EXCHANGE_ITEM2
{
	short PacketType;
	unsigned char result;
	unsigned long GID;
	short level;
};
#pragma pack(pop)

// ours: what ReqExchangeItem and AckReqExchangeItem both ask; the lapine box only of the player, as in the exe
static __forceinline bool IsExchangeBlocked(CPC* in_pPC, CPC* in_pOther)
{
	return in_pPC->m_isStylingShopOpen == true || in_pOther->m_isStylingShopOpen == true
		|| in_pPC->GetOpenWindows(CPC::OPENWINDOW_REFINING) > 0 || in_pOther->GetOpenWindows(CPC::OPENWINDOW_REFINING) > 0
		|| in_pPC->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0 || in_pOther->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0;
}

// OFFSET: 0x0049CE0C
// FUNCTION: fn_04256
void CPC::ReqExchangeItem(unsigned long in_AID)
{
	if (g_skillTypeInfoMgr.SendMsg(this, SKID_NV_BASIC, SM_REQ_EXCHANGE_ITEM, m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0
		&& 0 == m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0)  // 0x49ce0c: a Doram has its own basic skill
		)
	{
		SkillUseAck(SKID_NV_BASIC, 0, false, 0);
		return;
	}

#pragma pack(push, 1)
	struct PACKET_ZC_ACK_EXCHANGE_ITEM
	{
		short PacketType;
		unsigned char result;
	};
	struct PACKET_ZC_REQ_EXCHANGE_ITEM2
	{
		short PacketType;
		char name[24];
		unsigned long GID;
		short level;
	};
#pragma pack(pop)
	CPC* other = m_neighborCache.FindPC(in_AID);
	if (other == NULL || other == this)
	{
		PACKET_ZC_ACK_EXCHANGE_ITEM ack;
		ack.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM;
		ack.result = 1;
		Send(sizeof(ack), (char*)&ack);
	}
	else
	{
		if (g_ForeignCode == 5 && m_PersonalInfo.isPCBang == 1 && m_PersonalInfo.GetExpFactor() == 0.0f)
			return;
		if (g_ForeignCode == 2)
		{
			if (m_PersonalInfo.isPCBang == 1 && m_PersonalInfo.PremiumType == 0)
				return;
			if (other->m_PersonalInfo.isPCBang == 1 && other->m_PersonalInfo.PremiumType == 0)
				return;
		}
		if (g_zoneScript.CheckAccount((other)->GetAccountName(), (other)->GetAccountID(), 16) == 1)
			return;
		if (!IsItPossible(39))  // MAPPROPERTY_EXCHANGEITEM
		{
			PACKET_ZC_MSG packet = { 0 };
			packet.PacketType = HEADER_ZC_MSG;
			packet.msg = MSI_EXCHANGEITEM_DENY_MAP;
			Send(sizeof(packet), (char*)&packet);
			return;
		}
		if (IsSwapEquipRunning() || other->IsSwapEquipRunning())  // 0x49cf48
		{
			PACKET_ZC_ACK_EXCHANGE_ITEM2 packet;
			packet.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM2;
			packet.result = 5;
			packet.GID = other->GetCharacterID();
			packet.level = other->m_characterInfo.clevel;
			Send(sizeof(packet), (char*)&packet);
			return;
		}
		if (!IsMyArea(other, 2))
		{
			PACKET_ZC_ACK_EXCHANGE_ITEM ack;
			ack.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM;
			ack.result = 0;
			Send(sizeof(ack), (char*)&ack);
		}
		else if (other->m_exchangeItemInfo.AID != 0 || !other->IsItemMovable()
			|| other->GetBodyMaxItemWeight() < other->GetBodyItemWeight()
			|| GetBodyMaxItemWeight() < GetBodyItemWeight())
		{
			PACKET_ZC_ACK_EXCHANGE_ITEM ack;
			ack.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM;
			ack.result = 2;
			Send(sizeof(ack), (char*)&ack);
		}
		else
		{
			if (m_pcitemInventoryMgr.IsStoreOpen() || other->m_pcitemInventoryMgr.IsStoreOpen()
		|| m_isGuildStoreOpen || other->m_isGuildStoreOpen
		|| IsMailWriting() || other->IsMailWriting())
			{
				PACKET_ZC_ACK_EXCHANGE_ITEM2 packet;
				packet.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM2;
				packet.result = 5;
				packet.GID = other->GetCharacterID();
				packet.level = other->m_characterInfo.clevel;
				Send(sizeof(packet), (char*)&packet);
				return;
			}
			if (m_isLapineBoxOpen)
			{
				PACKET_ZC_ACK_EXCHANGE_ITEM2 packet;
				packet.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM2;
				packet.result = 5;
				packet.GID = other->GetCharacterID();
				packet.level = other->m_characterInfo.clevel;
				Send(sizeof(packet), (char*)&packet);
				return;
			}
			if (IsExchangeBlocked(this, other))
			{
				PACKET_ZC_ACK_EXCHANGE_ITEM2 packet;
				packet.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM2;
				packet.result = 5;
				packet.GID = other->GetCharacterID();
				packet.level = other->m_characterInfo.clevel;
				Send(sizeof(packet), (char*)&packet);
				return;
			}
			if (m_exchangeItemInfo.AID != 0)
			{
				CCharacterMgr::GetObj()->SendMsg(this, m_exchangeItemInfo.AID, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
				CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
			}
			if (IsMCStoreOpen() || other->IsMCStoreOpen())
				return;
			if (m_pcitemInventoryMgr.m_BuyingStore.m_isStoreOpen != 0 || other->m_pcitemInventoryMgr.m_BuyingStore.m_isStoreOpen != 0)
				return;
			PACKET_ZC_REQ_EXCHANGE_ITEM2 request;
			request.PacketType = HEADER_ZC_REQ_EXCHANGE_ITEM2;
			request.GID = m_characterInfo.characterID;
			request.level = m_characterInfo.clevel;
			memcpy_s(request.name, sizeof(request.name), m_characterInfo.characterName, 24);
			other->m_exchangeItemInfo.AID = m_characterInfo.accountID;
			m_exchangeItemInfo.AID = other->GetAccountID();
			other->Send(sizeof(request), (char*)&request);
			return;
		}
	}
}

// OFFSET: 0x0048D479
// FUNCTION: fn_04041
bool CPC::IsSwapEquipRunning()
{
	return GetEffective(EFST_SWAP_EQUIPITEM, 0) > 0;
}

// OFFSET: 0x0047F0C1
// FUNCTION: fn_03759
void CPC::AckReqExchangeItem(unsigned char in_Result)
{
	CPC* other = m_neighborCache.FindPC(m_exchangeItemInfo.AID);
	if (other == NULL)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		return;
	}
	if (other->m_exchangeItemInfo.AID != GetAccountID())
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		return;
	}
	if (!IsMyArea(other, 2)
		|| m_pcitemInventoryMgr.IsStoreOpen() || other->m_pcitemInventoryMgr.IsStoreOpen()
		|| m_isGuildStoreOpen || other->m_isGuildStoreOpen
		|| IsMailWriting() || other->IsMailWriting() || m_isLapineBoxOpen  // 0x47f15c
		|| IsExchangeBlocked(this, other)
		)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
			CCharacterMgr::GetObj()->SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		return;
	}
	if (in_Result == 4)
	{
		other->m_exchangeItemInfo.AID = 0;
		m_exchangeItemInfo.AID = 0;
	}
	else
	{
		PACKET_ZC_ACK_EXCHANGE_ITEM2 packet;
		packet.PacketType = HEADER_ZC_ACK_EXCHANGE_ITEM2;
		packet.result = in_Result;
		packet.GID = m_characterInfo.characterID;
		packet.level = m_characterInfo.clevel;
		other->Send(sizeof(packet), (char*)&packet);
		packet.GID = other->GetCharacterID();
		packet.level = other->m_characterInfo.clevel;
		m_exchangeItemInfo.isExchanging = true;
		other->m_exchangeItemInfo.isExchanging = true;
		Send(sizeof(packet), (char*)&packet);
	}
}

namespace Skill3rd
{
// OFFSET: 0x00484DA9
// FUNCTION: fn_03831
void Delete(int in_AID, int in_GID, int in_SKID, int in_What)
{
	CSkill3rdDeleteADBWork* work = new (std::nothrow) CSkill3rdDeleteADBWork(in_AID, in_GID, in_SKID, in_What);
	if (work != NULL && !NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}
}
  // namespace Skill3rd

void CPC::OnDeleteFamilyAfter()
{
	CPC* father = CCharacterMgr::GetObj()->FindPCByGID(m_familyInfo.father);
	CPC* mother = CCharacterMgr::GetObj()->FindPCByGID(m_familyInfo.mother);
	if (father != NULL)
	{
		father->m_pcSkill.DeleteSkill(SKID_WE_CALLBABY, 0);
		Skill3rd::Delete(father->GetAccountID(), father->GetCharacterID(), 410 , 3);
		father->m_pcSkill.NotifyAllSkillInfo();
		memset(&father->m_familyInfo, 0, sizeof(father->m_familyInfo));
	}
	if (mother != NULL)
	{
		mother->m_pcSkill.DeleteSkill(SKID_WE_CALLBABY, 0);
		Skill3rd::Delete(mother->GetAccountID(), mother->GetCharacterID(), 410 , 3);
		mother->m_pcSkill.NotifyAllSkillInfo();
		memset(&mother->m_familyInfo, 0, sizeof(mother->m_familyInfo));
	}
	m_pcSkill.DeleteSkill(SKID_WE_BABY, 0);
	m_pcSkill.DeleteSkill(SKID_WE_CALLPARENT, 0);
	Skill3rd::Delete(GetAccountID(), GetCharacterID(), 408 , 3);
	Skill3rd::Delete(GetAccountID(), GetCharacterID(), 409 , 3);
	m_pcSkill.NotifyAllSkillInfo();
	memset(&m_familyInfo, 0, sizeof(m_familyInfo));
}

// 0x496d32: the side that asks comes first, whichever it is (SetCoupleInfo looks at the character's number)
// OFFSET: 0x00496D32
// FUNCTION: fn_04176
void CPC::OnMakeCoupleAfter(unsigned long in_GID, const SYSTEMTIME& in_WeddingTime)
{
	CPC* const other = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (other == NULL)
		return;
	UpdateBodyItemCountByNPC(m_characterInfo.sex == 1 ? 2634 : 2635, 1, false);
	other->UpdateBodyItemCountByNPC(other->m_characterInfo.sex == 1 ? 2634 : 2635, 1, false);
	AsyncSaveBodyItem();
	other->AsyncSaveBodyItem();
	SetCoupleInfo(GetCharacterID(), other->GetCharacterID(), GetNamePtr(), other->GetNamePtr(), in_WeddingTime, true);
	other->SetCoupleInfo(GetCharacterID(), other->GetCharacterID(), GetNamePtr(), other->GetNamePtr(), in_WeddingTime, true);

#pragma pack(push, 1)
	struct PACKET_ZC_CONGRATULATION
	{
		short PacketType;
		unsigned long AID;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_CONGRATULATION;
	packet.AID = GetAccountID();
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

int GetStatusUpgradeCostImpl(int in_Value);
  // no source

// OFFSET: 0x0049705D
// FUNCTION: fn_04178
void CPC::OnMakeFamilyAfter(int in_Index, unsigned long in_FatherGID, unsigned long in_MotherGID)
{
	CPC* father = CCharacterMgr::GetObj()->FindPCByGID(in_FatherGID);
	CPC* mother = CCharacterMgr::GetObj()->FindPCByGID(in_MotherGID);
	m_pcitemInventoryMgr.OnSetBodyItem(0, 3932, 0);
	SYSTEMTIME babyTime = {};
	GetLocalTime(&babyTime);
	if (m_characterInfo.job < JT_SUPERNOVICE)
		m_characterInfo.job += JT_NOVICE_B - JT_NOVICE;
	else if (m_characterInfo.job == JT_SUPERNOVICE)
		m_characterInfo.job = JT_SUPERNOVICE_B;
	else
	{
		switch (m_characterInfo.job)
		{
		case JT_TAEKWON:
			m_characterInfo.job = JT_TAEKWON_B;
			break;
		case JT_STAR:
			m_characterInfo.job = JT_STAR_B;
			break;
		case JT_NINJA:
			m_characterInfo.job = JT_NINJA_B;
			break;
		case JT_GUNSLINGER:
			m_characterInfo.job = JT_GUNSLINGER_B;
			break;
		case JT_LINKER:
			m_characterInfo.job = JT_LINKER_B;
			break;
		case JT_SOUL_REAPER:
			m_characterInfo.job = JT_SOUL_REAPER_B;
			break;
		case JT_STAR_EMPEROR:
			m_characterInfo.job = JT_STAR_EMPEROR_B;
			break;
		case JT_DO_SUMMONER:
			m_characterInfo.job = JT_DO_SUMMONER_B;
			break;
		}
	}
#pragma pack(push, 1)
	struct PACKET_ZC_SPRITE_CHANGE2
	{
		short PacketType;
		unsigned long GID;
		unsigned char type;
		__int64 value;
	};
#pragma pack(pop)
	PACKET_ZC_SPRITE_CHANGE2 packet = { 0 };
	packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
	packet.GID = m_pcClientUpdater.GetAccountID();
	packet.type = 0;
	packet.value = m_characterInfo.job;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
	if (father != NULL)
	{
		father->SetFamilyInfo(in_Index, in_FatherGID, in_MotherGID, m_characterInfo.characterID, father->GetNamePtr(),
			mother != NULL ? mother->GetNamePtr() : "", m_characterInfo.characterName, babyTime);
		father->m_pcSkill.AddSkillFromNPCEvent(410, 1, 0);
		father->m_pcSkill.NotifyAllSkillInfo();
	}
	if (mother != NULL)
	{
		mother->SetFamilyInfo(in_Index, in_FatherGID, in_MotherGID, m_characterInfo.characterID,
			father != NULL ? father->GetNamePtr() : "", mother->GetNamePtr(), m_characterInfo.characterName, babyTime);
		mother->m_pcSkill.AddSkillFromNPCEvent(410, 1, 0);
		mother->m_pcSkill.NotifyAllSkillInfo();
	}
	SetFamilyInfo(in_Index, in_FatherGID, in_MotherGID, m_characterInfo.characterID,
		father != NULL ? father->GetNamePtr() : "", mother != NULL ? mother->GetNamePtr() : "", m_characterInfo.characterName, babyTime);
	m_pcSkill.AddSkillFromNPCEvent(408, 1, 0);
	m_pcSkill.AddSkillFromNPCEvent(409, 1, 0);
	m_pcSkill.AddSkillFromNPCEvent(5065, 1, 0);
	m_pcSkill.NotifyAllSkillInfo();

	int maxStatus = GetMaxStatusValue(m_characterInfo.job);
	if (m_characterInfo.Str > maxStatus)
	{
		while (m_characterInfo.Str > maxStatus)
		{
			--m_characterInfo.Str;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Str);
		}
		m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}
	if (m_characterInfo.Agi > maxStatus)
	{
		while (m_characterInfo.Agi > maxStatus)
		{
			--m_characterInfo.Agi;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Agi);
		}
		m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}
	if (m_characterInfo.Vit > maxStatus)
	{
		while (m_characterInfo.Vit > maxStatus)
		{
			--m_characterInfo.Vit;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Vit);
		}
		m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}
	if (m_characterInfo.Int > maxStatus)
	{
		while (m_characterInfo.Int > maxStatus)
		{
			--m_characterInfo.Int;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Int);
		}
		m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}
	if (m_characterInfo.Dex > maxStatus)
	{
		while (m_characterInfo.Dex > maxStatus)
		{
			--m_characterInfo.Dex;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Dex);
		}
		m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}
	if (m_characterInfo.Luk > maxStatus)
	{
		while (m_characterInfo.Luk > maxStatus)
		{
			--m_characterInfo.Luk;
			m_characterInfo.jobpoint += (short)GetStatusUpgradeCostImpl(m_characterInfo.Luk);
		}
		m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
		m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	}

	m_pcClientUpdater.ReqStatus();
}

// OFFSET: 0x004901E0
// FUNCTION: fn_04094
bool CPC::NotifyHPToBattleFieldCamp(unsigned long in_AID, int in_HP, int in_MaxHP, const char* in_Name)
{
	if (!IsBattleFieldMode())
		return false;
	if (GetCampID() == 0)
		return true;

#pragma pack(push, 1)
	struct PACKET_ZC_BATTLEFIELD_NOTIFY_HP2  // 0xa0e
	{
		short PacketType;
		unsigned long AID;
		int hp;
		int maxHP;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = 0xa0e;
	packet.AID = in_AID;
	packet.hp = in_HP;
	packet.maxHP = in_MaxHP;

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 18, &sections);
	for (size_t i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* ch = *iter;
			if (ch == NULL || ch->GetType() != PC_TYPE)
				continue;
			if (ch->GetCampID() != GetCampID() || !IsMyArea(ch, 18))
				continue;
			CCharacterMgr::GetObj()->SendMsg(NULL, ch, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
	}
	return true;
}

#pragma pack(push, 1)
struct PACKET_ZI_ADD_MEMBER_TO_GROUP2_INFO  // the group member the inter server sends (CM_ADD_MEMBER_TO_GROUP's data)
{
	short PacketType;
	unsigned long receiverAID;
	unsigned long AID;
	unsigned long role;
	unsigned char state;
	short level;
	short job;
	char groupName[24];
	char characterName[24];
	char mapName[16];
	unsigned char ItemPickupRule;
	unsigned char ItemDivisionRule;
};
#pragma pack(pop)

// OFFSET: 0x00491C23
// FUNCTION: fn_04121
void CPC::OnCM_ADD_MEMBER_TO_GROUP(int in_Length, int in_Data)
{
	PACKET_ZI_ADD_MEMBER_TO_GROUP2_INFO* info = (PACKET_ZI_ADD_MEMBER_TO_GROUP2_INFO*)in_Data;
#pragma pack(push, 1)
	struct PACKET_ZC_ADD_MEMBER_TO_GROUP2
	{
		short PacketType;
		unsigned long AID;
		unsigned long role;
		short job;
		short level;
		short xPos;
		short yPos;
		unsigned char state;
		char groupName[24];
		char characterName[24];
		char mapName[16];
		unsigned char ItemPickupRule;
		unsigned char ItemDivisionRule;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0xa43;
	packet.AID = info->AID;
	packet.role = info->role;
	packet.state = info->state;
	packet.job = info->job;
	packet.level = info->level;
	packet.xPos = 0;
	packet.yPos = 0;
	packet.ItemPickupRule = info->ItemPickupRule;
	packet.ItemDivisionRule = info->ItemDivisionRule;
	memcpy_s(packet.groupName, sizeof(packet.groupName), info->groupName, 24);
	memcpy_s(packet.characterName, sizeof(packet.characterName), info->characterName, 24);
	memcpy_s(packet.mapName, sizeof(packet.mapName), info->mapName, 16);
	if (strncmp(info->mapName, m_characterInfo.mapName, 16) == 0)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(info->AID, PC_TYPE);
		if (member != NULL)
		{
			int xPos;
			int yPos;
			member->GetParameterValue(VAR_CURXPOS, xPos);
			member->GetParameterValue(VAR_CURYPOS, yPos);
			packet.xPos = (short)xPos;
			packet.yPos = (short)yPos;
			if (m_characterInfo.GroupID != 0)
				NotifyPositionPartyEachOther(member, xPos, yPos);
		}
	}
	m_characterInfo.PartyItemPickupRule = info->ItemPickupRule;
	m_characterInfo.PartyItemDivisionRule = info->ItemDivisionRule;
	if (m_characterInfo.accountID == info->AID)
	{
		if (info->role == 0)
			m_characterInfo.isGroupMaster = 1;
		else
			m_characterInfo.isGroupMaster = 0;
	}
	if (info->state == 0)
		AddGroupMember(info->AID);
	else
		DeleteGroupMember(info->AID);
	ForceSend(sizeof(packet), (char*)&packet);

	int level = m_pcSkill.GetSkillLevel(SKID_MB_FIGHTING, 0);
	if (level != 0)
	{
		int count = GetPartyMemberCountInMyMap();
		ResetStatusAmount(SKID_MB_FIGHTING, 0);
		OnChangeStatusAmount(SKID_MB_FIGHTING, VAR_BASICAVOIDANCE, 9999, count * level);
	}
}

// OFFSET: 0x00490423
// FUNCTION: fn_04099
void CPC::NotifyLevelToParty()
{
	if (m_characterInfo.GroupID == 0)
		return;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		short job;
		short level;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0xabd;
	packet.AID = m_characterInfo.accountID;
	packet.job = m_characterInfo.job;
	packet.level = (short)m_characterInfo.clevel;
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE);
		if (member != NULL)
			member->Send(sizeof(packet), (const char*)&packet);
	}
}

// 0x49c8ba: the new member's place goes to this player, this player's place to the new member
// OFFSET: 0x0049C8BA
// FUNCTION: fn_04245
void CPC::NotifyPositionPartyEachOther(CCharacter* in_cpMember, int in_xPos, int in_yPos)
{
	if (in_cpMember == NULL)
		return;
	int mapID = 0;
	unsigned long AID = in_cpMember->GetAccountID();
	in_cpMember->GetParameterValue(VAR_MAPID, mapID);
	if (m_characterInfo.mapID != mapID || AID == m_characterInfo.accountID)
		return;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		short xPos;
		short yPos;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_POSITION_TO_GROUPM;
	packet.AID = AID;
	packet.xPos = (short)in_xPos;
	packet.yPos = (short)in_yPos;
	Send(sizeof(packet), (char*)&packet);
	packet.AID = m_characterInfo.accountID;
	packet.xPos = (short)m_pathInfo.m_moveInfo.xPos;
	packet.yPos = (short)m_pathInfo.m_moveInfo.yPos;
	static_cast<CPC*>(in_cpMember)->ForceSend(sizeof(packet), (char*)&packet);
}
// OFFSET: 0x0048A5F5
// FUNCTION: fn_03951
int CPC::GetPartyMemberCountInMyMap() const
{
	int count = 0;
	for (std::list<unsigned long>::const_iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == m_characterInfo.accountID)
		{
			++count;
			continue;
		}
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE);
		if (member != NULL)
		{
			int mapID = 0;
			member->GetParameterValue(VAR_MAPID, mapID);
			if (member->GetState() != CHARACTER_STATE_DEAD && m_characterInfo.mapID == mapID)
				++count;
		}
	}
	return count;
}

// OFFSET: 0x0049F291
// FUNCTION: fn_04318
void CPC::SetCoupleInfo(unsigned long in_HusbandGID, unsigned long in_WifeGID, const char* in_HusbandName,
	const char* in_WifeName, const SYSTEMTIME& in_WeddingTime, bool in_isNew)
{
	m_marriageInfo.bMarried = 1;
	if (in_HusbandGID == GetCharacterID())  // ASB7: 0x49f2b3
	{
		if (in_WifeName != NULL && strlen(in_WifeName) != 0)
			SetPartnerInfo(in_WifeGID, in_WifeName);
	}
	else
	{
		if (in_HusbandName != NULL && strlen(in_HusbandName) != 0)
			SetPartnerInfo(in_HusbandGID, in_HusbandName);
	}

	if (in_isNew)
	{
		SetEffectStateTimeInfo(3600000, 0x1000);
		return;
	}
	if (!(GetEffectState() & EFFECTSTATE_MARRIED))
		return;
	SYSTEMTIME now;
	GetLocalTime(&now);
	FILETIME weddingTime;
	FILETIME currentTime;
	SystemTimeToFileTime(&in_WeddingTime, &weddingTime);
	SystemTimeToFileTime(&now, &currentTime);
	__int64 elapsed = (((__int64)currentTime.dwHighDateTime << 32) + currentTime.dwLowDateTime)
		- (((__int64)weddingTime.dwHighDateTime << 32) + weddingTime.dwLowDateTime);
	__int64 minutes = elapsed / 600000000;
	if (minutes < 60)
		SetEffectStateTimeInfo((unsigned long)(60 - minutes) * 60000, 0x1000);
	else
		ResetEffectState(EFFECTSTATE_MARRIED);
}

// OFFSET: 0x0049F78C
// FUNCTION: fn_04322
void CPC::SetFamilyInfo(int in_Index, unsigned long in_FatherGID, unsigned long in_MotherGID, unsigned long in_BabyGID,
	const char* in_FatherName, const char* in_MotherName, const char* in_BabyName , SYSTEMTIME in_BabyTime)
{
	m_familyInfo.familyIndex = in_Index;
	if (in_FatherGID != 0)
	{
		m_familyInfo.father = in_FatherGID;
		memcpy_s(m_familyInfo.fatherName, 24, in_FatherName, 24);
	}
	if (in_MotherGID != 0)
	{
		m_familyInfo.mother = in_MotherGID;
		memcpy_s(m_familyInfo.motherName, 24, in_MotherName, 24);
	}
	if (in_BabyGID != 0)
	{
		m_familyInfo.baby = in_BabyGID;
		memcpy_s(m_familyInfo.babyName, 24, in_BabyName, 24);
	}
	if (m_characterInfo.characterID != in_BabyGID)
		m_familyInfo.bMarried = 1;
	m_familyInfo.babyTime = in_BabyTime;
}


// OFFSET: 0x004899A5
// FUNCTION: fn_03947
void CPC::GetPKInfo()
{
	if (!IsSetting(2))
		return;
	InstanceCPKInfoMgr()->GetPKInfo(GetCharacterID(), m_PKInfo);
	// PKInfo::KilledTime: when the killer mark expires
	if (m_PKInfo.KilledTime.dwHighDateTime != 0 || m_PKInfo.KilledTime.dwLowDateTime != 0)
	{
		SYSTEMTIME now;
		GetLocalTime(&now);
		FILETIME currentTime;
		SystemTimeToFileTime(&now, &currentTime);
		__int64 remain = (((__int64)m_PKInfo.KilledTime.dwHighDateTime << 32) + m_PKInfo.KilledTime.dwLowDateTime)
			- (((__int64)currentTime.dwHighDateTime << 32) + currentTime.dwLowDateTime);
		if (remain < 0)
			memset(&m_PKInfo.KilledTime, 0, sizeof(FILETIME));
		else
			m_PKInfo.expireTimeCheck = timeGetTime() + (unsigned long)(remain / 10000);
	}
	m_PKInfo.noPointTime += timeGetTime();
	m_PKInfo.lastCheckTime = timeGetTime();
	SetKillerSystem();
	NotifyPKInfo();
}

// OFFSET: 0x0048FD9D
// FUNCTION: fn_04084
int CPC::MyPartyJobCheck()
{
	std::map<short, int> jobCount;
	jobCount.insert(std::make_pair(GetCategorySecondJob(m_characterInfo.job), 1));
	std::map<short, int>::iterator found;
	std::list<unsigned long>::iterator iter = m_groupMember.begin();
	while (iter != m_groupMember.end())
	{
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE));
		if (member == NULL)
			return 2;
		int category = GetCategorySecondJob(member->m_characterInfo.job);
		found = jobCount.find((short)category);
		if (found != jobCount.end())
			++found->second;
		else
			jobCount.insert(std::make_pair(GetCategorySecondJob(member->m_characterInfo.job), 1));
		++iter;
	}
	found = jobCount.begin();
	while (found != jobCount.begin())  // base compares with begin(): never runs, so never 1
	{
		if (found->second > 1)
			return 1;
		++found;
	}
	return 0;
}

// OFFSET: 0x00496BE5
// FUNCTION: fn_04175
void CPC::OnMakeCouple(unsigned long in_GID)
{
	CPC* husband;
	CPC* wife;
	if (m_characterInfo.sex == 0)
	{
		husband = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
		wife = this;
	}
	else
	{
		husband = this;
		wife = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	}
	if (husband == NULL || wife == NULL)
		return;
	if (husband->m_marriageInfo.bMarried != 0 || wife->m_marriageInfo.bMarried != 0)
		return;
	if (::IsBaby(husband->m_characterInfo.job) || ::IsBaby(wife->m_characterInfo.job))
		return;
	UpdateAchievement(husband, ACHEVENT_MARRY, 1);  // 0x496c83: before the database has the couple
	UpdateAchievement(wife, ACHEVENT_MARRY, 1);

	CInsertCoupleADBWork* work = new (std::nothrow) CInsertCoupleADBWork(GetAccountID(), husband->GetCharacterID(),
		wife->GetCharacterID());
	if (work == NULL)
		return;
	if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
	else
		delete work;
}

static inline bool IsHighJob(unsigned short in_Job)  // name ours
{
	return in_Job >= JT_NOVICE_H && in_Job <= JT_DANCER_H;
}

// OFFSET: 0x00496E2F
// FUNCTION: fn_04177
void CPC::OnMakeFamily(unsigned long in_FatherGID, unsigned long in_MotherGID)
{
	CPC* father = g_characterMgr.FindPCByGID(in_FatherGID);
	CPC* mother = g_characterMgr.FindPCByGID(in_MotherGID);
	const unsigned short job = m_characterInfo.job;
	if (m_characterInfo.clevel > 50 || IsHighJob(job))
		return;
	if (father == NULL || mother == NULL)
		return;
	if (m_groupMember.size() != 3)
		return;
	if (!IsMyPartyMember(father->GetAccountID()) || !IsMyPartyMember(mother->GetAccountID()))
		return;
	if (father->m_familyInfo.familyIndex != 0 || mother->m_familyInfo.familyIndex != 0 || m_familyInfo.familyIndex != 0)
		return;
	if (::IsBaby(father->m_characterInfo.job) || ::IsBaby(mother->m_characterInfo.job))
		return;
	if (father->m_characterInfo.clevel < 70 || mother->m_characterInfo.clevel < 70)
		return;
	if (father->m_marriageInfo.bMarried == 0 || mother->m_marriageInfo.bMarried == 0)
		return;
	if (father->m_marriageInfo.partnerGID != in_MotherGID || mother->m_marriageInfo.partnerGID != in_FatherGID)
		return;

	CInsertFamilyADBWork* work = new (std::nothrow) CInsertFamilyADBWork(GetAccountID(), in_FatherGID, in_MotherGID,
		GetCharacterID());
	if (work == NULL)
		return;
	if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
	{
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		UpdateAchievement(father, ACHEVENT_ADOPT, 1);  // 0x497017
		UpdateAchievement(mother, ACHEVENT_ADOPT, 1);
		UpdateAchievement(this, ACHEVENT_GET_PARENTS, 1);
	}
	else
		delete work;
}

// the cooking success ranges by mastery grade (linker/CIL.obj, ZoneProcess.cpp; the base build's values)
short g_cmTBL[25][2] = {
	{ 6, 30 }, { 7, 30 }, { 8, 30 }, { 9, 30 }, { 10, 30 }, { 11, 35 }, { 12, 35 }, { 13, 35 }, { 14, 35 }, { 15, 35 },
	{ 16, 40 }, { 17, 40 }, { 18, 40 }, { 19, 40 }, { 20, 40 }, { 21, 45 }, { 22, 45 }, { 23, 45 }, { 24, 45 }, { 25, 45 },
	{ 26, 50 }, { 27, 50 }, { 28, 50 }, { 29, 50 }, { 30, 50 },
};
short g_cmDeltaTBL[5][2] = { { 5, -1 }, { 10, -5 }, { 20, -10 }, { 40, -20 }, { 80, -40 } };
  // the mastery a success or a failure gives

// OFFSET: 0x0048EE8B
// FUNCTION: fn_04062
int CPC::IsSucessCooking(short in_Level, short in_Count)
{
	unsigned short grade = (unsigned short)(m_characterInfo.cookMastery / 80);
	unsigned short success = (unsigned short)((GetDexValue() + 1) / 5 + (m_characterInfo.clevel + 1) / 5);
	success += (unsigned short)(GetServerRandom(g_cmTBL[(short)grade][0], g_cmTBL[(short)grade][1]) + m_cookSucc_Tool);
	unsigned short difficulty = (unsigned short)((101 - GetLukValue()) / 10 + in_Count * 5
		+ (GetServerRandom(1, 5) + in_Level * 4) - 1);
	if (GetServerRandom(0, 20000) % 100 < (short)success - (short)difficulty)
	{
		m_characterInfo.cookMastery += g_cmDeltaTBL[in_Level / 2][0];
		if (m_characterInfo.cookMastery > 1999)
			m_characterInfo.cookMastery = 1999;
		return 1;
	}
	m_characterInfo.cookMastery += g_cmDeltaTBL[in_Level / 2][1];
	if (m_characterInfo.cookMastery < 0)
		m_characterInfo.cookMastery = 0;
	return 0;
}

// OFFSET: 0x005052B4
// FUNCTION: fn_05735
void CPC::OnProcessEffectAttack(CCharacter* in_pAttacker, int in_Damage, int in_isMelee, int in_isSkill)
{
	if (m_mapRes != NULL)
		m_pcBattle.ProcessEffect_ATK(in_pAttacker, in_Damage, in_isMelee, in_isSkill, 0);
}

// OFFSET: 0x00480634
// FUNCTION: fn_03777
void CPC::AsyncLoadCart(bool in_bCartOn)  // the merchant's cart only: the Super Novice's skill 640 isn't asked for
{
	const int level = m_pcSkill.GetSkillLevel(SKID_MC_PUSHCART, 0);
	if (in_bCartOn)
		SetEffective(EFST_ON_PUSH_CART, 9999, 1, 0, 0, 0, 0);
	if (level <= 0)
		return;
	if (m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
	{
		if (GetErrorCount() < 4)
			m_pcitemInventoryMgr.NotifyItemInfo(1);
		return;
	}

	CLoadCartADBWork* work = CObjectRecycleMgr<CLoadCartADBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(GetAccountID(), GetCharacterID(), level);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
		{
			SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0, 0);
			return;
		}
		CObjectRecycleMgr<CLoadCartADBWork>::Instance()->Put(work);
	}
	AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x1d7d, 4, timeGetTime());
}

// OFFSET: 0x004931C2
// FUNCTION: fn_04134
void CPC::OnChangeStatusAmount(int in_SKID, unsigned short in_Type, unsigned long in_Time, int in_Amount)
{
	unsigned long endTime = 9999;
	if (in_Time != 9999)
		endTime = timeGetTime() + in_Time;
	typedef std::map<unsigned short, AmountValue> AMOUNTMAP;
	std::map<int, AMOUNTMAP>& statusEffInfo = m_statusEffInfo;
	std::map<int, AMOUNTMAP>::iterator iter = statusEffInfo.find(in_SKID);
	if (iter == statusEffInfo.end())
	{
		AMOUNTMAP amounts;
		const AmountValue value(endTime, in_Amount);
		amounts.insert(std::pair<unsigned short, AmountValue>(in_Type, value));
		statusEffInfo.insert(std::make_pair(in_SKID, amounts));
	}
	else
	{
		AMOUNTMAP& amounts = iter->second;
		AMOUNTMAP::iterator found = amounts.find(in_Type);
		if (found == amounts.end())
		{
			const AmountValue value(endTime, in_Amount);
			amounts.insert(std::pair<unsigned short, AmountValue>(in_Type, value));
		}
		else
		{
			if (abs(in_Amount) < abs(found->second.resetAmount))
				return;
			switch (in_Type)
			{
			case VAR_STR: m_characterInfo.StrAmount -= (short)found->second.resetAmount; break;
			case VAR_AGI: m_characterInfo.AgiAmount -= (short)found->second.resetAmount; break;
			case VAR_VIT: m_characterInfo.VitAmount -= (short)found->second.resetAmount; break;
			case VAR_INT: m_characterInfo.IntAmount -= (short)found->second.resetAmount; break;
			case VAR_DEX: m_characterInfo.DexAmount -= (short)found->second.resetAmount; break;
			case VAR_LUK: m_characterInfo.LukAmount -= (short)found->second.resetAmount; break;
			case 41: m_characterInfo.extAttPower -= found->second.resetAmount; break;
			case 46: m_pcBattle.m_optionInfo.plusStatusDEF -= (short)found->second.resetAmount; break;
			case 47: m_characterInfo.extMagicDefPower -= found->second.resetAmount; break;
			case 52: m_characterInfo.criPercent -= found->second.resetAmount; break;
			case 165: m_characterInfo.extDodgePercent -= found->second.resetAmount; break;
			case 166: m_characterInfo.hitPercent -= found->second.resetAmount; break;
			case 167: UpdateParameterValue(VAR_PLUSASPDPERCENT, -found->second.resetAmount); break;  // 0x4933ce
			}
			found->second.time = endTime;
			found->second.resetAmount = in_Amount;
		}
	}
	NotifyStatusAmount(in_Type, in_Amount);
}


// OFFSET: 0x004A003D
// FUNCTION: fn_04335
void CPC::SetPVPRanking(int in_Ranking)
{
	if (m_pvpRanking == 1)
	{
		if (in_Ranking == 1 || m_pvpFGStratTime == 0)
			return;
		PVPSCORE_INFO info;
		info.AID = GetAccountID();
		info.GID = m_characterInfo.characterID;
		strncpy(info.MapName, m_characterInfo.mapName, sizeof(info.MapName));
		info.WinTime = (timeGetTime() - m_pvpFGStratTime) / 1000;
		InstanceCPvPScoreDB()->Update(&info);
		m_pvpFGStratTime = 0;
	}
	else if (in_Ranking == 1)
	{
		m_pvpFGStratTime = timeGetTime();
	}
	m_pvpRanking = in_Ranking;
}

// OFFSET: 0x004902F9
// FUNCTION: fn_04095
void CPC::NotifyHpToParty(unsigned long in_AID, int in_HP, int in_MaxHP) const
{
	if (m_characterInfo.GroupID == 0)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_HP_TO_GROUPM_R2
	{
		short PacketType;
		unsigned long AID;
		int hp;
		int maxhp;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_HP_TO_GROUPM_R2;
	packet.AID = in_AID;
	packet.hp = in_HP;
	packet.maxhp = in_MaxHP;
	for (std::list<unsigned long>::const_iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == packet.AID)
			continue;
		CCharacterMgr::GetObj()->SendMsg(const_cast<CPC*>(this), *iter, CM_NOTIFY_HP_PARTY, sizeof(packet), (int)&packet,
			m_characterInfo.GroupID, MSGpar::CVar());
	}
}

// OFFSET: 0x0049056C
// FUNCTION: fn_04102
void CPC::NotifyPositionToParty(short in_xPos, short in_yPos)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_POSITION_TO_GROUPM
	{
		short PacketType;
		unsigned long AID;
		short xPos;
		short yPos;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_POSITION_TO_GROUPM;
	packet.AID = m_characterInfo.accountID;
	packet.xPos = in_xPos;
	packet.yPos = in_yPos;
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == m_characterInfo.accountID)
			continue;
		CCharacterMgr::GetObj()->SendMsg(this, *iter, CM_NOTIFY_POSITION_PARTY, sizeof(packet), (int)&packet,
			m_characterInfo.mapID, MSGpar::CVar());
	}
}

// OFFSET: 0x0048687D
// FUNCTION: fn_03845
void CPC::DrainDamage(int in_Damage)
{
	if (GetEffective(EFST_BERSERK, 0) > 0)
		return;
	if (m_characterInfo.HPdrain[0] != 0 && GetServerRandom(0, 20000) % 100 < m_characterInfo.HPdrain[0])
		UpdateParameterValue(VAR_HP, m_characterInfo.HPdrain[1] * in_Damage / 100);
	if (m_characterInfo.SPdrain[0] != 0 && GetServerRandom(0, 20000) % 100 < m_characterInfo.SPdrain[0])
		UpdateParameterValue(VAR_SP, m_characterInfo.SPdrain[1] * in_Damage / 100);
	if (m_characterInfo.HPDrain_100 != 0)
		UpdateParameterValue(VAR_HP, m_characterInfo.HPDrain_100 * in_Damage / 100);
}

// OFFSET: 0x00481232
// FUNCTION: fn_03795
void CPC::CancelExchangeItem()
{
	if (m_exchangeItemInfo.AID == 0)
		return;
	CPC* other = m_neighborCache.FindPC(m_exchangeItemInfo.AID);
	if (other == NULL)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		m_exchangeItemInfo.isExchanging = false;
		return;
	}
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
	if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
		CCharacterMgr::GetObj()->SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
	m_exchangeItemInfo.isExchanging = false;
	other->m_exchangeItemInfo.isExchanging = false;
}

// OFFSET: 0x004936AB
// FUNCTION: fn_04143
void CPC::OnCureFromAcolyte()
{
	int healthState = GetHealthState();
	if (GetEffective(EFST_PROPERTYUNDEAD, 0) != 0)
		return;
	if (healthState & HEALTHSTATE_SILENCE)
		ResetHealthState(4);
	if (healthState & HEALTHSTATE_CONFUSION)
		ResetHealthState(8);
	if (healthState & HEALTHSTATE_BLIND)
		ResetHealthState(16);
	if (GetEffective(EFST_SET_NUM_DEF, 0) > 0)
		ResetEffective(EFST_SET_NUM_DEF, 0);
	if (GetEffective(EFST_SET_NUM_MDEF, 0) > 0)
		ResetEffective(EFST_SET_NUM_MDEF, 0);
	ResetEffective(EFST_BITESCAR, 0);
}

// OFFSET: 0x0048D4C4
// FUNCTION: fn_04046
int CPC::IsPickable()
{
	if (GetEffective(EFST_NOACTION, 0) != 0 || GetEffective(EFST_CLOAKING, 0) != 0 || GetEffective(EFST_IMPOSSIBLEPICKUP, 0) != 0 || GetEffective(EFST_NOACTION_WAIT, 0) != 0
		|| GetEffective(EFST_CRYSTAL, 0) != 0)
		return 0;
	if (GetState() == CHARACTER_STATE_DEAD)
		return 0;
	int bodyState = m_characterPInfo.bodyState;
	if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE_ING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN)
		return 0;
	if (GetRoomID() != 0)
		return 0;
	if (m_pcSkill.m_spellCastingSKID != 0 || m_fvarb_ItemMoveBlock())
		return 0;
	return 1;
}

// OFFSET: 0x00484347
// FUNCTION: fn_03814
void CPC::CheckTouchNPCList()
{
	std::list<unsigned long>::iterator iter = m_touchNPCList.begin();
	while (iter != m_touchNPCList.end())
	{
		CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(*iter, NPC_TYPE);
		if (npc == NULL)
		{
			iter = m_touchNPCList.erase(iter);
			continue;
		}
		int xSize;
		int ySize;
		npc->GetParameterValue(VAR_NPCXSIZE, xSize);
		npc->GetParameterValue(VAR_NPCYSIZE, ySize);
		if (!m_pcClientUpdater.IsMyArea(npc, xSize, ySize))
		{
			iter = m_touchNPCList.erase(iter);
			continue;
		}
		++iter;
	}
}

// OFFSET: 0x004867B4
// FUNCTION: fn_03843
bool CPC::Divorce()
{
	if (m_marriageInfo.bMarried == 0)
		return false;
	CDeleteCoupleADBWork* work = new (std::nothrow) CDeleteCoupleADBWork(GetAccountID(), GetCharacterID());
	if (work != NULL)
	{
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
			SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		else
			delete work;
	}
	return true;
}

// OFFSET: 0x0048FFDC
// FUNCTION: fn_04090
void CPC::NotifyDivorce(unsigned long in_GID, char* in_Name)
{
	if (strlen(in_Name) == 0)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_DIVORCE
	{
		short PacketType;
		char name[24];
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_DIVORCE;
	memcpy_s(packet.name, sizeof(packet.name), in_Name, 24);
	Send(sizeof(packet), (char*)&packet);
	if (GetEffectState() & EFFECTSTATE_MARRIED)
		ResetEffectState(EFFECTSTATE_MARRIED);
}

// OFFSET: 0x00494065
// FUNCTION: fn_04148
void CPC::OnDeleteCoupleAfter()
{
	CPC* partner = CCharacterMgr::GetObj()->FindPCByGID(m_marriageInfo.partnerGID);
	if (partner != NULL)
	{
		DeleteMarriagering();
		NotifyDivorce(partner->GetCharacterID(), partner->m_characterInfo.characterName);
		partner->DeleteMarriagering();
		partner->NotifyDivorce(GetCharacterID(), m_characterInfo.characterName);
	}
	else
	{
#pragma pack(push, 1)
	struct PACKET_ZI_DIVORCE
	{
		short PacketType;
		unsigned long GID;
		char name[24];
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZI_DIVORCE;
	packet.GID = m_marriageInfo.partnerGID;
	memcpy_s(packet.name, sizeof(packet.name), m_marriageInfo.partnerName, 24);
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
	DeleteMarriagering();
	NotifyDivorce(m_marriageInfo.partnerGID, m_marriageInfo.partnerName);
	}
}

// OFFSET: 0x0048D99B
// FUNCTION: fn_04052
int CPC::IsShareEnable()
{
	int level = 0;
	int minLevel = 200;
	int maxLevel = 0;
	bool isMember = false;
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		if (*iter == m_characterInfo.accountID)
		{
			isMember = true;
			break;
		}
	}
	if (!isMember)
		AddGroupMember(m_characterInfo.accountID);
	if (m_familyInfo.expOption == 1)
		return 1;
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		CCharacter* member = g_characterMgr.FindCharacter(*iter, PC_TYPE);
		if (member == NULL)
			continue;
		member->GetParameterValue(VAR_CLEVEL, level);
		if (level > maxLevel)
			maxLevel = level;
		if (level < minLevel)
			minLevel = level;
	}
	return maxLevel - minLevel <= 15;
}

// OFFSET: 0x0049F09D
// FUNCTION: fn_04314
void CPC::SetBattleFieldInfo(char in_CampID, short in_xPos, short in_yPos, bool in_bSave)
{
	m_battleFieldInfo.campID = in_CampID;
	m_battleFieldInfo.xPos1 = in_xPos;
	m_battleFieldInfo.yPos1 = in_yPos;
	if (in_bSave != true)
		return;
	CSaveBattleFieldADBWork* work = new CSaveBattleFieldADBWork(m_characterInfo.accountID, m_characterInfo.characterID,
		m_battleFieldInfo.campID, m_battleFieldInfo.xPos1, m_battleFieldInfo.yPos1);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work) && work != NULL)
		delete work;
}

// OFFSET: 0x00480DAA
// FUNCTION: fn_03788
void CPC::AsyncSaveStore(bool in_bAfterCloseStore)
{
	if (!m_pcitemInventoryMgr.IsStoreOpen())
		return;
	if (m_isGuildStoreOpen == true)
		return;
	CSaveStoreADBWork* work = CObjectRecycleMgr<CSaveStoreADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), GetCharacterID(), in_bAfterCloseStore, m_pcitemInventoryMgr.m_storeItem.GetStoreNumber());
	m_pcitemInventoryMgr.GetStoreItemDBFormat(work->m_ItemDBFmtBuffer);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		CObjectRecycleMgr<CSaveStoreADBWork>::Instance()->Put(work);
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// OFFSET: 0x0048B48C
// FUNCTION: fn_03976
std::string CPC::GetStoreName()
{
	return m_pcitemInventoryMgr.GetStoreName();
}

// The storage's number and name come as arguments, too, but the function does not use them.
// OFFSET: 0x0048082B
// FUNCTION: fn_03779
void CPC::AsyncLoadStore(bool in_isSizeOnly, int in_StoreNumber, std::string in_StoreName)
{
	if (m_pcitemInventoryMgr.IsStoreOpen() == TRUE)
		return;
	if (GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_isGuildStoreOpen == true)
		return;
	if (IsMailWriting())
		return;
	if (m_isStylingShopOpen == true)
		return;
	if (m_isLapineBoxOpen == true)
		return;
	if (GetOpenWindows(OPENWINDOW_EXTEND_BODYITEM) > 0)
		return;
	m_StoreMaxItemSize = m_store.IsTakeOnly() ? 0 : m_PersonalInfo.MaxStoreCnt < 600 ? m_PersonalInfo.MaxStoreCnt : 600;  // 0x4808c0: nothing can be put in
	if (in_isSizeOnly)
		return;
	CLoadStoreADBWork* work = CObjectRecycleMgr<CLoadStoreADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), GetCharacterID(), m_pcitemInventoryMgr.m_storeItem.GetStoreNumber(), GetStoreName());
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		CObjectRecycleMgr<CLoadStoreADBWork>::Instance()->Put(work);
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// ASB6 0x45ad20
// OFFSET: 0x00480734
// FUNCTION: fn_03778
void CPC::AsyncLoadGuildStore()
{
	if (m_pcitemInventoryMgr.IsStoreOpen() == 1)
		return;
	if (m_isGuildStoreOpen == true)
		return;
	if (GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild == NULL)
		return;
	const int skLevel = guild->GetSkillLevel(SKID_GD_GUILD_STORAGE);
	m_StoreMaxItemSize = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_GUILD_STORAGE, SM_GETINFO_SKILL, skLevel, 0, 0, MSGpar::CVar());
	CLoadGuildStoreADBWork* work = CObjectRecycleMgr<CLoadGuildStoreADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), m_characterInfo.GuildID);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		CObjectRecycleMgr<CLoadGuildStoreADBWork>::Instance()->Put(work);
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// ASB6 0x45ae2d
// OFFSET: 0x00480C9D
// FUNCTION: fn_03787
void CPC::AsyncSaveGuildStore(bool in_bAfterCloseStore)
{
	if (m_pcitemInventoryMgr.IsStoreOpen() == 1)
		return;
	if (GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (!m_isGuildStoreOpen || !m_isGuildStoreUsable)
		return;
	CGuildStoreUpdateItemADBWork* work = CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), m_characterInfo.GuildID, m_characterInfo.characterID, in_bAfterCloseStore,
		GetInstantVar(CInstantVar::GUILDSTORE_CLOSE_TIMEOVER) != 0);
	SetInstantVar(CInstantVar::GUILDSTORE_CLOSE_TIMEOVER, 0);
	m_pcitemInventoryMgr.GetStoreItemDBFormat(work->m_ItemDBFmtBuffer);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>::Instance()->Put(work);
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// ASB6 0x45af06: in_Action 1 put in, 0 taken out
// OFFSET: 0x00480327
// FUNCTION: fn_03776
void CPC::WriteGuildStoreLog(IVItItem* in_pItem, int in_Action)
{
	if (m_pcitemInventoryMgr.IsStoreOpen() == 1)
		return;
	const bool isGuildStoreOpen = m_isGuildStoreOpen;
	if (isGuildStoreOpen == false)
		return;
	if (GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (GetGDID() <= 0)
		return;
	switch (in_pItem->GetType())
	{
	case INVENTORYITEMTYPE_NORMALITEM:
	{
		CITP* itp = g_itpMgr.GetITP(in_pItem->GetID());
		if (itp == NULL)
			return;
		CInsertGuildStorageLogADBWork* work = CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Get();
		if (work == NULL)
			return;
		const int itemType = itp->GetType();
		work->Init(GetAccountID(), GetCharacterID(), m_characterInfo.characterName, GetGDID(), in_pItem->GetID(), in_pItem->GetCount(),
			in_Action, 0, 0, in_pItem->IsIdentified(), itemType, in_pItem->m_slotInfo.info[0],
			in_pItem->m_slotInfo.info[1], in_pItem->m_slotInfo.info[2], in_pItem->m_slotInfo.info[3], 0);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Put(work);
			return;
		}
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		break;
	}
	case INVENTORYITEMTYPE_NORMALARROWITEM:
	{
		CITP* itp = g_itpMgr.GetITP(in_pItem->GetID());
		if (itp == NULL)
			return;
		CInsertGuildStorageLogADBWork* work = CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Get();
		if (work == NULL)
			return;
		const int itemType = itp->GetType();
		work->Init(GetAccountID(), GetCharacterID(), m_characterInfo.characterName, GetGDID(), in_pItem->GetID(), in_pItem->GetCount(),
			in_Action, 0, 0, in_pItem->IsIdentified(), itemType, in_pItem->m_slotInfo.info[0],
			in_pItem->m_slotInfo.info[1], in_pItem->m_slotInfo.info[2], in_pItem->m_slotInfo.info[3], 0);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Put(work);
			return;
		}
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		break;
	}
	case INVENTORYITEMTYPE_EQUIPITEM:
	{
		CITP* itp = g_itpMgr.GetITP(in_pItem->GetID());
		if (itp == NULL)
			return;
		CInsertGuildStorageLogADBWork* work = CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Get();
		if (work == NULL)
			return;
		const int itemType = itp->GetType();
		work->Init(GetAccountID(), GetCharacterID(), m_characterInfo.characterName, GetGDID(), in_pItem->GetID(), 1,
			in_Action, static_cast<const IVItEquipItem*>(in_pItem)->GetRefiningLevel(), in_pItem->GetUniqueIdentityNumV2(), in_pItem->IsIdentified(), itemType, in_pItem->m_slotInfo.info[0],
			in_pItem->m_slotInfo.info[1], in_pItem->m_slotInfo.info[2], in_pItem->m_slotInfo.info[3], 0);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Put(work);
			return;
		}
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		break;
	}
	case INVENTORYITEMTYPE_QUESTITEM:
	{
		CITP* itp = g_itpMgr.GetITP(in_pItem->GetID());
		if (itp == NULL)
			return;
		CInsertGuildStorageLogADBWork* work = CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Get();
		if (work == NULL)
			return;
		const int itemType = itp->GetType();
		work->Init(GetAccountID(), GetCharacterID(), m_characterInfo.characterName, GetGDID(), in_pItem->GetID(), in_pItem->GetCount(),
			in_Action, 0, 0, in_pItem->IsIdentified(), itemType, in_pItem->m_slotInfo.info[0],
			in_pItem->m_slotInfo.info[1], in_pItem->m_slotInfo.info[2], in_pItem->m_slotInfo.info[3], 0);
		if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		{
			CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Put(work);
			return;
		}
		SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
		break;
	}
	default:
		return;
	}
}

// FOLDED: fn_01349
void CPC::WritePlayerLog(const char*, const char*)
{
}

// ASB6 0x45b218
// OFFSET: 0x0049C57B
// FUNCTION: fn_04233
void CPC::ReqGuildStoreLog(int in_Param2)
{
	if (GetGDID() <= 0)
		return;
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(GetGDID());
	if (guild == NULL)
		return;
	if (guild->GetSkillLevel(SKID_GD_GUILD_STORAGE) == 0)
		return;
	CSelectGuildStorageLogADBWork* work = CObjectRecycleMgr<CSelectGuildStorageLogADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), GetGDID(), in_Param2);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		CObjectRecycleMgr<CSelectGuildStorageLogADBWork>::Instance()->Put(work);
		return;
	}
	SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// ASB6 0x45b2c7: saves and closes the guild storage and tells the inter server, which lets the next member in. ASB7
// (0x4848d8) tells it when the storage is saved: NAsyncDBMgr::ProcessDBWork_SAVE_GUILDSTORE.
// OFFSET: 0x004848D8
// FUNCTION: fn_03820
void CPC::CloseGuildStore(bool in_bTimeOver)
{
	if (!m_isGuildStoreOpen)
		return;
	SetInstantVar(CInstantVar::GUILDSTORE_CLOSE_TIMEOVER, in_bTimeOver);
	m_pcitemInventoryMgr.CloseStore();
}

// OFFSET: 0x0049C31B
// FUNCTION: fn_04231
void CPC::OnWarpPositionRemember(int in_Par1, int in_Par2, int in_Par3)
{
#pragma pack(push, 1)
	struct PACKET_ZC_ACK_REMEMBER_WARPPOINT
	{
		short PacketType;
		unsigned char errorCode;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_ACK_REMEMBER_WARPPOINT;
	const short warpPortalLevel = m_pcSkill.GetSkillLevel(SKID_AL_WARP, 0);
	if (warpPortalLevel == -1)
	{
		packet.errorCode = 2;
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_mapRes == NULL)
		return;
	if (!m_mapRes->IsValidPosition(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 15536, "Warp Position Fail");
		return;
	}
	std::vector<CNPC*> warps = CCharacterMgr::GetObj()->GetWarpNpcList(m_mapRes);
	const int xPos = m_pathInfo.m_moveInfo.xPos;
	const int yPos = m_pathInfo.m_moveInfo.yPos;
	for (std::vector<CNPC*>::iterator it = warps.begin(); it != warps.end(); ++it)
	{
		CNPC* npc = *it;
		if (abs(npc->m_pathInfo.m_moveInfo.xPos - xPos) <= npc->m_characterInfo.xSize
			&& abs(npc->m_pathInfo.m_moveInfo.yPos - yPos) <= npc->m_characterInfo.ySize)
		{
			packet.errorCode = 3;  // on a warp
			Send(sizeof(packet), (char*)&packet);
			return;
		}
	}
	m_pcSkill.PushWarpPosition((short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos,
		m_characterInfo.mapName);
}

// OFFSET: 0x0049E66F
// FUNCTION: fn_04285
void CPC::SelectDealType(unsigned long in_NPCAID, unsigned char in_Type)
{
	if (in_Type == 0)
		CCharacterMgr::GetObj()->SendMsg(this, in_NPCAID, CM_PURCHASE_ITEM, 0, 0, 0, MSGpar::CVar());
	else if (in_Type == 1)
		m_pcitemInventoryMgr.NotifyMySellableItem();
	else  // 0x49e6a7
	{
		ResetEffective(EFST_NOACTION, 0);
		m_isTraderOpen = 0;
	}
}

// OFFSET: 0x0049EF15
// FUNCTION: fn_04310
void CPC::ServerMove()
{
	int SID = CMapInfoMgr::GetObj()->GetServerID(m_characterInfo.targetMapName);
	if (SID == -1)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 22583, 4, timeGetTime());
		return;
	}
	m_pcBattle.Mercenary_Release(true);
#pragma pack(push, 1)
	struct PACKET_ZC_NPCACK_SERVERMOVE
	{
		short PacketType;
		char mapName[16];
		short xPos;
		short yPos;
		unsigned long ip;
		short port;
	} packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NPCACK_SERVERMOVE;
	memcpy_s(packet.mapName, sizeof(packet.mapName), m_characterInfo.targetMapName, 16);
	packet.xPos = m_characterInfo.targetxPos;
	packet.yPos = m_characterInfo.targetyPos;
	packet.ip = g_serverInfo.GetServerIPAddr(SID);
	packet.port = (short)g_serverInfo.GetServerPort(SID);
	ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00491F99
// FUNCTION: fn_04125
void CPC::OnCM_WARP_BETWEENSERVER()
{
	int SID = CMapInfoMgr::GetObj()->GetServerID(m_characterInfo.targetMapName);
	if (SID == -1)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 5367, 4, timeGetTime());
		return;
	}
	m_pcBattle.Mercenary_Release(true);
#pragma pack(push, 1)
	struct PACKET_ZC_NPCACK_SERVERMOVE
	{
		short PacketType;
		char mapName[16];
		short xPos;
		short yPos;
		unsigned long ip;
		short port;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NPCACK_SERVERMOVE;
	memcpy_s(packet.mapName, sizeof(packet.mapName), m_characterInfo.targetMapName, 16);
	packet.xPos = m_characterInfo.targetxPos;
	packet.yPos = m_characterInfo.targetyPos;
	packet.ip = g_serverInfo.GetServerIPAddr(SID);
	packet.port = (short)g_serverInfo.GetServerPort(SID);
	ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00492060
// FUNCTION: fn_04126
void CPC::OnCZ_REQ_RANDOM_COMBINE_ITEM(int in_Length, const char* in_pPacket)
{
	const int itemsLength = in_Length - (int)sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM);
	if (itemsLength % (int)sizeof(RANDOM_COMBINE_ITEM) != 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8d23, 4, timeGetTime());
		return;
	}

	const RANDOM_COMBINE_ITEM* sourceItem = (const RANDOM_COMBINE_ITEM*)(in_pPacket + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	const RANDOM_COMBINE_ITEM* consumeItem = sourceItem;
	const int itemCount = itemsLength / (int)sizeof(RANDOM_COMBINE_ITEM);
	if (itemCount == 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8d2e, 4, timeGetTime());
		return;
	}

	PACKET_ZC_ACK_LAPINE ackPacket = { 0xa50, 0 };
	const int boxITID = ((const PACKET_CZ_REQ_RANDOM_COMBINE_ITEM*)in_pPacket)->boxITID;
	if (GetOtherOpenWindows(OPENWINDOW_LAPINEBOX) != 0)
	{
		ackPacket.result = 1;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}

	IVItItem* const box = m_pcitemInventoryMgr.SearchItemByID(BODY, boxITID);
	if (box == NULL)
	{
		ackPacket.result = 2;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	if (itemCount != (int)CLapineDdukddakBoxMgr::GetObj()->GetNeedCount(boxITID))
	{
		ackPacket.result = 8;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}

	for (int i = 0; i < itemCount; ++i, ++sourceItem)
	{
		const unsigned short index = sourceItem->index;
		const unsigned short count = sourceItem->count;
		IVItItem* const item = m_pcitemInventoryMgr.SearchItem(BODY, index);
		if (item == NULL || item->GetCount() <= 0)
		{
			ackPacket.result = 3;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
		const int error = CLapineDdukddakBoxMgr::GetObj()->CheckSourceItem(boxITID, item->m_ID, count);
		if (error != 0)
		{
			ackPacket.result = (short)error;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
		if (!item->m_isIdentified)
		{
			ackPacket.result = 4;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
		if (item->GetCount() < count || m_pcitemInventoryMgr.IsSwapEquipItem(index, true))
		{
			ackPacket.result = 5;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
		const unsigned short needRefine = CLapineDdukddakBoxMgr::GetObj()->GetNeedRefine(boxITID);
		if (needRefine != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && needRefine > item->GetRefiningLevel())
		{
			ackPacket.result = 9;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
	}

	const int maxItemSize = GetBodyMaxItemSize();
	if (maxItemSize <= m_pcitemInventoryMgr.GetBodyItemSize())
	{
		PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0x624, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	const int maxWeight = GetBodyMaxItemWeight() > 1 ? GetBodyMaxItemWeight() : 1;
	if (m_pcitemInventoryMgr.GetBodyItemWeight() * 100 / maxWeight >= 80)
	{
		PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xb68, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}

	const CLapineDdukddakBoxMgr::PICK_RESULT pick = CLapineDdukddakBoxMgr::GetObj()->PickResult(boxITID);
	const int newITID = std::get<0>(pick);
	const int newCount = std::get<1>(pick);
	const unsigned short refiningLevel = std::get<2>(pick);
	if (newITID == 0)
	{
		ackPacket.result = 10;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}

	{
		std::vector<CImitationInventory::lcItem> newItems;
		CImitationInventory::lcItem imitationItem = { 0 };
		imitationItem.ITID = newITID;
		imitationItem.Count = newCount;
		const int inventoryType = g_itpMgr.GetInventoryItemType(newITID);
		if (inventoryType == 3 || inventoryType == 8)
			imitationItem.UniqueID = CUIDGenerator::GetObj()->Get();
		newItems.push_back(imitationItem);
		const int maxCount = m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
		switch (CImitationInventory(m_pcitemInventoryMgr, GetBodyMaxItemWeight(), maxCount, newItems).GetResult())
		{
		case CImitationInventory::RESULT_OK:
			break;
		case CImitationInventory::RESULT_WEIGHT:
			{
				PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xa4e, 0xff };
				Send(sizeof(packet), (char*)&packet);
			}
		case CImitationInventory::RESULT_PLACE:
		case CImitationInventory::RESULT_RUNE_COUNT:
		case CImitationInventory::RESULT_COUNT:
			{
				PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xa4d, 0xff };
				Send(sizeof(packet), (char*)&packet);
			}
		default:
			return;
		}
	}

	for (int i = 0; i < itemCount; ++i, ++consumeItem)
	{
		const unsigned short index = consumeItem->index;
		const unsigned short count = consumeItem->count;
		IVItItem* const item = m_pcitemInventoryMgr.SearchItem(BODY, index);
		if (item == NULL)
		{
			ackPacket.result = 3;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
		ConsumeItem(0, count, item, 8);
		AEGIS_ADDITEMLOG(0x3b, this, NULL, item, 0, count, 0, "", 0);
	}
	ConsumeItem(0, 1, box, 0);
	AEGIS_ADDITEMLOG(0x3b, this, NULL, box, 0, 1, 0, "", 0);

	CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(newITID, 1);
	if (newItem.get() == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8e33,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM AllocInventoryItem error AID=%d GID=%d ITID=%d", GetAccountID(), GetCharacterID(), newITID);
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8e34, 4, timeGetTime());
		return;
	}
	const int newItemType = newItem->GetType();
	if (newItemType == 3 || newItemType == 8)
		newItem->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	newItem->m_isIdentified = true;
	newItem->m_count = (short)newCount;

	IVItItem* const added = m_pcitemInventoryMgr.Add(newItem, 0, 0, 0, 0);
	if (added == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8e5a,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM m_pcitemInventoryMgr.Add error AID=%d GID=%d ITID=%d", GetAccountID(), GetCharacterID(), newITID);
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8e5b, 4, timeGetTime());
		return;
	}
	if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		if (refiningLevel != 0)
			((IVItEquipItem*)added)->m_refiningLevel = (unsigned char)refiningLevel;
		const std::string optionGroup = CLapineDdukddakBoxMgr::GetObj()->GetOptionGroup(boxITID);
		if (optionGroup.size() > 0)
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(optionGroup);
			if (option.m_bOK == true)
				added->SetRandomOption(option.m_Option);
		}
	}
	m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);
	m_pcitemInventoryMgr.RefreshItemWeight();
	AEGIS_ADDITEMLOG(0x3a, this, NULL, added, 0, added->GetCount(), 0, "", 0);
	Send(sizeof(ackPacket), (char*)&ackPacket);
}

// OFFSET: 0x0049284E
// FUNCTION: fn_04127
void CPC::OnLapineUpgrade(int in_Length, const char* in_pPacket)
{
	const PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM* const request = (const PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM*)in_pPacket;
	const int boxITID = request->boxITID;
	const unsigned short index = request->index;
	PACKET_ZC_ACK_LAPINE ackPacket = { 0xab7, 0 };
	if (GetOtherOpenWindows(0x80000) != 0)
	{
		ackPacket.result = 1;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	const int maxWeight = GetBodyMaxItemWeight() > 1 ? GetBodyMaxItemWeight() : 1;
	if (m_pcitemInventoryMgr.GetBodyItemWeight() * 100 / maxWeight >= 80)
	{
		PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xb68, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}

	IVItItem* const box = m_pcitemInventoryMgr.SearchItemByID(BODY, boxITID);
	if (box == NULL)
	{
		ackPacket.result = 2;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	IVItItem* const item = m_pcitemInventoryMgr.SearchItem(BODY, index);
	if (item == NULL)
	{
		ackPacket.result = 3;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
	{
		ackPacket.result = 5;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	const unsigned short refiningLevel = item->GetRefiningLevel();
	const unsigned short needRefine = CLapineUpgradeBoxMgr::GetObj()->GetNeedRefine(boxITID);
	if (refiningLevel < needRefine)
	{
		ackPacket.result = 8;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	const unsigned short optionCount = item->GetRandomOptionCount();
	const unsigned short needOptionCount = CLapineUpgradeBoxMgr::GetObj()->GetNeedOptionCount(boxITID);
	if (optionCount < needOptionCount)
	{
		ackPacket.result = 9;
		Send(sizeof(ackPacket), (char*)&ackPacket);
		return;
	}
	if (CLapineUpgradeBoxMgr::GetObj()->IsNoCard(boxITID) == true)
	{
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp != NULL)
		{
			for (int slot = 3; slot + 1 > itp->GetMaxSlot(); --slot)
			{
				if (item->m_slotInfo.info[slot] != 0)
				{
					ackPacket.result = 12;
					Send(sizeof(ackPacket), (char*)&ackPacket);
					return;
				}
			}
		}
		else
		{
			ackPacket.result = 12;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}
	}

	int failureITID = 0;
	int failureCount = 0;
	const bool isSuccess = CLapineUpgradeBoxMgr::GetObj()->IsSuccess(boxITID);
	if (isSuccess)
	{
		PACKET_ZC_RANDOM_UPGRADE_ITEM packet = { 0 };
		packet.PacketType = 0xab9;
		packet.index = index;
		const std::pair<int, std::string> pick = CLapineUpgradeBoxMgr::GetObj()->PickSuccess(boxITID);
		if (pick.first > -1)
		{
			((IVItEquipItem*)item)->m_refiningLevel = (unsigned char)pick.first;
			packet.refiningLevel = (short)pick.first;
		}
		else
		{
			packet.refiningLevel = refiningLevel;
		}
		packet.slot = item->m_slotInfo;
		AEGIS_ADDITEMLOG(0x3f, this, NULL, item, 0, 1, 0, "", 0);
		if (pick.second.size() > 0)
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(pick.second);
			if (option.m_bOK == true)
			{
				item->SetRandomOption(option.m_Option);
				packet.randomOption = *(const ITEM_RANDOM_OPTIONS*)option.m_Option;
			}
		}
		else
		{
			packet.randomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
		}
		AEGIS_ADDITEMLOG(0x40, this, NULL, item, 0, 1, 0, "", 0);
		Send(sizeof(packet), (char*)&packet);
	}
	else
	{
		const CLapineUpgradeBoxMgr::lcFailurePick pick = CLapineUpgradeBoxMgr::GetObj()->PickFailure(boxITID);
		failureITID = pick.m_ITID;
		failureCount = pick.m_Count;
		if (failureITID == 0)
		{
			ackPacket.result = 10;
			Send(sizeof(ackPacket), (char*)&ackPacket);
			return;
		}

		std::vector<CImitationInventory::lcItem> newItems;
		CImitationInventory::lcItem imitationItem = { 0 };
		imitationItem.ITID = failureITID;
		imitationItem.Count = failureCount;
		const int inventoryType = g_itpMgr.GetInventoryItemType(failureITID);
		if (inventoryType == 3 || inventoryType == 8)
			imitationItem.UniqueID = CUIDGenerator::GetObj()->Get();
		newItems.push_back(imitationItem);
		const int maxCount = m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
		const int result = CImitationInventory(m_pcitemInventoryMgr, GetBodyMaxItemWeight(), maxCount, newItems).GetResult();
		if (result != CImitationInventory::RESULT_OK)
		{
			switch (result)
			{
			case CImitationInventory::RESULT_WEIGHT:
				{
					PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xa4e, 0xff };
					Send(sizeof(packet), (char*)&packet);
				}
			case CImitationInventory::RESULT_PLACE:
			case CImitationInventory::RESULT_RUNE_COUNT:
			case CImitationInventory::RESULT_COUNT:
				{
					PACKET_ZC_MSG_COLOR packet = { 0x9cd, 0xa4d, 0xff };
					Send(sizeof(packet), (char*)&packet);
				}
				break;
			}
		}
	}

	ConsumeItem(0, 1, box, 0);
	AEGIS_ADDITEMLOG(ITEMLOG_USEITEM, this, NULL, box, 0, 1, 0, "", 0);
	if (!isSuccess)
	{
		ConsumeItem(0, 1, item, 10);
		AEGIS_ADDITEMLOG(0x3f, this, NULL, item, 0, 1, 0, "", 0);

		CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(failureITID, 1);
		if (newItem.get() == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8faa,
				"OnCZ_REQ_RANDOM_COMBINE_ITEM AllocInventoryItem error AID=%d GID=%d ITID=%d", GetAccountID(), GetCharacterID(), failureITID);
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8fab, 4, timeGetTime());
			return;
		}
		const int newItemType = newItem->GetType();
		if (newItemType == 3 || newItemType == 8)
			newItem->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
		newItem->m_isIdentified = true;
		newItem->m_count = (short)failureCount;
		if (m_pcitemInventoryMgr.Add(newItem, 0, 0, 0, 1) == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8fd2,
				"OnCZ_REQ_RANDOM_COMBINE_ITEM m_pcitemInventoryMgr.Add error AID=%d GID=%d ITID=%d", GetAccountID(), GetCharacterID(), failureITID);
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x8fd3, 4, timeGetTime());
			return;
		}
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);
	}
	Send(sizeof(ackPacket), (char*)&ackPacket);
	m_pcitemInventoryMgr.RefreshItemWeight();
}

// OFFSET: 0x00484A8B
// FUNCTION: fn_03823
void CPC::ConcludeExchangeItem()
{
	CPC* other = m_neighborCache.FindPC(m_exchangeItemInfo.AID);
	if (other == NULL)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0, MSGpar::CVar());
		return;
	}
	if (m_exchangeItemInfo.isConcluded == 0)
	{
#pragma pack(push, 1)
		struct PACKET_ZC_CONCLUDE_EXCHANGE_ITEM
		{
			short PacketType;
			unsigned char who;
		} packet;
#pragma pack(pop)
		m_exchangeItemInfo.isConcluded = 1;
		packet.PacketType = HEADER_ZC_CONCLUDE_EXCHANGE_ITEM;
		packet.who = 0;
		Send(sizeof(packet), (char*)&packet);
		packet.who = 1;
		other->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0048C9C4
// FUNCTION: fn_04014
int CPC::IsDisconnectable()
{
	unsigned long now = timeGetTime();
	if (GetState() == CHARACTER_STATE_DEAD && GetEffective(EFST_TRICKDEAD, 0) == 0)
		return 1;
	long attackTime;
	long attackedTime;
	GetAttackLastTime(attackTime);
	GetLastAttackedTime(attackedTime);
	if (now - attackTime < 4000 || now - attackedTime < 4000)
		return 0;
	int effectState = m_characterPInfo.effectState;
	if ((effectState & EFFECTSTATE_BURROW) || (effectState & EFFECTSTATE_HIDING))
		return 0;
	int bodyState = m_characterPInfo.bodyState;
	if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_STONECURSE_ING)
		return 0;
	return 1;
}

// OFFSET: 0x0048CA79
// FUNCTION: fn_04016
int CPC::IsEnableCart()
{
	switch (m_characterInfo.job)
	{
	case JT_MERCHANT:
	case JT_BLACKSMITH:
	case JT_ALCHEMIST:
	case JT_SUPERNOVICE:
	case JT_MERCHANT_H:
	case JT_BLACKSMITH_H:
	case JT_ALCHEMIST_H:
	case JT_MERCHANT_B:
	case JT_BLACKSMITH_B:
	case JT_ALCHEMIST_B:
	case JT_SUPERNOVICE_B:
	case JT_MECHANIC:
	case JT_MECHANIC_H:
	case JT_GENETIC:
	case JT_GENETIC_H:
	case JT_MECHANIC_B:
	case JT_GENETIC_B:
	case JT_SUPERNOVICE2:
	case JT_SUPERNOVICE2_B:
		return 1;
	}
	return 0;
}

// OFFSET: 0x0049C7EE
// FUNCTION: fn_04242
void CPC::ProcessPKInfo()
{
	if (!IsSetting(2))
		return;
	unsigned long now = timeGetTime();
	unsigned long& expireTimeCheck = m_PKInfo.expireTimeCheck;
	unsigned long& noPointTime = m_PKInfo.noPointTime;
	unsigned long& lastCheckTime = m_PKInfo.lastCheckTime;
	if (expireTimeCheck != 0 && expireTimeCheck < now)
	{
		expireTimeCheck = 0;
		memset(&m_PKInfo.KilledTime, 0, sizeof(m_PKInfo.KilledTime));
		SavePKInfo();
		NotifyPKInfo();
		return;
	}
	if (noPointTime != 0 && noPointTime < now)
	{
		noPointTime = 0;
		SavePKInfo();
		NotifyPKInfo();
		return;
	}
	if (lastCheckTime != 0 && lastCheckTime + 1800000 < now)
	{
		lastCheckTime = 0;
		SavePKInfo();
	}
}

// OFFSET: 0x0049E9C3
// FUNCTION: fn_04295
void CPC::SendPacketToPartyInMap(int in_Length, char* in_Buf, bool in_bIncludeMe)
{
	if (m_characterInfo.GroupID == 0)
		return;
	for (std::list<unsigned long>::iterator iter = m_groupMember.begin(); iter != m_groupMember.end(); ++iter)
	{
		const unsigned long AID = *iter;
		if (!in_bIncludeMe && AID == m_characterInfo.accountID)
			continue;
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(AID, PC_TYPE);
		if (member == NULL || member->m_mapRes == NULL || member->m_mapRes != m_mapRes)
			continue;
		member->Send(in_Length, in_Buf);
	}
}

// OFFSET: 0x0049016A
// FUNCTION: fn_04093
void CPC::NotifyGroundSkillUsing(unsigned short in_SKID, short in_xPos, short in_yPos, short in_Level, unsigned long in_Time)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_GROUNDSKILL
	{
		short PacketType;
		unsigned short SKID;
		unsigned long AID;
		short xPos;
		short yPos;
		short level;
		unsigned long startTime;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_GROUNDSKILL;
	packet.SKID = in_SKID;
	packet.AID = m_characterInfo.accountID;
	packet.xPos = in_xPos;
	packet.yPos = in_yPos;
	packet.level = in_Level;
	packet.startTime = in_Time;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x00484C61
// FUNCTION: fn_03828
int CPC::ConsumeJamstone(ITEMID in_ITID, int in_Count, int in_SPCost)
{
	switch (in_ITID)
	{
	case 715:
	case 716:
	case 717:
		if (m_characterInfo.noJamstone != 0 || GetEffective(EFST_INTOABYSS, 0) != 0)
			return 1;
		if (GetEffective(EFST_SOULLINK, 0) == 9)
		{
			int sp = in_SPCost / 2;
			if (sp != 0)
				UpdateParameterValue(VAR_SP, -sp);
			return 1;
		}
		return ConsumeItem(in_ITID, in_Count, NULL, 0);  // 0x484cf7
	}
	return 0;
}

// OFFSET: 0x00490FDD
// FUNCTION: fn_04108
void CPC::OnAckMakeGroup(int in_Length, int in_Data)
{
	char* data = (char*)in_Data;  // PACKET_IZ_ACK_MAKE_GROUP: GRID at +6, the group's name at +0xa, the result at +0x22
#pragma pack(push, 1)
	struct PACKET_ZC_ACK_MAKE_GROUP
	{
		short PacketType;
		unsigned char result;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_ACK_MAKE_GROUP;
	packet.result = data[0x22];
	if (packet.result == 0)
	{
		memcpy_s(m_characterInfo.partyID, sizeof(m_characterInfo.partyID), data + 0xa, 24);
		m_characterInfo.GroupID = *(int*)(data + 6);
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_GROUPINFO_CHANGE, 0, 0, 0, MSGpar::CVar());
		UpdateAchievement(this, ACHEVENT_MAKE_PARTY, 1);  // 0x491041
	}
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049CA6A
// FUNCTION: fn_04251
void CPC::RemovePet()
{
	if (m_myPetID != 0)
	{
		CNpcPet* pet = static_cast<CNpcPet*>(CCharacterMgr::GetObj()->FindCharacter(m_myPetID, NPC_TYPE));
		if (pet != NULL)
		{
			pet->UpdateDB();
			CCharacterMgr::GetObj()->SendMsg(this, pet, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
		}
	}
	m_myPetID = 0;
}

// OFFSET: 0x00497BFC
// FUNCTION: fn_04185
void CPC::OnNotifyMannerPointGiven(CCharacter* in_cpOther, int in_Type, int in_Point)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_MANNER_POINT_GIVEN
	{
		short PacketType;
		unsigned char type;
		char otherCharName[24];
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_MANNER_POINT_GIVEN;
	packet.type = (unsigned char)in_Type;
	if (in_cpOther == NULL || in_cpOther->GetType() != PC_TYPE)
		return;
	if (in_Type == 1)
		in_Point = -in_Point;
	UpdateParameterValue(VAR_HONOR, in_Point);
	strncpy(packet.otherCharName, static_cast<CPC*>(in_cpOther)->m_characterInfo.characterName, sizeof(packet.otherCharName));
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049C058
// FUNCTION: fn_04229
void CPC::OnVending(int in_Par1, int in_Par2, int in_Par3)
{
	if (m_lockCounter > 0 || m_characterInfo.roomID != 0)
		return;
	if (GetEffective(EFST_NOACTION_WAIT, 0) > 0 || m_isGuildStoreOpen == true)
	{
		SkillUseAck(SKID_MC_VENDING, 0, false, USESKILL_FAIL_CONDITION);
		return;
	}
	if (CPCFriendClass::CheckNPCAround(this) == true)
	{
		SkillUseAck(SKID_MC_VENDING, 0, false, USESKILL_FAIL_THERE_ARE_NPC_AROUND);
		return;
	}
	SetEffective(EFST_STOP, 9999, 1, 0, 0, 0);
	++m_lockCounter;
	__int64* data = (__int64*)in_Par3;  // MSG_TYPE: the shop's item count, the SP cost
	UpdateParameterValue(VAR_SP, -data[1]);
#pragma pack(push, 1)
	struct PACKET_ZC_OPENSTORE
	{
		short PacketType;
		short count;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_OPENSTORE;
	packet.count = *(short*)data;
	Send(sizeof(packet), (char*)&packet);
	SetInstantVar(CInstantVar::MC_VENDING_RACKCNT, data[0]);  // the shop's item count
}

// OFFSET: 0x0048EE48
// FUNCTION: fn_04061
int CPC::GetCollectionItemCount(const CCollection::Box* in_cpBox)
{
	const int rate = GetServerRandom(0, 20000) % 100;
	const int count = (int)in_cpBox->items.size();
	for (int i = 0; i < count; ++i)
	{
		if (rate >= in_cpBox->rates[i])
			return i;
	}
	return count;
}

// OFFSET: 0x004A0DA0
// FUNCTION: fn_04364
void CPC::TryCollection(unsigned long in_AID)
{
	if (m_collectionItemList.empty())
		return;
	const ITEMID boxITID = (ITEMID)m_collectionItemList.front();
	m_collectionItemList.pop_front();

	bool success = false;
	CCharacter* target = NULL;
	for (int i = 0; i < 1; ++i)
	{
		target = CCharacterMgr::GetObj()->FastFindCharacter(in_AID);
		if (target == NULL || target->GetType() != NPC_MOB_TYPE)
			break;
		const NpcInfo* const info = ((CNPC*)target)->GetCharacterInfo();
		if (info == NULL)
			break;
		const CCollection::Box* const box = InstanceCCollection()->Find(boxITID);
		if (box == NULL || box->job != info->job)
			break;
		if (!IsCapturable((CNPC*)target))
			break;
		m_pcClientUpdater.StopMove();
		const int count = GetCollectionItemCount(box);
		if (count <= 0 || count > InstanceCCollection()->GetMaxItemCount(boxITID))
			break;
		success = true;
		for (int index = 0; index < count; ++index)
		{
			if (OnAddItem(box->items[index], 10, 1, 0, false, 2) == NULL)
			{
				if (index == 0)
					success = false;
				break;
			}
		}
	}
	SendTryCollection(success);
	if (success == true)
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0048C809
// FUNCTION: fn_04009
bool CPC::IsCapturable(CNPC* in_cpMonster)
{
	if (GetEffectState() & EFFECTSTATE_HIDING)
		return false;
	if (in_cpMonster->GetType() == NPC_PET_TYPE)
		return false;
	if (in_cpMonster->IsAvoidable(7, 0, 0))
		return false;
	if (!in_cpMonster->IsAttackable())
		return false;
	int xPos;
	int yPos;
	in_cpMonster->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpMonster->GetParameterValue(VAR_CURYPOS, yPos);
	if (m_mapRes == NULL)
		return false;
	if (m_mapRes->IsDirectPath(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, xPos, yPos, 0) && IsMyArea(in_cpMonster, 5) != 0)
		return true;
	return false;
}

#include "StorePasswordDB.h"
#include <time.h>
void DecryptStorePassword(unsigned char code[], int& password);  // shared/Padding.cpp
extern unsigned long g_storePasswordPanaltyCount;  // ZoneProcess.cpp
extern unsigned long g_storePasswordPanaltyTime;
extern unsigned long g_cashShopPasswordPanaltyTime;
extern unsigned long g_cashShopPasswordPanaltyCount;


#pragma pack(push, 1)
struct PACKET_ZC_RESULT_STORE_PASSWORD
{
	short PacketType;
	short Result;
	short ErrorCount;
};
struct PACKET_ZC_RESULT_CASH_PASSWORD
{
	short PacketType;
	short Result;
	short ErrorCount;
};
#pragma pack(pop)


#include "LottoDB.h"


// The lotto numbers of the account (NpcEvent's getlotto): read from the database once, then from m_lottoNumbers.
// index runs from 1 to 6.
// OFFSET: 0x0048877E
// FUNCTION: fn_03924
bool CPC::GetLotto(int index, int& number)
{
	if (index < 1 || index > 6)
		return false;
	if (!m_lottoNumbers.isLoadedFromDB)
	{
		_LOTTO_NUMBERS numbers;
		memset(&numbers, 0, sizeof(numbers));
		if (InstanceCLottoDB()->GetLotto(GetAccountID(), numbers) == 0)
		{
			memcpy(m_lottoNumbers.numbers, numbers.Number, sizeof(m_lottoNumbers.numbers));
			m_lottoNumbers.isLoadedFromDB = true;
			number = m_lottoNumbers.numbers[index - 1];
			return true;
		}
		number = 0;
		return false;
	}
	else
	{
	number = m_lottoNumbers.numbers[index - 1];
	return true;
}
}

// NpcEvent's setlotto: the account's six numbers into the database and, when that works, into m_lottoNumbers
// OFFSET: 0x0049FD1F
// FUNCTION: fn_04329
bool CPC::SetLotto(int n1, int n2, int n3, int n4, int n5, int n6)
{
	_LOTTO_NUMBERS numbers;
	numbers.Number[0] = n1;
	numbers.Number[1] = n2;
	numbers.Number[2] = n3;
	numbers.Number[3] = n4;
	numbers.Number[4] = n5;
	numbers.Number[5] = n6;
	if (InstanceCLottoDB()->InsertLotto(GetAccountID(), numbers) == 0)
	{
		memcpy(m_lottoNumbers.numbers, numbers.Number, sizeof(m_lottoNumbers.numbers));
		m_lottoNumbers.isLoadedFromDB = true;
		return true;
	}
	return false;
}


#include "ZGuildInfo.h"
#include <algorithm>
#include "CImitationInventory.h"
extern int g_isGuildEmergencyCall;
  // ZoneProcess.cpp

#pragma pack(push, 1)
struct PACKET_ZI_MOVE
{
	short PacketType;
	int type;
	unsigned long AID;
	int xPos;
	int yPos;
	char CharName[24];
};
#pragma pack(pop)

namespace
{
// the cells around the guild master the emergency call puts the members on, in random order
class GD_EMERGENCYCALLPos
{
public:
	GD_EMERGENCYCALLPos(CMapRes* in_cpMapRes, int in_xPos, int in_yPos);
	std::pair<int, int> Get()
	{
		if (m_List.empty())
			return std::pair<int, int>(m_xPos, m_yPos);
		if (++m_Idx > m_List.size())
			m_Idx = 1;
		return m_List[m_Idx - 1];
	}
	bool IsNearGuardian() const { return m_isNearGuardian; }  // name ours

private:
	std::vector<std::pair<int, int> > m_List;
	int m_xPos;
	int m_yPos;
	unsigned int m_Idx;
	bool m_isNearGuardian;  // +0x18, name ours
};

// OFFSET: 0x0047D35A
// FUNCTION: fn_03705
GD_EMERGENCYCALLPos::GD_EMERGENCYCALLPos(CMapRes* in_cpMapRes, int in_xPos, int in_yPos)
	: m_xPos(in_xPos), m_yPos(in_yPos), m_Idx(0) , m_isNearGuardian(false)
{
	// 0x47d3ac: a monster of class 4 (the emperium, a guardian) within one cell: no call at all
	NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, 1, &sections);
	for (unsigned int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL || ch->GetType() != NPC_MOB_TYPE)
				continue;
			if (std::abs((__int64)in_xPos - ch->GetParameterValue64(VAR_CURXPOS)) <= 1
				&& std::abs((__int64)in_yPos - ch->GetParameterValue64(VAR_CURYPOS)) <= 1
				&& static_cast<CNPC*>(ch)->m_characterInfo._class == 4)
			{
				m_isNearGuardian = true;
				return;
			}
		}
	}
	for (int dx = -3; dx <= 3; ++dx)
	{
		for (int dy = -3; dy <= 3; ++dy)
		{
			if (in_cpMapRes->IsDirectPath2(in_xPos, in_yPos, in_xPos + dx, in_yPos + dy, 1))
				m_List.push_back(std::pair<int, int>(in_xPos + dx, in_yPos + dy));
		}
	}
	std::random_shuffle(m_List.begin(), m_List.end());
}
}

#pragma pack(push, 1)
struct PACKET_ZI_MOVE_2  // 0x2a2a; type 5: the character with this AID and GID comes to xPos, yPos
{
	short PacketType;
	int type;
	unsigned long AID;
	int xPos;
	int yPos;
	union
	{
		struct
		{
			__int64 par1;
			__int64 par2;
			__int64 par3;
			__int64 par4;
		};
		struct
		{
			unsigned long targetAID;
			unsigned long targetGID;
		};
		char data[32];
	};
};
#pragma pack(pop)

// The guild's calls: not in a castle whose siege starts within BEFORE_SIEGE_BLOCKMOVE_TIME minutes; says so (0x486cb6)

// INLINED
static __forceinline void lcSendMsgValue(CPC* in_pPC, short in_msg, int in_value)
{
#pragma pack(push, 1)
	struct { short PacketType; short msg; int value; } packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_MSG_VALUE;
	packet.msg = in_msg;
	packet.value = in_value;
	in_pPC->Send(sizeof(packet), (char*)&packet);
}

// INLINED
static __forceinline bool lcIsBlockedBeforeSiege(CPC* in_pPC)
{
	if (static_cast<CAgitMapRes*>(in_pPC->m_mapRes)->IsBeforeSiege() != true)
		return false;
	lcSendMsgValue(in_pPC, 0xdc0, CGVar::GetObj()->GetBeforeSiegeBlockMoveTime());
	return true;
}

#pragma pack(push, 1)
struct PACKET_ZC_MSG_TEXT
{
	short PacketType;
	short PacketLength;
	unsigned short msg;
	int color;
};
#pragma pack(pop)

// OFFSET: 0x0047CC27
// FUNCTION: fn_03690
template <> CListPacket<PACKET_ZC_MSG_TEXT>::CListPacket() : std::vector<char>(sizeof(PACKET_ZC_MSG_TEXT))
{
	reserve(sizeof(PACKET_ZC_MSG_TEXT) + sizeof(PACKET_ZC_MSG_TEXT));
}

// 0x49ee79, name ours: a client message with a text in it (0xa6f)
// OFFSET: 0x0049EE79
// FUNCTION: fn_04309
void SendZCMsgText(CPC* in_pPC, unsigned short in_msg, int in_color, const char* in_text)
{
	CListPacket<PACKET_ZC_MSG_TEXT> packet;
	packet.GetHeader()->PacketType = 0xa6f;
	packet.GetHeader()->msg = in_msg;
	packet.GetHeader()->color = in_color;
	packet.Add(in_text, strlen(in_text));
	{
		const char end = 0;
		packet.Add(&end, sizeof(end));
	}
	packet.GetHeader()->PacketLength = (short)packet.size();
	in_pPC->Send(packet.GetHeader()->PacketLength, (char*)packet.GetHeader());
}

// 0x486c95: members are called by AID and GID; one who has switched calls off stays, and the master is told
// OFFSET: 0x00486C95
// FUNCTION: fn_03855
bool CPC::GD_EMERGENCYCALL(CZGuildInfo* in_cpGuild)
{
	if (m_mapRes == NULL || !m_mapRes->IsAgit())
		return false;
	if (lcIsBlockedBeforeSiege(this))
		return false;
	if (g_isGuildEmergencyCall == 0)
		return false;
	GD_EMERGENCYCALLPos pos(m_mapRes, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
	if (pos.IsNearGuardian() == true)  // 0x486d16
		return false;
	for (std::vector<GUILDMINFO*>::iterator it = in_cpGuild->m_guildMInfo.begin(); it != in_cpGuild->m_guildMInfo.end(); ++it)
	{
		GUILDMINFO* member = *it;
		if (member->AID == m_characterInfo.accountID || member->GID == m_characterInfo.characterID)
			continue;
		CPC* memberPC = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(member->AID, 0));
		if (memberPC != NULL)
		{
			memberPC->CloseGuildStore(false);
			if (memberPC->m_characterInfo.bCallConfig == true)
			{
				SendZCMsgText(this, 0xb92, 0xff, memberPC->m_characterInfo.characterName);
				continue;
			}
		}
		std::pair<int, int> xy = pos.Get();
		PACKET_ZI_MOVE_2 packet;
		packet.PacketType = HEADER_ZI_MOVE_2;
		packet.AID = m_characterInfo.accountID;
		packet.xPos = xy.first;
		packet.targetAID = member->AID;
		packet.targetGID = member->GID;
		packet.par2 = 0;
		packet.par3 = 0;
		packet.par4 = 0;
		packet.type = 5;
		packet.yPos = xy.second;
		CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
	}
	SetEffective(EFST_POSTDELAY, 1000, 1, 0, 0, 0);
	return true;
}

// OFFSET: 0x004907D2
// FUNCTION: fn_04105
void CPC::OPSkillToGuild(int SKID, int target, int par)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)par;
	if (m_mapRes == NULL)
		return;
	const int skLevel = msg->data5;
	CZGuildInfo* guild = static_cast<CZGuildInfo*>(g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID));
	if (guild == NULL)
		return;
	switch (SKID)
	{
	case SKID_GD_EMERGENCYCALL:
		if (!GD_EMERGENCYCALL(guild))
			return;
		break;
	case SKID_GD_DEVELOPMENT:
		break;
	case SKID_GD_ITEMEMERGENCYCALL:
	{
		if (g_isGuildEmergencyCall == 0)
			return;
		if (m_mapRes != NULL && m_mapRes->IsAgit() == true && lcIsBlockedBeforeSiege(this))
			return;
		int maxCount[4] = { 0, 7, 12, 20 };
		int count = 0;
		int x;
		int y;
		std::vector<GUILDMINFO*>::iterator iter = guild->m_guildMInfo.begin();
		std::vector<GUILDMINFO*>::iterator iterEnd = guild->m_guildMInfo.end();
		std::list<std::pair<unsigned long, unsigned long> > names;
		for (; iter != iterEnd; ++iter)
		{
			GUILDMINFO* member = *iter;
			if (member->status == 1 && member->AID != m_characterInfo.accountID && member->GID != m_characterInfo.characterID)
			{
				std::pair<unsigned long, unsigned long> info(member->AID, member->GID);
				names.push_back(info);
			}
		}
		bool isRandom = true;
		if (names.size() <= (unsigned int)maxCount[skLevel])
			isRandom = false;
		std::list<std::pair<unsigned long, unsigned long> >::iterator it = names.begin();
		while (names.size() != 0 && count < maxCount[skLevel])
		{
			if (it == names.end())
			{
				it = names.begin();
				isRandom = false;
			}
			if (isRandom && rand() % 3 == 0)
			{
				++it;
				continue;
			}
			x = m_pathInfo.m_moveInfo.xPos;
			y = m_pathInfo.m_moveInfo.yPos;
			m_mapRes->GetRandomPosByRange(x, y, 3, 3, 0);
			PACKET_ZI_MOVE_2 packet;
			packet.PacketType = HEADER_ZI_MOVE_2;
			packet.AID = m_characterInfo.accountID;
			packet.xPos = x;
			packet.yPos = y;
			packet.par1 = 0;
			packet.par2 = 0;
			packet.par3 = 0;
			packet.par4 = 0;
			packet.type = 5;
			packet.targetAID = it->first;
			packet.targetGID = it->second;
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
			++count;
			it = names.erase(it);
		}
		names.clear();
		SetEffective(EFST_GDSKILL_POSTDELAY, 300000, 1, 0, 0, 0);
		break;
	}
	}
	NotifyUseSkill(SKID, target, m_characterInfo.accountID, skLevel, true);
	BeginSkillPostDelay(SKID, skLevel);
}

// OFFSET: 0x00490A73
// FUNCTION: fn_04106
void CPC::OPSkillToRangeGuild(int SKID, int target, int par)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)par;
	if (m_mapRes == NULL)
		return;
	const int skLevel = msg->data5;
	NEIGHBORHOOD_SECTION sections;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 18, &sections);
	for (int i = 0; i < 4; i++)
	{
		std::vector<CCharacter*>* list = sections.section[i];
		if (list == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
		{
			CCharacter* other = *it;
			if (other == NULL || other == this || other->GetType() != PC_TYPE || IsMyArea(other, 18) == 0 || IsMyGuildMember(other, 1) == 0)
				continue;
			switch (SKID)
			{
			case SKID_GD_BATTLEORDER:
				((CPC*)other)->OnChangeStatusAmount(SKID_GD_BATTLEORDER, VAR_STR, msg->data2, msg->data1);
				((CPC*)other)->OnChangeStatusAmount(SKID_GD_BATTLEORDER, VAR_INT, msg->data2, msg->data1);
				((CPC*)other)->OnChangeStatusAmount(SKID_GD_BATTLEORDER, VAR_DEX, msg->data2, msg->data1);
				other->SetEffective(EFST_GDSKILL_BATTLEORDER, msg->data2, 1, 0, 0, 1);
				break;
			case SKID_GD_REGENERATION:
			{
				int val1 = skLevel;
				int val2 = val1;
				if (val1 == 1)
				{
					val1 = 2;
					val2 = 0;
				}
				other->SetEffective(EFST_GDSKILL_REGENERATION, 300000, val1, val2, 0, 1);
				break;
			}
			case SKID_GD_RESTORE:
			{
				int value;
				int maxValue;
				other->GetParameterValue(VAR_HP, value);
				other->GetParameterValue(VAR_MAXHP, maxValue);
				int heal = maxValue * 90 / 100;
				if (value < heal)
				{
					other->UpdateParameterValue(VAR_HP, heal - value);
					NotifyUseSkill(SKID_AL_HEAL, other->GetAccountID(), 0, heal - value, true);
				}
				other->GetParameterValue(VAR_SP, value);
				other->GetParameterValue(VAR_MAXSP, maxValue);
				heal = maxValue * 90 / 100;
				if (value < heal)
					other->UpdateParameterValue(VAR_SP, heal - value);
				break;
			}
			}
		}
	}
	NotifyUseSkill(SKID, target, m_characterInfo.accountID, skLevel, true);
	BeginSkillPostDelay(SKID, skLevel);
}

#include "ITEM_INFO.h"
void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot);
  // ZoneProcessStuff.cpp, no source

// OFFSET: 0x004968C5
// FUNCTION: fn_04174
void CPC::OnMVPItem(__int64 name)
{
	const ITEMID itid = g_itpMgr.GetITID((char*)name);
	if (itid != 0)
	{
		UpdateAchievement(this, ACHEVENT_GET_MVP_ITEM, 1, itid);
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(itid, 1);
		if (item)
		{
			const bool isIdentified = g_itpMgr.IsApparel(itid) ? false : true;
			item->m_isIdentified = isIdentified;
			if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
				item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
			IVItItem* const added = m_pcitemInventoryMgr.Add(item, 0, 0, 1, 0);
			if (added != NULL)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(ITEMLOG_MVP, this, NULL, added, 0, 1, 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
			}
			else
			{
				ITEM_INFO info;
				info.mapRes = m_mapRes;
				info.count = 1;
				info.IsIdentified = item->m_isIdentified;
				CopyEquipItemSlotInfo(&info.slot, NULL);
				info.xPos = m_pathInfo.m_moveInfo.xPos;
				info.IsDamaged = false;
				info.RefiningLevel = 0;
				info.yPos = m_pathInfo.m_moveInfo.yPos;
				CITP* itp = g_itpMgr.GetITP(itid);
				if (itp != NULL)
				{
					info.unique_identity_numberV2 = item->m_unique_identity_number;
					CCharacterMgr::GetObj()->CreateItem(itp, &info);
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
					CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
					if (itemLogDB != NULL)
					{
						if (itemLogDB->SetItemLog(ITEMLOG_MVP, this, NULL, item, 0, 1, 0, 0, "", 0))
							CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
			}
		}
	}
	MultiCastMVP();
}

// types: 0 script, 1 a made weapon (in_Par: its MAKABLEITEM_INFO*), 2 a pet egg (in_Par: the pet), 3 plain, 4, 5, 6,
// 7 and 9 from a cash item, 8, 10 collection box, 11 rented, 12 with random options (in_HireDate: the options)
// OFFSET: 0x00491430
// FUNCTION: fn_04112
IVItItem* CPC::OnAddItem(int in_ITID, int in_Type, int in_Par, int in_HireDate, bool in_bUID, int in_HireUnit,
	std::string in_OptionGroup)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return NULL;
	CITP* const itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return NULL;
	if (in_HireDate > 0)
	{
		switch (in_HireUnit)
		{
		case 0:
			item->SetHireExpireDate(_time32(NULL) + in_HireDate);
			break;
		case 1:
			item->SetHireExpireDate(_time32(NULL) + in_HireDate * 60);
			break;
		case 2:
			item->SetHireExpireDate(_time32(NULL) + in_HireDate * 3600);
			break;
		}
	}
	if (in_bUID == true)
		item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	switch (in_Type)
	{
	case 0:
	case 4:
	case 5:
	case 6:
	case 8:
	case 9:
		if (itp->IsApparel() == 0 || in_Type == 9)
			item->m_isIdentified = true;
		item->m_count = in_Par;
		break;
	case 3:
	case 7:
	case 10:
	case 11:
		item->m_isIdentified = true;
		item->m_count = in_Par;
		break;
	default:
		item->m_count = 1;
		break;
	}
	IVItItem* const added = m_pcitemInventoryMgr.Add(item, 0, 0, 0, 0);
	if (added == NULL)
		return NULL;
	switch (in_Type)
	{
	case 1:
	{
		unsigned char element = 0;
		unsigned char star = 0;
		added->m_isIdentified = true;
		if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			const MAKABLEITEM_INFO* const info = (const MAKABLEITEM_INFO*)in_Par;
			for (int i = 0; i < 3; i++)
			{
				switch (info->material_ID[i])
				{
				case 994:
					element = 3;
					break;
				case 995:
					element = 1;
					break;
				case 996:
					element = 4;
					break;
				case 997:
					element = 2;
					break;
				case 1000:
					star += 5;
					break;
				}
			}
			added->m_slotInfo.info[0] = 255;
			added->m_slotInfo.info[1] = MAKEWORD(element, star);
			added->m_slotInfo.info[2] = LOWORD(m_characterInfo.characterID);
			added->m_slotInfo.info[3] = HIWORD(m_characterInfo.characterID);
			if (itp->GetItemLevel() == 3 && (star == 15 || star >= 10 && element != 0))
				(*CMakerRankMgr::GetObj()).UpdateMakerRank(this, BLACKSMITH_VERSION, 5, m_makerRankPoint);
			if (CSmeltingSystem::GetObj()->GetLevel(in_ITID) >= 3)  // 0x49170a: random options by the smith's place in the ranking
			{
				std::string group = in_OptionGroup;
				const int rank = GetCategorySecondJob(m_characterInfo.job) == JT_BLACKSMITH ? (*CMakerRankMgr::GetObj()).GetRankFromTop10(m_characterInfo.characterID, 0) : 0;
				group = CSmeltingSystem::GetObj()->GetRankTableName(rank);
				const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(group);
				if (option.m_bOK == true)
					added->SetRandomOption(option.m_Option);
			}
		}
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, added);
		break;
	}
	case 2:
		if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			added->m_isIdentified = true;
			added->SetUniqueIdentityNumV2(in_Par);
			((IVItEquipItem*)added)->m_isDamaged = false;
			added->m_slotInfo.info[3] = 0;
		}
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, added);
		break;
	case 3:
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, added);
		break;
	case 11:  // RentItem changes the item before it tells the player
		return added;
	case 12:
		if (in_HireDate == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4303, "\276\306\300\314\305\333 \303\337\260\241\264\302 \265\307\276\372\264\302\265\245, "
				"\267\243\264\375\277\311\274\307 \265\245\300\314\305\315\260\241 \301\246\264\353\267\316 \300\374\264\336\265\307\301\366 \276\312\276\322\264\331. "
				"(ITID:%d) (type:%d) (AID:%d)", in_ITID, 12, GetAccountID());
			return NULL;
		}
		added->SetRandomOption((const ITEM_RANDOM_OPTION*)in_HireDate);
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, added);
		break;
	default:
		m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
		break;
	}
	m_pcitemInventoryMgr.RefreshItemWeight();
	int logType = ITEMLOG_UPDATEBODYITEM_PLUS;
	switch (in_Type)
	{
	case 1:
		logType = ITEMLOG_BS_CREATEITEM;
		break;
	case 4:
		logType = ITEMLOG_GM_CREATEITEM;
		break;
	case 5:
		logType = ITEMLOG_ITEM_CREATEITEM;
		break;
	case 6:
		logType = ITEMLOG_STEAL;
		break;
	case 7:
	case 9:
		logType = ITEMLOG_CASH_CREATEITEM;
		break;
	}
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		if (itemLogDB->SetItemLog(logType, this, NULL, added, 0, added->GetCount(), 0, 0, "", 0))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	return added;
}

#include "PetDB.h"
#include "PetLog.h"
#include "PetDefaultValue.h"
extern CPetLog g_petLog;
  // PetLog.cpp

// OFFSET: 0x004A0B34
// FUNCTION: fn_04363
void CPC::TryCaptureMonster(unsigned long aid)
{
	if (m_captureItemList.empty())
		return;
	int trap = m_captureItemList.front();
	m_captureItemList.pop_front();
	unsigned char success = 0;
	PET_PROPERTY pet;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(aid);
	if (target != NULL && target->GetType() == NPC_MOB_TYPE)
	{
		CNPC* npc = (CNPC*)target;
		PET_INFO* info = g_petDefaultValue.GetDefaultValue(npc->m_characterInfo.job);
		if (info != NULL)
		{
			int egg = info->nPetEgg;
			if (info->nTrap == trap && IsCapturable(npc))
			{
				m_pcClientUpdater.StopMove();
				if (IsCaptureSuccess(npc, trap))
				{
					memcpy_s(pet.name, sizeof(pet.name), npc->m_characterInfo.accountName, sizeof(pet.name));
					pet.modified = 0;
					pet.spriteType = npc->m_characterInfo.job;
					pet.level = npc->m_characterInfo.clevel;
					pet.fullness = 25;
					pet.relationship = 250;
					pet.accessary = 0;
					success = 1;
					IVItItem* item = OnAddItem(egg, 2, 0, 0, false, (2));
					if (item != NULL)
					{
						if (InstanceCPetDB()->Insert_WithGID(&pet, GetCharacterID()))
						{
							item->SetUniqueIdentityNumV2(pet.dbkey);
							const char* mapName = m_mapRes != NULL ? m_mapRes->m_mapName : NULL;
							CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPetLogDB"));
							CPetLogDB* petLogDB = static_cast<CPetLogDB*>(logWork.get());
							if (petLogDB != NULL)
							{
								petLogDB->SetPetLog(GetCharacterID(), pet, mapName, 1);
								CAdvancedDBLogMgr::GetObj()->Request(logWork);
							}
						}
						else
						{
							ConsumeItem(0, 1, item, 0);
							success = 0;
						}
					}
					else
						success = 0;
				}
			}
		}
	}
#pragma pack(push, 1)
	struct
	{
		short header;
		bool result;
	} packet;
#pragma pack(pop)
	packet.header = HEADER_ZC_TRYCAPTURE_MONSTER;
	packet.result = success;
	Send(3, (char*)&packet);
	if (success)
	{
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
		UpdateAchievement(this, ACHEVENT_CAPTURE_MONSTER, 1, pet.spriteType);  // 0x4a0d7e
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_MAIL_ADD_ITEM
{
	short PacketType;
	short Index;
	unsigned char result;
};
#pragma pack(pop)


// OFFSET: 0x0049C138
// FUNCTION: fn_04230
void CPC::OnWarpCharacter(int name, int, int)
{
	if (m_mapRes == NULL)
		return;
	char mapName[16];
	strncpy(mapName, (char*)name, 16);
	mapName[15] = '\0';
	short x;
	short y;
	char* restartMapName = GetRestartMapName();
	if (strncmp(mapName, restartMapName, 16) == 0)
	{
		strncpy(mapName, restartMapName, 16);
		x = m_characterInfo.sxPos;
		y = m_characterInfo.syPos;
	}
	else
	{
		int count = g_skillTypeInfoMgr.SendMsg(this, SKID_AL_WARP, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AL_WARP, 0), 0, 0, MSGpar::CVar());
		if (m_pcSkill.SearchWarpList(mapName, x, y, count) == 0)
			return;
	}
	if (m_characterInfo.noJamstone == 0 && GetEffective(EFST_INTOABYSS, 0) == 0 && m_pcitemInventoryMgr.SearchItemByID(0, 717) == NULL)
	{
		SkillUseAck(SKID_AL_WARP, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
		return;
	}
	short warpX = m_pcSkill.GetWarpXPos();
	short warpY = m_pcSkill.GetWarpYPos();
	unsigned long expire = m_pcSkill.GetWarpExpireTime();
	int size = m_pcSkill.GetWarpSize();
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), warpX, warpY, m_mapRes, 129, m_characterInfo.accountID, timeGetTime() + expire, 1, SKID_AL_WARP, size, 0, 0, -1);
	if (skill == NULL)
		return;
	skill->SetWarpMapName(mapName);
	skill->SetWarpXPos(x);
	skill->SetWarpYPos(y);
	m_pcSkill.m_warpCount++;
	if (ConsumeItemForSkill(717, 1) != 0)
		return;
	SkillUseAck(SKID_AL_WARP, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_ADD_EXCHANGE_ITEM
{
	short PacketType;
	short Index;
	unsigned char result;
};
struct PACKET_ZC_ADD_EXCHANGE_ITEM2
{
	short PacketType;
	ITEMID ITID;
	unsigned char type;
	int count;
	bool IsIdentified;
	bool IsDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
	ITEM_RANDOM_OPTION randomOption[MAX_ITEM_RANDOM_OPTION];
	unsigned long location;
	unsigned short viewSprite;
};

#pragma pack(pop)

#define ADD_EXCHANGE_ITEM_PACKET PACKET_ZC_ADD_EXCHANGE_ITEM2
#define ADD_EXCHANGE_ITEM_HEADER 0xa96

// OFFSET: 0x0047F7F0
// FUNCTION: fn_03765
void CPC::AddExchangeItem(short index, int count)
{
	if (CheckRestraintTrade("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4831))
		return;
	CPC* other = m_neighborCache.FindPC(m_exchangeItemInfo.AID);
	if (other == NULL)
	{
		g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	if (IsMyArea(other, 2) == 0)
	{
		g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
			g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	if (GetEffective(EFST_NOACTION_WAIT, 0) > 0 || other->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
	{
		g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
			g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	if (m_pcitemInventoryMgr.IsSwapEquipItem((unsigned short)index, true))
		return;
	PACKET_ZC_ACK_ADD_EXCHANGE_ITEM ack;
	ack.PacketType = HEADER_ZC_ACK_ADD_EXCHANGE_ITEM;
	ack.Index = index;
	if (m_exchangeItemInfo.isConcluded != 0)
	{
		ack.result = 2;
	}
	else if (index == 0)
	{
		if (count < 0 || m_characterInfo.money < 0)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4868, 4, timeGetTime());
			return;
		}
		if (count > m_characterInfo.money)
			count = m_characterInfo.money;
		if (other->m_characterInfo.money + count < 0)
		{
			g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
				g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			return;
		}
		if (count > 0)  // 0x47f926: the answer's result stays as it is for 0 zeny
		{
		CARItemPtr money = CRecycleARItemMgr::GetObj()->AllocBlankInventoryItem(INVENTORYITEMTYPE_MONEYITEM);
		IVItMoneyItem* const moneyItem = dynamic_cast<IVItMoneyItem*>(money.get());
		if (moneyItem == NULL)
		{
			g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			return;
		}
		moneyItem->m_ID = 0;
		moneyItem->m_count = 0;
		moneyItem->SetMoney(count);
		if (m_pcitemInventoryMgr.Add(money, 3, 0, 1, 0))
		{
			ack.result = 0;
			m_characterInfo.AddMoney(-count);
		}
		else
		{
			g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
				g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		}
		}
		ADD_EXCHANGE_ITEM_PACKET packet ;
		SecureZeroMemory(&packet, sizeof(packet));
		packet.PacketType = ADD_EXCHANGE_ITEM_HEADER;
		packet.ITID = 0;
		packet.count = count;
		packet.IsIdentified = true;
		packet.IsDamaged = false;
		packet.refiningLevel = 0;
		other->Send(sizeof(packet), (char*)&packet);
	}
	else
	{
		IVItItem* item = m_pcitemInventoryMgr.SearchItem(0, index);
		CITP* itp;
		if (item == NULL || (itp = g_itpMgr.GetITP(item->GetID())) == NULL)
		{
			g_characterMgr.SendMsg(NULL, this, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			if (other->m_exchangeItemInfo.AID == m_characterInfo.accountID)
				g_characterMgr.SendMsg(NULL, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			return;
		}
		if (m_pcitemInventoryMgr.ConvertPet(item))
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4901, 4, timeGetTime());
			return;
		}
		if (7 == itp->GetType())
			return;
		if (item->IsMovable() & 2)
		{
			ack.result = 2;
			Send(sizeof(ack), (char*)&ack);
			return;
		}

		const short itemCount = item->GetCount();
		if (itemCount < count)
			count = itemCount;
		const int isAddable = other->m_pcitemInventoryMgr.IsAddableMoreItemToBody(item->m_ID, count, this);
		if (isAddable == 0)
		{
			CImitationInventory::lcItem exchangeItem;
			exchangeItem.ITID = item->m_ID;
			exchangeItem.Count = item->GetCount();
			exchangeItem.MakerGID = item->GetMakerGID();
			exchangeItem.HireExpireDate = item->m_hire_expire_date;
			exchangeItem.UniqueID = item->m_unique_identity_number;
			if (CImitationExchangeInventory(m_pcitemInventoryMgr, exchangeItem).GetResult() != CImitationExchangeInventory::RESULT_OK)
			{
				AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x492d, 4, timeGetTime());
				return;
			}
			CARItemPtr removed = m_pcitemInventoryMgr.Remove(0, index, count);
			m_pcitemInventoryMgr.Add(removed, 3, 0, 1, 0);
			ack.result = 0;
			ADD_EXCHANGE_ITEM_PACKET packet;
			SecureZeroMemory(&packet, sizeof(packet));
			packet.PacketType = ADD_EXCHANGE_ITEM_HEADER;
			packet.ITID = item->m_ID;
			packet.count = count;
			packet.IsIdentified = item->m_isIdentified;
			packet.type = (unsigned char)itp->GetType();
			if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
			{
				packet.IsDamaged = ((IVItEquipItem*)item)->m_isDamaged;
				packet.refiningLevel = ((IVItEquipItem*)item)->GetRefiningLevel();
				packet.slot = item->m_slotInfo;
				packet.location = itp->GetLocation(other->m_characterInfo.job);
				packet.viewSprite = itp->GetClass();
				if (0 != item->m_randomOption[0].index)
					*(ITEM_RANDOM_OPTIONS*)packet.randomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
			}
			else
			{
				packet.IsDamaged = false;
				packet.refiningLevel = 0;
				packet.slot = item->m_slotInfo;
			}
			other->Send(sizeof(packet), (char*)&packet);
		}
		else
		{
			switch (isAddable)
			{
			case 1: ack.result = 1; break;
			case CPCItemInventoryMgr::BODYITEM_NO_PLACE: ack.result = 3; break;
			case 3:
			case CPCItemInventoryMgr::BODYITEM_TOO_MANY: ack.result = 4; break;
			}
		}
	}
	Send(sizeof(ack), (char*)&ack);
}

#include "Skills/SK_RA_SENSITIVEKEEN.h"


// OFFSET: 0x00485325
// FUNCTION: fn_03840
void CPC::DetectHidingCharacter(int range, SKILLATTACK_MSG* msg, int plusAttPower, int xPos, int yPos)
{
	const std::vector<CCharacter*> list = SkillStuff::GetNeighborCharacterList(m_mapRes, m_pathInfo.m_moveInfo.xPos + xPos, m_pathInfo.m_moveInfo.yPos + yPos, range);
	bool isWugBiteInvoked = false;
	for (std::vector<CCharacter*>::const_iterator it = list.begin(); it != list.end(); ++it)
	{
		CCharacter* other = *it;
		int x = 0;
		int y = 0;
		other->GetParameterValue(VAR_CURXPOS, x);
		other->GetParameterValue(VAR_CURYPOS, y);
		switch (other->GetType())
		{
		case PC_TYPE:
		case NPC_MOB_TYPE:
		{
			int isDetected = DetectAndReleaseHidingState(other);
			if (msg != NULL)
			{
				if (msg->SKID == SKID_RA_SENSITIVEKEEN && other->GetEffective(EFST_ANKLESNARE, 0))
				{
					CSkill* skill = CCharacterMgr::GetObj()->GetSkill(SKID_HT_ANKLESNARE, x, y, m_mapRes);
					if (skill != NULL)
					{
						other->ResetEffective(EFST_ANKLESNARE, 0);
						if (skill->m_trapState != TRAP_DESTROY)
							skill->SetExpireTime(0);
					}
				}
				if (msg->SKID == SKID_NC_INFRAREDSCAN)
				{
					isDetected = 0;
					if (other != this && other->IsTarget(this, 0))
						other->SetEffective(EFST_INFRAREDSCAN, 5000, 20, 0, 0, 0);
				}
			}
			if (isDetected == 0 || msg == NULL)
				break;
			msg->targetAID = other->GetAccountID();
			SkillAttack(msg, plusAttPower, 100, false);
			if (isWugBiteInvoked || msg->SKID != SKID_RA_SENSITIVEKEEN || msg->skLevel <= 0)
				break;
			if (m_pcSkill.GetSkillLevel(SKID_RA_WUGBITE, 0) <= 0)
				break;
			const bool isTarget = other != this && other->IsTarget(this, 0);
			if (isTarget == false)
				break;
			static const SK_RA_SENSITIVEKEEN* cpSK_RA_SENSITIVEKEEN = static_cast<const SK_RA_SENSITIVEKEEN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_SENSITIVEKEEN));
			if (GetServerRandom(0, 20000) % 100 < cpSK_RA_SENSITIVEKEEN->GetRA_WUGBITEInvokePercent(msg->skLevel))
			{
				isWugBiteInvoked = true;
				COMMAND_QUEUE command;
				command.commandID = USE_AUTOSPELL_IN;
				command.executionTime = GetAttackMotionTime() + timeGetTime();
				command.sender = GetAccountID();
				command.par1 = SKID_RA_WUGBITE;
				command.par2 = other->GetAccountID();
				command.par3 = m_pcSkill.GetSkillLevel(SKID_RA_WUGBITE, 0);
				command.par4 = 0;
				InsertCommand(&command);
			}
			break;
		}
		case 3:
		{
			int job;
			other->GetParameterValue(VAR_JOB, job);
			CSkill* skill = (CSkill*)other;
			if (job != JT_TRAPBOOM && msg != NULL && msg->SKID == SKID_RA_SENSITIVEKEEN && skill->m_trapState != TRAP_DESTROY
				&& ((skill->m_property & 1) || skill->GetSKID() == 2238 || skill->GetSKID() == 2239))
			{
				CCharacter* master = skill->GetMasterCharacter();
				if (master != NULL && master->GetType() == PC_TYPE && CPC::GetCategorySecondJob(((CPC*)master)->m_characterInfo.job) == 11)
				{
					skill->SetExpireTime(0);
					const int trapItem = skill->GetInstantVar((CInstantVar::enumVAR)18);
					const int ITID = trapItem ? trapItem : 1065;
					CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
					if (item.get() == NULL)
						return;
					item->m_isIdentified = false;
					ITEM_INFO info;
					info.IsIdentified = false;
					info.count = 1;
					info.xPos = x;
					info.yPos = y;
					info.mapRes = m_mapRes;
					info.IsDamaged = false;
					info.RefiningLevel = 0;
					CopyEquipItemSlotInfo(&info.slot, NULL);
					CITP* itp = g_itpMgr.GetITP(ITID);
					if (itp != NULL && CCharacterMgr::GetObj()->CreateItem(itp, &info) != NULL)
						AEGIS_ADDITEMLOG(0, (CPC*)master, NULL, item, 0, info.count, 0, "", 0);
						}
					}
			switch (job)
			{
			case JT_TRAP_BLASTMINE:
			case JT_TRAP_SKIDTRAP:
			case JT_TRAP_ANKLESNARE:
			case JT_TRAP_LANDMINE:
			case JT_TRAP_SHOCKWAVE:
			case JT_TRAP_SANDMAN:
			case JT_TRAP_FLASHER:
			case JT_TRAP_FREEZINGTRAP:
			case JT_TRAP_CLAYMORETRAP:
			case 153:
				if (skill->m_trapState == TRAP_HIDDEN)
				{
					skill->m_trapState = TRAP_NORMAL;
					skill->NotifyUpdateSkillInfo();
				}
				break;
			}
			break;
		}
		}
	}
}

namespace
{
inline int GetCharacterMapID(CCharacter* in_cpCharacter)
{
	int mapID = 0;
	in_cpCharacter->GetParameterValue(VAR_MAPID, mapID);
	return mapID;
}

__forceinline int GetPartyShardEXPPercent(int in_Count)
{
	static int Tbl[12] = { 0, 20, 40, 60, 80, 100, 120, 140, 160, 180, 200, 220 };
	if (!CGVar::GetObj()->IsPartySharedBonus())  // 0x498731
		return 0;
	return Tbl[min(_countof(Tbl), max(1, in_Count)) - 1];
}

__forceinline int GetPartyShardJOBEXPPercent(int in_Count)
{
	static int Tbl[12] = { 0, 20, 40, 60, 80, 100, 120, 140, 160, 180, 200, 220 };
	return Tbl[min(_countof(Tbl), max(1, in_Count)) - 1];  // the job experience doesn't ask IsPartySharedBonus (0x498808)
}
}


// OFFSET: 0x00498706
// FUNCTION: fn_04205
void CPC::OnShareExp(CCharacter* from, int exp)
{
	if (!IsShareEnable())
		return;
	int count = GetPartyMemberCountInMyMap();
	exp = (int)((double)(GetPartyShardEXPPercent(count) * exp) / 100.0 + exp);
	int each = exp / (count < 1 ? 1 : count) + 1;
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member != NULL)
		{
			int mapID = 0;
			member->GetParameterValue(VAR_MAPID, mapID);
			if (member->GetState() != CHARACTER_STATE_DEAD && m_characterInfo.mapID == mapID)
			CCharacterMgr::GetObj()->SendMsg(from, member, CM_ADD_EXP, each, 0, 0, MSGpar::CVar());
		}
	}
}

// OFFSET: 0x004987F1
// FUNCTION: fn_04206
void CPC::OnShareJobExp(CCharacter* from, int exp)
{
	if (!IsShareEnable())
		return;
	int count = GetPartyMemberCountInMyMap();
	exp = (int)((double)(GetPartyShardJOBEXPPercent(count) * exp) / 100.0 + exp);
	int each = exp / max(1, count) + 1;
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member != NULL)
		{
		int mapID = 0;
		member->GetParameterValue(VAR_MAPID, mapID);
		if (member->GetState() != CHARACTER_STATE_DEAD && m_characterInfo.mapID == mapID)
			CCharacterMgr::GetObj()->SendMsg(from, member, CM_ADD_JOBEXP, each, 0, 0, MSGpar::CVar());
		}
	}
}

#include "NpcPet.h"
#include "ItemServer/specialitemmgr.h"


#pragma pack(push, 1)
struct PACKET_ZC_PROPERTY_PET
{
	short PacketType;
	char szName[24];
	unsigned char bModified;
	short nLevel;
	short nFullness;
	short nRelationship;
	unsigned short ITID;
	short job;
};
#pragma pack(pop)

// OFFSET: 0x0048A7F8
// FUNCTION: fn_03953
void CPC::GetPetEggInfo(int index)
{
	IVItItem* item = m_pcitemInventoryMgr.SearchItem(0, (short)index);
	if (item == NULL || !g_petDefaultValue.IsPetEgg(item->m_ID))
		return;
	PET_PROPERTY pet;
	pet.dbkey = (int)item->GetUniqueIdentityNumV2();
	unsigned long GID = 0;
	if (!InstanceCPetDB()->Get_WithGID(&pet, GID))
		return;
	PACKET_ZC_PROPERTY_PET packet;
	packet.PacketType = HEADER_ZC_PROPERTY_PET;
	memcpy_s(packet.szName, 24, pet.name, 24);
	packet.bModified = (unsigned char)pet.modified;
	packet.nLevel = (short)pet.level;
	packet.nFullness = (short)pet.fullness;
	packet.nRelationship = (short)pet.relationship;
	packet.ITID = (unsigned short)pet.accessary;
	packet.job = (short)pet.spriteType;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048111A
// FUNCTION: fn_03794
void CPC::CallPet(IVItEquipItem* egg)
{
	if (GetMyPetObject() != NULL)
		return;
	PET_PROPERTY pet;
	pet.dbkey = (int)egg->GetUniqueIdentityNumV2();
	unsigned long GID = 0;
	if (!InstanceCPetDB()->Get_WithGID(&pet, GID))
	{
		ConsumeItem(0, 1, egg, 0);
		return;
	}
	m_isPetOwner = true;
	int x;
	int y;
	GetParameterValue(VAR_CURXPOS, x);
	GetParameterValue(VAR_CURYPOS, y);
	CNPC* npc = CallMonster(pet.spriteType, x, y, m_characterInfo.mapName, pet.name, GetAccountID(), GetCharacterID(), 30);
	if (npc == NULL)
		return;
	npc->SetSpeed(GetSpeed());
	m_myPetID = npc->GetAccountID();
	static_cast<CNpcPet*>(npc)->m_ownerAID = GetAccountID();
	((CNpcPet*)npc)->InitPetProperty(pet);
	const unsigned long ITID = egg->m_ID;
	g_specialItmMgr.SendMsg(ITID, 2, GetAccountID(), 0);
	static_cast<CNpcPet*>(npc)->SendPetState(6, 1);  // 0x48121c
}

// OFFSET: 0x0048C8A4
// FUNCTION: fn_04010
bool CPC::IsCaptureSuccess(CNPC* npc, int trap)
{
	PET_INFO* info = g_petDefaultValue.GetDefaultValue(npc->m_characterInfo.job);
	if (info == NULL)
		return false;
	float percent = (float)info->iCapturePercent;
	int hp;
	int maxHp;
	npc->GetParameterValue(VAR_HP, hp);
	npc->GetParameterValue(VAR_MAXHP, maxHp);
	percent = percent + (double)((1.0 - (float)hp / (float)maxHp) * percent);
	return GetServerRandom(0, 20000) % 100 < (int)percent;
}

// OFFSET: 0x0049D856
// FUNCTION: fn_04264
void CPC::Reset()
{
	ResetEffective(EFST_CASH_BOSS_ALARM, 0);
	ResetEffective(EFST_DEVOTION, 0);
	m_eventNo = 0;
	memset(&m_characterInfo, 0, sizeof(CharacterInfo));
	m_whisperExRegister.erase(m_whisperExRegister.begin(), m_whisperExRegister.end());
	m_pathInfo.Reset();
	m_neighborCache.Reset();
	m_pcitemInventoryMgr.Reset();
	m_pcSkill.Reset(false);
	m_pcBattle.Reset();
	m_captureItemList.clear();
	m_useIncubator = 0;
	m_isPetOwner = false;
	m_effectiveList.clear();
	m_effectStateTimeL.clear();
	m_disappearHP_ItemList.clear();
	m_disappearSP_ItemList.clear();
	ClearDevotionList();
	for (std::map<int, std::map<unsigned short, AmountValue> >::iterator it = m_statusEffInfo.begin(); it != m_statusEffInfo.end(); )
	{
		it->second.erase(it->second.begin(), it->second.end());
		it = m_statusEffInfo.erase(it);
	}
	m_statusEffInfo.clear();
	ResetCommandQueue();
	m_questEvent.Reset();
	m_palmstrikeList.erase(m_palmstrikeList.begin(), m_palmstrikeList.end());
	memset(&m_familyInfo, 0, sizeof(m_familyInfo));
	m_HireItemCtrl.Reset();
	ResetItemScriptEvent();
	m_scrollItemIndex = 0;
	m_pcproperty->Reset();
	m_isProgress = false;
	m_open_simpleCashShop = false;
	m_clientVersion = 0;
	ClearElemental();
	m_PropertyWalkList.clear();
	m_collectionItemList.clear();
	m_entryQueueName.clear();
	m_lobbyName.clear();
	m_mailWriteState = 0;
	ResetShownNpcs();
	m_equipmentEffects.Clear();
	m_rootTwistTargets.Clear();
	ResetToldPlayers();
	m_givenEfst.clear();
	m_openWindows = 0;
}

// OFFSET: 0x0049DF0F
// FUNCTION: fn_04269
void CPC::ResetToldPlayers()  // 0x49df0f
{
	m_toldPlayers.clear();
}

#include "ScriptEventMgr.h"

// OFFSET: 0x0049E356
// FUNCTION: fn_04274
void CPC::ResetItemScriptEvent()
{
	if (m_itemScriptEventNo != 0)
		g_scriptEventMgr.RemoveEvent(m_itemScriptEventNo);
	m_itemScriptEventNo = 0;
}

#include "MonParameterMgr.h"
namespace
{
// the eight cells around a summoner, where its monster may appear
// OFFSET: 0x0048B5F6
// FUNCTION: fn_03982
std::vector<std::pair<int, int> > GetSummonPosDisTbl()
{
	std::vector<std::pair<int, int> > tbl;
	tbl.push_back(std::pair<int, int>(-1, -1));
	tbl.push_back(std::pair<int, int>(0, -1));
	tbl.push_back(std::pair<int, int>(1, -1));
	tbl.push_back(std::pair<int, int>(1, 0));
	tbl.push_back(std::pair<int, int>(1, 1));
	tbl.push_back(std::pair<int, int>(0, 1));
	tbl.push_back(std::pair<int, int>(-1, 1));
	tbl.push_back(std::pair<int, int>(-1, 0));
	return tbl;
}
}


// OFFSET: 0x00498E2F
// FUNCTION: fn_04218
void CPC::OnSummon(int table)
{
	if (table == 0)
		return;
	int job = 0;
	int npcType = 0;
	if (!g_summonMonsterTable.GetRandomMatch(table, job, npcType))
		return;
	const char* name = g_monParameter.GetMonsterName(job);
	if (name == NULL)
		return;
	int xPos = m_pathInfo.m_moveInfo.xPos;
	int yPos = m_pathInfo.m_moveInfo.yPos;
	CMapRes* mapRes = m_mapRes;
	static std::vector<std::pair<int, int> > disTbl = GetSummonPosDisTbl();
	std::vector<std::pair<int, int> > posList;
	for (std::vector<std::pair<int, int> >::iterator it = disTbl.begin(); it != disTbl.end(); ++it)
	{
		int x = it->first;
		int y = it->second;
		x += xPos;
		y += yPos;
		if (mapRes->IsMovableCell(x, y))
			posList.push_back(std::pair<int, int>(x, y));
	}
	int summonX = xPos;
	int summonY = yPos;
	if (!posList.empty())
	{
		std::random_shuffle(posList.begin(), posList.end());
		summonX = posList.front().first;
		summonY = posList.front().second;
	}
	CallMonster(job, summonX, summonY, m_characterInfo.mapName, name, 0, 0, npcType);
}

#include "MAKABLEITEM_INFO.h"
#include "MakingLog.h"
extern CMakingLog g_makingLog;
  // CProcessMgr.cpp

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQMAKINGITEM
{
	short PacketType;
	short result;
	ITEMID ITID;
};
#pragma pack(pop)

// OFFSET: 0x0049D319
// FUNCTION: fn_04261
void CPC::ReqMakingItem(MAKABLEITEM_INFO* info)
{
	if (info == NULL)
		return;
	PACKET_ZC_ACK_REQMAKINGITEM packet;
	packet.PacketType = HEADER_ZC_ACK_REQMAKINGITEM;
	packet.ITID = info->ITID;
	for (int i = 0; i < 3; i++)
	{
		if (info->material_ID[i] != 0)
		{
			IVItItem* item = m_pcitemInventoryMgr.SearchItemByID(0, info->material_ID[i]);
			if (item == NULL)
			{
				packet.result = 1;
				Send(sizeof(packet), (char*)&packet);
				return;
			}
			m_pcitemInventoryMgr.DeleteItem(0, item->m_index, 1);
		}
	}
	if (m_pcSkill.IsMakableItemBySkill(info->ITID) != 0
		&& m_pcSkill.IsMakableItemByItem(info->ITID) != 0
		&& m_pcSkill.ManufactureItem(info->ITID, 1, info) != 0)
	{
		packet.result = 0;
		Send(sizeof(packet), (char*)&packet);
		MulticastEffect(3);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMakingLogDB"));
		CMakingLogDB* makingLogDB = static_cast<CMakingLogDB*>(logWork.get());
		if (makingLogDB != NULL)
		{
			makingLogDB->SetMakingLog(this, 1, info->ITID, info->material_ID[0], info->material_ID[1], info->material_ID[2]);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		return;
	}
	packet.result = 1;
	Send(sizeof(packet), (char*)&packet);
	MulticastEffect(2);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMakingLogDB"));
	CMakingLogDB* makingLogDB = static_cast<CMakingLogDB*>(logWork.get());
	if (makingLogDB != NULL)
	{
		makingLogDB->SetMakingLog(this, 0, info->ITID, info->material_ID[0], info->material_ID[1], info->material_ID[2]);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}

// OFFSET: 0x0048A668
// FUNCTION: fn_03952
int CPC::GetPetEgg(int monsterType, int in_LogType)
{
	MONPARAMETER* param = g_monParameter.GetMonParameter(monsterType);
	if (param == NULL)
		return 1;
	PET_INFO* info = g_petDefaultValue.GetDefaultValue(monsterType);
	if (info == NULL)
		return 2;
	int egg = info->nPetEgg;
	const char* name = g_monParameter.GetMonsterName(monsterType);
	if (name == NULL)
		return 3;
	PET_PROPERTY pet;
	memcpy_s(pet.name, sizeof(pet.name), name, sizeof(pet.name));
	pet.modified = 0;
	pet.spriteType = monsterType;
	pet.level = param->LV;
	pet.fullness = 25;
	pet.relationship = 250;
	pet.accessary = 0;
	IVItItem* item = OnAddItem(egg, 2, 0, 0, false, (2));
	if (item != NULL && InstanceCPetDB()->Insert_WithGID(&pet, GetCharacterID()))
	{
		item->SetUniqueIdentityNumV2(pet.dbkey);
		const char* mapName = m_mapRes != NULL ? m_mapRes->m_mapName : NULL;
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPetLogDB"));
		CPetLogDB* petLogDB = static_cast<CPetLogDB*>(logWork.get());
		if (petLogDB != NULL)
		{
			petLogDB->SetPetLog(GetCharacterID(), pet, mapName, in_LogType);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	return 0;
}

#include "CVarLenPacketPtr.h"


#pragma pack(push, 1)
struct PACKET_ZC_SHOWSCRIPT
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
};
#pragma pack(pop)

// OFFSET: 0x004989FD
// FUNCTION: fn_04211
void CPC::OnShowScript(const char* in_Script)
{
	CVarLenPacketPtr<PACKET_ZC_SHOWSCRIPT, 128> packet;
	packet->PacketType = HEADER_ZC_SHOWSCRIPT;
	packet->AID = GetAccountID();
	const unsigned int len = strlen(in_Script) + 1;
	if (len >= 128)
		packet.add((unsigned char*)in_Script, 128);
	else
		packet.add((unsigned char*)in_Script, len);
	packet->PacketLength = packet.size();
	Send(packet->PacketLength, packet);
	MultiCast(packet, packet->PacketLength);
}

#pragma pack(push, 1)
struct PACKET_ZC_WHISPER_SERVER  // 0x97, the text follows
{
	short PacketType;
	unsigned short PacketLength;
	char Sender[24];
	int isAdmin;
};
#pragma pack(pop)


// ASB6 0x45b36d (name ours): a whisper from "SERVER"
// OFFSET: 0x0049EB95
// FUNCTION: fn_04302
void CPC::SendServerWhisper(const char* in_Text , ...)
{
	CVarLenPacketPtr<PACKET_ZC_WHISPER_SERVER, 100> packet;
	packet->PacketType = HEADER_ZC_WHISPER;
	strcpy(packet->Sender, "SERVER");
	packet.add((unsigned char*)in_Text, strlen(in_Text) + 1);
	packet->PacketLength = packet.size();
	Send((unsigned short)packet->PacketLength, packet);
}

// OFFSET: 0x004A0A2F
// FUNCTION: fn_04361
void CPC::TransferSKILLtoPARTYmember(CCharacter* const in_cpSource, int in_SKID, int in_SKLevel, int in_Par1, int in_Par2, int in_Par3)
{
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member == NULL || member == this || member == in_cpSource)
			continue;
		if (!in_cpSource->IsMyArea(member, 18))
			continue;
		int state = 111;
		state = member->GetEffective(state, 0);
		if (state != 0)
			continue;
		int hide = 0;
		member->GetParameterValue(VAR_ISMAGICIMMUNE, hide);
		if (hide != 0)
			continue;
		CCharacterMgr::GetObj()->SendMsg(NULL, member, CM_SETEFFECTIVE, in_Par1, in_Par2, in_Par3, MSGpar::CVar());
		NotifyUseSkill(in_SKID, member->GetAccountID(), member->GetAccountID(), in_SKLevel, true);
	}
}

#include "RoomMgr.h"


#pragma pack(push, 1)
struct PACKET_ZC_ROOM_NEWENTRY
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long roomID;
	short maxcount;
	short curcount;
	unsigned char type;
};
struct PACKET_ZN_PROGRESS_ANSWER
{
	short PacketType;
	unsigned long NAID;
	unsigned long AID;
	unsigned char kind;
	unsigned long value;
};
#pragma pack(pop)

// OFFSET: 0x0049E3D8
// FUNCTION: fn_04276
void CPC::RoomNewEntry(unsigned long roomID)
{
	PACKET_ZC_ROOM_NEWENTRY packet;
	char title[128];
	packet.PacketType = HEADER_ZC_ROOM_NEWENTRY;
	packet.AID = g_roomMgr.GetOwner(roomID);
	packet.curcount = g_roomMgr.GetSize(roomID);
	packet.maxcount = g_roomMgr.GetMaxSize(roomID);
	packet.roomID = roomID;
	packet.type = g_roomMgr.GetType(roomID);
	if (g_roomMgr.GetRoomName(roomID) == NULL)
		return;
	strncpy(title, g_roomMgr.GetRoomName(roomID), 128);
	packet.PacketLength = strlen(title) + sizeof(packet);
	Send(sizeof(packet), (char*)&packet);
	Send(strlen(title), title);
}

// OFFSET: 0x00498D31
// FUNCTION: fn_04216
void CPC::OnStopedProgress()
{
	unsigned long now = GetTickCount();
	m_characterTimeInfo.LastNPCEventAnswerTime = now;
	if (m_isValid == 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 32120, 4, timeGetTime());
		return;
	}
	if (GetState() == CHARACTER_STATE_DEAD)
		return;
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_lastNPCAID, 1);
	if (npc == NULL || m_eventNo == 0 || !IsMyArea(npc, 18) || npc->GetType() != NPC_EVT_TYPE)
		return;
	m_isProgress = false;
	PACKET_ZN_PROGRESS_ANSWER packet = { 0 };
	packet.PacketType = HEADER_ZN_ANSWER;
	packet.AID = GetAccountID();
	packet.NAID = npc->GetAccountID();
	packet.kind = 0;
	CCharacterMgr::GetObj()->SendToNPCServer(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048FCFF
// FUNCTION: fn_04083
void CPC::MulticastRoomNewEntry(unsigned long roomID)
{
	if (g_roomMgr.GetOwner(roomID) != m_characterInfo.accountID)
		return;
	std::vector<ClientCache*>& list = m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CPC* other = CCharacterMgr::GetObj()->FindCharacterByIndex((*it)->AID, 0);
		if (other == NULL)
			continue;
		if (other->GetRoomID() != GetRoomID() && m_pcClientUpdater.IsMyArea(other, 15))
			CCharacterMgr::GetObj()->SendMsg(this, other, CM_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_REQ_PASSWORD
{
	short PacketType;
	short Info;
};
#pragma pack(pop)

// OFFSET: 0x00491EC2
// FUNCTION: fn_04124
void CPC::OnCM_NOTIFY_STOREDITEM()
{
	_STORE_PASSWORD_INFO* info = &m_storePasswordInfo;
	if (info->Password == 0 && InstanceCStorePasswordDB()->GetStorePassword(m_characterInfo.accountID, *info) == -1)
	{
		info->Password = 0;
		return;
	}
	if (m_storePasswordInfo.PanaltyTime != 0)
	{
		if ((unsigned long)_time32(NULL) < m_storePasswordInfo.PanaltyTime)
		{
			PACKET_ZC_REQ_PASSWORD packet;
			packet.PacketType = HEADER_ZC_REQ_STORE_PASSWORD;
			packet.Info = 8;
			Send(4, (char*)&packet);
			return;
		}
		m_storePasswordInfo.PanaltyTime = 0;
		InstanceCStorePasswordDB()->UpdateStorePassword(m_characterInfo.accountID, *info);
	}
	PACKET_ZC_REQ_PASSWORD packet;
	packet.PacketType = HEADER_ZC_REQ_STORE_PASSWORD;
	packet.Info = info->Password != -1;
	Send(4, (char*)&packet);
	OpenPasswordWindow(false);  // 0x491f70
}

// OFFSET: 0x00491DEB
// FUNCTION: fn_04123
void CPC::OnCM_NOTIFY_CASHITEM()
{
	_CASHSHOP_PASSWORD_INFO* info = &m_CashPasswordInfo;
	if (info->Password == 0 && InstanceCStorePasswordDB()->GetCashPassword(m_characterInfo.accountID, *info) == -1)
	{
		info->Password = 0;
		return;
	}
	if (m_CashPasswordInfo.PanaltyTime != 0)
	{
		if ((unsigned long)_time32(NULL) < m_CashPasswordInfo.PanaltyTime)
		{
			PACKET_ZC_REQ_PASSWORD packet;
			packet.PacketType = HEADER_ZC_REQ_CASH_PASSWORD;
			packet.Info = 8;
			Send(4, (char*)&packet);
			return;
		}
		m_CashPasswordInfo.PanaltyTime = 0;
		InstanceCStorePasswordDB()->UpdateCashPassword(m_characterInfo.accountID, *info);
	}
	PACKET_ZC_REQ_PASSWORD packet;
	packet.PacketType = HEADER_ZC_REQ_CASH_PASSWORD;
	packet.Info = info->Password != -1;
	Send(4, (char*)&packet);
	OpenPasswordWindow(true);  // 0x491e99
}

static int itemID = 7621;
  // the Token of Siegfried

// ASB6 0x457515 (name ours)
// OFFSET: 0x0048B1F1
// FUNCTION: fn_03966
static std::vector<int> GetStandingResurrectionItemList()
{
	std::vector<int> itemIDs;
	itemIDs.push_back(7621);
	itemIDs.push_back(6833);
	itemIDs.push_back(6316);
	itemIDs.push_back(6293);
	itemIDs.push_back(25310);  // 0x48b265
	return itemIDs;
}

// OFFSET: 0x00498B0A
// FUNCTION: fn_04214
void CPC::OnStandingResurrection()
{
	static const std::vector<int> s_itemIDs = GetStandingResurrectionItemList();
	if (!IsDeadState())
		return;
	if (GetEffective(EFST_HELLPOWER, 0) != 0)
		return;
	// the first of these that the player has
	IVItItem* item = NULL;
	for (std::vector<int>::const_iterator iter = s_itemIDs.begin(); iter != s_itemIDs.end(); ++iter)
	{
		item = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)*iter);
		if (item != NULL)
			break;
	}
	if (item != NULL && 0 < (int)item->m_ID && ConsumeItem(item->m_ID, 1, item, 0) == 1)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_USEITEM, this, NULL, item, 0, 1, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		OnResurrection(100, 0);
		UpdateParameterValue(VAR_SP, GetMaxSP());
	}
	else
	{
		int level = GetEffective(EFST_LIGHT_OF_REGENE, 0);
		if (level <= 0)  // 0x457631
			return;
		OnResurrection(level * 20, 0);
		ResetEffective(EFST_LIGHT_OF_REGENE, 0);
	}
	OnShowEffect(140);
	OnShowEffect(77);
}

// OFFSET: 0x00488A2A
// FUNCTION: fn_03929
bool CPC::GetMEventItemName(int in_Index, std::string& out_Name)
{
	if (!m_mobileEvent.m_isLoaded && !m_mobileEvent.Load(GetAccountID()))
		return false;
	m_mobileEvent.GetMEventItemName(in_Index, out_Name);
	return true;
}

// OFFSET: 0x004889F2
// FUNCTION: fn_03928
bool CPC::GetMEventItemID(int in_Index, int& out_ItemID)
{
	if (!m_mobileEvent.m_isLoaded && !m_mobileEvent.Load(GetAccountID()))
		return false;
	m_mobileEvent.GetMEventItemID(in_Index, out_ItemID);
	return true;
}

// OFFSET: 0x00488871
// FUNCTION: fn_03927
bool CPC::GetMEventItem(int in_Index, int& out_ItemID, short& out_Count)
{
	const bool isLoaded = m_mobileEvent.m_isLoaded;
	if (isLoaded == false)
		return isLoaded;
	bool result = false;
	if (m_mobileEvent.GetMEventItem(in_Index, out_ItemID, out_Count) && !IsMaxWeight(out_ItemID, out_Count)
		&& !IsMaxCount(out_ItemID, out_Count) && m_mobileEvent.DeleteMEventItem(in_Index))
	{
		const short type = g_itpMgr.GetITP(out_ItemID)->GetType();
		if (type == 18)
		{
			IVItItem* item = m_pcitemInventoryMgr.BuyCashPointItem((ITEMID)out_ItemID);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_CASH_MOBILE, this, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			result = true;
		}
		else if (m_pcitemInventoryMgr.UpdateBodyItemCount((ITEMID)out_ItemID, out_Count, 12, false) != NULL)
			result = true;
	}
	return result;
}

namespace
{
const unsigned long EquipLocationTbl[] = {
	0x1, 0x10, 0x20, 0x2, 0x4, 0x40, 0x8, 0x80, 0x100, 0x200, 0x8000, 0x400, 0x800, 0x1000, 0x2000,
	0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0xffff
};
}


// ASB6 0x459104: brings each worn item's effects in line with the map. Where the map makes the item ineffective, its
// values, its special effect and its cards all go; elsewhere the values stay and only blocked special items stop.
// OFFSET: 0x00482512
// FUNCTION: fn_03806
void CPC::CheckBlockEquipItem()
{
	for (int i = 0; EquipLocationTbl[i] != 0xffff; i++)
	{
		IVItEquipItem* item = GetEquipItem(EquipLocationTbl[i]);
		if (item == NULL)
			continue;
		if (IsMapPropertyIneffectiveEquipItem(this, item->m_ID) == true)
		{
			if (item->IsEffectApplied(ITEMEFFECT_STATUS))
			{
				m_pcitemInventoryMgr.m_equipedItem.RemoveItemStatus(item);
				item->ResetEffectApplied(ITEMEFFECT_STATUS);
				UpdateParameterValue(VAR_UNKNOWN_01, 0);
				UpdateParameterValue(VAR_UNKNOWN_05, 0);
				UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
				UpdateParameterValue(VAR_MDEFPOWER, 0);
			}
			if (item->IsEffectApplied(ITEMEFFECT_SPECIAL))
			{
				const ITEMID ITID = item->m_ID;
				g_specialItmMgr.SendMsg(ITID, 4, GetAccountID(), item->m_index);
				item->ResetEffectApplied(ITEMEFFECT_SPECIAL);
				CItemRandomOptMgr::GetObj()->EndEquip(GetCharacterID(), item);
			}
			if (item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)
				continue;
			for (unsigned int j = 0; j < 4; j++)
			{
				if (item->m_slotInfo.info[j] == 0)
					continue;
				if (item->IsEffectApplied(GetCardItemEffect(j)) == true)
				{
					const unsigned short index = item->m_index;
					g_specialItmMgr.SendMsg(item->m_slotInfo.info[j], 4, GetAccountID(), index, j + 1);
					item->ResetEffectApplied(GetCardItemEffect(j));
				}
			}
			continue;
		}
		if (!item->IsEffectApplied(ITEMEFFECT_STATUS))
		{
			m_pcitemInventoryMgr.m_equipedItem.ApplyItemStatus(item);
			item->SetEffectApplied(ITEMEFFECT_STATUS);
			UpdateParameterValue(VAR_UNKNOWN_01, 0);
			UpdateParameterValue(VAR_UNKNOWN_05, 0);
			UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
			UpdateParameterValue(VAR_MDEFPOWER, 0);
		}
		if (IsMapPropertyBlockEquipItem(item->m_ID))
		{
			if (item->IsEffectApplied(ITEMEFFECT_SPECIAL))
			{
				const ITEMID ITID = item->m_ID;
				g_specialItmMgr.SendMsg(ITID, 4, GetAccountID(), item->m_index);
				item->ResetEffectApplied(ITEMEFFECT_SPECIAL);
				CItemRandomOptMgr::GetObj()->EndEquip(GetCharacterID(), item);
			}
		}
		else if (!item->IsEffectApplied(ITEMEFFECT_SPECIAL))
		{
			const ITEMID ITID = item->m_ID;
			g_specialItmMgr.SendMsg(ITID, 2, GetAccountID(), item->m_index);
			item->SetEffectApplied(ITEMEFFECT_SPECIAL);
			CItemRandomOptMgr::GetObj()->StartEquip(GetCharacterID(), item);
		}
		if (item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)
			continue;
		for (unsigned int j = 0; j < 4; j++)
		{
			ITEMID& card = item->m_slotInfo.info[j];
			if (card == 0)
				continue;
			if (IsMapPropertyBlockEquipItem(card))
			{
				if (item->IsEffectApplied(GetCardItemEffect(j)) == true)
				{
					const unsigned short index = item->m_index;
					g_specialItmMgr.SendMsg(card, 4, GetAccountID(), index, j + 1);
					item->ResetEffectApplied(GetCardItemEffect(j));
				}
			}
			else if (!item->IsEffectApplied(GetCardItemEffect(j)))
			{
				const unsigned short index = item->m_index;
				g_specialItmMgr.SendMsg(card, 2, GetAccountID(), index, j + 1);
				item->SetEffectApplied(GetCardItemEffect(j));
			}
		}
	}
}

// OFFSET: 0x0047B9F0
// FUNCTION: fn_03638
bool IsMapPropertyIneffectiveEquipItem(CPC* in_cpPC, ITEMID in_ITID)  // 0x47b9f0
{
	if (!in_cpPC->IsItPossible(42))  // MAPPROPERTY_INEFFECTIVE_EQUIPITEM
		return false;
	return in_cpPC->m_mapRes->IsPropertyIneffectiveEquipItem(in_ITID);
}

// OFFSET: 0x0048CEB4
// FUNCTION: fn_04030
bool CPC::IsMapPropertyBlockEquipItem(int in_ITID)
{
	if (!IsItPossible(36))
		return false;
	return m_mapRes->IsPropertyBlockEquipItem(in_ITID);
}

#include "CashItemShopDB.h"
#include "CashItemShopScript.h"
#include "CMsg.h"


#pragma pack(push, 1)
struct PACKET_ZC_PC_CASH_POINT_UPDATE
{
	short PacketType;
	unsigned long CashPoint;
	short Error;
};
struct PACKET_ZC_DESTROY_ROOM
{
	short PacketType;
	unsigned long roomID;
};
#pragma pack(pop)


#include "NpcEvt.h"
// in_Point: 0 before ASB7
// OFFSET: 0x0049E8BC
// FUNCTION: fn_04292
void CPC::SendNPCCashPoint(unsigned long in_NAID, int in_CashPoint, int in_Point)
{
	CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_lastNPCAID, 1);
	if (npc == NULL || npc->m_npcType != 36 || !IsMyArea(npc, 18))
		return;
	m_CashPoint = in_CashPoint;
	CNpcEvt* shop = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(in_NAID, 1);
	if (shop != NULL)
		shop->OnCashItemList(this, in_CashPoint, in_Point);
}


// OFFSET: 0x00484CDA
// FUNCTION: fn_03829
int CPC::ConvertPetToPetEgg()
{
	CNpcPet* pet = GetMyPetObject();
	if (pet == NULL)
		return 0;
	pet->UpdateDB();
	int renamed = pet->m_renamed;
	if (!m_pcitemInventoryMgr.ConvertPetToPetEgg(pet->m_dbkey, renamed))
		return 0;
	SetPetAutoFeeding(false);
	CCharacterMgr::GetObj()->SendMsg(this, pet, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	pet->SendPetState(6, 0);  // 0x484d27
	m_myPetID = 0;
	m_isPetOwner = false;
	return 1;
}

// OFFSET: 0x00484910
// FUNCTION: fn_03821
void CPC::CommandPet(char in_Command)
{
	switch (in_Command)
	{
	case 0:
		SendMsgToPet(0, 0);
		break;
	case 1:
		OnFeedPet();
		break;
	case 2:
		SendMsgToPet(2, 0);
		break;
	case 3:
		if (GetOpenWindows(OPENWINDOW_MAIL2) != 0)  // 0x4849ce
		{
			SendZCMsg(0xdc5);
			break;
		}
		ConvertPetToPetEgg();
		break;
	case 4:
	{
		CNpcPet* pet = GetMyPetObject();
		if (pet == NULL)
			break;
		short weight = g_itpMgr.GetItemWeight((ITEMID)pet->m_characterInfo.accessory);
		if (weight < 0)
			weight = 0;
		CPCItemInventoryMgr& inventory = m_pcitemInventoryMgr;
		if (inventory.GetBodyItemWeight() + weight > GetBodyMaxItemWeight())
		{
			inventory.NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
			break;
		}
		const short maxSize = (short)(inventory.m_BodyItemExtendSize + 100);
		if (inventory.GetBodyItemSize() > maxSize - 1)
		{
			inventory.NotifyAckAddItemToBody(PICKUP_OVERCOUNT, NULL);
			break;
		}
		pet->ModifyAccessary(0);
		break;
	}
	}
}

// OFFSET: 0x0048FC23
// FUNCTION: fn_04081
void CPC::MulticastDestroyRoom()
{
	PACKET_ZC_DESTROY_ROOM packet;
	unsigned long roomID = GetRoomID();
	packet.PacketType = HEADER_ZC_DESTROY_ROOM;
	packet.roomID = roomID;
	std::vector<ClientCache*>& list = m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CPC* other = CCharacterMgr::GetObj()->FindCharacterByIndex((*it)->AID, 0);
		if (other == NULL)
			continue;
		if (m_pcClientUpdater.IsMyArea(other, 15))
			CCharacterMgr::GetObj()->SendMsg(this, other, CM_DESTROY_ROOM, roomID, 6, (int)&packet, MSGpar::CVar());
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_FEED_PET
{
	short PacketType;
	unsigned char cRet;
	ITEMID ITID;
};
#pragma pack(pop)

// OFFSET: 0x004944FC
// FUNCTION: fn_04160
void CPC::OnFeedPet()
{
	CNpcPet* pet = GetMyPetObject();
	if (pet == NULL)
		return;
	const ITEMID food = pet->GetPetFoodKind();
	bool result;
	IVItItem* const item = m_pcitemInventoryMgr.SearchItemByID(0, food);
	if (item != NULL && ConsumeItem(0, 1, item, 0))
	{
		CAdvancedDBLogMgr::GetObj()->AddItemLog(ITEMLOG_USEITEM, this, NULL, item, 0, 1, 0, 0,
			ThreadText("{ \"RemainCnt\" : %d }", item->GetCount() - 1), 0);  // the target's count, too
		SendMsgToPet(1, 0);
		result = true;
	}
	else
		result = false;
	PACKET_ZC_FEED_PET packet;
	packet.PacketType = HEADER_ZC_FEED_PET;
	packet.cRet = result;
	packet.ITID = food;
	Send(sizeof(packet), (char*)&packet);
}


#include "CRACE_INFO.h"


// OFFSET: 0x00488ED1
// FUNCTION: fn_03938
int CPC::GetModifiedTargetItemDEF(CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL)
		return 0;
	int def = (int)in_cpTarget->GetParameterValue64(VAR_ITEMDEFPOWER);
	int cls;
	in_cpTarget->GetParameterValue(VAR_CLASS, cls);
	const int percent = GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_IGNOREDEFPERCENT, 0) + *(short*)((char*)m_characterInfo.classInfo + cls * 12 + 8);
	if (percent != 0)
		def += percent * def / -100;
	return def;
}

// OFFSET: 0x00488FB2
// FUNCTION: fn_03940
int CPC::GetModifiedTargetItemMDEF(CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL)
		return 0;
	int mdef = (int)in_cpTarget->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
	int cls;
	in_cpTarget->GetParameterValue(VAR_CLASS, cls);
	int percent = GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_IGNOREMDEFPERCENT, 0);
	percent += *(short*)((char*)m_characterInfo.classInfo + cls * 12 + 6);
	if (percent != 0)
		mdef += percent * mdef / -100;
	return mdef;
}

// OFFSET: 0x00488F30
// FUNCTION: fn_03939
int CPC::GetModifiedTargetItemMDEF2(CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL)
		return 0;
	int mdef = (int)in_cpTarget->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
	int cls = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, cls);
	const int percent = GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_IGNOREMDEFPERCENT, 0) + *(short*)((char*)m_characterInfo.classInfo + cls * 12 + 6);
	if (percent > 0)
	{
		int capped = percent > 100 ? 100 : percent;
		mdef = (int)(mdef - capped / 100.0 * mdef);
	}
	return mdef;
}

// OFFSET: 0x0048FADF
// FUNCTION: fn_04078
void CPC::MoveToBattleFieldRespawnPoint(short in_Type, unsigned long in_MoveType)
{
	MAPMOVE_MSG msg;
	msg.type = in_MoveType;
	strcpy(msg.mapName, m_characterInfo.mapName);
	if (2 == in_Type && 0 != m_battleFieldInfo.xPos2 && 0 != m_battleFieldInfo.yPos2)
	{
		msg.xPos = m_battleFieldInfo.xPos2;
		msg.yPos = m_battleFieldInfo.yPos2;
	}
	else
	{
		msg.xPos = m_battleFieldInfo.xPos1;
		msg.yPos = m_battleFieldInfo.yPos1;
	}
	OnMsg(NULL, this, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
}

#include "HuntingList.h"


// OFFSET: 0x0049664F
// FUNCTION: fn_04168
void CPC::OnHuntingList(int in_MobID)
{
	if (m_characterInfo.GroupID == 0)
	{
		m_huntingList.PlusOneCount(in_MobID);
		return;
	}
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member == NULL || !IsMyArea(member, 18) || member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		member->m_huntingList.PlusOneCount(in_MobID);
	}
}

// OFFSET: 0x00498066
// FUNCTION: fn_04193
void CPC::OnQuestHuntingList(int in_MobID)
{
	if (m_characterInfo.GroupID == 0)
	{
		m_questEvent.UpdateMission_Hunt(in_MobID);
		return;
	}
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member == NULL || !IsMyArea(member, 18) || member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		member->m_questEvent.UpdateMission_Hunt(in_MobID);
	}
}

// OFFSET: 0x0049C75A
// FUNCTION: fn_04241
void CPC::ProcessGroundEffective(int in_EfstID, int in_SKID, bool in_bOnSkill)
{
	CSkill* skill = CCharacterMgr::GetObj()->GetSkill(in_SKID, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes);
	if (skill == NULL)
	{
		if (in_bOnSkill)
			UpdateEffectiveTime(in_EfstID, 20000);
		else
			ResetEffective(in_EfstID, 0);
		return;
	}
	if (in_EfstID == 189 && skill->GetMasterCharacter() != this)
	{
		if (skill->GetMasterCharacter()->GetAccountID() != m_pcSkill.GetPartnerAID())
			ResetEffective(EFST_LONGING, 0);
	}
}

#include "AsyncDBWork/SaveCharacterInfoADBWork.h"

// OFFSET: 0x00480B94
// FUNCTION: fn_03785
void CPC::AsyncSaveCharacterInfo(int in_Par)
{
	CSaveCharacterInfoADBWork* work = new CSaveCharacterInfoADBWork(GetAccountID(), GetCharacterID());
	if (work == NULL)
		return;
	GetDBInfo(in_Par, work->m_data);
	memcpy_s(work->m_characterName, 24, m_characterInfo.characterName, 24);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}

#pragma pack(push, 1)
struct PACKET_ZI_REQ_MAKE_GUILD
{
	short PacketType;
	unsigned long GID;
	unsigned long AID;
	char GName[24];
};
#pragma pack(pop)

// OFFSET: 0x0049D52F
// FUNCTION: fn_04262
bool CPC::ReqNpcCreateGuild(char* in_GuildName)
{
	if (strlen(in_GuildName) >= 24 || strlen(in_GuildName) == 0)
		return false;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
		return false;
	PACKET_ZI_REQ_MAKE_GUILD packet;
	packet.PacketType = 0x2ef6;
	packet.AID = m_characterInfo.accountID;
	packet.GID = m_characterInfo.characterID;
	memcpy_s(packet.GName, 24, in_GuildName, 24);
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
	return true;
}

#include "CharInfoDB.h"


#pragma pack(push, 1)
struct PACKET_ZC_SHORTCUT_KEY_LIST_V2
{
	short PacketType;
	unsigned char ShortCutKey[0x10a];
};
#pragma pack(pop)

void CPC::SendShortCutKeyInfo()
{
	PACKET_ZC_SHORTCUT_KEY_LIST_V2 packet;
	packet.PacketType = HEADER_ZC_SHORTCUT_KEY_LIST_V2;
	if (InstanceCCharInfoDB()->GetShortCutKey(GetCharacterID(), m_ShortCutKey) == 0)
		memset(packet.ShortCutKey, 0, sizeof(packet.ShortCutKey));
	else
		memcpy_s(packet.ShortCutKey, sizeof(packet.ShortCutKey), m_ShortCutKey, sizeof(packet.ShortCutKey));
	ForceSend(sizeof(packet), (char*)&packet);
}

#include "AsyncDBWork/SaveBodyItemADBWork.h"

// OFFSET: 0x00480AD7
// FUNCTION: fn_03783
void CPC::AsyncSaveBodyItem()
{
	CSaveBodyItemADBWork* work = CObjectRecycleMgr<CSaveBodyItemADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), GetCharacterID());
	m_pcitemInventoryMgr.GetBodyItemDBFormat(work->m_ItemDBFmtBuffer);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		CObjectRecycleMgr<CSaveBodyItemADBWork>::Instance()->Put(work);
}

#pragma pack(push, 1)
struct PACKET_ZC_BOSS_INFO
{
	short PacketType;
	unsigned char infoType;
	int xPos;
	int yPos;
	short minHours;
	short minMinutes;
	short maxHours;
	short maxMinutes;
	char name[51];
};
#pragma pack(pop)

// OFFSET: 0x0049BC22
// FUNCTION: fn_04223
void CPC::OnUseBossPerception(unsigned long in_Time)
{
	if (m_mapRes == NULL)
		return;
	CNPC* boss = CCharacterMgr::GetObj()->FindBossInMap(m_mapRes->m_mapID);
	if (boss == NULL)
	{
		OnNotifyBossInfo(NULL);
		return;
	}
	SetEffective(EFST_CASH_BOSS_ALARM, in_Time, 1, 0, 0, 1);
	CCharacterMgr::GetObj()->SendMsg(this, boss, CM_REQUEST_BOSSINFO, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004978FE
// FUNCTION: fn_04181
void CPC::OnNotifyBossInfo(char* in_pPacket)
{
	if (in_pPacket == NULL)
	{
		PACKET_ZC_BOSS_INFO packet;
		packet.PacketType = HEADER_ZC_BOSS_INFO;
		packet.infoType = 0;
		strcpy(packet.name, "");
		Send(sizeof(packet), (char*)&packet);
		if (GetEffective(EFST_CASH_BOSS_ALARM, 0))
			ResetEffective(EFST_CASH_BOSS_ALARM, 0);
	}
	else
	{
		Send(sizeof(PACKET_ZC_BOSS_INFO), in_pPacket);
	}
}

#pragma pack(push, 1)
struct PACKET_ZH_SAVECHARINFO
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int AuthCode;
};
#pragma pack(pop)

// FOLDED: fn_03781
void CPC::AsyncSaveALL_AFTER_ACTION_XXX()
{
	PACKET_ZH_SAVECHARINFO packet;
	packet.PacketType = HEADER_ZH_SAVECHARINFO;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	packet.AuthCode = m_characterInfo.AuthCode;
	CCharacterMgr::GetObj()->SendToHServer(sizeof(packet), (char*)&packet);
	const unsigned long homunID = m_pcBattle.m_myHomunID;
	if (homunID != 0)
		CCharacterMgr::GetObj()->SendMsg(this, homunID, CM_SAVE_CHARINFO, GetCharacterID(), 0, 0, MSGpar::CVar());
}



// OFFSET: 0x00480987
// FUNCTION: fn_03780
bool CPC::AsyncMonopolyProcess()
{
	if (nullptr != m_AsyncMonopolyProcessPtr)
	{
		if (!(*m_AsyncMonopolyProcessPtr)())
			m_AsyncMonopolyProcessPtr.reset();
		return true;
	}
	return false;
}


#include "EStateTypeInfoMgr.h"


// OFFSET: 0x004882D2
// FUNCTION: fn_03907
void CPC::GetEfstListDBFmt_And_UpdateResetFlag(std::vector<Effect3rd::tagEffect3rdDBFmt>& out_List, const bool in_bResetFlag)
{
	__int64 alignmentNeed = 0;  // ASB6's frame is 8-aligned here (GLOSSARY "Alignment need")
	unsigned long now = timeGetTime();
	for (std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.begin(); it != m_effectiveList.end(); ++it)
	{
		int efstID = it->first;
		EFFECTIVE_INFO info = it->second;
		if (!EStateTypeInfoMgr::GetObj()->IsSave(now, efstID, info))
			continue;
		if (efstID == 630)
		{
			EFFECTIVE_INFO* other = GetEffectiveInfo(631);
			if (other != NULL && other->val[0] != 0)
			{
				unsigned long elapsed = now - other->val[0];
				const int left = info.val[0] - elapsed;
				info.val[0] = (elapsed < (unsigned long)info.val[0]) ? left : 0;
			}
		}
		int remain = (info.time == 9999) ? 0 : info.time - now;

		Effect3rd::tagEffect3rdDBFmt data(efstID, info.TotalMS, remain == 9999 ? 9998 : remain, info.val[0], info.val[1], info.val[2]);
		out_List.push_back(data);
		if (!in_bResetFlag)
			it->second.bDeleteDBWhenReset = 1;
	}
}

// OFFSET: 0x00480A35
// FUNCTION: fn_03782
void CPC::AsyncSaveALL_AFTER_ACTION_NONE()
{
	PACKET_ZH_SAVECHARINFO packet;
	packet.PacketType = HEADER_ZH_SAVECHARINFO;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	packet.AuthCode = m_characterInfo.AuthCode;
	CCharacterMgr::GetObj()->SendToHServer(sizeof(packet), (char*)&packet);
	const unsigned long homunID = m_pcBattle.m_myHomunID;
	if (homunID != 0)
		CCharacterMgr::GetObj()->SendMsg(this, homunID, CM_SAVE_CHARINFO, GetCharacterID(), 0, 0, MSGpar::CVar());
	Request request;
	if (m_isGuildStoreOpen)
	{
		request.SetID(21);
		m_pcitemInventoryMgr.Save(&request);
	}
	else
	{
		request.SetID(4);
		m_pcitemInventoryMgr.Save(&request);
	}
}

// OFFSET: 0x00491B83
// FUNCTION: fn_04120
void CPC::OnBlessingFromAcolyte(CCharacter* from, int in_Unused, int level, int time)
{
	if (GetEffective(EFST_PROPERTYUNDEAD, 0))
	{
		if (m_HPAmount != 1)
			NotifySkillAction(from, from, this, 1, 1, 1, SKID_SM_BASH);
		return;
	}
	ResetEffective(EFST_REBOUND, 0);
	if (GetHealthState() & HEALTHSTATE_CURSE)
	{
		ResetHealthState(2);
		return;
	}
	if (GetBodyState() == BODYSTATE_STONECURSE)
	{
		SetBodyStateTimeInfo(0, 0, 0);
		return;
	}
	SetEffective(EFST_BLESSING, level, in_Unused, time, 0, 0);  // 0x491c17: the first number is the stat bonus, the third the hit bonus
}

#include "PCItem.h"
#include "CPubScheduler.h"
#include "CharInfoDB.h"
extern int g_freeServer;


// OFFSET: 0x0048C16A
// FUNCTION: fn_03994
void MannerPointInfo::Init(CPC* owner)
{
	m_owner = owner;
	Reset();
}

// OFFSET: 0x0049DA5A
// FUNCTION: fn_04265
void MannerPointInfo::Reset()
{
	m_list.erase(m_list.begin(), m_list.end());
}

// OFFSET: 0x0048F7D0
// FUNCTION: fn_04072
int MannerPointInfo::LoadMPInfo()
{
	return InstanceCCharInfoDB()->LoadMPInfo(m_owner->GetAccountID(), &m_list, m_lastDay);
}


// OFFSET: 0x0070DA4A
// FUNCTION: fn_19646
void CPCStore::Init()
{
	m_isTakeOnly = false;
}

namespace
{
class CSessionIdnetityKeyGenerator
{
public:
	// INLINED
	CSessionIdnetityKeyGenerator() : m_lastKey(0) {}
	// INLINED
	virtual ~CSessionIdnetityKeyGenerator() {}
	// INLINED
	__int64 Create() { return ++m_lastKey; }

private:
	__int64 m_lastKey;
};

// GLOBAL: gl_04095
CSessionIdnetityKeyGenerator s_sessionIdentityKeyGenerator;
}

// OFFSET: 0x0059AAA8
// FUNCTION: fn_08783
void CPC::ClearLottoNumbers()
{
	memset(&m_lottoNumbers, 0, sizeof(m_lottoNumbers));
}

// OFFSET: 0x0048B2E2
// FUNCTION: fn_03971
__int64 CPC::GetLoginKey()
{
	return m_loginKey;
}

// OFFSET: 0x004A02C8
// FUNCTION: fn_04342
void CPC::SetLoginKey(const __int64& key)
{
	m_loginKey = key;
}

// OFFSET: 0x0048C08F
// FUNCTION: fn_03993
void CharacterInfo::Init()  // 0x48c08f, name ours: what isn't 0 at the start
{
	accountID = -1;
	mapID = -1;
	MHP_Percent = 100;
	MSP_Percent = 100;
	xSize = 5;
	ySize = 5;
	targetxPos = 100;
	targetyPos = 100;
	isWhisperAcceptable = 1;
	headpalette = 0;
	bodypalette = 0;
	robe = 0;
	m_nChrSlotChangeCnt = 0;
	m_nCharNameChangeCnt = 0;
	accessory2 = 0;
	accessory3 = 0;
	headDir = 0;
	shoes = 0;
	NotifyPositionX = 9999;
	NotifyPositionY = 9999;
	ATKPercent = 100;
	DEFPercent = 100;
	extDEFPercent = 100.0f;
	extMDEFPercent = 100.0f;
	DEFFluctuation = 100;
	MDEFFluctuation = 100;
	MATKPercent = 100;
	MDEFPercent = 100;

	virtue = 0;
	exp.Init();
	jobexp.Init();
	titleID = 0;
	bCallConfig = false;
	bPetAutoFeeding = false;
	bHomunAutoFeeding = false;
	tolerFactor = 1.0f;
}

// OFFSET: 0x0048BAF4
// FUNCTION: fn_03992
void CPC::Init(CAsyncStream* in_cpStream, unsigned long in_IP)
{
	CActor::Init();
	m_asyncStream = in_cpStream;
	m_unknown81d = false;
	m_DisconnectStep = DISCONNECTSTEP_NONE;
	m_nBanTime = 0;
	m_dwErrorCount = 0;
	m_ip = in_IP;
	m_mapRes = NULL;
	m_eventNo = 0;
	m_captureItemList.clear();
	m_useIncubator = 0;
	m_isPetOwner = false;
	SetLoginKey(s_sessionIdentityKeyGenerator.Create());
	SecureZeroMemory(&m_characterInfo, sizeof(CharacterInfo));
	m_characterInfo.Init();
	InitTime();
	m_characterPInfo.bodyState = BODYSTATE_NORMAL;
	m_characterPInfo.healthState = 0;
	m_characterPInfo.effectState = 0;
	m_characterPInfo.armor = 0;
	m_characterPInfo.currentProperty = 0;
	m_characterPInfo.attack = 0;
	SecureZeroMemory(&m_plusStatusByJob, sizeof(m_plusStatusByJob));
	m_isValid = 0;
	m_isPKModeON = 0;
	m_lastNPCAID = 0;
	m_npcTouchCount = 0;
	m_lastCardIndex = 0;
	m_itemMoveCount = 1;
	m_isItemMovable = 1;
	m_cookSucc_Tool = 0;
	ResetGroupMember();
	m_whisperExRegister.clear();
	m_pathInfo.Reset();
	m_neighborCache.Init();
	m_pcClientUpdater.SetMyOwner(this);
	m_pcClientUpdater.Init();
	m_pcClientUpdater.SetSendable(0);
	m_pcItem.Init();
	m_pcItem.SetMyOwner(this);
	m_pcitemInventoryMgr.Init();
	m_pcitemInventoryMgr.SetMyOwner(this);
	m_questEvent.Reset();
	m_pcSkill.Init(false);
	m_pcSkill.SetMyOwner(this);
	m_packetHandler.Init();
	m_packetHandler.SetMyOwner(this);
	m_pcBattle.Init();
	m_pcBattle.m_pc = this;
	SecureZeroMemory(&m_exchangeItemInfo, sizeof(m_exchangeItemInfo));
	m_mannerPoint.Init(this);
	m_touchNPCList.clear();
	InitEnemyInfo();
	m_skillUseRefCounter = 0;
	m_lockCounter = 0;
	m_lastSendTime = 0;
	m_loadingCompleteTime = 0;
	m_pvpWinPoint = 5;
	m_pvpRanking = 0;
	SetPVPRanking(0);
	m_pvpFGStratTime = 0;
	m_pvpTotal = 0;
	m_myPetID = 0;
	m_effectiveList.clear();
	m_effectStateTimeL.clear();
	m_disappearHP_ItemList.clear();
	m_disappearSP_ItemList.clear();
	m_makingItemFlag = 0;
	m_devotionList.clear();
	m_magicTargetAID = 0;
	memset(&m_marriageInfo, 0, sizeof(m_marriageInfo));
	m_specialSP = 0;
	m_specialDeath = 1;
	m_questEvent.InIt(this);
	m_achievementMgr.Init(this);
	m_macroDetector.Init();
	m_statusEffInfo.clear();
	m_lastTargetAID = 0;
	m_palmstrikeList.erase(m_palmstrikeList.begin(), m_palmstrikeList.end());
	memset(&m_familyInfo, 0, sizeof(m_familyInfo));

	m_noPointEvent = 0;
	for (int i = 0; i < 21; ++i)
		m_makerRankPoint[i] = 0;
	m_makerAMPoint = 0;
	m_isLessEffect = 0;
	memset(&m_PKInfo, 0, sizeof(m_PKInfo));
	memset(&m_storePasswordInfo, 0, sizeof(m_storePasswordInfo));
	memset(&m_CashPasswordInfo, 0, sizeof(m_CashPasswordInfo));
	memset(&m_lottoNumbers, 0, sizeof(m_lottoNumbers));
	m_isMapLoading = 0;
	m_invalidPacket = 0;
	m_isAuctionOpen = 0;
	m_isMailOpen = 0;
	m_isTraderOpen = 0;
	isInitSendGameGuard = 0;
	m_PersonalInfo.Init();
	m_CashPoint = 0;
	m_HireItemCtrl.Init(this);
	m_itemScriptEventNo = 0;
	m_charBuff2.Init(this);
	ScriptTimeClear();
	m_scrollItemIndex = 0;
	m_pcproperty->Reset();
	memset(&m_battleFieldInfo, 0, sizeof(m_battleFieldInfo));
	m_characterInfo.deadCount = 0;
	m_StoreMaxItemSize = 600;
	if (g_freeServer == 1)
		m_StoreMaxItemSize = 300;
	m_isProgress = false;
	m_PubScheduler.Init();
	m_open_simpleCashShop = false;
	m_clientVersion = 0;
	SetEffective(EFST_BLOCKING_PLAY, 9999, 1, 0, 0, 0);  // 0x48bf2c
	m_Elemental.Init();
	m_AsyncMonopolyProcessPtr.reset();
	m_packetHeaderKey.Init(0, 0, 0);
	m_seCashPoint = 0;
	m_Open_SeSimpleCashShop = false;
	m_sePoint = 0;
	m_collectionItemList.clear();
	m_SPAmount.Init();
	m_HPAmount.Init();
	m_bWorldEntrance = false;
	m_FixedSKcasingTMvar.m_Amount.Init();
	m_FixedSKcasingTMvar.m_Permill.Init();
	m_VariableSKcasingTMvar.m_Amount.Init();
	m_VariableSKcasingTMvar.m_Permill.Init();
	m_entryQueueName.clear();
	m_lobbyName.clear();
	m_mapEnterTime = 0;
	m_isOpenBargainSaleTool = false;
	m_unknown1e15 = false;
	m_isGuildStoreUsable = false;
	m_isGuildStoreOpen = false;
	m_dynamicNpc.Clear();
	m_dynamicNpc.SetMyOwner(this);
	m_DisconnetTime = 0;
	m_mailWriteState = MAILWRITE_NONE;
	m_store.Init();
	ResetShownNpcs();
	m_equipmentEffects.Clear();
	m_rootTwistTargets.Clear();
	m_isStylingShopOpen = false;
	ResetToldPlayers();
	m_givenEfst.clear();
	m_isLapineBoxOpen = false;  // m_isLapineUpgradeOpen isn't set here: 0x48c064
	m_attendanceCount = 0;
	m_attendanceDate = 0;
	m_openWindows = 0;
	m_isRestartWished = false;
	m_isEntering = false;
}

#include "AsyncDBWork/Effect3rdDeleteADBWork.h"
namespace Effect3rd
{
// OFFSET: 0x00484D4A
// FUNCTION: fn_03830
inline void Delete(int in_AID, int in_GID, int in_EfstID)
{
	CEffect3rdDeleteADBWork* work = new (std::nothrow) CEffect3rdDeleteADBWork(in_AID, in_GID, in_EfstID);
	if (work != NULL && !NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}
}
  // namespace Effect3rd

// FOLDED: fn_04128
void CPC::OnChangeAGI(int in_Value, int in_Time, int in_Type)
{
	if (in_Type == 29)
		ResetStatusAmount(SKID_AL_DECAGI, 14);
	else if (in_Type == 30)
		ResetStatusAmount(SKID_AL_INCAGI, 14);
	OnChangeStatusAmount(in_Type, VAR_AGI, in_Time, in_Value);
}

// FOLDED: fn_04129
void CPC::OnChangeDEX(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_DEX, in_Time, in_Value);
}

// OFFSET: 0x0048F47A
// FUNCTION: fn_04070
void CPC::LoadEffect3rd(std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List)
{
	const int bBlockBuffMap = IsItPossible(37);
	for (std::vector<Effect3rd::tagEffect3rdDBFmt>::iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(it->ID);
		if (state == NULL)
			continue;
		if (!state->IsSave())
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 27125, "EFST(%d) Data1(%d) Data2(%d) Data3(%d)",
				it->ID, it->Data1, it->Data2, it->Data3);
			Effect3rd::Delete(GetAccountID(), GetCharacterID(), it->ID);
			continue;
		}
		if (bBlockBuffMap != 0 && m_mapRes->IsPropertyBlockBuff(it->ID) == true)
		{
			Effect3rd::Delete(GetAccountID(), GetCharacterID(), it->ID);
			continue;
		}
		if (!state->m_isEfstForAID && it->TimeMS > 172800000)  // 48 hours, not 6 (0x48f57f)
			it->TimeMS = 0;

		switch (it->ID)
		{
		case EFST_PROVOKE:
			break;
		case EFST_CONCENTRATION:
		{
			const int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AC_CONCENTRATION, SM_GETINFO_SKILL, it->Data1, 0, 0, MSGpar::CVar());
			OnChangeDEX((GetDexValue() - m_characterInfo.DexAmount) * percent / 100, it->TimeMS, SKID_AC_CONCENTRATION);
			OnChangeAGI((GetAgiValue() - m_characterInfo.AgiAmount) * percent / 100, it->TimeMS, SKID_AC_CONCENTRATION);
			break;
		}
		case EFST_POISONREACT:
			it->Data2 = 1;
			it->Data3 = 0;
			break;
		case EFST_OVERHEAT_LIMITPOINT:
		case EFST_OVERHEAT:
		case EFST_BANDING:
		case EFST_SPELLBOOK1:
		case EFST_SPELLBOOK2:
		case EFST_SPELLBOOK3:
		case EFST_SPELLBOOK4:
		case EFST_SPELLBOOK5:
		case EFST_SPELLBOOK6:
		case EFST_SPELLBOOK7:
		case EFST_ONAIR:
		case EFST_MACRO_PERMIT:
		case EFST_SAVEPOSITION:
			it->TimeMS = 9999;
			break;
		case 1052:  // 0x48f757: not looked up
			break;
		case EFST_WUGRIDER:
			if ((GetEffectState() & EFFECTSTATE_WUGRIDER) == 0)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 27202, "WUGRIDER BUG, %s", m_characterInfo.characterName);
				continue;
			}
			it->TimeMS = 9999;
			break;
		case EFST_REPRODUCE:
			if (m_pcSkill.GetSkillLevel(SKID_SC_REPRODUCE, 0) >= 1)
				it->TimeMS = 9999;
			else
				it->TimeMS = 0;
			break;
		case EFST_MONSTER_TRANSFORM:
			it->Data3 = 1;
			break;
		default:
			if (EStateTypeInfoMgr::GetObj()->IsSaveInfinitTimeEfst(it->ID))
				it->TimeMS = 9999;
			break;
		}

		SetEffective(it->ID, it->TimeMS, it->Data1, it->Data2, it->Data3, 1 , true, it->TotalMS);
		EFFECTIVE_INFO* info = GetEffectiveInfo(it->ID);
		if (info != NULL)
			info->bDeleteDBWhenReset = 1;
		else
			Effect3rd::Delete(GetAccountID(), GetCharacterID(), it->ID);
	}

	if (GetCategoryThirdJob() == JT_MECHANIC && GetEffective(EFST_OVERHEAT_LIMITPOINT, 0) == 0)
		SetEffective(EFST_OVERHEAT_LIMITPOINT, 9999, timeGetTime(), 0, 0, 0 , true, -1);
}

// OFFSET: 0x004938DB
// FUNCTION: fn_04146
void CPC::OnDamagedWeapon()
{
	if (m_characterInfo.isNeverBreakWeapon > 0)
		return;
	if (GetEffective(EFST_PROTECTWEAPON, 0) != 0)
		return;
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon == NULL || weapon->IsDamagable() != 0)
		return;
	IVItEquipItem* item = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
	if (item == NULL)
		return;
	NotifyEquipItemDamaged(2);
	item->m_isDamaged = true;
	m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);  // 0x4938db: before the packet, unlike the armour's
	m_pcitemInventoryMgr.NotifyEquipItemInfo(item->GetIndex(), true, item->GetRefiningLevel(), item->m_slotInfo, *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption);
	CheckWeaponState();
}

// OFFSET: 0x00493854
// FUNCTION: fn_04145
void CPC::OnDamagedArmor()
{
	if (m_characterInfo.isNeverBreakArmor > 0)
		return;
	if (GetEffective(EFST_PROTECTARMOR, 0) != 0)
		return;
	CPCItemInventoryMgr& inventory = m_pcitemInventoryMgr;
	CITP* armor = inventory.GetITPEquipedArmor();
	if (armor == NULL || armor->IsDamagable() != 0)
		return;
	IVItEquipItem* item = inventory.GetEquipedItem(LOCATION_BODY);
	if (item == NULL)
		return;
	NotifyEquipItemDamaged(16);
	item->m_isDamaged = true;
	inventory.NotifyEquipItemInfo(item->GetIndex(), true, item->GetRefiningLevel(), item->m_slotInfo, *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption);
	inventory.TakeOffEquip(LOCATION_BODY);
}

// OFFSET: 0x00490053
// FUNCTION: fn_04091
void CPC::NotifyEquipItemDamaged(unsigned short in_wearLocation)
{
#pragma pack(push, 1)
	struct PACKET_ZC_EQUIPITEM_DAMAGED
	{
		short PacketType;
		unsigned short wearLocation;
		unsigned long accountID;
	};
#pragma pack(pop)
	PACKET_ZC_EQUIPITEM_DAMAGED packet;
	packet.PacketType = HEADER_ZC_EQUIPITEM_DAMAGED;
	packet.accountID = GetAccountID();
	packet.wearLocation = in_wearLocation;
	Send(sizeof(packet), (char*)&packet);
	SendPacketToPartyInMap(sizeof(packet), (char*)&packet, false);
}

// OFFSET: 0x004829D5
// FUNCTION: fn_03808
void CPC::CheckEquipItemUsableLevel()
{
	int i = 0;
	unsigned long location;
	while ((location = EquipLocationTbl[i++]) != 0xffff)
	{
		IVItEquipItem* item = GetEquipItem(location);
		if (item == NULL)
			continue;
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL)
			continue;
		if (!itp->IsUsableLevel(m_characterInfo.clevel))
			TakeOffEquip(location);
	}
}

// OFFSET: 0x004913B4
// FUNCTION: fn_04111
void CPC::OnAddExp(CCharacter* in_other, __int64 in_exp, int in_isCheckRange)
{
	if (in_isCheckRange == 0)
	{
		AddExp(in_other, in_exp);
	}
	else if (in_other != NULL)
	{
		int xPos;
		int yPos;
		in_other->GetParameterValue(VAR_CURXPOS, xPos);
		in_other->GetParameterValue(VAR_CURYPOS, yPos);
		if (abs(m_pathInfo.m_moveInfo.xPos - xPos) < 20 && abs(m_pathInfo.m_moveInfo.yPos - yPos) < 20)
			AddExp(in_other, in_exp);
	}
}

// OFFSET: 0x0049EA34
// FUNCTION: fn_04296
void CPC::SendPacketToPartyInMapOuterRange(int in_len, char* in_buf)
{
	if (m_characterInfo.GroupID <= 0)
		return;
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE);
		if (member == NULL)
			continue;
		if (IsMyArea(member, 18))
			continue;
		member->Send(in_len, in_buf);
	}
}

// OFFSET: 0x0048F2DF
// FUNCTION: fn_04067
int CPC::IsWarpPossible()
{
	if (GetState() == CHARACTER_STATE_DEAD || GetState() == CHARACTER_STATE_MOVE)
		return 0;
	if (IsMCStoreOpen() != 0 || GetRoomID() != 0)
		return 0;
	if (m_pcitemInventoryMgr.IsOpenBuyingStore())
		return 0;
	if ((m_characterPInfo.effectState & EFFECTSTATE_BURROW) != 0)
		return 0;
	if (m_characterPInfo.bodyState == BODYSTATE_FREEZING || m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_pcitemInventoryMgr.IsStoreOpen() != 0)
		return 0;
	return 1;
}

#include "AsyncDBWork/SaveCartADBWork.h"

// OFFSET: 0x00480B31
// FUNCTION: fn_03784
void CPC::AsyncSaveCart()
{
	if (m_pcitemInventoryMgr.m_cartItem.IsCartOn() == 0)
		return;
	CSaveCartADBWork* work = CObjectRecycleMgr<CSaveCartADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init(GetAccountID(), GetCharacterID());
	m_pcitemInventoryMgr.GetCartItemDBFormat(work->m_ItemDBFmtBuffer);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		CObjectRecycleMgr<CSaveCartADBWork>::Instance()->Put(work);
}

// OFFSET: 0x004919A0
// FUNCTION: fn_04113
void CPC::OnAddJobExp(CCharacter* in_other, __int64 in_exp, int in_xPos, int in_yPos)
{
	if (in_xPos == 0 || in_yPos == 0
		|| (abs(m_pathInfo.m_moveInfo.xPos - in_xPos) < 20 && abs(m_pathInfo.m_moveInfo.yPos - in_yPos) < 20))
		AddJobExp(in_other, in_exp);
}

// OFFSET: 0x00491A43
// FUNCTION: fn_04115
void CPC::OnAddPartyExp(int in_exp, int in_count, int in_mapID)
{
	if (m_characterInfo.mapID != in_mapID || GetState() == CHARACTER_STATE_DEAD)
		return;
	const PARAMVALUE nextExp = g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job);
	const int count = in_count < 1 ? 1 : in_count;
	AddExp(NULL, (short)((double)nextExp / (double)count * (double)in_exp));
}

// OFFSET: 0x00491ABC
// FUNCTION: fn_04116
void CPC::OnAddPartyJOBExp(int in_exp, int in_total, int in_mapID)
{
	if (m_characterInfo.mapID != in_mapID || GetState() == CHARACTER_STATE_DEAD)
		return;
	const int total = in_total < 1 ? 1 : in_total;
	AddJobExp(NULL, (short)(m_characterInfo.clevel * in_exp / total));
}

// OFFSET: 0x004943C1
// FUNCTION: fn_04151
void CPC::OnDeleteMemberFromGroup(int in_par1, int in_msg)
{
#pragma pack(push, 1)
	struct PACKET_ZC_DELETE_MEMBER_FROM_GROUP
	{
		short PacketType;
		unsigned long AID;
		char characterName[24];
		unsigned char result;
	};
#pragma pack(pop)
	PACKET_ZC_DELETE_MEMBER_FROM_GROUP packet;
	packet.PacketType = HEADER_ZC_DELETE_MEMBER_FROM_GROUP;
	packet.AID = *(unsigned long*)(in_msg + 6);
	memcpy_s(packet.characterName, sizeof(packet.characterName), (char*)in_msg + 10, 24);
	packet.result = *(unsigned char*)(in_msg + 34);
	DeleteGroupMember(*(unsigned long*)(in_msg + 6));
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004935FF
// FUNCTION: fn_04140
void CPC::OnCompass(int in_NAID, int in_type, int in_data)
{
#pragma pack(push, 1)
	struct PACKET_ZC_COMPASS
	{
		short PacketType;
		unsigned long NAID;
		int type;
		int xPos;
		int yPos;
		unsigned char id;
		unsigned long color;
	};
#pragma pack(pop)
	PACKET_ZC_COMPASS packet;
	packet.PacketType = HEADER_ZC_COMPASS;
	packet.NAID = in_NAID;
	const __int64* const data = (const __int64*)in_data;  // CNpcEvt::OnCompass
	packet.xPos = (int)data[0];
	packet.yPos = (int)data[1];
	packet.id = (unsigned char)data[2];
	packet.color = (unsigned long)data[3];
	packet.type = in_type;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049811E
// FUNCTION: fn_04195
void CPC::OnReqJoinGroup(int in_size, int in_msg)
{
#pragma pack(push, 1)
	struct PACKET_ZC_REQ_JOIN_GROUP
	{
		short PacketType;
		unsigned long GRID;
		char groupName[24];
	};
#pragma pack(pop)
	PACKET_ZC_REQ_JOIN_GROUP packet;
	packet.PacketType = HEADER_ZC_REQ_JOIN_GROUP;
	packet.GRID = *(unsigned long*)(in_msg + 6);
	memcpy_s(packet.groupName, sizeof(packet.groupName), (char*)in_msg + 10, 24);
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00491059
// FUNCTION: fn_04109
void CPC::OnAckReqJoinGroup(int in_size, int in_msg)
{
#pragma pack(push, 1)
	struct PACKET_ZC_ACK_REQ_JOIN_GROUP
	{
		short PacketType;
		char characterName[24];
		unsigned char answer;
	};
#pragma pack(pop)
	PACKET_ZC_ACK_REQ_JOIN_GROUP packet;
	packet.PacketType = HEADER_ZC_ACK_REQ_JOIN_GROUP;
	packet.answer = *(unsigned char*)(in_msg + 30);
	memcpy_s(packet.characterName, sizeof(packet.characterName), (char*)in_msg + 6, 24);
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00491B02
// FUNCTION: fn_04117
void CPC::OnAddReservedEmpeliumItem()
{
	if (m_pcitemInventoryMgr.GetEmpeliumItem() != 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_ADD_ITEM, 714, 0, 1, MSGpar::CVar());
}

// OFFSET: 0x00497CE0
// FUNCTION: fn_04188
void CPC::OnNotifyRankingInfo(int in_ranking, int in_total)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_RANKING
	{
		short PacketType;
		unsigned long AID;
		int ranking;
		int total;
	};
#pragma pack(pop)
	SetPVPRanking(in_ranking);
	m_pvpTotal = in_total;
	PACKET_ZC_NOTIFY_RANKING packet;
	packet.PacketType = HEADER_ZC_NOTIFY_RANKING;
	packet.AID = GetAccountID();
	packet.ranking = in_ranking;
	packet.total = in_total;
	Send(sizeof(packet), (char*)&packet);
}

#include "TimeList.h"

// OFFSET: 0x0048F773
// FUNCTION: fn_04071
void CPC::LoadHuntingList()
{
	unsigned char buf[512];
	m_huntingList.ClearHuntingList();
	const int len = InstanceCCharInfoDB()->SelectHuntingList(m_characterInfo.characterID, buf);
	if (len > 0)
		m_huntingList.ReadBinary(buf, len);
}

// OFFSET: 0x0048F7F0
// FUNCTION: fn_04073
void CPC::LoadTimeList()
{
	unsigned char buf[512];
	m_timeList.ClearTimeList();
	const int len = InstanceCCharInfoDB()->SelectTimeList(m_characterInfo.characterID, buf);
	if (len > 0)
		m_timeList.ReadBinary(buf, len);
}

// OFFSET: 0x004824B9
// FUNCTION: fn_03805
void CPC::CheckBlockBuff()
{
	if (!IsItPossible(37))
		return;
	for (std::map<int, EFFECTIVE_INFO>::const_iterator it = m_effectiveList.begin(); it != m_effectiveList.end(); ++it)
	{
		const int efstID = it->first;
		if (m_mapRes->IsPropertyBlockBuff(efstID) == true)
			ResetEffective(efstID, 0);
	}
}

// OFFSET: 0x0049D174
// FUNCTION: fn_04257
void CPC::ReqGroupInfoChangeV2(int in_size, int in_msg)
{
#pragma pack(push, 1)
	struct PACKET_ZC_REQ_GROUPINFO_CHANGE_V2
	{
		short PacketType;
		unsigned long expOption;
		unsigned char ItemPickupRule;
		unsigned char ItemDivisionRule;
	};
#pragma pack(pop)
	m_characterInfo.GroupExpOption = *(unsigned long*)(in_msg + 10);
	m_characterInfo.PartyItemPickupRule = *(unsigned char*)(in_msg + 14);
	m_characterInfo.PartyItemDivisionRule = *(unsigned char*)(in_msg + 15);
	PACKET_ZC_REQ_GROUPINFO_CHANGE_V2 packet;
	packet.PacketType = HEADER_ZC_REQ_GROUPINFO_CHANGE_V2;
	packet.expOption = *(unsigned long*)(in_msg + 10);
	packet.ItemPickupRule = *(unsigned char*)(in_msg + 14);
	packet.ItemDivisionRule = *(unsigned char*)(in_msg + 15);
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004A0542
// FUNCTION: fn_04357
void CPC::StartCapture(int in_ITID)
{
	if (!IsItPossible(MAPPROPERTY_TAMINGMONSTER))
	{
		SendZCMsg(0xd98);
		return;
	}
	struct
	{
		short PacketType;
	} packet;
	m_captureItemList.clear();
	m_captureItemList.push_back(in_ITID);
	packet.PacketType = HEADER_ZC_START_CAPTURE;
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0049BE7D
// FUNCTION: fn_04227
int CPC::OnUsePetAcc(ITEMID in_ITID)
{
	CNpcPet* pet = GetMyPetObject();
	if (pet == NULL)
		return 0;
	if (ConsumeItem(in_ITID, 1, NULL, 0))
		pet->ModifyAccessary(in_ITID);
	return 1;
}

// OFFSET: 0x0048D303
// FUNCTION: fn_04036
int CPC::IsMyAgitCase()
{
	if (m_characterInfo.GuildID == 0)
		return 0;
	if (m_mapRes == NULL)
		return 0;
	if (!m_mapRes->IsAgit())
		return 0;
	unsigned long gdid = m_mapRes->GetGDID();
	return gdid == m_characterInfo.GuildID;
}

// OFFSET: 0x00498522
// FUNCTION: fn_04201
void CPC::OnSendPlayBgm(const char* in_bgm)
{
#pragma pack(push, 1)
	struct PACKET_ZC_PLAY_NPC_BGM
	{
		short PacketType;
		char bgm[24];
	};
#pragma pack(pop)
	PACKET_ZC_PLAY_NPC_BGM packet = { 0 };
	packet.PacketType = HEADER_ZC_PLAY_NPC_BGM;
	strcpy(packet.bgm, in_bgm);
	Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00497CA0
// FUNCTION: fn_04187
void CPC::OnNotifyPositionParty(CCharacter* in_sender, int in_len, int in_buf, int in_mapID)
{
	if (in_mapID != m_characterInfo.mapID)
		return;
	int groupID;
	in_sender->GetParameterValue(VAR_GROUPID, groupID);
	if (groupID == m_characterInfo.GroupID && m_characterInfo.GroupID != 0)
		Send(in_len, (char*)in_buf);
}

// OFFSET: 0x00491B33
// FUNCTION: fn_04118
void CPC::OnAddSkill(int in_data)
{
	PC_SKILL_INFO info;
	info.level = *(short*)(in_data + 6);
	info.type = 0;
	m_pcSkill.AddSkill(*(unsigned short*)in_data, &info, (SKILLINFO*)in_data, true);
}

// OFFSET: 0x004962FE
// FUNCTION: fn_04165
void CPC::OnHPPlus(int in_SKID, int in_time, int in_value)
{
	if (in_SKID != 0)
		m_pcSkill.UpgradSkill3rdLevel(in_SKID);
	m_fvarPassiveSKHPRecovery.Set(4, in_time, in_value);
}

// OFFSET: 0x004984F0
// FUNCTION: fn_04200
void CPC::OnSPPlus(int in_SKID, int in_time, int in_value)
{
	if (in_SKID != 0)
		m_pcSkill.UpgradSkill3rdLevel(in_SKID);
	m_fvarPassiveSKSPRecovery.Set(9, in_time, in_value);
}

// OFFSET: 0x004961F8
// FUNCTION: fn_04163
void CPC::OnGroupInfoChange(int in_expOption)
{
#pragma pack(push, 1)
	struct PACKET_ZC_GROUPINFO_CHANGE
	{
		short PacketType;
		unsigned long expOption;
	};
#pragma pack(pop)
	PACKET_ZC_GROUPINFO_CHANGE packet;
	packet.PacketType = HEADER_ZC_GROUPINFO_CHANGE;
	packet.expOption = in_expOption;
	m_characterInfo.GroupExpOption = in_expOption;
	if (in_expOption == 0)
		m_familyInfo.expOption = 0;
	ForceSend(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0048CD4D
// FUNCTION: fn_04024
bool CPC::IsInvincibleTime()
{
	if (!IsItPossible(30))
		return false;
	const unsigned long now = timeGetTime();
	return now >= m_loadingCompleteTime && now <= m_loadingCompleteTime + 10000;
}

int CPC::ModifyMoney(int in_delta)
{
	const int money = m_characterInfo.money + in_delta;
	if (money < 0)
		return 0;
	m_characterInfo.money = money;
	m_pcClientUpdater.NotifyLongParameter(VAR_MONEY, money);
	return 1;
}

// OFFSET: 0x00493677
// FUNCTION: fn_04142
void CPC::OnCooking(short in_tool)
{
	if (m_lockCounter >= 1)
		return;
	if (m_pcitemInventoryMgr.OnNotifyCookingList() == 0)
		return;
	m_lockCounter++;
	m_cookSucc_Tool = in_tool;
}

void CPC::AuctionOpen()
{
}

void CPC::MailOpen()
{
}

// OFFSET: 0x004988C9
// FUNCTION: fn_04207
void CPC::OnShortcutKey_Change(int in_index, tagShortCutKey in_key)
{
	// 0x4988cf: the original's && lets every index from 0 on through, too large ones as well
	if (in_index < 0 && in_index >= sizeof(tagShortCutKey[38]) / sizeof(tagShortCutKey))
		return;
	m_isChangeShortCutKey = 1;
	reinterpret_cast<tagShortCutKey*>(m_ShortCutKey)[in_index] = in_key;
}

// ASB6 0x4589e7: the keys as the database has them
void CPC::SetShortCutKey(const unsigned char* in_Data)
{
	memcpy_s(m_ShortCutKey, 0x10a, in_Data, 0x10a);
}

// ASB6 0x458a09
void CPC::GetShortCutKey(unsigned char* out_Data)
{
	memcpy_s(out_Data, 0x10a, m_ShortCutKey, 0x10a);
}


// OFFSET: 0x00488530
// FUNCTION: fn_03915
int CPC::GetGuildSkillLevel(unsigned short in_SKID)
{
	if (m_characterInfo.GuildID != 0)
	{
		CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
		if (guild != NULL)
			return guild->GetSkillLevel(in_SKID);
	}
	return 0;
}

// OFFSET: 0x0048C19B
// FUNCTION: fn_03996
void CPC::InitMobileEvent()
{
	m_mobileEvent.Init(GetAccountID(), GetCharacterID());
}

// OFFSET: 0x00486862
// FUNCTION: fn_03844
int CPC::DownGradeOfItemRef(int in_location, int in_count)
{
	m_pcitemInventoryMgr.DownGradeRefiningLevel(in_location, in_count);
	return 1;
}

// OFFSET: 0x00493657
// FUNCTION: fn_04141
void CPC::OnConSumeSpecialItem(int in_ITID)
{
	g_specialItmMgr.SendMsg(in_ITID, 7, GetAccountID(), 0);
}

int CPC::PutInventoryBinaryItem(char* in_buf, int in_len)
{
	return m_pcitemInventoryMgr.PutMailBinaryItem(in_buf, in_len);
}

// OFFSET: 0x00498A9D
// FUNCTION: fn_04212
void CPC::OnSkillLevelUp(int in_SKID)
{
	m_pcSkill.UpgradSkill3rdLevel(in_SKID);
}

// OFFSET: 0x0048C777
// FUNCTION: fn_04006
int CPC::IsBaby() const
{
	return ::IsBaby(m_characterInfo.job);
}

// OFFSET: 0x0048486B
// FUNCTION: fn_03817
int CPC::ChkGndSkillDurability()
{
	return m_pcSkill.m_sanctuaryCnt > 0;
}

// OFFSET: 0x00497D3E
// FUNCTION: fn_04189
void CPC::OnPVPPlusPoint(int in_point)
{
	UpdatePVPWinPoint(in_point);
}

#include "SectionLog.h"
extern int g_gameGuardSwitch;  // ZoneProcess.cpp
extern int g_isGameGuardCheckTime;
  // idem


// OFFSET: 0x0049EAEF
// FUNCTION: fn_04299
inline void SendPacket_ZC_STATUS_CHANGE(CPC* const in_cpPC, unsigned short in_statusID, unsigned char in_value)
{
#pragma pack(push, 1)
	struct PACKET_ZC_STATUS_CHANGE
	{
		short PacketType;
		unsigned short statusID;
		unsigned char value;
	};
#pragma pack(pop)
	PACKET_ZC_STATUS_CHANGE packet;
	packet.PacketType = HEADER_ZC_STATUS_CHANGE;
	packet.statusID = in_statusID;
	packet.value = in_value;
	in_cpPC->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00498AAC
// FUNCTION: fn_04213
void CPC::OnStandardStatChange(unsigned long in_varID)
{
	int statusID;
	switch (in_varID)
	{
	case VAR_STR: statusID = VAR_STANDARD_STR; break;
	case VAR_AGI: statusID = VAR_STANDARD_AGI; break;
	case VAR_VIT: statusID = VAR_STANDARD_VIT; break;
	case VAR_INT: statusID = VAR_STANDARD_INT; break;
	case VAR_DEX: statusID = VAR_STANDARD_DEX; break;
	case VAR_LUK: statusID = VAR_STANDARD_LUK; break;
	default: return;
	}
	SendPacket_ZC_STATUS_CHANGE(this, (unsigned short)statusID, (unsigned char)m_pcClientUpdater.GetStatusUpgradeCost(in_varID));
}

// OFFSET: 0x00481010
// FUNCTION: fn_03792
void CPC::BroadcastHP()
{
	if (NotifyHPToBattleFieldCamp(GetAccountID(), m_HPAmount, GetMaxHP(), m_characterInfo.characterName) == true)
		return;
	NotifyHpToParty(GetAccountID(), m_HPAmount, GetMaxHP());
}

// OFFSET: 0x00480FE1
// FUNCTION: fn_03791
void CPC::BroadcastHP(unsigned long in_AID, int in_HP, int in_MaxHP)
{
	if (NotifyHPToBattleFieldCamp(in_AID, in_HP, in_MaxHP, NULL) == true)
		return;
	NotifyHpToParty(in_AID, in_HP, in_MaxHP);
}

// OFFSET: 0x0049037E
// FUNCTION: fn_04096
void CPC::NotifyInfoToSection()
{
	if (m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 18, &result);
	for (int i = 0; i < 4; i++)
	{
		if (result.section[i] != NULL)
			m_pcClientUpdater.UpdateCharacter(result.section[i]);
	}
}

// OFFSET: 0x004A2D7C
// FUNCTION: fn_04424
int CPC::isNotifyPosition(short in_xPos, short in_yPos)
{
	if (abs(in_xPos - m_characterInfo.NotifyPositionX) > 10)
	{
		m_characterInfo.NotifyPositionX = in_xPos;
		m_characterInfo.NotifyPositionY = in_yPos;
		return 1;
	}
	if (abs(in_yPos - m_characterInfo.NotifyPositionY) > 10)
	{
		m_characterInfo.NotifyPositionX = in_xPos;
		m_characterInfo.NotifyPositionY = in_yPos;
		return 1;
	}
	return 0;
}

// OFFSET: 0x00490534
// FUNCTION: fn_04101
void CPC::NotifyPositionToGuild(short in_xPos, short in_yPos)
{
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild == NULL)
		return;
	guild->NotifyPositionToGuild(m_characterInfo.accountID, in_xPos, in_yPos, m_characterInfo.mapID);
}

// OFFSET: 0x00484B01
// FUNCTION: fn_03824
int CPC::ConsumeEquipedArrow(short in_count)
{
	IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow != NULL)
	{
		const int index = arrow->m_index;
		if (m_pcitemInventoryMgr.DeleteItem(4, index, in_count))
		{
			NotifyDeleteItemFromBody(index, in_count, 0);
			return arrow->m_ID;
		}
	}
	NotifyActionFailure(0);
	return 0;
}

// OFFSET: 0x004A00E8
// FUNCTION: fn_04336
void CPC::SetParameterValue(unsigned short in_varID, int in_value)
{
	switch (in_varID)
	{
	case VAR_HP:
		m_HPAmount = in_value;
		OnChangedHP();
		break;
	case VAR_SP:
		m_SPAmount = in_value;
		OnChangedSP();
		break;
	}
}

// OFFSET: 0x00488A62
// FUNCTION: fn_03930
bool CPC::GetMEventZeny(int in_Index)
{
	int money = 0;
	const bool isLoaded = m_mobileEvent.m_isLoaded;
	if (isLoaded == false)
		return isLoaded;
	bool result = false;
	if (m_mobileEvent.GetMEventZeny(in_Index, money) && !IsMaxZeny(money) && m_mobileEvent.DeleteMEventZeny(in_Index))
	{
		result = true;
		UpdateParameterValue(VAR_MONEY, money);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_MOBILE_EVENT, this, NULL, NULL, money, 0, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	return result;
}

// OFFSET: 0x00488B83
// FUNCTION: fn_03931
bool CPC::GetMEventZenyName(int in_Index, std::string& out_Name)
{
	if (!m_mobileEvent.m_isLoaded && !m_mobileEvent.Load(GetAccountID()))
		return false;
	m_mobileEvent.GetMEventZenyName(in_Index, out_Name);
	return true;
}

static inline IVItItem* SearchMarriageRing(CPCItemInventoryMgr& in_Mgr, const unsigned long in_Type, const ITEMID in_ITID)
{
	return in_Mgr.SearchItemByID(in_Type, in_ITID);
}

// OFFSET: 0x004850B1
// FUNCTION: fn_03837
void CPC::DeleteMarriagering()
{
	const int ringID = (m_characterInfo.sex != 1) + 2634;
	memset(&m_marriageInfo, 0, sizeof(m_marriageInfo));
	IVItItem* ring = SearchMarriageRing(m_pcitemInventoryMgr, 4, ringID);
	if (ring != NULL)
	{
		Request request;
		request.par1 = ring->m_index;
		request.SetID(12);
		OnDispatchClientRequest(&request);
	}
	if (SearchMarriageRing(m_pcitemInventoryMgr, 0, ringID) != NULL)
	{
		UpdateBodyItemCountByNPC(ringID, -1, false);
		m_pcitemInventoryMgr.OnSetBodyItem(0, 3112, 0);
		m_pcitemInventoryMgr.OnSetBodyItem(0, 3929, 0);  // 0x485144
	}
}

#include "SimpleCashItemShopScript.h"
#include "ActorScheduler.h"
namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_ACK_SE_CASH_ITEM_LIST2
{
	short PacketType;
	short PacketLength;
	unsigned long OpenIdentity;
	short itemcount;
};
#pragma pack(pop)

// a list too long for one packet goes out 32 items at a time, one packet every 100 ms
class CTask_SendSimpleCashShopItemList : public ActorScheduler::CTask
{
	const unsigned long m_OpenIdentity;  // +0xc
	const std::vector<CASH_ITEM_LIST2>& m_List;  // +0x10
	int m_Index;  // +0x14
	const int m_Count;  // +0x18
	const unsigned long m_StartTime;  // +0x1c
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		CPC* pc = static_cast<CPC*>(in_cpActor);
		if (pc->m_isValid == 0 || pc->m_mapRes == NULL)
			return false;
		const int remain = m_Count - m_Index;
		const int count = remain > 32 ? 32 : remain;
		const int len = count * sizeof(CASH_ITEM_LIST2);
		PACKET_ZC_ACK_SE_CASH_ITEM_LIST2 packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_SE_CASH_ITEM_LIST2;
		packet.OpenIdentity = m_OpenIdentity;
		packet.itemcount = (short)count;
		packet.PacketLength = (short)(len + sizeof(packet));
		pc->Send(sizeof(packet), (char*)&packet);
		if (len > 0)
			pc->Send(len, (char*)&m_List[m_Index]);
		m_Index += 32;
		if (remain <= 32)
			return true;
		m_Time = timeGetTime() + 100;
		return false;
	}
	CTask_SendSimpleCashShopItemList(const unsigned long in_OpenIdentity, const std::vector<CASH_ITEM_LIST2>& in_List)
		: CTask(83, timeGetTime()), m_OpenIdentity(in_OpenIdentity), m_List(in_List), m_Index(0),
		  m_Count(in_List.size()), m_StartTime(timeGetTime())
	{
	}
	virtual ~CTask_SendSimpleCashShopItemList() {}
};

class CSimpleCashShopSEOpenIDGenerator
{
private:
	unsigned int m_ID;

public:
	CSimpleCashShopSEOpenIDGenerator() : m_ID(0) {}
	~CSimpleCashShopSEOpenIDGenerator() {}
	unsigned int Alloc()
	{
		if (m_ID >= 0x7fffffff)
			m_ID = 0;
		return ++m_ID;
	}
};
}


void CPC::OnSEGetCashShopList(short in_tab)
{
	static CSimpleCashShopSEOpenIDGenerator InstanceSimpleCashShopSEOpenIDGenerator;
	const std::vector<CASH_ITEM_LIST2>& list = CSimpleCashShopScript::GetObj()->GetTab(in_tab);
	const int count = list.size();
	if (count <= 32)
	{
		PACKET_ZC_ACK_SE_CASH_ITEM_LIST2 packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_SE_CASH_ITEM_LIST2;
		packet.OpenIdentity = InstanceSimpleCashShopSEOpenIDGenerator.Alloc();
		packet.itemcount = (short)count;
		const int len = count * sizeof(CASH_ITEM_LIST2);
		packet.PacketLength = (short)(len + sizeof(packet));
		Send(sizeof(packet), (char*)&packet);
		if (len > 0)
			Send(len, (char*)&list[0]);
		return;
	}
	std::tr1::shared_ptr<ActorScheduler::CTask> task(
		new (std::nothrow) CTask_SendSimpleCashShopItemList(InstanceSimpleCashShopSEOpenIDGenerator.Alloc(), list));
	InsertSchedule(task);
}

namespace
{
// while it lives, the player's cash points stay locked (the packet handler's flag at +0x9c)
struct stUnlockCashPoint
{
	CPCPacketHandler* m_cpHandler;
	bool m_bUnlock;

	stUnlockCashPoint(CPCPacketHandler* in_cpHandler) : m_cpHandler(in_cpHandler), m_bUnlock(true) {}
	~stUnlockCashPoint()
	{
		if (m_bUnlock == true)
			m_cpHandler->m_bLockCashPoint = 0;
	}
};

#pragma pack(push, 1)
struct PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT
{
	short PacketType;
	unsigned long itemID;
	short result;
	int cashPoint;
};
#pragma pack(pop)
}


#include "AsyncDBWork/BargainSaleADBWorks.h"

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_ACK_SCHEDULER_CASHITEM  // 0x8ca, the items follow
{
	short PacketType;
	short PacketLength;
	short count;
	short tabNum;
};
#pragma pack(pop)

// 0x4599e7: every tab of the cash shop, 64 items every 100 ms, then the bargain sales that are on
class CTask_SendSchedulerSimpleCashItemList : public ActorScheduler::CTask
{
private:
	int m_Index;  // +0xc
	int m_Tab;  // +0x10

public:
	CTask_SendSchedulerSimpleCashItemList() : CTask(90, timeGetTime()), m_Index(0), m_Tab(0) {}
	virtual ~CTask_SendSchedulerSimpleCashItemList() {}

	// OFFSET: 0x0047E6EA
	// FUNCTION: fn_03747
	virtual bool operator()(CActor* in_cpActor)
	{
		static const int s_LastTab = CSimpleCashShopScript::GetObj()->GetLastTab();
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		CPC* pc = static_cast<CPC*>(in_cpActor);
		if (!pc->IsValid() || pc->GetMapRes() == NULL)
			return false;
		const std::vector<CASH_ITEM_LIST2>& list = CSimpleCashShopScript::GetObj()->GetTab(m_Tab);
		const int remain = static_cast<int>(list.size()) - m_Index;
		const int count = remain > 64 ? 64 : remain;
		const int len = count * sizeof(CASH_ITEM_LIST2);
		if (len > 0)
		{
			PACKET_ZC_ACK_SCHEDULER_CASHITEM header = {0};
			header.PacketType = HEADER_ZC_ACK_SCHEDULER_CASHITEM;
			header.count = static_cast<short>(count);
			header.tabNum = static_cast<short>(m_Tab);
			std::vector<unsigned char> data;
			data.insert(data.end(), reinterpret_cast<unsigned char*>(&header), reinterpret_cast<unsigned char*>(&header + 1));
			unsigned char* const pItems = reinterpret_cast<unsigned char*>(const_cast<CASH_ITEM_LIST2*>(&list[m_Index]));
			data.insert(data.end(), pItems, pItems + len);
			PACKET_ZC_ACK_SCHEDULER_CASHITEM* const packet = reinterpret_cast<PACKET_ZC_ACK_SCHEDULER_CASHITEM*>(&data[0]);
			packet->PacketLength = static_cast<short>(data.size());
			pc->Send(packet->PacketLength, reinterpret_cast<char*>(&data[0]));
		}
		m_Index += count;
		if (static_cast<int>(list.size()) - m_Index == 0)
		{
			if (m_Tab >= s_LastTab)
			{
				const std::vector<CASH_ITEM_LIST2>& saleList = CSimpleCashShopScript::GetObj()->GetTab(8);
				for (std::vector<CASH_ITEM_LIST2>::const_iterator it = saleList.begin(); it != saleList.end(); ++it)
				{
					const ITEMID ITID = it->item_id;
					const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(ITID);
					if (item.first == false)
						continue;
					if (item.second.state == BARGAIN_SALE_ITEM::STATE_SALE)
					{
						PACKET_ZC_NOTIFY_BARGAIN_SALE_SELLING packet = {0};
						packet.PacketType = 0x9b2;
						packet.ITID = ITID;
						packet.remainTime = item.second.endTime - static_cast<int>(time(NULL));
						pc->Send(sizeof(packet), (char*)&packet);
					}
				}
				return true;
			}
			++m_Tab;
			m_Index = 0;
		}
		m_Time = timeGetTime() + 100;
		return false;
	}

};

// part of 0x459d28: the sold numbers go to the DB and to the inter server, which has every zone count down
inline void lcSendBargainSaleSold(const std::vector<CASH_BUY_ITEM>& in_List)
{
	for (std::vector<CASH_BUY_ITEM>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		const ITEMID ITID = static_cast<ITEMID>(it->itemID);
		const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(ITID);
		if (item.first == false)
			continue;
		CBargainSaleItemUpdateADBWork* const work = CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Get();
		if (work != NULL)
		{
			work->Init(item.second.ITID, item.second.price, item.second.count - it->count, item.second.startTime, item.second.endTime,
				item.second.state);
			if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
				CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Put(work);
		}
		PACKET_ZI_BUY_BARGAIN_SALE_ITEM packet = {0};
		packet.PacketType = 0x2ac0;
		packet.ITID = ITID;
		packet.count = static_cast<unsigned short>(it->count);
		CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
	}
}
}


// 0x459c73: once per login
// OFFSET: 0x0049857B
// FUNCTION: fn_04202
void CPC::OnSendScheduleCashItemList()
{
	if ((int)m_InstantVar((CInstantVar::enumVAR)0x4d) > 0)
		return;
	m_InstantVar((CInstantVar::enumVAR)0x4d, 1);
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_SendSchedulerSimpleCashItemList));
}


// OFFSET: 0x0048CCDD
// FUNCTION: fn_04022
int CPC::IsInitingState()
{
	if (m_pcClientUpdater.IsSendable())
	{
		if (m_loadingCompleteTime == 0)
			return 0;
		const unsigned long limit = IsItPossible(30) == 1 ? 10000 : 3000;
		const unsigned long now = timeGetTime();
		if (now < m_loadingCompleteTime || now > m_loadingCompleteTime + limit)
		{
			m_loadingCompleteTime = 0;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0048B28A
// FUNCTION: fn_03969
int CPC::GetScale()
{
	switch (m_characterInfo.job)
	{
	case JT_DO_SUMMONER:
	case JT_DO_SUMMONER_B:
		return 0;
	}
	if (IsBaby())
		return 0;
	return 1;
}

// OFFSET: 0x0048CB02
// FUNCTION: fn_04017
bool CPC::IsExistItem(int in_ITID, int in_count, bool in_isSkill)
{
	if (in_isSkill == true)
	{
		switch (in_ITID)
		{
		case 715:
		case 716:
		case 717:
			if (m_characterInfo.noJamstone != 0 || GetEffective(EFST_INTOABYSS, 0) != 0 || GetEffective(EFST_SOULLINK, 0) == 9)
				return true;
			break;
		case 6146:
			if ((int)m_InstantVar(CInstantVar::NO_MADOGEARFUEL_CNT) > 0)
				return true;
			break;
		}
	}
	if (in_count <= GetItemCount((ITEMID)in_ITID))
		return true;
	return false;
}

// OFFSET: 0x00484BB5
// FUNCTION: fn_03826
bool CPC::ConsumeItemByUseSkill(int in_ITID, int in_count, bool in_isSkill)
{
	if (in_isSkill == true)
		return ConsumeItemForSkill((ITEMID)in_ITID, in_count) == 1 ? true : false;
	return ConsumeItem((ITEMID)in_ITID, in_count, NULL, 0) == 1 ? true : false;
}

// OFFSET: 0x004871EB
// FUNCTION: fn_03868
int CPC::GetAdditionalSkillSPCost(int in_SKID)
{
	return m_pcBattle.GetAdditionalSkillSPCost((unsigned short)in_SKID);
}

// OFFSET: 0x00498954
// FUNCTION: fn_04209
void CPC::OnShowEffect(int in_effectID)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_EFFECT2
	{
		short PacketType;
		unsigned long AID;
		int effectID;
	};
#pragma pack(pop)
	PACKET_ZC_NOTIFY_EFFECT2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_EFFECT2;
	packet.AID = GetAccountID();
	packet.effectID = in_effectID;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x004988F9
// FUNCTION: fn_04208
void CPC::OnShowEffect3(int in_effectID, __int64 in_numdata)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_EFFECT3
	{
		short PacketType;
		unsigned long AID;
		int effectID;
		int numdata;
	};
#pragma pack(pop)
	PACKET_ZC_NOTIFY_EFFECT3 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_EFFECT3;
	packet.AID = GetAccountID();
	packet.effectID = in_effectID;
	packet.numdata = in_numdata;
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
}

#include "PACKET_NZ_NEWNPC.h"

// OFFSET: 0x0048105C
// FUNCTION: fn_03793
CNPC* CPC::CallMonster(int in_spriteType, int in_xPos, int in_yPos, const char* in_mapName, const char* in_npcName,
	int in_parentAID, int in_parentGID, int in_npcType)
{
	if (in_npcType == -1)
		return NULL;
	if (in_npcName == NULL)
		return NULL;
	PACKET_NZ_NEWNPC pkt = {0};
	pkt.xPos = (short)in_xPos;
	pkt.xSize = 0;
	pkt.ySize = 0;
	pkt.force = true;
	pkt.yPos = (short)in_yPos;
	pkt.spriteType = (short)in_spriteType;
	pkt.direction = 0;
	pkt.npcType = (unsigned char)in_npcType;
	pkt.RegenMinTime = 1;
	pkt.RegenMaxTime = 1;
	pkt.RegenType = 0;
	strncpy(pkt.mapName, in_mapName, 16);
	pkt.mapName[15] = '\0';
	strncpy(pkt.NPCName, in_npcName, 24);
	pkt.NPCName[23] = '\0';
	return CCharacterMgr::GetObj()->AddNPC(&pkt, in_parentAID, in_parentGID);
}

// OFFSET: 0x0049C985
// FUNCTION: fn_04247
void CPC::ReductionPredelay(int& io_delay)
{
	int percent = GetEffective(EFST_POEMBRAGI, 1);  // 0x49c985: together with the 16, which stays
	const int plus = GetEffective(EFST_SUFFRAGIUM, 0);
	if (plus != 0)
		percent += plus;
	io_delay -= io_delay * percent / 100;
	if (m_characterInfo.reduceSpellCastTime != 0)
		io_delay -= io_delay * m_characterInfo.reduceSpellCastTime / 100;
	if (io_delay < 0)
		io_delay = 0;
}

#include "PCProperty.h"
#include "TimeList.h"
#include <new>

// OFFSET: 0x0047CEAA
// FUNCTION: fn_03701
CPC::CPC()
	: m_unknown81d(false)
{
	m_dwErrorCount = 0;
	m_type = 0;
	m_mapRes = NULL;
	m_DisconnectStep = DISCONNECTSTEP_NONE;
	m_pcproperty = new CPCProperty(this);
	m_StoreMaxItemSize = 600;
	m_seCashPoint = 0;
	m_sePoint = 0;
	m_Open_SeSimpleCashShop = false;
}

// OFFSET: 0x0047DD36
// FUNCTION: fn_03737
CPC::~CPC()
{
}

// OFFSET: 0x0048993E
// FUNCTION: fn_03945
const char* CPC::GetNamePtr() const
{
	return m_characterInfo.characterName;
}

// OFFSET: 0x004A0306
// FUNCTION: fn_04344
void CPC::SetSkillSinglePostDelay(unsigned short in_SKID, unsigned long in_delay)
{
	if (in_SKID == SKID_SO_EL_ACTION)
	{
		CCharacter* elemental = CCharacterMgr::GetObj()->FindCharacter(m_Elemental.GetAID(), 1);
		if (elemental != NULL && elemental->GetType() == NPC_ELEMENTAL_TYPE)
			in_delay = static_cast<CNpcElemental*>(elemental)->m_Scale * 3000;  // its level
	}
	in_delay += m_pcBattle.GetAdditionalSkillDelayTime(in_SKID);
	if (in_delay != 0)
		m_pcSkill.SetPostdelaySkill(in_SKID, in_delay);
}

// --- pc39: PC.obj functions that were stand-ins elsewhere, from the base build's cut ---

#include "TimeList.h"
#include "HuntingList.h"
#include "CompositionLog.h"
#include "AsyncDBWork/Skill3rdResetADBWork.h"
extern CCompositionLog g_compositionLog;
  // CProcessMgr.cpp

#pragma pack(push, 1)
struct PACKET_ZC_SE_CASHSHOP_OPEN
{
	short PacketType;
	int cashPoint;
};
#pragma pack(pop)

// OFFSET: 0x0049E514
// FUNCTION: fn_04278
int CPC::SavePKInfo()
{
	if (!IsSetting(2))
		return 0;
	return InstanceCPKInfoMgr()->UpdatePKInfo(GetCharacterID(), m_PKInfo);
}

// OFFSET: 0x0049E4BA
// FUNCTION: fn_04277
void CPC::SaveHuntingList()
{
	unsigned char buf[512];
	int len;
	m_huntingList.WriteBinary(buf, len);
	InstanceCCharInfoDB()->UpdateHuntingList(m_characterInfo.characterID, buf, len);
}

// OFFSET: 0x0049E54C
// FUNCTION: fn_04279
void CPC::SaveTimeList()
{
	unsigned char buf[512];
	int len;
	m_timeList.WriteBinary(buf, len);
	InstanceCCharInfoDB()->UpdateTimeList(m_characterInfo.characterID, buf, len);
}

void CPC::SaveShortCut()
{
	if (m_isChangeShortCutKey == 1)
		InstanceCCharInfoDB()->UpdateShortCutKey(GetCharacterID(), m_ShortCutKey);
}


// OFFSET: 0x0049D1C3
// FUNCTION: fn_04258
void CPC::ReqItemComposition(short in_CardIndex, short in_EquipIndex)
{
	OnEnableItemMove(1);
	const short lastCardIndex = m_lastCardIndex;
	if (lastCardIndex != in_CardIndex)
		return;
	m_pcitemInventoryMgr.ReqItemComposition(in_CardIndex, in_EquipIndex);
	m_lastCardIndex = 0;
	IVItItem* equip = m_pcitemInventoryMgr.SearchItem(0, in_EquipIndex);
	if (equip != NULL)
	{
		const EQUIPSLOTINFO& slot = *(const EQUIPSLOTINFO*)((const char*)equip + 8);  // IVItItem::m_slotInfo (protected)
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CCompositionLogDB"));
		CCompositionLogDB* compositionLogDB = static_cast<CCompositionLogDB*>(logWork.get());
		if (compositionLogDB != NULL)
		{
			compositionLogDB->SetCompositionLog(this, in_CardIndex, slot.info[0], slot.info[1], slot.info[2],
				slot.info[3], equip->GetID(), equip->GetUniqueIdentityNumV2());
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
}

// OFFSET: 0x0049E6C0
// FUNCTION: fn_04286
void CPC::SelectPetEgg(int in_Index)
{
	if (m_isPetOwner)
		return;
	if (--m_useIncubator < 0)
		return;
	if (GetEffective(EFST_GROOMY, 0) != 0)
		return;
	if (GetMyPetObject() != NULL && ConvertPetToPetEgg() == 0)
		return;
	m_pcitemInventoryMgr.ConvertPetEggToPet((short)in_Index);
}

// OFFSET: 0x0049E71E
// FUNCTION: fn_04287
void CPC::SellItem(const std::vector<CZ_SELL_ITEM>& in_List)
{
	float rate = (float)min((float)m_pcSkill.GetOverChargePercent() / 100.0, 1.25);
	if (IsCrazyKiller())
		rate += 0.1;
	m_pcitemInventoryMgr.SellItem(in_List, rate);
}

namespace Skill3rd
{
// OFFSET: 0x0049DA71
// FUNCTION: fn_04266
inline void Reset(CPC* in_cpPlayer, CSkill3rdResetADBWork::enumAfterAction in_AfterAction)
{
	CSkill3rdResetADBWork* work = new (std::nothrow) CSkill3rdResetADBWork(in_cpPlayer->GetAccountID(),
		in_cpPlayer->GetCharacterID(), in_AfterAction);
	if (work == NULL)
		return;
	if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
		delete work;
	else
		in_cpPlayer->SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}
}
  // namespace Skill3rd

// OFFSET: 0x00498173
// FUNCTION: fn_04196
void CPC::OnResetSkill3rd()
{
	if (GetCategorySecondJob(m_characterInfo.job))
		Skill3rd::Reset(this, CSkill3rdResetADBWork::AFTER_ACTION_RESET);
}

// OFFSET: 0x00498194
// FUNCTION: fn_04197
void CPC::OnResetSkill3rdAfter()
{
	DisableAllCommand();
	UpdateParameterValue(VAR_SPPOINT, m_pcSkill.GetTotalFirstJobSkillLevel() + m_pcSkill.GetTotalSecondJobSkillLevel() + m_pcSkill.GetTotalThirdJobSkillLevel() + m_pcSkill.GetTotalNextJobSkillLevel());
	m_pcSkill.ResetFirstJobSkillLevel();
	m_pcSkill.ResetSecondJobSkillLevel();
	m_pcSkill.ResetThirdJobSkillLevel();
	m_pcSkill.NotifyAllSkillInfo();
	SetEffectState(0);
	m_pcBattle.RestHomun(0);
}

// OFFSET: 0x004802C5
// FUNCTION: fn_03775
void CPC::AsyncDBComplete_LoadCart(int in_SKLevel, const unsigned char* in_pData, int in_Length)
{
	if (m_pcitemInventoryMgr.ParseDBFmtCartItemData(in_Length, in_pData) != true)
		return;
	m_characterInfo.plusCartspeed = m_characterInfo.speed * g_skillTypeInfoMgr.SendMsg(this, SKID_MC_PUSHCART, SM_GETINFO_SKILL, in_SKLevel, 0, 0, MSGpar::CVar()) / 100;
	m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
}

// OFFSET: 0x004919F1
// FUNCTION: fn_04114
void CPC::OnAddParamTimeByFood(unsigned short in_Param, unsigned long in_Time, int in_Amount, int in_Type)
{
	unsigned short efst = GetEFSTFoodByParam(in_Param, in_Type);
	if (0 != efst)
		SetEffective(efst, in_Time, in_Amount, 0, 0, 1);
	else
		OnChangeStatusAmount(30000, in_Param, in_Time, in_Amount);
}

// ---- pc67: PC.obj's last stubbed functions ----

extern int g_backpedalTable[][2];


// the failure packet of a skill that needs an item: ZC_ACK_TOUSESKILL with cause 0x47, the item and count in NUM
// OFFSET: 0x00467054
// FUNCTION: fn_02975
inline void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count)
{
	PACKET_ZC_ACK_TOUSESKILL packet;
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.ITID = in_ITID;
	packet.NUM = in_Count;
	packet.result = false;
	packet.cause = USESKILL_FAIL_NEED_ITEM;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// a move packet's 3-byte position: x (10 bits), y (10 bits), dir (4 bits)
void EncodePosDir(int x, int y, int dir, unsigned char* p)
{
	p[0] = (unsigned char)(x >> 2);
	p[1] = (unsigned char)((x << 6) | ((y >> 4) & 0x3f));
	p[2] = (unsigned char)((y << 4) | (dir & 0xf));
}

// the random attack bonus of an over-refined weapon: by weapon level (1-4) and refine (5-20); 1..range, or 0
// OFFSET: 0x004801E5
// FUNCTION: fn_03771
int CPC::AddRandomAttackPower(int in_ItemLevel, int in_RefiningLevel) const
{
	static const int s_range[4][16] = {
		{ 0, 0, 0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 33, 36, 39 },
		{ 0, 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70 },
		{ 0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120 },
		{ 14, 28, 42, 56, 70, 84, 98, 112, 126, 140, 154, 168, 182, 196, 210, 224 },
	};
	if (in_ItemLevel < 1 || in_ItemLevel > 4 || in_RefiningLevel < 5 || in_RefiningLevel > 20)
		return 0;
	const int range = s_range[in_ItemLevel - 1][in_RefiningLevel - 5];
	if (range == 0)
		return 0;
	return GetServerRandom(0, 20000) % range + 1;
}

// the refine success bonus: none in this build. A bare `return 0`, folded by the base build's ICF with the other
// zero getters (0x52aa95); noinline keeps the call its callers make
// FOLDED: fn_01346
__declspec(noinline) int CPC::GetPlusRefinerySuccessPercent()
{
	return 0;
}

// pushed back from (x, y) against in_Dir while the cells are movable, at most in_Distance cells
// (the base build folds it with CNPC's twin and names it by CNPC's)
// 0x4878e9 and 0x487905 (names ours): a direction's step, 0 for what is no direction. Each has its own table.
// OFFSET: 0x004878E9
// FUNCTION: fn_03879
int GetDirectionX(const int in_Dir)
{
	static int dirTable[][2] = { { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 } };
	if (in_Dir < 0 || in_Dir >= sizeof(dirTable) / sizeof(dirTable[0]))
		return 0;
	return dirTable[in_Dir][0];
}

// OFFSET: 0x00487905
// FUNCTION: fn_03880
int GetDirectionY(const int in_Dir)
{
	static int dirTable[][2] = { { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 } };
	if (in_Dir < 0 || in_Dir >= sizeof(dirTable) / sizeof(dirTable[0]))
		return 0;
	return dirTable[in_Dir][1];
}

// OFFSET: 0x0048AED2
// FUNCTION: fn_03959
void CPC::GetPushedPosition2(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos)
{
	if (m_mapRes == NULL)
	{
		out_Pos.x = in_xPos;
		out_Pos.y = in_yPos;
		return;
	}
	int i;
	for (i = 1; i <= in_Distance; ++i)
	{
		if (!m_mapRes->IsMovableCell(in_xPos - GetDirectionX(in_Dir) * i, in_yPos - GetDirectionY(in_Dir) * i))
			break;
	}
	out_Pos.x = in_xPos - GetDirectionX(in_Dir) * (i - 1);
	out_Pos.y = in_yPos - GetDirectionY(in_Dir) * (i - 1);
}

// ASB6 0x446c8d (name ours): as above, and an arrow must pass the cells too
// OFFSET: 0x0048AF68
// FUNCTION: fn_03960
void CPC::GetBackwardPosition(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos)
{
	if (m_mapRes == NULL)
	{
		out_Pos.x = in_xPos;
		out_Pos.y = in_yPos;
		return;
	}
	int i;
	for (i = 1; i <= in_Distance; ++i)
	{
		if (!m_mapRes->IsMovableCell(in_xPos - GetDirectionX(in_Dir) * i, in_yPos - GetDirectionY(in_Dir) * i))
			break;
		if (!m_mapRes->IsArrowCrossCell(in_xPos - GetDirectionX(in_Dir) * i, in_yPos - GetDirectionY(in_Dir) * i))
			break;
	}
	out_Pos.x = in_xPos - GetDirectionX(in_Dir) * (i - 1);
	out_Pos.y = in_yPos - GetDirectionY(in_Dir) * (i - 1);
}

// in_Count cells from in_Dest away from in_Src: along x when the line is flat (slope within 1/3), along y when it is
// steep (3 or more), else diagonally (the base build folds it with CNPC's twin and names it by CNPC's)
void CPC::GetSplashCells2(PosInfo in_Src, PosInfo in_Dest, int in_Count, PosInfo* out_Cells)
{
	const int stepX = (in_Src.x - in_Dest.x > 0) ? 1 : -1;
	const int stepY = (in_Src.y - in_Dest.y > 0) ? 1 : -1;
	const float slope = (float)(in_Dest.y - in_Src.y) / (in_Dest.x - in_Src.x);
	if (fabs(slope) <= 0.3333333333333333)
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x + stepX * i;
			out_Cells[i].y = in_Dest.y;
		}
	}
	else if (fabs(slope) >= 3.0f)
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x;
			out_Cells[i].y = in_Dest.y + stepY * i;
		}
	}
	else
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x + stepX * i;
			out_Cells[i].y = in_Dest.y + stepY * i;
		}
	}
}

// OFFSET: 0x0048B37C
// FUNCTION: fn_03973
void CNPC::GetSplashCells2(PosInfo in_Src, PosInfo in_Dest, int in_Count, PosInfo* out_Cells)
{
	const int stepX = (in_Src.x - in_Dest.x > 0) ? 1 : -1;
	const int stepY = (in_Src.y - in_Dest.y > 0) ? 1 : -1;
	const float slope = (float)(in_Dest.y - in_Src.y) / (in_Dest.x - in_Src.x);
	if (fabs(slope) <= 0.3333333333333333)
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x + stepX * i;
			out_Cells[i].y = in_Dest.y;
		}
	}
	else if (fabs(slope) >= 3.0f)
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x;
			out_Cells[i].y = in_Dest.y + stepY * i;
		}
	}
	else
	{
		for (int i = 0; i < in_Count; ++i)
		{
			out_Cells[i].x = in_Dest.x + stepX * i;
			out_Cells[i].y = in_Dest.y + stepY * i;
		}
	}
}

// the save after any action: as AsyncSaveALL_AFTER_ACTION_XXX (the base build folds the two)
// OFFSET: 0x004809B5
// FUNCTION: fn_03781
void CPC::AsyncSaveALL_AFTER_ACTION_ANYTIME()
{
	PACKET_ZH_SAVECHARINFO packet;
	packet.PacketType = HEADER_ZH_SAVECHARINFO;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	packet.AuthCode = m_characterInfo.AuthCode;
	CCharacterMgr::GetObj()->SendToHServer(sizeof(packet), (char*)&packet);
	const unsigned long homunID = m_pcBattle.m_myHomunID;
	if (homunID != 0)
		CCharacterMgr::GetObj()->SendMsg(this, homunID, CM_SAVE_CHARINFO, GetCharacterID(), 0, 0, MSGpar::CVar());
}

// CNPC's twins that the base build counts in PC.obj (ICF: the same code as CPC's, the cut names them by CNPC's)
// OFFSET: 0x004930DF
// FUNCTION: fn_04128
void CNPC::OnChangeAGI(int in_Value, int in_Time, int in_Type)
{
	if (in_Type == 29)
		ResetStatusAmount(SKID_AL_DECAGI, 14);
	else if (in_Type == 30)
		ResetStatusAmount(SKID_AL_INCAGI, 14);
	OnChangeStatusAmount(in_Type, VAR_AGI, in_Time, in_Value);
}

// OFFSET: 0x00493134
// FUNCTION: fn_04130
void CNPC::OnChangeINT(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_INT, in_Time, in_Value);
}

// OFFSET: 0x00493441
// FUNCTION: fn_04135
void CNPC::OnChangeVIT(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_VIT, in_Time, in_Value);
}

// OFFSET: 0x00487AA9
// FUNCTION: fn_03884
short CNPC::GetBodyState()
{
	return (short)m_characterPInfo.bodyState;
}

// OFFSET: 0x00429C14
// FUNCTION: fn_01339
void CNPC::DisableCommand(unsigned long in_CommandID)
{
	m_commandQueue.DisableCommand(in_CommandID);
}


// ---- The battlefield's entry queues (ASB6 0x45a06b to 0x45a9df; the base build only reads these packets)
#include "C2InterServerClient.h"
#include "CEntryQueueMgr.h"
#pragma pack(push, 1)
namespace
{
struct PACKET_ZI_OTHER_ZONE_PC_SEND_MSG
{
	short PacketType;
	unsigned short msg;
	unsigned long AID;
};

struct PACKET_ZI_REQ_ENTRY_QUEUE_APPLY
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	short ApplyType;  // 1 alone, 2 party, 4 guild
	int GDID;
};
struct PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char mapName[16];
	int xPos;
	int yPos;
};
struct PACKET_ZI_LOBBY_ADMISSION_ACCEPT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char LobbyName[24];
	char mapName[16];
	int xPos;
	int yPos;
};
struct PACKET_ZC_ENTRY_QUEUE_RESULT { short PacketType; unsigned char Result; char EntryQueueName[24]; };
}
#pragma pack(pop)

// The message for a player who can be on another zone
// OFFSET: 0x0049E992
// FUNCTION: fn_04294
void CPC::SendZCMsgToOtherZone(unsigned long in_AID, unsigned short in_MsgID)
{
	PACKET_ZI_OTHER_ZONE_PC_SEND_MSG packet = { 0 };
	packet.PacketType = HEADER_ZI_OTHER_ZONE_PC_SEND_MSG;
	packet.msg = in_MsgID;
	packet.AID = in_AID;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (char*)&packet);
}


// 0x45a9e2: the jobs that may enter the low level siege: no third job, expanded super novice, Kagerou, Oboro or Rebellion
// OFFSET: 0x0048CDF4
// FUNCTION: fn_04027
bool CPC::IsLowLevelSiegeJob()
{
	const int job = GetPureJob(m_characterInfo.job);
	if (job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B)  // the third jobs
		return false;
	switch (job)
	{
	case JT_SUPERNOVICE2:
	case JT_KAGEROU:
	case JT_OBORO:
	case JT_REBELLION:
	case JT_DO_SUMMONER:
	case JT_DO_SUMMONER_B:
	case JT_STAR_EMPEROR:
	case JT_SOUL_REAPER:
		return false;
	}
	return true;
}

// OFFSET: 0x0048F291
// FUNCTION: fn_04064
bool CPC::IsOnNormalMap() const
{
	if (m_mapRes != NULL && (unsigned int)m_mapRes->m_mapType <= 3)
		return true;
	return false;
}

// OFFSET: 0x004869C7
// FUNCTION: fn_03847
void CPC::ReqEntryQueueApply(const std::string in_Queue, short in_Type)
{
	if (GetEffective(EFST_ENTRY_QUEUE_APPLY_DELAY, 0) != 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x85c4, 4, timeGetTime());
		return;
	}
	SetEffective(EFST_ENTRY_QUEUE_APPLY_DELAY, 60000, 1, 0, 0, 0);
	switch (in_Type)
	{
	case 1:
		break;
	case 2:
		if (m_characterInfo.GroupID == 0 || m_characterInfo.isGroupMaster == 0)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x85cf, 4, timeGetTime());
			return;
		}
		break;
	case 4:
		if (GetGDID() == 0 || IsGuildMaster(GetGDID()) == 0)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x85d7, 4, timeGetTime());
			return;
		}
		break;
	default:
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x85e0, 4, timeGetTime());
		return;
	}
	PACKET_ZI_REQ_ENTRY_QUEUE_APPLY packet = {0};
	packet.PacketType = HEADER_ZI_REQ_ENTRY_QUEUE_APPLY;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	packet.ApplyType = in_Type;
	packet.GDID = 4 == in_Type ? GetGDID() : 0;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0049ED11
// FUNCTION: fn_04306
void CPC::NotifyEntryQueueApply(const std::string in_Queue, int in_Ranking)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_ENTRY_QUEUE_APPLY { short PacketType; char EntryQueueName[24]; int Ranking; } packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_ENTRY_QUEUE_APPLY;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	packet.Ranking = in_Ranking;
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0049EC17
// FUNCTION: fn_04303
void CPC::AckEntryQueueApply(unsigned char in_Result, const std::string in_Queue)
{
	PACKET_ZC_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZC_ACK_ENTRY_QUEUE_APPLY;
	packet.Result = in_Result;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00486B1C
// FUNCTION: fn_03848
void CPC::ReqEntryQueueCancel(const std::string in_Queue)
{
	PACKET_ENTRY_QUEUE_NAME packet = {0};
	packet.PacketType = HEADER_ZI_REQ_ENTRY_QUEUE_CANCEL;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0049EC82
// FUNCTION: fn_04304
void CPC::AckEntryQueueCancel(unsigned char in_Result, const std::string in_Queue)
{
	PACKET_ZC_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZC_ACK_ENTRY_QUEUE_CANCEL;
	packet.Result = in_Result;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00486B9C
// FUNCTION: fn_03849
void CPC::ReqEntryQueueRanking(const std::string in_Queue)
{
	PACKET_ENTRY_QUEUE_NAME packet = {0};
	packet.PacketType = HEADER_ZI_ENTRY_QUEUE_RANKING;
	packet.AID = GetAccountID();
	packet.GID = GetCharacterID();
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// State 0x29f: the second value is 1 once the player answered, the third 1 for a queue and 0 for a lobby.
// OFFSET: 0x004A2EDE
// FUNCTION: fn_04428
void CPC::NotifyEntryQueueAdmission(const std::string in_Queue)
{
	SetEffective(EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT, 40000, 1, 0, 1, 0);
	m_entryQueueName = in_Queue;
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_ENTRY_QUEUE_ADMISSION { short PacketType; char EntryQueueName[24]; } packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_ENTRY_QUEUE_ADMISSION;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0049CAD6
// FUNCTION: fn_04254
void CPC::ReplyEntryQueueAdmission(unsigned char in_Reply, const std::string in_Queue)
{
	EFFECTIVE_INFO* info = GetEffectiveInfo(0x29f);
	if (info != NULL && info->val[1] == 0)
	{
		info->val[1] = 1;
		info->val[2] = 1;
		ResetEffective(EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT, 0);
		m_entryQueueName.clear();
	}
	if (in_Reply == 1)
	{
		PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT packet = {0};
		packet.PacketType = HEADER_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT;
		packet.AID = GetAccountID();
		packet.GID = GetCharacterID();
		strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
		if (IsOnNormalMap() == true)
		{
			strncpy_s(packet.mapName, 16, m_characterInfo.mapName, _TRUNCATE);
			packet.xPos = m_pathInfo.m_moveInfo.xPos;
			packet.yPos = m_pathInfo.m_moveInfo.yPos;
		}
		else
		{
			strncpy_s(packet.mapName, 16, m_characterInfo.restartMapName, _TRUNCATE);
			packet.xPos = m_characterInfo.sxPos;
			packet.yPos = m_characterInfo.syPos;
		}
		C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	}
	else
	{
		PACKET_ENTRY_QUEUE_NAME packet = {0};
		packet.PacketType = HEADER_ZI_ENTRY_QUEUE_ADMISSION_REFUSE;
		packet.AID = GetAccountID();
		packet.GID = GetCharacterID();
		strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
		C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	}
}

// OFFSET: 0x0049ED7B
// FUNCTION: fn_04307
void CPC::AckEntryQueueAdmission(unsigned char in_Result, const std::string in_Queue)
{
	PACKET_ZC_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZC_REPLY_ACK_ENTRY_QUEUE_ADMISSION;
	packet.Result = in_Result;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x004A2F75
// FUNCTION: fn_04429
void CPC::NotifyLobbyAdmission(const std::string in_Queue, const std::string in_Lobby)
{
	SetEffective(EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT, 40000, 1, 0, 0, 0);
	m_entryQueueName = in_Queue;
	m_lobbyName = in_Lobby;
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_LOBBY_ADMISSION { short PacketType; char EntryQueueName[24]; char LobbyName[24]; } packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_NOTIFY_LOBBY_ADMISSION;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	strncpy_s(packet.LobbyName, 24, in_Lobby.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0049CC49
// FUNCTION: fn_04255
void CPC::ReplyLobbyAdmission(unsigned char in_Reply, const std::string in_Queue, const std::string in_Lobby)
{
	EFFECTIVE_INFO* info = GetEffectiveInfo(0x29f);
	if (info != NULL && info->val[1] == 0)
	{
		info->val[1] = 1;
		ResetEffective(EFST_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT, 0);
		m_entryQueueName.clear();
		m_lobbyName.clear();
	}
	if (in_Reply == 1)
	{
		PACKET_ZI_LOBBY_ADMISSION_ACCEPT packet = {0};
		packet.PacketType = HEADER_ZI_LOBBY_ADMISSION_ACCEPT;
		packet.AID = GetAccountID();
		packet.GID = GetCharacterID();
		strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
		strncpy_s(packet.LobbyName, 24, in_Lobby.c_str(), _TRUNCATE);
		if (IsOnNormalMap() == true)
		{
			strncpy_s(packet.mapName, 16, m_characterInfo.mapName, _TRUNCATE);
			packet.xPos = m_pathInfo.m_moveInfo.xPos;
			packet.yPos = m_pathInfo.m_moveInfo.yPos;
		}
		else
		{
			strncpy_s(packet.mapName, 16, m_characterInfo.restartMapName, _TRUNCATE);
			packet.xPos = m_characterInfo.sxPos;
			packet.yPos = m_characterInfo.syPos;
		}
		C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	}
	else
	{
		PACKET_LOBBY_NAME packet = {0};
		packet.PacketType = HEADER_ZI_LOBBY_ADMISSION_REFUSE;
		packet.AID = GetAccountID();
		packet.GID = GetCharacterID();
		strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
		strncpy_s(packet.LobbyName, 24, in_Lobby.c_str(), _TRUNCATE);
		C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	}
}

// OFFSET: 0x0049EDE6
// FUNCTION: fn_04308
void CPC::AckLobbyAdmission(unsigned char in_Result, const std::string in_Queue, const std::string in_Lobby)
{
#pragma pack(push, 1)
	struct PACKET_ZC_REPLY_ACK_LOBBY_ADMISSION { short PacketType; unsigned char Result; char EntryQueueName[24]; char LobbyName[24]; }
		packet = {0};
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_REPLY_ACK_LOBBY_ADMISSION;
	packet.Result = in_Result;
	strncpy_s(packet.EntryQueueName, 24, in_Queue.c_str(), _TRUNCATE);
	strncpy_s(packet.LobbyName, 24, in_Lobby.c_str(), _TRUNCATE);
	Send(sizeof(packet), (const char*)&packet);
}

// ASB7 0x48da42: a cinematic NPC the scripts said nothing about shows unless it is hidden
// OFFSET: 0x0048DA42
// FUNCTION: fn_04053
bool CPC::IsNpcShown(CCharacter* in_npc)
{
	std::map<unsigned long, bool>::iterator it = m_shownNpcs.find(in_npc->GetAccountID());
	if (it == m_shownNpcs.end())
		return (in_npc->GetEffectState() & EFFECTSTATE_HIDING) == 0;
	return it->second;
}

// OFFSET: 0x0048D48E
// FUNCTION: fn_04042
bool CPC::IsMailWriting() const
{
	return m_mailWriteState != 0;
}

// ASB7 0x4a220f: the windows and states of in_Mask that are open now
// OFFSET: 0x004A220F
// FUNCTION: fn_04388
int CPC::GetOpenWindows(unsigned long in_Mask)
{
	unsigned long open = 0;
	open |= (in_Mask & OPENWINDOW_VENDING) ? (m_pcitemInventoryMgr.IsStoreOpen() ? OPENWINDOW_VENDING : 0) : 0;
	open |= (in_Mask & OPENWINDOW_GUILDSTORE) ? (m_isGuildStoreOpen ? OPENWINDOW_GUILDSTORE : 0) : 0;
	open |= (in_Mask & OPENWINDOW_EXCHANGE) ? (m_exchangeItemInfo.AID ? OPENWINDOW_EXCHANGE : 0) : 0;
	open |= (in_Mask & OPENWINDOW_MAIL) ? (IsMailWriting() ? OPENWINDOW_MAIL : 0) : 0;
	open |= (in_Mask & OPENWINDOW_MCSTORE) ? (IsMCStoreOpen() ? OPENWINDOW_MCSTORE : 0) : 0;
	open |= (in_Mask & OPENWINDOW_BUYINGSTORE) ? (m_pcitemInventoryMgr.IsBuyingStoreOpen() ? OPENWINDOW_BUYINGSTORE : 0) : 0;
	open |= (in_Mask & OPENWINDOW_CASHSHOP) ? (m_open_simpleCashShop ? OPENWINDOW_CASHSHOP : 0) : 0;
	open |= (in_Mask & OPENWINDOW_STYLINGSHOP) ? (m_isStylingShopOpen ? OPENWINDOW_STYLINGSHOP : 0) : 0;
	open |= (in_Mask & OPENWINDOW_TRADER) ? (m_isTraderOpen ? OPENWINDOW_TRADER : 0) : 0;
	open |= (in_Mask & OPENWINDOW_LAPINEBOX) ? (m_isLapineBoxOpen ? OPENWINDOW_LAPINEBOX : 0) : 0;
	open |= (in_Mask & OPENWINDOW_ROOM) ? (GetRoomID() ? OPENWINDOW_ROOM : 0) : 0;
	open |= (in_Mask & OPENWINDOW_MAIL2) ? (IsMailWriting() ? OPENWINDOW_MAIL2 : 0) : 0;
	open |= (in_Mask & OPENWINDOW_REFINING) ? (m_openWindows & OPENWINDOW_REFINING) : 0;
	open |= (in_Mask & OPENWINDOW_NPCEVENT) ? (m_eventNo ? OPENWINDOW_NPCEVENT : 0) : 0;
	open |= (in_Mask & OPENWINDOW_40000) ? (m_openWindows & OPENWINDOW_40000) : 0;
	open |= (in_Mask & OPENWINDOW_LOCK) ? (m_lockCounter ? OPENWINDOW_LOCK : 0) : 0;
	open |= (in_Mask & OPENWINDOW_EXTEND_BODYITEM) ? (m_openWindows & OPENWINDOW_EXTEND_BODYITEM) : 0;
	return open;
}

// OFFSET: 0x004A23E8
// FUNCTION: fn_04389
int CPC::GetOtherOpenWindows(unsigned long in_Except)
{
	unsigned long mask = 0x3fffff0;
	if (in_Except != 0)
		mask &= ~in_Except;
	return GetOpenWindows(mask);
}

#include "PCAsb7.inl"
#include "PCGuildSkillsAsb7.inl"

// OFFSET: 0x0042DBB6
// FUNCTION: fn_01457
CExpVar::~CExpVar()
{
}

// OFFSET: 0x0042F7A0
// FUNCTION: fn_01514
CJobExpVar::~CJobExpVar()
{
}
