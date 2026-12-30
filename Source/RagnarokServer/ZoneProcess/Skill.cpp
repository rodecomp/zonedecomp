// Skill.cpp (base build: own/Skill.obj): CSkill, a skill placed on a map's cells.
// Partial: the functions under about 0x600 bytes are here with their logic checked against the cut; the very large
// ones were stand-ins, all now in source.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <algorithm>
#include <list>
#include <vector>
#include "Skill.h"
#include "MapRes.h"
#include "MapResMgr.h"
#include "MyRect.h"
#include "CMyPoint.h"
#include "SkillTypeInfoMgr.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
#include "Skills/SK_WM_REVERBERATION.h"
#include "Skills/SK_SC_FEINTBOMB.h"
#include "Skills/SK_WL_EARTHSTRAIN.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM.h"
#include "Actor.h"
#include "Skills/SK_GN_WALLOFTHORN.h"
#include "CListPacket.h"

#pragma pack(push, 1)
struct PACKET_ZC_SKILL_ENTRY5  // 0x9ca
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long creatorAID;
	short xPos;
	short yPos;
	int job;
	unsigned char RadiusRange;
	unsigned char isVisible;
	unsigned char level;
};
#pragma pack(pop)
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ActorScheduler.h"
#include "NCriticalErrorLog.h"
#include "ExpParameter.h"
#include "NpcMob.h"
#include "ITP.h"
#include "IVItItem.h"
#include "ZoneProcessStuff.h"
#include "CVarLenPacketPtr.h"
#include "MSG_TYPE.h"
#include "ITPMgr.h"
#include "CharSkill.h"
#include "ItemLog.h"
#include "ITEM_INFO.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "CBigMonster.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "NPCSkillAttackAsb6.h"


#include "PCStuff.h"

namespace
{
// 0x716b5d: only a player's weapon counts
bool IsBowMaster(CCharacter* in_cpMaster)
{
	if (in_cpMaster->GetType() != PC_TYPE)
		return false;
	CITP* weapon = static_cast<CPC*>(in_cpMaster)->GetITPEquipedWeapon();
	return weapon != NULL && weapon->GetClass() == WEAPONTYPE_BOW;
}
}

const char* g_SkillObjectName = "SkillObject Default";

// OFFSET: 0x00715065
// FUNCTION: fn_19851
CSkill::CSkill(const std::string in_Name)
	: m_GroupUniqueID(0)
{
	m_type = 3;
	m_mapRes = 0;
	_snprintf(m_Name, sizeof(m_Name), "UNKNOWN");
	m_groupFlag = 0;
	m_groupOwnerAID = 0;
}

// OFFSET: 0x00715162
// FUNCTION: fn_19853
CSkill::~CSkill() {}

// OFFSET: 0x00715EBE
// FUNCTION: fn_19869
const char* CSkill::GetNamePtr() const { return m_Name; }

// FOLDED: fn_16636
unsigned long CSkill::GetState() { return m_state; }

// OFFSET: 0x00715DF7
// FUNCTION: fn_19863
unsigned long CSkill::GetAccountID() { return m_AID; }

// OFFSET: 0x007196CD
// FUNCTION: fn_19903
void CSkill::SetAccountID(unsigned long AID) { m_AID = AID; }

// OFFSET: 0x00716460
// FUNCTION: fn_19873
unsigned short CSkill::GetSKID() { return m_SKID; }

// OFFSET: 0x00719771
// FUNCTION: fn_19907
void CSkill::SetSKID(unsigned short in_SKID) { m_SKID = in_SKID; }

// OFFSET: 0x0071646F
// FUNCTION: fn_19875
short CSkill::GetxPos() { return m_xPos; }

// OFFSET: 0x00716477
// FUNCTION: fn_19876
short CSkill::GetyPos() { return m_yPos; }

// OFFSET: 0x00715E34
// FUNCTION: fn_19865
unsigned long CSkill::GetCreatorAID() const
{ return m_creatorAID; }

// OFFSET: 0x00715EB7
// FUNCTION: fn_19868
CCharacter* CSkill::GetMasterCharacter() { return m_master; }

// OFFSET: 0x007196DD
// FUNCTION: fn_19904
void CSkill::SetExpireTime(unsigned short in_Time)
{
	if (m_groupFlag & GROUP_OWNER)  // it goes with its last cell (OnProcess)
		return;
	m_expireTime = timeGetTime() + in_Time;
	m_trapState = TRAP_DESTROY;
}

// OFFSET: 0x00715E63
// FUNCTION: fn_19867
bool CSkill::GetInvincibleTimeInfo(int in_SKID)
{
	std::map<unsigned long, unsigned long>::iterator it = m_invincibleTime.find(in_SKID);
	if (it == m_invincibleTime.end())
		return false;
	if (it->second < timeGetTime())
	{
		m_invincibleTime.erase(it);
		return false;
	}
	return true;
}

// Init2: sets a new skill object up on its map cell. The radius comes from the skill type when
// the caller gives none (in_RadiusRange < 0); par1 and par2 mean what each SKID makes of them (HP, warp count,
// direction...). The switch sets the property bits (m_property), arms the traps (m_trapState 1) with a 0.4 s delay
// (m_unk3a0), tells the creator about the skills that cancel others (message 0xd5) and sets the instant variables of
// the 3rd-class ground skills. Every skill but Graffiti then looks at its neighbourhood.
// OFFSET: 0x0071647F
// FUNCTION: fn_19877
void CSkill::Init2(const unsigned int in_SKGroupUniqueID, const short in_xPos, const short in_yPos,
	CMapRes* in_cpMapRes, const int in_Job, const unsigned long in_CreatorAID,
	const unsigned long in_ExpiredTime, const short in_Level, const unsigned short in_SKID, const int in_par1,
	const int in_par2, const char in_RadiusRange, const unsigned long in_GroupOwnerAID, const int in_GroupFlag)
{
	CCharacter::Init();
	m_groupCells.clear();
	m_groupFlag = in_GroupFlag;
	m_groupOwnerAID = in_GroupOwnerAID;
	const unsigned long now = timeGetTime();
	m_GroupUniqueID = in_SKGroupUniqueID;
	m_mapRes = in_cpMapRes;
	m_mapProp = in_cpMapRes->m_mapID;
	if (in_RadiusRange < 0)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		m_RadiusRange = info != NULL ? info->GetGNDRange(in_Level) : 0;
	}
	else
	{
		m_RadiusRange = in_RadiusRange;
	}
	m_xPos = in_xPos;
	m_yPos = in_yPos;
	m_jobByte = in_Job;
	m_job = in_Job;
	m_unk3a0 = now + 1500;
	m_expireTime = in_ExpiredTime;
	m_level = in_Level;
	m_unk3b4 = now;
	m_unk3a8 = now;
	m_unk3c8 = 0;
	m_unk3cc = 0;
	m_unk3b8 = in_par1;
	m_unk3d4 = 0;
	m_dwErrorCount = 0;
	m_property = 0;
	m_trapState = TRAP_NORMAL;
	m_master = NULL;
	m_targetAID = 0;
	m_unk3dc = in_par1;
	m_creatorAID = in_CreatorAID;
	m_state = 3;
	m_unk454 = in_par2;
	SetSKID(in_SKID);
	m_master = CCharacterMgr::GetObj()->FastFindCharacter(in_CreatorAID);
	if (m_master != NULL)
	{
		m_master->GetParameterValue(VAR_CURXPOS, m_unk3c8);
		m_master->GetParameterValue(VAR_CURYPOS, m_unk3cc);
	}

	switch (in_SKID)
	{
	case SKID_MG_SAFETYWALL:
	case SKID_MH_STEINWAND:
		m_unk3b8 = in_par2;
		break;
	case SKID_AL_WARP:
		m_unk3d8 = in_par1;
		break;
	case SKID_WZ_FIREPILLAR:
		m_property |= 8;
		m_unk3a0 = now;
		m_property |= 1;
		break;
	case SKID_WZ_WATERBALL:
		m_targetAID = (unsigned long)in_par1;
		m_unk3dc = in_par2;
		break;
	case SKID_WZ_ICEWALL:
		InstanceCMapResMgr()->UpdateTileInfo(m_mapRes, in_xPos, in_yPos, 5, 0);
		break;
	case SKID_SC_ESCAPE:
	case SKID_HT_SKIDTRAP:
	case SKID_HT_LANDMINE:
	case SKID_HT_ANKLESNARE:
	case SKID_HT_SHOCKWAVE:
	case SKID_HT_FLASHER:
	case SKID_HT_FREEZINGTRAP:
	case SKID_MA_SKIDTRAP:
	case SKID_MA_LANDMINE:
	case SKID_MA_FREEZINGTRAP:
		m_property |= 8;
		// fall through
	case SKID_HT_SANDMAN:
	case SKID_MA_SANDMAN:
		m_property |= 3;
		m_trapState = TRAP_HIDDEN;
		m_unk3a0 = now + 400;
		break;
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
		m_property |= 0xb;
		m_unk3a0 = now + 400;
		break;
	// a unit that ends when its creator dies (OnProcess)
	case SKID_PF_SPIDERWEB:
	case SKID_NPC_WIDEWEB:
	case SKID_NPC_SR_CURSEDCIRCLE:
	case SKID_SR_CURSEDCIRCLE:
		m_property |= 0x20;
		break;
	case SKID_SU_CN_METEOR:
	case SKID_SU_CN_METEOR2:  // one after the other, 700 ms apart
		m_unk3a0 = now + in_par1 * 700 - 700;
		break;
	// ASB7 has no units for the songs, Basilica and Gravitational Field any more, only the monsters' two songs
	case SKID_NPC_DISSONANCE:
		m_property |= 4;
		break;
	case SKID_NPC_UGLYDANCE:
		m_property |= 4;
		break;
	case SKID_NPC_ASSASSINCROSS:
		m_property |= 0x10;
		break;
	case SKID_PR_SANCTUARY:
	case SKID_WZ_QUAGMIRE:
	case SKID_AM_DEMONSTRATION:
	case SKID_CR_GRANDCROSS:
	case SKID_NPC_GRANDDARKNESS:
	case SKID_PF_FOGWALL:
	case SKID_NPC_EVILLAND:
	case SKID_NPC_EVILLAND2:
	case SKID_NC_NEUTRALBARRIER:
	case SKID_SC_DIMENSIONDOOR:
	case SKID_SC_CHAOSPANIC:
	case SKID_SO_WARMER:
	case SKID_SO_FIRE_INSIGNIA:
	case SKID_SO_WATER_INSIGNIA:
	case SKID_SO_WIND_INSIGNIA:
	case SKID_SO_EARTH_INSIGNIA:
	case SKID_GN_WALLOFTHORN:
	case SKID_GN_FIRE_EXPANSION_SMOKE_POWDER:
		m_property |= 2;
		break;
	case SKID_AB_EPICLESIS:
		m_unk464 = 0;
		m_unk468 = timeGetTime();
		m_property |= 2;
		break;
	case SKID_GC_POISONSMOKE:
		m_unk464 = in_par1;
		m_unk468 = timeGetTime();
		if (m_master != NULL)
			CCharacterMgr::GetObj()->SendMsg(NULL, m_master, CM_ADD_SPECIALZONELIST, GetAccountID(), 0, 0, MSGpar::CVar());
		break;
	case SKID_HT_TALKIEBOX:  // 0x71671d
		m_property |= 8;
		m_property |= 1;
		// fall through
	case SKID_SA_VOLCANO:
	case SKID_SA_DELUGE:
	case SKID_SA_VIOLENTGALE:
		m_property |= 2;
		// fall through
	case SKID_SA_LANDPROTECTOR:
	case SKID_PA_GOSPEL:
		if (m_master != NULL)
			CCharacterMgr::GetObj()->SendMsg(NULL, m_master, CM_ADD_SPECIALZONELIST, GetAccountID(), 0, 0, MSGpar::CVar());
		break;
	case SKID_GS_GROUNDDRIFT:
	case SKID_NJ_KAENSIN:
	case SKID_DE_WAVE:
	case SKID_DE_WATERATTACK:
	case SKID_WZ_SIGHTBLASTER:
		m_property |= 8;
		m_unk3a0 = now;
		break;
	case SKID_NPC_REVERBERATION:  // the monsters' reverberation
	case SKID_WM_REVERBERATION:
	case SKID_WM_POEMOFNETHERWORLD:
	case SKID_SO_FIREWALK:
	case SKID_SO_ELECTRICWALK:
	case SKID_GN_THORNS_TRAP:
	case SKID_GN_HELLS_PLANT:
		m_property |= 8;
		break;
	case SKID_NPC_ELECTRICWALK:
	case SKID_NPC_FIREWALK:
		m_property |= 8;
		break;
	case SKID_RA_FIRINGTRAP:
	case SKID_RA_ICEBOUNDTRAP:
		m_property |= 1;
		// fall through
	case SKID_RA_ELECTRICSHOCKER:
	case SKID_RA_CLUSTERBOMB:
		m_property |= 8;
		m_unk3a0 = timeGetTime() + 400;
		break;
	case SKID_RA_MAGENTATRAP:
	case SKID_RA_COBALTTRAP:
	case SKID_RA_MAIZETRAP:
	case SKID_RA_VERDURETRAP:
		m_property |= 0x19;
		m_unk3a0 = timeGetTime() + 400;
		break;
	case SKID_SO_CLOUD_KILL:
		m_InstantVar(CInstantVar::SO_CLOUD_KILL_FireTM, (int)timeGetTime());
		break;
	case SKID_WM_SEVERE_RAINSTORM:
	{
		// the attack count by level, and the damage percent from the caster's DEX, AGI and base level
		static const SK_WM_SEVERE_RAINSTORM* cpSK_WM_SEVERE_RAINSTORM =
			(const SK_WM_SEVERE_RAINSTORM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SEVERE_RAINSTORM);
		const PARAMVALUE maxCount = cpSK_WM_SEVERE_RAINSTORM->GetTotalAtkCnt(m_level);
		m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_MAXCNT, maxCount);
		m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_CNT, 0);
		int dex = 0;
		int agi = 0;
		int baseLevel = 0;
		m_master->GetParameterValue(VAR_DEX, dex);
		m_master->GetParameterValue(VAR_AGI, agi);
		m_master->GetParameterValue(VAR_CLEVEL, baseLevel);
		// 0x716a86: a bow keeps the divisor, an instrument or whip hits harder
		int percent = (int)((dex + agi) * (m_level / 3.0) * baseLevel / 100.0);
		if (m_master->GetType() == PC_TYPE)
		{
			CITP* weapon = static_cast<CPC*>(m_master)->GetITPEquipedWeapon();
			if (weapon != NULL && 11 == weapon->GetClass())
				percent = (int)((dex + agi) * (m_level / 5.0) * baseLevel / 100.0);
		}
		m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_PERCENT, percent);
		break;
	}
	case SKID_WL_EARTHSTRAIN:
	{
		// the wall moves one cell per 140 ms in the direction par1 gives (0: +y, 2: -x, 4: -y, else +x)
		m_unk3dc = 1;
		static const SK_WL_EARTHSTRAIN* cpSK_WL_EARTHSTRAIN =
			(const SK_WL_EARTHSTRAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_EARTHSTRAIN);
		m_unk474 = 0x8c;
		m_unk470 = (int)now;
		m_unk464 = cpSK_WL_EARTHSTRAIN->GetMaxMoveCellCnt(in_Level);
		if (in_par1 == 0)
		{
			m_unk468 = 0;
			m_unk46c = 1;
		}
		else if (in_par1 == 2)
		{
			m_unk468 = -1;
			m_unk46c = 0;
		}
		else if (in_par1 == 4)
		{
			m_unk46c = -1;
			m_unk468 = 0;
		}
		else
		{
			m_unk468 = 1;
			m_unk46c = 0;
		}
		break;
	}
	case SKID_SO_PSYCHIC_WAVE:
		m_InstantVar(CInstantVar::SO_PSYCHIC_WAVE_FireTM, (int)timeGetTime());
		break;
	case SKID_NPC_PSYCHIC_WAVE:  // the monsters' psychic wave
		m_InstantVar(CInstantVar::SO_PSYCHIC_WAVE_FireTM, (int)timeGetTime());
		break;
	case SKID_NPC_CLOUD_KILL:
		m_InstantVar((CInstantVar::enumVAR)0x72, (int)timeGetTime());
		break;
	case SKID_SO_VACUUM_EXTREME:
	{
		const int fireTime = (int)timeGetTime();
		m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_FIRE_TM, fireTime);
		m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_TARGET_MOVED, 0);
		break;
	}
	case SKID_NPC_HELLBURNING:  // a monster's ground skill
		m_InstantVar((CInstantVar::enumVAR)0x53, (int)timeGetTime());
		m_property |= 4;
		break;
	case SKID_NC_MAGMA_ERUPTION:
		m_unk3a0 = now + 1000;
		m_InstantVar((CInstantVar::enumVAR)0x54, (int)(now + 1000));
		break;
	case SKID_NPC_MAGMA_ERUPTION:
		m_unk3a0 = now + 1000;
		m_InstantVar((CInstantVar::enumVAR)0x54, (int)timeGetTime());
		break;
	case SKID_SO_ELEMENTAL_SHIELD:
		if (in_Job == JT_SAFETYWALL)
			m_unk3b8 = in_par2;
		break;
	case SKID_RL_FIRE_RAIN:
	{
		// ten cells, one per 140 ms, in the direction par1 gives (as the earth strain's)
		m_unk3dc = 1;
		static const SK_RL_FIRE_RAIN* cpSK_RL_FIRE_RAIN =
			(const SK_RL_FIRE_RAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FIRE_RAIN);
		m_unk474 = 0x8c;
		m_unk470 = (int)now;
		m_unk464 = cpSK_RL_FIRE_RAIN->GetMaxMoveCellCnt();
		if (in_par1 == 0)
		{
			m_unk468 = 0;
			m_unk46c = 1;
		}
		else if (in_par1 == 2)
		{
			m_unk468 = -1;
			m_unk46c = 0;
		}
		else if (in_par1 == 4)
		{
			m_unk46c = -1;
			m_unk468 = 0;
		}
		else
		{
			m_unk468 = 1;
			m_unk46c = 0;
		}
		break;
	}
	case SKID_KO_ZENKAI:
		m_unk464 = timeGetTime();
		break;
	}
	if (m_SKID != SKID_RG_GRAFFITI)
		UpdateNeighborhood();
	m_invincibleTime.erase(m_invincibleTime.begin(), m_invincibleTime.end());
}

// OFFSET: 0x007197BF
// FUNCTION: fn_19909
void CSkill::SetWarpMapName(char* in_MapName) { memcpy_s(m_warpMapName, sizeof(m_warpMapName), in_MapName, 0x10); }

// OFFSET: 0x007197DC
// FUNCTION: fn_19910
void CSkill::SetWarpXPos(short in_xPos) { m_warpXPos = in_xPos; }

// OFFSET: 0x007197EE
// FUNCTION: fn_19911
void CSkill::SetWarpYPos(short in_yPos) { m_warpYPos = in_yPos; }

// OFFSET: 0x00719783
// FUNCTION: fn_19908
void CSkill::SetTalkBoxcontents(char* in_Contents)
{
	if (in_Contents == 0)
		return;

	memcpy_s(m_talkBoxContents, sizeof(m_talkBoxContents), in_Contents, 0x50);
	if (m_SKID == SKID_RG_GRAFFITI)
		UpdateNeighborhood();
}

// OFFSET: 0x00716468
// FUNCTION: fn_19874
char* CSkill::GetTalkBoxcontents() { return m_talkBoxContents; }

// OFFSET: 0x00715DFE
// FUNCTION: fn_19864
CMyRect CSkill::GetArea() const
{
	const int range = m_RadiusRange;
	return CMyRect(m_xPos - range, m_yPos - range, range * 2 + 1, range * 2 + 1);
}

bool CSkill::IsIntersection(const CMyRect& in_Rect) const
{
	return GetArea().IsIntersection(in_Rect);
}

// OFFSET: 0x00717006
// FUNCTION: fn_19882
bool CSkill::IsMyArea(int xPos, int yPos)
{
	if (m_groupFlag & GROUP_OWNER)
		return false;
	CMyPoint point;
	point.m_x = xPos;
	point.m_y = yPos;
	return GetArea().IsMyPoint(point);
}

//
// OFFSET: 0x00716F69
// FUNCTION: fn_19881
bool CSkill::IsIgnoreLANDPROTECTOR(const unsigned short in_SKID)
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
	case SKID_CG_HERMODE:
	case SKID_NPC_EARTHQUAKE:
	case SKID_NPC_EVILLAND:
	case SKID_RA_DETONATOR:
	case SKID_RA_ELECTRICSHOCKER:
	case SKID_RA_CLUSTERBOMB:
	case SKID_RA_MAGENTATRAP:
	case SKID_RA_COBALTTRAP:
	case SKID_RA_MAIZETRAP:
	case SKID_RA_VERDURETRAP:
	case SKID_RA_FIRINGTRAP:
	case SKID_RA_ICEBOUNDTRAP:
	case SKID_CR_GRANDCROSS:  // 0x51632a
	case SKID_CR_DEVOTION:
	case SKID_NPC_VENOMFOG:
	case SKID_NPC_EARTHQUAKE_K:  // 0x716f69
	case SKID_NPC_EVILLAND2:
	case SKID_WM_SEVERE_RAINSTORM:
	case SKID_RL_FIRE_RAIN:
	case SKID_NC_MAGMA_ERUPTION:
	case SKID_SC_ESCAPE:
	case SKID_MA_SKIDTRAP:
	case SKID_MA_LANDMINE:
	case SKID_MA_SANDMAN:
	case SKID_MA_FREEZINGTRAP:
		return true;
	}

	return false;
}

// the skill that is the cause of a command queue goes to the dispatch
// FOLDED: fn_01359
void CSkill::InsertCommand(COMMAND_QUEUE* command)
{
	m_commandQueue.push_back(*command);
}

// the characters on the skill's cells get the skill's effect: message 0x47 to the creator for each one
// OFFSET: 0x007188F0
// FUNCTION: fn_19898
void CSkill::ProcessCollision()
{
	if (m_groupFlag & GROUP_NO_TOUCH)
		return;
	if (m_jobByte == 0xcc && (int)m_InstantVar(CInstantVar::JT_MANHOLE_DISABLE) != 0)
		return;

	switch (m_SKID)
	{
	case 769:  // the same as Meteor Storm
	case SKID_WZ_METEOR:
		if (timeGetTime() <= (unsigned long)((m_unk3dc - 1) * 1000 + m_unk3a8 + 700))
			return;
		SetExpireTime(0);
		break;
	case SKID_WZ_VERMILION:
		if (timeGetTime() < m_unk3a8 + 500)
			return;
		break;
	case SKID_SC_ESCAPE:
	case SKID_HT_ANKLESNARE:
		if (m_targetAID != 0)
		{
			CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(m_targetAID);
			if (target == NULL)
			{
				SetExpireTime(0);
				return;
			}
			int value = 45;
			value = target->GetEffective(value, 0);
			if (value == 0)
			{
				SetExpireTime(0);
				return;
			}
		}
		break;
	case SKID_WZ_WATERBALL:
	{
		if (timeGetTime() < (unsigned long)((m_unk3dc - 1) * 150 + m_unk3a8))
			return;
		__int64 info[5];  // 0x719405, 0x4992f4: the readers' MSG_TYPE4_FIVEDWORD
		info[0] = m_AID;
		info[1] = m_level;
		info[2] = m_SKID;
		info[3] = m_xPos;
		info[4] = m_yPos;
		CCharacterMgr::GetObj()->SendMsg(this, m_creatorAID, CM_TOUCHED_SKILLOBJECT, (int)m_targetAID, (int)info, 1, MSGpar::CVar());
		SetExpireTime(0);
		return;
	}
	case SKID_GS_DESPERADO:
		if (timeGetTime() <= (unsigned long)(m_unk3dc * 100 + m_unk3a8))
			return;
		SetExpireTime(0);
		break;
	case SKID_NPC_EVILLAND:
		m_RadiusRange = (10 == m_level) ? 13 : 5;
		break;
	case SKID_GC_POISONSMOKE:
	{
		const unsigned long next = (unsigned long)m_unk468;
		if (timeGetTime() < next)
			return;
		m_unk468 = (int)(next + 2000);
		break;
	}
	case SKID_NPC_HELLBURNING:
	{
		const unsigned long next = (unsigned long)m_InstantVar((CInstantVar::enumVAR)0x53);
		if (timeGetTime() < next)
			return;
		m_InstantVar((CInstantVar::enumVAR)0x53, (int)(next + 1000));
		break;
	}
	case SKID_NPC_PSYCHIC_WAVE:
	case SKID_SO_PSYCHIC_WAVE:
	{
		const unsigned long next = (unsigned long)m_InstantVar(CInstantVar::SO_PSYCHIC_WAVE_FireTM);
		if (timeGetTime() < next)
			return;
		m_InstantVar(CInstantVar::SO_PSYCHIC_WAVE_FireTM, (int)(next + 500));
		--m_unk3dc;
		break;
	}
	case SKID_NPC_MAGMA_ERUPTION:
	{
		const unsigned long next = (unsigned long)m_InstantVar((CInstantVar::enumVAR)0x54);
		if (timeGetTime() < next)
			return;
		m_InstantVar((CInstantVar::enumVAR)0x54, (int)(next + 500));
		--m_unk3dc;
		break;
	}
	case SKID_NC_MAGMA_ERUPTION:
	{
		const unsigned long next = (unsigned long)m_InstantVar((CInstantVar::enumVAR)0x54);
		if (timeGetTime() < next)
			return;
		m_InstantVar((CInstantVar::enumVAR)0x54, (int)(next + 500));
		break;
	}
	case SKID_NPC_CLOUD_KILL:
	{
		const unsigned long next = (unsigned long)m_InstantVar((CInstantVar::enumVAR)0x72);
		if (timeGetTime() < next)
			return;
		m_InstantVar((CInstantVar::enumVAR)0x72, (int)(next + 500));
		break;
	}
	case SKID_SJ_BOOKOFCREATINGSTAR:
	{
		const unsigned long next = (unsigned long)m_InstantVar(CInstantVar::SJ_CREATINGSTAR_TIME);
		if (timeGetTime() < next)
			return;
		m_InstantVar(CInstantVar::SJ_CREATINGSTAR_TIME, (int)(next + 500));
		break;
	}
	case SKID_SU_CN_METEOR:
	case SKID_SU_CN_METEOR2:
		if (timeGetTime() <= m_unk3a0 + 700)
			return;
		SetExpireTime(0);
		break;
	case SKID_SO_CLOUD_KILL:
	{
		const unsigned long next = (unsigned long)m_InstantVar(CInstantVar::SO_CLOUD_KILL_FireTM);
		if (timeGetTime() < next)
			return;
		m_InstantVar(CInstantVar::SO_CLOUD_KILL_FireTM, (int)(next + 500));
		break;
	}
	case SKID_SO_VACUUM_EXTREME:
	{
		const unsigned long next = (unsigned long)m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_FIRE_TM);
		if (timeGetTime() < next)
			return;
		m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_FIRE_TM, (int)(timeGetTime() + 500));
		m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_TARGET_MOVED, 0);
		break;
	}
	case SKID_KO_ZENKAI:
	{
		const unsigned long next = (unsigned long)m_unk464;
		if (timeGetTime() < next)
			return;
		m_unk464 = (int)(next + 2000);
		break;
	}
	}

	const unsigned short skid = m_SKID;  // 0x718d43: not m_reactSKID
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	std::multimap<unsigned long, CCharacter*> targets;  // by the object that touches: this one or a cell of its group
	if (m_RadiusRange == 0)
		sections.section[0] = m_mapRes->GetSectionByCellPos(m_xPos, m_yPos);
	else
		m_mapRes->GetNeighborhoodSections(m_xPos, m_yPos, m_RadiusRange, &sections);

	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end();)
		{
			const std::vector<CCharacter*>::iterator current = it++;
			if ((m_property & 8) && (m_trapState == TRAP_RUNNING || m_trapState == TRAP_DESTROY))
				break;
			CCharacter* const ch = *current;
			if (ch == NULL)
				continue;

			const int type = ch->GetType();
			if (ch->GetInvincibleTimeInfo(skid))
				continue;
			switch (type)
			{
			case PC_TYPE:
				if (ch->GetEffectState() & EFFECTSTATE_SPECIALHIDING)
					continue;
				if (ch->IsInitingState() == 1)
					continue;
				break;
			case SKILL_TYPE:
				if (static_cast<CSkill*>(ch)->m_groupFlag & GROUP_OWNER)
					continue;
				if ((m_groupFlag & GROUP_OWNER) && m_groupCells.end() != m_groupCells.find(ch->GetAccountID()))
					continue;
				if (m_property & 4)
					continue;
				if (SKID_WZ_ICEWALL == static_cast<CSkill*>(ch)->GetSKID())  // an ice wall is a target too
					break;
				if (SKID_GN_DEMONIC_FIRE == m_SKID && SKID_GN_WALLOFTHORN == static_cast<CSkill*>(ch)->GetSKID())
					break;
				continue;
			case NPC_MOB_TYPE:
				if (SKID_SC_BLOODYLUST == m_SKID && IsAgitTrigerNPC(ch))
					continue;
				if (m_property & 4)
					continue;
				break;
			case NPC_HO_TYPE:
				if (m_property & 4)
					continue;
				break;
			case NPC_MERSOL_TYPE:
				if (m_property & 4)
					continue;
				break;
			case NPC_ELEMENTAL_TYPE:
				if (SKID_SC_BLOODYLUST == m_SKID && IsAgitTrigerNPC(ch))
					continue;
				if (m_property & 4)
					continue;
				break;
			case NPC_ABR_TYPE:
				if (SKID_SC_BLOODYLUST == m_SKID && IsAgitTrigerNPC(ch))
					continue;
				if (m_property & 4)
					continue;
				break;
			default:
				continue;
			}

			if ((m_property & 0x10) && type != NPC_MOB_TYPE)
				continue;
			if (ch->GetMapRes() == NULL)
				continue;
			const unsigned long touchedAID = ch->GetAccountID();
			if (touchedAID == m_master->GetAccountID() && !(m_property & 2) && ch->GetEffective(EFST_SOULLINK, 0) != 0x13)
				continue;
			if (m_groupFlag & GROUP_OWNER)
			{
				int x = 0, y = 0;
				ch->GetParameterValue(VAR_CURXPOS, x);
				ch->GetParameterValue(VAR_CURYPOS, y);
				for (std::set<unsigned long>::iterator cell = m_groupCells.begin(); cell != m_groupCells.end(); ++cell)
				{
					CSkill* cellSkill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(*cell, SKILL_TYPE);
					if (cellSkill == NULL)
						continue;
					const int radius = InstanceCBigMonster()->GetRadius(ch);
					if (abs(x - cellSkill->m_xPos) <= radius && abs(y - cellSkill->m_yPos) <= radius)
						targets.insert(std::multimap<unsigned long, CCharacter*>::value_type(*cell, ch));
				}
				continue;
			}
			if (IsMyArea(ch, InstanceCBigMonster()->GetRadius(ch) + m_RadiusRange) == 1)
				targets.insert(std::multimap<unsigned long, CCharacter*>::value_type(m_AID, ch));
		}
	}

	for (std::multimap<unsigned long, CCharacter*>::iterator it = targets.begin(); it != targets.end(); ++it)
	{
		CCharacter* const ch = it->second;
		const unsigned long touchedAID = it->first;
		const unsigned long aid = ch->GetAccountID();
		std::vector<CCharacter*>* sectionList = ch->GetSectionList();
		if ((m_property & 8) && (m_trapState == TRAP_RUNNING || m_trapState == TRAP_DESTROY))
			break;

		__int64 info[5] = { 0 };
		info[0] = it->first;
		info[1] = m_level;
		info[2] = skid;
		info[3] = (m_xPos << 16) | m_yPos;
		info[4] = m_jobByte;
		if (m_SKID == SKID_HT_SKIDTRAP || m_SKID == SKID_MA_SKIDTRAP)
			info[3] = (m_unk3c8 << 16) | m_unk3cc;
		else if (m_SKID == SKID_GC_POISONSMOKE)
			info[4] = m_unk464;
		else if (m_SKID == SKID_WL_EARTHSTRAIN)
			m_unk474 = 210;
		CCharacter* sender = touchedAID == m_AID ? this : CCharacterMgr::GetObj()->FindCharacter(touchedAID, 4);  // 4: any kind
		CCharacterMgr::GetObj()->SendMsg(sender, m_creatorAID, CM_TOUCHED_SKILLOBJECT, (int)aid, (int)info, 1, MSGpar::CVar());
		if (ch->GetType() != PC_TYPE && sectionList != ch->GetSectionList())
			CCharacterMgr::GetObj()->SendMsg(sender, ch, CM_NOTIFY_INFOTOSECTION, 0, 0, 0, MSGpar::CVar());

		if (m_jobByte == 0xcc)
			break;
		if (m_jobByte == 0xeb && (int)m_InstantVar(CInstantVar::SO_VACUUM_EXTREME_TARGET_MOVED) != 0)
			break;
	}
	targets.clear();
}

namespace
{
class CCommandQueue : public CCommandQueueList
{
public:
	void DisableCommand(unsigned long in_CommandID);
};

// FOLDED: fn_01338
void CCommandQueue::DisableCommand(unsigned long in_CommandID)
{
	for (iterator iter = begin(); iter != end(); ++iter)
	{
		if (iter->commandID == in_CommandID)
			iter->executionTime = 0;
	}
}
}

// FOLDED: fn_01339
void CSkill::DisableCommand(unsigned long commandID)
{
	static_cast<CCommandQueue&>(m_commandQueue).DisableCommand(commandID);
}

// OFFSET: 0x007155C8
// FUNCTION: fn_19858
void CSkill::CheckCommandQueue()
{
	for (std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin(); it != m_commandQueue.end();)
	{
		if (it->executionTime == 0)
		{
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
			it = next;
		}
		else if (it->executionTime <= timeGetTime())
		{
			if (CCharacterMgr::GetObj()->FindCharacter(it->sender, 0) != NULL)
			{
				COMMAND_QUEUE command = *it;
				m_commandQueue.erase(it);
				DispatchCommand((int)&command);
				return;
			}
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
			it = next;
		}
		else
			++it;
	}
}

namespace {
std::vector<int> InitAttackedSKJobTbl()
{
	std::vector<int> tbl;
	tbl.push_back(0xe6);
	tbl.push_back(0x8d);
	tbl.push_back(0xda);
	return tbl;
}
}


// OFFSET: 0x007170D9
// FUNCTION: fn_19885
int CSkill::IsTarget(CCharacter* ch, unsigned long flag)
{
	static std::vector<int> AttackedSKJobTbl = InitAttackedSKJobTbl();

	if ((flag & 2) != 0 && g_skillTypeInfoMgr.IsSkillCategory(m_SKID, 0))
		return 1;

	if (std::find(AttackedSKJobTbl.begin(), AttackedSKJobTbl.end(), m_jobByte) != AttackedSKJobTbl.end())
		return 1;

	return 0;
}

// OFFSET: 0x00716F07
// FUNCTION: fn_19879
bool CSkill::IsAvailableReflectDamage(unsigned short skill)
{
	switch (skill)
	{
	case 0x74:
	case 0x7b:
	case 0x8bf:
	case 0x8cd:
	case 0x8ce:
	case 0x2012:
		return false;
	}
	return true;
}

void CSkill::ModifyDamage(int&, int, int, CCharacter*, unsigned short)
{
}

// OFFSET: 0x0071719A
// FUNCTION: fn_19886
void CSkill::ModifyDamage_ATKED(CCharacter* attacker, int& damage, int isRangeAttack, int type, int property, int skill)
{
	if (m_jobByte == 0xda)
		damage = 1;
}

// OFFSET: 0x0071705A
// FUNCTION: fn_19884
int CSkill::IsMyArea(CCharacter* ch, int range)
{
	int x;
	int y;
	int mapID;
	ch->GetParameterValue(VAR_MAPID, mapID);  // the base build doesn't test this result
	if (ch->GetParameterValue(VAR_CURXPOS, x) == 0)
		return 0;
	if (ch->GetParameterValue(VAR_CURYPOS, y) == 0)
		return 0;
	if (abs(m_xPos - x) <= range && abs(m_yPos - y) <= range && m_mapProp == mapID)
		return 1;
	return 0;
}

// commandID 6 and 0x26 deal damage to the skill (a trap or a wall); 0x37 is a trap touched
// OFFSET: 0x00715C54
// FUNCTION: fn_19860
void CSkill::RemoveGroupCell(const unsigned long in_AID) { m_groupCells.erase(in_AID); }

// OFFSET: 0x00719740
// FUNCTION: fn_19906
void CSkill::SetInvincibleTime(const int in_Time, const int in_SKID)
{
	const unsigned long key = in_SKID;
	m_invincibleTime[key] = timeGetTime() + in_Time;
}

// OFFSET: 0x00715C6A
// FUNCTION: fn_19861
void CSkill::DispatchCommand(int in_Command)
{
	COMMAND_QUEUE* command = (COMMAND_QUEUE*)in_Command;

	if (command->commandID == ATTACKED_IN || command->commandID == MULTIPLE_ATTACKED_IN)
	{
		if (GetState() == CHARACTER_STATE_DEAD)
			return;

		m_unk3b8 -= command->par1;

		if (m_SKID == SKID_HT_BLASTMINE)
		{
			CCharacterMgr::GetObj()->SendMsg(this, command->sender, CM_PUSH_SKILLOBJECT, 3, 0, 0 , MSGpar::CVar());
		}
		else if (m_SKID == SKID_HT_CLAYMORETRAP)
		{
			m_expireTime -= 1000;
		}
		else if (m_SKID == SKID_GN_WALLOFTHORN)
		{
			m_unk3b8 = 100;
			if (command->par6 % 10 == 3)
				GN_WALLOFTHORN_fire();
		}
		else if (m_SKID == 5331 || m_SKID == 5332 || m_SKID == 5333 || m_SKID == 5335)  // 0x715d14: a hit costs a life
		{
			--m_unk3dc;
		}
	}
	else if (command->commandID == TRAP_TOUCHED_IN)
	{
		ProcessTrapTouched(command->par1, command->par2);
	}
}

// the parameters a ground skill answers to (the base build's ids: 5 HP, 0x13 job, 0x3d/0x3e x/y, 0x42 map, 0x4f state, 0x50 unk3b4, 0x5a constant 20)
// OFFSET: 0x00715EC5
// FUNCTION: fn_19870
int CSkill::GetParameterValue(unsigned short id, int& value)
{
	switch (id)
	{
	case VAR_MAXHP:
	case VAR_HP:
		value = m_unk3b8;
		break;
	case VAR_JOB:
		value = m_jobByte;
		break;
	case VAR_CURXPOS:
		value = m_xPos;
		break;
	case VAR_CURYPOS:
		value = m_yPos;
		break;
	case VAR_MAPID:
		value = m_mapProp;
		break;
	case VAR_STATE:
		value = m_state;
		break;
	case VAR_MOVEREQTIME:
		value = m_unk3b4;
		break;
	default:
		value = 0;
		return 0;
	case VAR_CURRENTSTATE:
		value = 20;
		break;
	}

	return 1;
}

#pragma pack(push, 1)
struct AegisSkillSpriteChange  // ZC_SPRITE_CHANGE2 (0x1d7)
{
	short header;
	unsigned long AID;
	unsigned char type;
	PARAMVALUE value;  // ASB7: 15 bytes, not 11
};
#pragma pack(pop)


#pragma warning(disable: 4716)  // ASB7's returns no value (0x719870), which nothing reads
// OFFSET: 0x00719870
// FUNCTION: fn_19913
void CSkill::UpdateParameterValue(unsigned short id, PARAMVALUE value)
{
	switch (id)
	{
	case VAR_JOB:
	{
		AegisSkillSpriteChange packet;
		packet.header = 0x1d7;
		m_jobByte = value;
		packet.AID = GetAccountID();
		packet.type = 0;
		packet.value = value;
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	case VAR_HP:
		m_unk3b8 += value;
		if (m_unk3b8 < 0)
			m_unk3b8 = 0;
		break;
	}
	
}

// ZI_MOVE_GID (0x2990, 46 bytes): asks the inter server to move a player of another zone to this skill's cell
#pragma pack(push, 1)
struct PACKET_ZI_MOVE_GID
{
	short PacketType;
	int type;
	unsigned long AID;
	int xPos;
	int yPos;
	char CharName[24];
	unsigned long GID;
};
#pragma pack(pop)

// the warp message (CM 2) the family/marriage calls send to a player on this map (as ProcessWarpPortal's)
struct AegisSkillCallWarp
{
	int zero;
	short x;
	short y;
	char name[16];
};


// CheckStateChange: what changes a skill's state over time, by its SKID. Ice wall loses
// 50 HP a second; armed traps blow up (job 0x8c, expire in 1.5 s) when their HP is gone; the blast mine and claymore
// tell their creator (message 0x47) near expiry or at no HP; the bard and dancer songs turn into Dissonance or Ugly
// Dance while another song of the same class overlaps them; the wedding and family calls bring the partner, the
// parents or the baby to the skill's cell (through the inter server when they are not in this zone).
// OFFSET: 0x0071565D
// FUNCTION: fn_19859
void CSkill::CheckStateChange()
{
	if (m_groupFlag & GROUP_OWNER)
		return;
	const unsigned long now = timeGetTime();
	switch (m_SKID)
	{
	case SKID_WZ_ICEWALL:
		if (now - (unsigned long)m_unk3d4 > 1000)
		{
			UpdateParameterValue(VAR_HP, -50);
			m_unk3d4 = (int)now;
		}
		break;
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
		if (m_trapState == TRAP_DESTROY)
			break;
		if (now >= m_expireTime - 1500 || m_unk3b8 <= 0)
		{
			__int64 info[5];
			info[0] = m_AID;
			info[1] = m_level;
			info[2] = m_SKID;
			info[3] = m_xPos;
			info[4] = m_yPos;
			CCharacterMgr::GetObj()->SendMsg(this, m_creatorAID, CM_TOUCHED_SKILLOBJECT, (int)m_AID, (int)info, 1 , MSGpar::CVar());
		}
		break;
	case SKID_SC_ESCAPE:
	case SKID_HT_SKIDTRAP:
	case SKID_HT_LANDMINE:
	case SKID_HT_ANKLESNARE:
	case SKID_HT_SHOCKWAVE:
	case SKID_HT_SANDMAN:
	case SKID_HT_FLASHER:
	case SKID_HT_FREEZINGTRAP:
	case SKID_MA_SKIDTRAP:
	case SKID_MA_LANDMINE:
	case SKID_MA_SANDMAN:
	case SKID_MA_FREEZINGTRAP:
		if (m_trapState == TRAP_DESTROY || m_unk3b8 > 0)
			break;
		UpdateParameterValue(VAR_JOB, 0x8c);
		SetExpireTime(1500);
		break;
	case SKID_WE_CALLPARTNER:
	{
		if (m_unk454 == 0 || m_expireTime - now >= 2000)
			break;
		m_unk454 = 0;
		// the partner's GID is kept in the skill's HP slot
		CPC* partner = CCharacterMgr::GetObj()->FindPCByGID((unsigned long)m_unk3b8);
		if (partner == NULL)
		{
			PACKET_ZI_MOVE_GID packet;
			packet.PacketType = HEADER_ZI_MOVE_GID;
			packet.AID = m_creatorAID;
			packet.xPos = m_xPos;
			packet.yPos = m_yPos;
			packet.GID = (unsigned long)m_unk3b8;
			packet.type = 4;
			memcpy_s(packet.CharName, sizeof(packet.CharName),
				static_cast<CPC*>(m_master)->m_marriageInfo.partnerName, 24);
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
			return;
		}
		if (m_mapRes == NULL)
			break;
		if (partner->m_characterInfo.bCallConfig == true)  // calls switched off: a player who called is told
		{
			if (m_master->GetType() == PC_TYPE)
				SendZCMsgText(static_cast<CPC*>(m_master), 0xb92, 0xff, partner->m_characterInfo.characterName);
			break;
		}
		partner->CloseGuildStore(false);  // ASB6 0x514319: only Call Partner
		if (partner->GetState() == CHARACTER_STATE_DEAD)
			break;
		AegisSkillCallWarp warp;
		memcpy_s(warp.name, sizeof(warp.name), m_mapRes->m_mapName, 16);
		warp.x = m_xPos;
		warp.y = m_yPos;
		warp.zero = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, partner, CM_MAPMOVE, (int)&warp, 3, 0, MSGpar::CVar());
		break;
	}
	case SKID_WE_CALLPARENT:
	{
		if (m_unk454 == 0 || m_expireTime - now >= 2000)
			break;
		m_unk454 = 0;
		if (m_master->GetType() != PC_TYPE)
			break;
		FAMILY_INFO* family = &static_cast<CPC*>(m_master)->m_familyInfo;
		if (family == NULL)
			break;
		CPC* father = CCharacterMgr::GetObj()->FindPCByGID(family->father);
		CPC* mother = CCharacterMgr::GetObj()->FindPCByGID(family->mother);
		PACKET_ZI_MOVE_GID packet;
		packet.PacketType = HEADER_ZI_MOVE_GID;
		packet.AID = m_creatorAID;
		packet.type = 4, packet.xPos = m_xPos;
		packet.yPos = m_yPos;
		if (father == NULL)
		{
			packet.GID = family->father;
			memcpy_s(packet.CharName, sizeof(packet.CharName), family->fatherName, 24);
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
		}
		if (mother == NULL)
		{
			packet.GID = family->mother;
			memcpy_s(packet.CharName, sizeof(packet.CharName), family->motherName, 24);
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
		}
		if (m_mapRes == NULL)
			break;
		AegisSkillCallWarp warp;
		memcpy_s(warp.name, sizeof(warp.name), m_mapRes->m_mapName, 16);
		warp.x = m_xPos;
		warp.y = m_yPos;
		warp.zero = 0;
		if (father != NULL && father->GetState() != CHARACTER_STATE_DEAD)
		{
			if (father->m_characterInfo.bCallConfig == true)  // calls switched off: a player who called is told
			{
				if (m_master->GetType() == PC_TYPE)
					SendZCMsgText(static_cast<CPC*>(m_master), 0xb92, 0xff, family->fatherName);
			}
			else
				CCharacterMgr::GetObj()->SendMsg(NULL, father, CM_MAPMOVE, (int)&warp, 3, 0, MSGpar::CVar());
		}
		if (mother != NULL && mother->GetState() != CHARACTER_STATE_DEAD)
		{
			if (mother->m_characterInfo.bCallConfig == true)  // calls switched off: a player who called is told
			{
				if (m_master->GetType() == PC_TYPE)
					SendZCMsgText(static_cast<CPC*>(m_master), 0xb92, 0xff, family->motherName);
			}
			else
				CCharacterMgr::GetObj()->SendMsg(NULL, mother, CM_MAPMOVE, (int)&warp, 3, 0, MSGpar::CVar());
		}
		break;
	}
	case SKID_WE_CALLBABY:
	{
		if (m_unk454 == 0 || m_expireTime - now >= 2000)
			break;
		m_unk454 = 0;
		if (m_master->GetType() != PC_TYPE)
			break;
		FAMILY_INFO* family = &static_cast<CPC*>(m_master)->m_familyInfo;
		if (family == NULL)
			break;
		CPC* baby = CCharacterMgr::GetObj()->FindPCByGID(family->baby);
		if (baby == NULL)
		{
			PACKET_ZI_MOVE_GID packet;
			packet.PacketType = HEADER_ZI_MOVE_GID;
			packet.AID = m_creatorAID;
			packet.xPos = m_xPos;
			packet.yPos = m_yPos;
			packet.GID = family->baby;
			packet.type = 4;
			memcpy_s(packet.CharName, sizeof(packet.CharName), family->babyName, 24);
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
			break;
		}
		if (m_mapRes == NULL || baby->GetState() == CHARACTER_STATE_DEAD)
			break;
		if (baby->m_characterInfo.bCallConfig == true)  // calls switched off: a player who called is told
		{
			if (m_master->GetType() == PC_TYPE)
				SendZCMsgText(static_cast<CPC*>(m_master), 0xb92, 0xff, family->babyName);
			break;
		}
		AegisSkillCallWarp warp;
		memcpy_s(warp.name, sizeof(warp.name), m_mapRes->m_mapName, 16);
		warp.x = m_xPos;
		warp.y = m_yPos;
		warp.zero = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, baby, CM_MAPMOVE, (int)&warp, 3, 0, MSGpar::CVar());
		break;
	}
	default:
		break;
	}
}

// tells the PCs in the section list about this skill (within 18 cells)
// OFFSET: 0x007198EC
// FUNCTION: fn_19914
void CSkill::UpdateSkill(std::vector<CCharacter*>* section)
{
	for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
	{
		CCharacter* ch = *iter;  // ASB6 0x5150f2: NULL before the type
		if (ch == NULL || ch->GetType() != PC_TYPE || !((CPC*)ch)->IsSendable())
			continue;

		if (IsMyArea(ch, 0x12))
			NotifyUpdateInfo((CPC*)ch);
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_SKILL_ENTRY  // 0x8c7 (ENTRY4), in ASB6 0x9ca (ENTRY5); a talk box's text follows; field names ours
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long creatorAID;
	short xPos;
	short yPos;
	int job;
	unsigned char RadiusRange;
	unsigned char isVisible;
	unsigned char level;
};

#pragma pack(pop)

#pragma pack(push, 1)
struct AegisSkillDisappear  // ZC_SKILL_DISAPPEAR (0x120)
{
	short header;
	unsigned long AID;
};
#pragma pack(pop)


// the spawn packet (0x8c7) is 0x13 bytes; a talk box (0xdc) adds its 0x50 bytes of text
// OFFSET: 0x007171B6
// FUNCTION: fn_19887
void CSkill::NotifyUpdateInfo(CPC* pc)
{
	if (m_groupFlag & GROUP_UNSEEN)
		return;
	switch (m_neighborCache.GetUpdateInfo(this, pc))
	{
	case 1:
	case 3:
	{
		CListPacket<PACKET_ZC_SKILL_ENTRY5, sizeof(m_talkBoxContents)> packet;
		packet.GetHeader()->PacketType = 0x9ca;
		packet.GetHeader()->PacketLength = sizeof(PACKET_ZC_SKILL_ENTRY5);
		packet.GetHeader()->level = (unsigned char)m_level;
		packet.GetHeader()->AID = m_AID;
		packet.GetHeader()->creatorAID = m_creatorAID;
		packet.GetHeader()->xPos = m_xPos;
		packet.GetHeader()->yPos = m_yPos;
		packet.GetHeader()->job = m_jobByte;
		packet.GetHeader()->RadiusRange = (unsigned char)m_RadiusRange;
		packet.GetHeader()->isVisible = m_trapState == TRAP_NORMAL;
		if (0xdc == m_SKID)
			packet.Add(m_talkBoxContents, sizeof(m_talkBoxContents));
		packet.GetHeader()->PacketLength = (short)packet.size();
		pc->Send(packet.size(), (char*)packet.GetHeader());
		return;
	}
	case 4:
	{
		AegisSkillDisappear packet;
		packet.header = 0x120;
		packet.AID = m_AID;
		pc->Send(sizeof(packet), (char*)&packet);
		break;
	}
	}
}

#pragma pack(push, 1)
struct AegisSkillInfoPacket  // ZC_SKILLINFO_DELETE-style notice (0x1ac)
{
	short header;
	unsigned long AID;
};
#pragma pack(pop)


// UpdateNeighborhood: shows the skill to the PCs of the sections within 18 cells, and a new
// skill (state 3) becomes active (state 1)
// OFFSET: 0x00719800
// FUNCTION: fn_19912
void CSkill::UpdateNeighborhood()
{
	if (m_groupFlag & GROUP_UNSEEN)
	{
		if (m_state == 3)
			m_state = 1;
		return;
	}
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_xPos, m_yPos, 0x12, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] != NULL)
			UpdateSkill(sections.section[i]);
	}
	if (m_state == 3)
		m_state = 1;
}

// sends the 0x1ac notice to every PC within 18 cells, through the PC's message queue
// OFFSET: 0x007172FA
// FUNCTION: fn_19888
void CSkill::NotifyUpdateSkillInfo()
{
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(m_xPos, m_yPos, 0x12, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] == NULL)
			continue;

		std::vector<CCharacter*>& list = *sections.section[i];
		for (std::vector<CCharacter*>::iterator iter = list.begin(); iter != list.end(); ++iter)
		{
			CCharacter* ch = *iter;
			if (ch == NULL || ch->GetType() != PC_TYPE)
				continue;

			int x, y;
			ch->GetParameterValue(VAR_CURXPOS, x);
			ch->GetParameterValue(VAR_CURYPOS, y);
			if (abs(m_xPos - x) > 0x12 || abs(m_yPos - y) > 0x12)
				continue;

			AegisSkillInfoPacket packet;
			packet.header = 0x1ac;
			packet.AID = m_AID;
			InstanceCCharacterMgr()->SendMsg(this, ch, CM_SEND_PACKET, 6, (int)&packet, 0 , MSGpar::CVar());
		}
	}
}

// ProcessWarpPortal: a warp portal sends each player standing in it (and able to warp) to its destination.
// OFFSET: 0x007194B1
// FUNCTION: fn_19901
void CSkill::ProcessWarpPortal()
{
	if (m_unk3d8 <= 0)
		return;
	std::vector<ClientCache*>& list = m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		ClientCache* cache = *it;
		CPC* pc = InstanceCCharacterMgr()->FindCharacterByIndex(cache->AID, 0);
		if (pc == NULL)
			continue;
		if (pc->IsWarpPossible() && IsMyArea(pc, 0))
		{
			--m_unk3d8;
			struct { int zero; short x; short y; char name[16]; } warp;
			memcpy_s(warp.name, 16, m_warpMapName, 16);
			warp.x = m_warpXPos;
			warp.y = m_warpYPos;
			warp.zero = 0;
			InstanceCCharacterMgr()->SendMsg(this, pc, CM_MAPMOVE, (int)&warp, 3, 0 , MSGpar::CVar());
			return;
		}
	}
}

// ProcessNeighborhood: what a skill does about the players around it, by its job byte (the ground effect it is)
// OFFSET: 0x007192AD
// FUNCTION: fn_19899
void CSkill::ProcessNeighborhood()
{
	switch (m_jobByte)
	{
	case JT_WARPPORTAL:
		ProcessWarpPortal();
		return;
	case JT_PREFIREPILLAR: case JT_TRAP_BLASTMINE: case JT_TRAP_SKIDTRAP: case JT_TRAP_ANKLESNARE: case JT_TRAP_LANDMINE: case JT_TRAP_SHOCKWAVE: case JT_TRAP_SANDMAN: case JT_TRAP_FLASHER: case JT_TRAP_FREEZINGTRAP: case JT_TRAP_CLAYMORETRAP:
	case JT_TRAP_TALKIEBOX: case JT_MAGENTATRAP: case JT_COBALTTRAP: case JT_MAIZETRAP: case JT_VERDURETRAP: case JT_FIRINGTRAP: case JT_ICEBOUNDTRAP: case JT_ELECTRICSHOCKER: case JT_CLUSTERBOMB: case JT_KO_MAKIBISHI:
	case JT_MAGMA_ERUPTION:
		if (timeGetTime() > m_unk3a0)
			break;
		return;
	case JT_FIREWALL: case JT_SANCTUARY: case JT_MAGNUS: case JT_DUMMYSKILL: case JT_QUAGMIRE: case JT_VENOMDUST: case JT_VOLCANO: case JT_DELUGE: case JT_VIOLENTGALE: case JT_LULLABY:
	case JT_RICHMANKIM: case JT_ETERNALCHAOS: case JT_DRUMBATTLEFIELD: case JT_RINGNIBELUNGEN: case JT_ROKISWEIL: case JT_INTOABYSS: case JT_SIEGFRIED: case JT_DISSONANCE: case JT_WHISTLE: case JT_ASSASSINCROSS:
	case JT_POEMBRAGI: case JT_APPLEIDUN:
		break;
	case JT_UGLYDANCE: case JT_HUMMING: case JT_DONTFORGETME: case JT_FORTUNEKISS: case JT_SERVICEFORYOU: case JT_DEMONSTRATION: case JT_GOSPEL: case JT_BASILICA:
	case JT_MOONLIT: case JT_FOGWALL: case JT_SPIDERWEB: case JT_GRAVITATION: case JT_HERMODE: case JT_SUITON: case JT_TATAMI: case JT_KAEN: case JT_LIGHTNING_S: case JT_BLIND_S:
	case JT_POISON_S: case JT_FREEZING_S: case JT_FLARE_S: case JT_DEATHWAVE: case JT_WATERATTACK: case JT_WINDATTACK: case JT_EVILLAND: case JT_DARK_RUNNER: case JT_DARK_TRANSFER: case JT_FIREWALK:
	case JT_ELECTRICWALK: case JT_PSYCHIC_WAVE: case JT_CLOUD_KILL: case JT_FIRE_MANTLE: case JT_POISON_MIST: case JT_LAVA_SLIDE: case JT_VOLCANIC_ASH: case JT_VENOMFOG: case JT_ICEMINE: case JT_FLAMECROSS:
	case 0x104:
	case 0x108:
		break;
	case JT_EPICLESIS: case JT_EARTHSTRAIN: case JT_MANHOLE: case JT_DIMENSIONDOOR: case JT_CHAOSPANIC: case JT_BLOODYLUST: case JT_REVERBERATION: case JT_POEMOFNETHERWORLD: case JT_POISONSMOKE: case JT_NEUTRALBARRIER:
	case JT_STEALTHFIELD: case JT_WARMER:
		ProcessCollision();
		return;
	case JT_THORNS_TRAP: case JT_WALLOFTHORN: case JT_DEMONIC_FIRE: case JT_FIRE_EXPANSION_SMOKE_POWDER: case JT_FIRE_EXPANSION_TEAR_GAS: case JT_HELLS_PLANT: case JT_VACUUM_EXTREME: case JT_BANDING:
	case JT_WATER_BARRIER: case JT_ZEPHYR: case JT_POWER_OF_GAIA:
		ProcessCollision();
		return;
	case JT_FIRE_INSIGNIA: case JT_WATER_INSIGNIA: case JT_WIND_INSIGNIA: case JT_EARTH_INSIGNIA: case JT_KO_ZENKAI_WATER: case JT_KO_ZENKAI_LAND: case JT_KO_ZENKAI_FIRE:
	case JT_KO_ZENKAI_WIND: case JT_HELLBURNING: case 0x105: case JT_4_F_JOB_ASSASSIN:
	case 0x106: case 0x107: case 0x109:
		ProcessCollision();
		return;
	default:
		return;
	}
	if (m_trapState != TRAP_DESTROY)
		ProcessCollision();
}

namespace
{
// ASB6 0x512ffa: the skills Rebellion's fire rain destroys (name ours)
std::vector<int> GetDestroyableSkills()
{
	std::vector<int> skills;
	skills.push_back(0x21a);
	skills.push_back(0x120);
	skills.push_back(0x57);
	skills.push_back(0x12);
	skills.push_back(0x994);
	skills.push_back(0x992);
	skills.push_back(0x995);
	skills.push_back(0x195);
	skills.push_back(0x194);
	skills.push_back(0x11e);
	skills.push_back(0x11f);
	skills.push_back(0x11d);
	skills.push_back(0x5c);
	skills.push_back(0x1e4);
	skills.push_back(0x4f);
	skills.push_back(0x9af);
	skills.push_back(0x9b2);
	skills.push_back(0x8bf);
	skills.push_back(0x9b3);
	skills.push_back(0x9b5);
	skills.push_back(0x9ba);
	skills.push_back(0x1f61);
	skills.push_back(0x1390);
	skills.push_back(0x7f0);
	skills.push_back(0x8c);
	skills.push_back(0x8fe);
	skills.push_back(0x8fb);
	skills.push_back(0x8fc);
	skills.push_back(0xdc);
	skills.push_back(0x74);
	skills.push_back(0x7a);
	skills.push_back(0x77);
	skills.push_back(0x76);
	skills.push_back(0x73);
	skills.push_back(0x75);
	skills.push_back(0x7b);
	skills.push_back(0x7d);
	skills.push_back(0x79);
	skills.push_back(0x78);
	skills.push_back(0x8ca);
	skills.push_back(0x8c9);
	skills.push_back(0x8cb);
	skills.push_back(0x8cc);
	skills.push_back(0x8ce);
	skills.push_back(0x8cd);
	skills.push_back(0x8be);
	skills.push_back(0x8fd);
	skills.push_back(0x900);
	skills.push_back(0x8ff);
	skills.push_back(0xc);
	skills.push_back(0x50);
	skills.push_back(0x19);
	skills.push_back(0xe5);
	skills.push_back(0x9b5);
	skills.push_back(0x1f6b);
	skills.push_back(0x1f69);
	skills.push_back(0x1f54);
	skills.push_back(0xbc2);
	skills.push_back(0x209);
	skills.push_back(0x9fb);
	skills.push_back(0x2c7);
	skills.push_back(0x2c5);
	skills.push_back(0x217);
	skills.push_back(0x2e3);
	skills.push_back(0x13b8);
	skills.push_back(0xa1b);
	return skills;
}

// ASB6 0x513378 (name ours): the traps and ground skills of the list in a cell go,
// each with the rest of its group nearby.
void DestroyGroundSkills(int in_xPos, int in_yPos, CMapRes* in_mapRes)
{
	static const std::vector<int> destroyableSkills = GetDestroyableSkills();
	std::vector<CSkill*> skills;
	InstanceCCharacterMgr()->GetSkillList(in_xPos, in_yPos, skills, NULL, in_mapRes);
	for (std::vector<CSkill*>::iterator it = skills.begin(); it != skills.end(); ++it)
	{
		CSkill* skill = *it;
		if (destroyableSkills.end() == std::find(destroyableSkills.begin(), destroyableSkills.end(), skill->GetSKID()))
			continue;
		if (skill->m_trapState == TRAP_DESTROY)  // it ends already
			continue;
		if (skill->m_GroupUniqueID != 0)
			InstanceCCharacterMgr()->DestroySkillGroup(skill->GetMapRes(), in_xPos, in_yPos, skill->GetSKID(), skill->m_GroupUniqueID);
		else
			InstanceCCharacterMgr()->SendMsg(NULL, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
	}
}
}  // namespace

// ASB6 0x51347a (name ours): the fire rain's next cell. Init2 set the count, the step in x and y, the time and the interval.
// OFFSET: 0x007183E7
// FUNCTION: fn_19894
void CSkill::OnProcess_RL_FIRE_RAIN()
{
	const unsigned long now = timeGetTime();
	if (now - (unsigned long)m_unk470 < (unsigned long)m_unk474)
		return;
	if (--m_unk464 <= 0)
	{
		m_expireTime = now;
	}
	else
	{
		const int x = m_xPos + m_unk468;
		const int y = m_yPos + m_unk46c;
		if (static_cast<int>(m_InstantVar(CInstantVar::DESTROY_SKILL_OBJ_BY_RL_FIRERAIN)) != 0)
			DestroyGroundSkills(x, y, m_mapRes);
		if (m_mapRes->IsMovableCell(x, y) == 0)
			m_expireTime = now;
		else
			OnMsg(NULL, this, CM_MOVE_STOP, x, y, 1, MSGpar::CVar());
	}
	m_unk470 = (int)now;
	m_unk474 = 0x8c;
}


// OnExpired: what a skill does when its time is up (a trap's owner loses its effect state; Reverberation fires)
// OFFSET: 0x007176B8
// FUNCTION: fn_19890
void CSkill::OnExpired()
{
	switch (m_jobByte)
	{
	case JT_TRAP_ANKLESNARE:
		if (m_targetAID != 0)
		{
			CCharacter* target = InstanceCCharacterMgr()->FindCharacter(m_targetAID, 4);
			if (target != NULL)
				target->ResetEffective(EFST_ANKLESNARE, 0);
		}
		break;
	case JT_MANHOLE:
		if (m_targetAID != 0)
		{
			CCharacter* target = InstanceCCharacterMgr()->FindCharacter(m_targetAID, 4);
			if (target != NULL)
				target->ResetEffective(EFST_MANHOLE, 0);
		}
		break;
	case JT_REVERBERATION:
		if (m_master->GetType() == NPC_MOB_TYPE)
			AEGIS_NPCSKILL((CNPC*)m_master, REVERBERATION_Explode, m_level, m_AID);
		else if (m_master->GetType() == PC_TYPE)
			SK_WM_REVERBERATION::OperationWM_REVERBERATION((CPC*)m_master, m_AID);
		break;
	case JT_VACUUM_EXTREME:
	{
		if (m_mapRes == NULL)
			break;
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_xPos, m_yPos, m_RadiusRange, &sections);
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* const section = sections.section[i];
			if (section == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
			{
				CCharacter* const ch = *it;
				if (IsMyArea(ch, InstanceCBigMonster()->GetRadius(ch) + m_RadiusRange))
					ch->ResetEffective(EFST_VACUUM_EXTREME, 0);
			}
		}
		break;
	}
	case 0x106:  // the creator's catnip powder is over
	{
		const int AID = static_cast<int>(m_master->m_InstantVar(CInstantVar::SU_CN_POWDERING_AID));
		if ((int)GetAccountID() == AID)
			m_master->m_InstantVar(CInstantVar::SU_CN_POWDERING_AID, 0);
		break;
	}
	}
}

// OnDisappear: tell the creator the skill is gone (a message by SKID), then everybody nearby
// OFFSET: 0x00717400
// FUNCTION: fn_19889
void CSkill::OnDisappear()
{
	if (m_groupFlag & GROUP_OWNER)
		return;
	if (m_SKID == SKID_WZ_ICEWALL)
		g_mapResMgr.UpdateTileInfo(m_mapRes, GetxPos(), GetyPos(), 0, m_creatorAID);

	switch (m_SKID)
	{
	case SKID_GC_POISONSMOKE: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x1c, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_MAGENTATRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2b, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_ELECTRICSHOCKER: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2a, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_COBALTTRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2c, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_MAIZETRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2d, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_VERDURETRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2e, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_FIRINGTRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x2f, -1, 0, MSGpar::CVar()); break;
	case SKID_RA_ICEBOUNDTRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x30, -1, 0, MSGpar::CVar()); break;
	case SKID_SC_MANHOLE: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 9, -1, 0, MSGpar::CVar()); break;
	case SKID_SC_DIMENSIONDOOR: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0xe, -1, 0, MSGpar::CVar()); break;
	case SKID_SC_CHAOSPANIC: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0xf, -1, 0, MSGpar::CVar()); break;
	case SKID_WM_POEMOFNETHERWORLD: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x19, -1, 0, MSGpar::CVar()); break;
	case SKID_GN_THORNS_TRAP: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x39, -1, 0, MSGpar::CVar()); break;
	case SKID_GN_WALLOFTHORN: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x1b, -1, 0, MSGpar::CVar()); break;
	case SKID_GN_HELLS_PLANT: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x29, -1, 0, MSGpar::CVar()); break;
	case SKID_NC_MAGMA_ERUPTION: InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_ADD, 0x55, -1, 0, MSGpar::CVar()); break;
	case SKID_RL_B_TRAP:  // the creator remembers one of these
		if ((int)GetAccountID() == InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_GET, 0x66, 0, 0, MSGpar::CVar()))
			InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_INSTANTVAR_SET, 0, 0, 0, MSGpar::CVar());
		break;
	case SKID_WM_SEVERE_RAINSTORM:
	{
		CCharacter* creator = InstanceCCharacterMgr()->FastFindCharacter(m_creatorAID);
		if (creator != NULL && creator->GetType() == PC_TYPE)
			creator->m_fvarb_WearTakeOff_Forbid.Reset(0x972);
		break;
	}
	case SKID_RL_FIRE_RAIN:
	{
		CCharacter* creator = InstanceCCharacterMgr()->FastFindCharacter(m_creatorAID);
		if (creator != NULL && creator->GetType() == PC_TYPE)
			creator->m_fvarb_WearTakeOff_Forbid.Reset(0xa07);
		break;
	}
	default:
		break;
	}
	CSkill* groupOwner = (CSkill*)InstanceCCharacterMgr()->FindCharacter(m_groupOwnerAID, SKILL_TYPE);
	if (groupOwner != NULL)
		groupOwner->RemoveGroupCell(m_AID);
	InstanceCCharacterMgr()->SendMsg(this, m_creatorAID, CM_MODIFY_SKILLCOUNT, m_SKID, m_unk454, -1, MSGpar::CVar());  // base: (SKID, count, -1); CPC::OnCM_MODIFY_SKILLCOUNT reads id, b, c
	AegisSkillDisappear packet;
	packet.header = 0x120;
	packet.AID = m_AID;
	MultiCast((char*)&packet, sizeof(packet));
}

// Warlock's Earth Strain: every m_unk474 ms the wave advances one cell (m_unk468/m_unk46c) and sends message 0x48
// to this skill's own handler; it ends when the steps run out or the next cell is blocked.
bool IsCreatedRedCellBySkill(CMapRes* in_cpMapRes, int in_X, int in_Y);  // AmpLogonPermit.cpp
// OFFSET: 0x00718654
// FUNCTION: fn_19896
void CSkill::OnProcess_WL_EARTHSTRAIN()
{
	const unsigned long now = timeGetTime();
	if (now - m_unk470 >= (unsigned long)m_unk474) {
		if (--m_unk464 <= 0) {
			m_expireTime = now;
		} else {
			const int x = m_xPos + m_unk468;
			const int y = m_yPos + m_unk46c;
			if (!m_mapRes->IsMovableCell(x, y) && !IsCreatedRedCellBySkill(m_mapRes, x, y))
				m_expireTime = now;
			else
				OnMsg(NULL, this, CM_MOVE_STOP, x, y, 1, MSGpar::CVar());
		}
		m_unk470 = now;
		m_unk474 = 0x8c;
	}
}

// Tells the creator that a trap was touched at cell (a, b): message 0x47 with the skill's AID, level, SKID, packed
// cell and job byte (a record of five ints). Armed-and-fired traps (state 3, 4) and job 0x8c are skipped.
// OFFSET: 0x00719405
// FUNCTION: fn_19900
void CSkill::ProcessTrapTouched(int a, int b)
{
	if (m_trapState == TRAP_DESTROY || m_trapState == TRAP_RUNNING || m_jobByte == 0x8c)
		return;
	__int64 info[5];
	info[0] = m_AID;
	info[1] = m_level;
	info[2] = m_SKID;
	info[3] = (a << 16) | b;
	info[4] = m_jobByte;
	CCharacterMgr::GetObj()->SendMsg(this, GetCreatorAID(), CM_TOUCHED_SKILLOBJECT, GetAccountID(), (int)info, 1, MSGpar::CVar());
}

// Priest's Epiclesis: state 1 reads the skill's range from the skill type and sends a message to
// every PC in range; state 2 (or 3 after five seconds) tells the master where the skill is.
// OFFSET: 0x007181BE
// FUNCTION: fn_19893
void CSkill::OnProcess_AB_EPICLESIS()
{
	switch (m_unk464)
	{
	case 0:
		m_unk464 = 1;
		m_unk468 = timeGetTime();
		return;
	case 1:
	{
		const int range = g_skillTypeInfoMgr.SendMsg(this, SKID_AB_EPICLESIS, SM_GETINFO_SKILL, 0, 0, 0, MSGpar::CVar());
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		m_mapRes->GetNeighborhoodSections(m_xPos, m_yPos, range, &sections);
		for (int i = 0; i < 4; ++i)
		{
			if (sections.section[i] == NULL)
				continue;

			std::vector<CCharacter*>& list = *sections.section[i];
			for (std::vector<CCharacter*>::iterator iter = list.begin(); iter != list.end(); ++iter)
			{
				CCharacter* ch = *iter;
				if (ch == NULL || ch->GetType() != PC_TYPE || (void*)ch == (void*)this || ch == m_master)
					continue;
				if (!static_cast<CPC*>(ch)->IsDeadState())
					continue;

				int x = 0, y = 0;
				ch->GetParameterValue(VAR_CURXPOS, x);
				ch->GetParameterValue(VAR_CURYPOS, y);
				if (abs(m_xPos - x) > range || abs(m_yPos - y) > range)
					continue;
				if (ch->IsTarget(m_master, 0) != 0 || ch->IsRightProperty(PROPERTY_UNDEAD) != 0)
					continue;

				CCharacterMgr::GetObj()->SendMsg(this, ch, CM_RESURRECTION, 0x32, 0, 0, MSGpar::CVar());
			}
		}
		m_unk464 = 2;
		m_unk468 = timeGetTime();
		return;
	}
	case 3:
		if (timeGetTime() - m_unk468 < 5000)
			return;
		// fall through
	case 2:
		if (m_master != NULL && m_master->GetType() == PC_TYPE)
		{
			CCharacter* const master = m_master;
			int x = 0, y = 0;
			master->GetParameterValue(VAR_CURXPOS, x);
			master->GetParameterValue(VAR_CURYPOS, y);
			static_cast<CActor*>(master)->DetectHidingCharacter(2, 0, 0, m_xPos - x, m_yPos - y);
		}
		m_unk464 = 3;
		m_unk468 = timeGetTime();
		return;
	}
}

// OFFSET: 0x007186FD
// FUNCTION: fn_19897
void CSkill::OnProcess_WM_SEVERE_RAINSTORM()
{
	if (m_master->GetType() != PC_TYPE)
		return;

	CPC* master = static_cast<CPC*>(m_master);
	const unsigned long now = timeGetTime();
	int cnt = m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_CNT);
	if (now < (unsigned long)(cnt * 300 + m_unk3a8))
		return;

	const int next = cnt + 1;
	m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_CNT, next);
	if (next >= (int)m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_MAXCNT))
		SetExpireTime(0);

	const int cx = m_xPos;
	const int cy = m_yPos;
	const int percent = m_InstantVar(CInstantVar::JT_SEVERE_RAINSTORM_ATK_PERCENT);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(cx, cy, 5, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] == NULL)
			continue;

		std::vector<CCharacter*>& list = *sections.section[i];
		for (std::vector<CCharacter*>::iterator iter = list.begin(); iter != list.end(); ++iter)
		{
			CCharacter* ch = *iter;
			if (ch == NULL)
				continue;

			int x = 0, y = 0;
			ch->GetParameterValue(VAR_CURXPOS, x);
			ch->GetParameterValue(VAR_CURYPOS, y);
			if (abs(cx - x) > 5 || abs(cy - y) > 5)
				continue;
			if (ch == m_master)
				continue;
			if (ch->IsTarget(m_master, 0) != 0)
			{
				COMMAND_QUEUE cq;
				cq.commandID = USE_AUTOSPELL_IN;
				cq.executionTime = master->GetAttackMotionTime() + timeGetTime();
				cq.sender = master->GetAccountID();
				cq.par1 = 0x9d4;
				cq.par2 = ch->GetAccountID();
				cq.par3 = m_level;
				cq.par7 = MSGpar::PutInt(percent);
				master->InsertCommand(&cq);
			}
		}
	}
}

// Shadow Chaser's Feint Bomb: one second after it is set (and only for a player creator) the bomb goes off; the
// damage is from the creator's parameters 0x11, 0xb and 0x37 and the level, the splash is the type's range.
// OFFSET: 0x0071849F
// FUNCTION: fn_19895
void CSkill::OnProcess_SC_FEINTBOMB()
{
	const unsigned long now = timeGetTime();
	if (m_expireTime <= now)
		return;
	if (now - m_unk3a8 < 1000)
		return;
	SetExpireTime(0);
	if (m_master->GetType() != PC_TYPE)
		return;
	CActor* const master = static_cast<CActor*>(m_master);
	static const SK_SC_FEINTBOMB* cpSK_SC_FEINTBOMB = (const SK_SC_FEINTBOMB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_FEINTBOMB);
	int a = 0, b = 0, c = 0;
	m_master->GetParameterValue(VAR_DEX, a);
	m_master->GetParameterValue(VAR_CLEVEL, b);
	m_master->GetParameterValue(VAR_JOBLEVEL, c);
	const int dmg = (int)((m_level + 1) * (a * 0.5) * (c / 10.0) * (b / 120.0));
	const int range = cpSK_SC_FEINTBOMB->GetSplashAtkRange(m_level);
	master->SplashAttack(dmg, (short)m_xPos, (short)m_yPos, 0, range, range, master->GetAccountID(), &MSG_TYPE2_THREEDWORD(m_SKID, m_level, 0), 100, 1);
}

// the base build's CSkill is 0x478 bytes

// FOLDED: fn_01358
void CSkill::InitThePCCacheInfo(int id) { m_neighborCache.InitThePCCacheInfo(id); }

// 0x512b3f, name ours: these units stay where they are
// OFFSET: 0x00716F49
// FUNCTION: fn_19880
static bool IsFixedSkillUnit(int in_SKID)
{
	if (in_SKID == SKID_WZ_ICEWALL || in_SKID == SKID_HT_ANKLESNARE || in_SKID == SKID_SC_ESCAPE)
		return true;
	return false;
}

#define ONMSG_DONE return 0
// OFFSET: 0x00717876
// FUNCTION: fn_19891
int CSkill::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3 , MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_SKILL_EXPIRETIME:
	{
		SetExpireTime((unsigned short)par1);
		return 0;
	}
	case CM_INIT_CACHEINFO_THEPC:
	{
		InitThePCCacheInfo(par1);
		return 0;
	}
	case CM_SEND_DAMAGEPACKET:  // 0x717ad4: on a map that hides damage, the damage in the act packets is masked
	{
		if (IsItPossible(0x1c) == 1)
		{
			short header;
			memcpy_s(&header, sizeof(header), (void*)par2, sizeof(header));
			switch (header)
			{
			case HEADER_ZC_NOTIFY_ACT2:
			{
				char packet[0x21] = { 0 };
				memcpy_s(packet, sizeof(packet), (void*)par2, par1);
				*(int*)(packet + 0x16) = *(int*)(packet + 0x16) != 0 ? -29999 : *(int*)(packet + 0x16);
				MultiCast(packet, par1);
				break;
			}
			case HEADER_ZC_NOTIFY_SKILL2:
			{
				char packet[0x21] = { 0 };
				memcpy_s(packet, sizeof(packet), (void*)par2, par1);
				*(int*)(packet + 0x18) = *(int*)(packet + 0x18) != 0 ? -29999 : *(int*)(packet + 0x18);
				MultiCast(packet, par1);
				break;
			}
			case HEADER_ZC_NOTIFY_ACT:
			{
				char packet[0x1d] = { 0 };
				memcpy_s(packet, sizeof(packet), (void*)par2, par1);
				if (*(short*)(packet + 0x16) != 0)
					*(short*)(packet + 0x16) = -29999;
				MultiCast(packet, par1);
				break;
			}
			default:
				MultiCast((char*)par2, par1);
				break;
			}
		}
		else
		MultiCast((char*)par2, par1);
		return 0;
	}
	case CM_SETINVINCIBLE:
		SetInvincibleTime(par1, par2);
		return 0;
	case CM_SKILL_UPDATEPARAMETER:
	{
		UpdateParameterValue((unsigned short)par1, par2);
		return 0;
	}
	case CM_SKILLOBJ_DECLIFECOUNT:
	{
		if (m_unk3dc > 0)
			--m_unk3dc;
		return 0;
	}
	case CM_MOVE_STOP:
	case CM_MOVE_STOP_FORCE:
	case CM_KNOCKBACK:
	case CM_KNOCKBACK_FORCE:
	{
		if (m_mapRes == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skillobject\\skill.cpp", 707,
				"CSkill::OnMsg, CM_MOVE_STOP, mapRes=NULL, SkillName = %s", g_skillTypeInfoMgr.GetSkillName(m_SKID));
			if (m_master == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt(
					"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skillobject\\skill.cpp", 710, "CSkill::OnMsg, CM_MOVE_STOP, Master Disappeared");
				ONMSG_DONE;
			}
			if (m_master->GetType() != PC_TYPE)
				ONMSG_DONE;
			if (m_master->m_mapRes == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skillobject\\skill.cpp", 715,
					"CSkill::OnMsg, CM_MOVE_STOP, MasterPC_AID = %d, mapRes=NULL", m_master->GetAccountID());
				return 0;
			}
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skillobject\\skill.cpp", 717,
				"CSkill::OnMsg, CM_MOVE_STOP, MasterPC_AID = %d, MasterPC_mapName = %s, skillXpos = %d, skillYPos = %d, "
				"par1 = %d, par2 = %d",
				m_master->GetAccountID(), m_master->m_mapRes->m_mapName, (int)m_xPos, (int)m_yPos, par1, par2);
			return 0;
		}
		if (IsFixedSkillUnit(m_SKID))
			return 0;
		if ((par3 & 1) != 0)
		{
			std::vector<CCharacter*>* from = m_mapRes->GetSectionByCellPos(m_xPos, m_yPos);
			std::vector<CCharacter*>* to = m_mapRes->GetSectionByCellPos(par1, par2);
			if (from != to && m_mapRes->MoveCharacter(from, to, this) == 0)
				ONMSG_DONE;
		}
		m_xPos = (short)par1;
		m_yPos = (short)par2;
		m_unk3b4 = timeGetTime();
		UpdateNeighborhood();
		ONMSG_DONE;
	}
	default:
		break;
	}

	return CCharacter::OnMsg(sender, receiver, msgID, par1, par2, par3, MSGpar::CVar());
}

namespace
{
// the wall's timer: Wall of Thorn's installation animation and life (base build PDB: CTask_GN_WALLOFTHORN)
class CTask_GN_WALLOFTHORN : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x007151FE
	// FUNCTION: fn_19855
	virtual bool operator()(CActor* in_cpActor)
	{
		CPC* pc = static_cast<CPC*>(in_cpActor);
		if (m_count == 0)
		{
			const int packed = static_cast<int>(pc->m_InstantVar(CInstantVar::GN_WALLOFTHORN_INSTALL_ORIGIN_POS));
			m_posX = (packed >> 16) & 0xffff;
			m_posY = packed & 0xffff;
			CSkill* const wall = static_cast<CSkill*>(CCharacterMgr::GetObj()->FindCharacter(m_skillAID, 3));
			if (wall == NULL)
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, m_masterAID, CM_INSTANTVAR_SET, 0x26, 0, 0, MSGpar::CVar());
				return true;
			}
			m_unk1c = wall->m_GroupUniqueID;
			m_dir = SK_GN_WALLOFTHORN::GetInstallOffsetPosIndex(wall->GetxPos() - m_posX, wall->GetyPos() - m_posY);
			if (m_dir < 0)
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, m_masterAID, CM_INSTANTVAR_SET, 0x26, 0, 0, MSGpar::CVar());
				return true;
			}
			m_step = 0;
			m_unk28 = 1;
			m_unk34 = wall->m_level;
			m_unk38 = -1;
			m_unk30 = (m_unk34 + 4) * 1000;
			m_unk3c = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			m_Time += 100;
			++m_count;
			return false;
		}

		int firstX = 0;
		int firstY = 0;
		if (m_step >= 0)
		{
			firstX = m_posX + SK_GN_WALLOFTHORN::GetInstallOffsetPosX(Wrap(m_dir + m_step));
			firstY = m_posY + SK_GN_WALLOFTHORN::GetInstallOffsetPosY(Wrap(m_dir + m_step));
			CSkill* const cell = CCharacterMgr::GetObj()->GetSkillWithSKGroupUniqueID(firstX, firstY, m_unk1c, pc->GetMapRes());
			if (cell != NULL)
			{
				cell->SetExpireTime(0);
				if (m_unk38 < 0)
					m_unk38 = pc->m_pcSkill.GetFireWallIndex();
				CCharacterMgr::GetObj()->CreateSkill2(m_unk3c, firstX, firstY, pc->GetMapRes(), 0x7f, pc->GetAccountID(),
					timeGetTime() + m_unk30, (short)m_unk34, SKID_MG_FIREWALL, m_unk34 + 4, m_unk38, 0, -1);
				pc->m_pcSkill.SetFireWallCount(m_unk38, 1);
				++m_step;
			}
			else
				m_step = -1;
		}
		if (m_unk28 >= 0 && m_count >= 2)
		{
			const int x = m_posX + SK_GN_WALLOFTHORN::GetInstallOffsetPosX(Wrap(m_dir - m_unk28));
			const int y = m_posY + SK_GN_WALLOFTHORN::GetInstallOffsetPosY(Wrap(m_dir - m_unk28));
			if (firstX != x || firstY != y)
			{
				CSkill* const cell = CCharacterMgr::GetObj()->GetSkillWithSKGroupUniqueID(x, y, m_unk1c, pc->GetMapRes());
				if (cell != NULL)
				{
					cell->SetExpireTime(0);
					if (m_unk38 < 0)
						m_unk38 = pc->m_pcSkill.GetFireWallIndex();
					CCharacterMgr::GetObj()->CreateSkill2(m_unk3c, x, y, pc->GetMapRes(), 0x7f, pc->GetAccountID(),
						timeGetTime() + m_unk30, (short)m_unk34, SKID_MG_FIREWALL, m_unk34 + 4, m_unk38, 0, -1);
					pc->m_pcSkill.SetFireWallCount(m_unk38, 1);
					++m_unk28;
				}
				else
					m_unk28 = -1;
			}
			else
				m_unk28 = -1;
		}
		if (m_step < 0 && m_unk28 < 0)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_masterAID, CM_INSTANTVAR_SET, 0x26, 0, 0, MSGpar::CVar());
			return true;
		}
		++m_count;
		m_Time += m_count * 30 + 100;
		return false;
	}
private:
	static int Wrap(const int in_Index)
	{
		if (in_Index < 0)
			return in_Index + 16;
		if (in_Index >= 16)
			return in_Index - 16;
		return in_Index;
	}

public:
	CTask_GN_WALLOFTHORN(unsigned long in_SkillAID, unsigned long in_MasterAID) : CTask(25, timeGetTime())
	{
		m_masterAID = in_MasterAID;
		m_skillAID = in_SkillAID;
		m_posX = -1;
		m_posY = -1;
		m_step = -1;
		m_unk28 = -1;
		m_count = 0;
		m_Time = timeGetTime() + 100;
	}
	virtual ~CTask_GN_WALLOFTHORN() {}
private:

	unsigned long m_masterAID;  // +0xc
	unsigned long m_skillAID;  // +0x10
	int m_posX;  // +0x14
	int m_posY;  // +0x18
	int m_unk1c;  // +0x1c
	int m_dir;  // +0x20
	int m_step;  // +0x24
	int m_unk28;  // +0x28
	int m_count;  // +0x2c
	int m_unk30;  // +0x30
	int m_unk34;  // +0x34
	int m_unk38;  // +0x38
	int m_unk3c;  // +0x3c
};
}
  // namespace

// OFFSET: 0x00715D42
// FUNCTION: fn_19862
void CSkill::GN_WALLOFTHORN_fire()
{
	CCharacter* master = GetMasterCharacter();
	if (master == NULL || !master->IsActor())
		return;
	const int isFiring = static_cast<int>(master->m_InstantVar(CInstantVar::GN_WALLOFTHORN_FIRE));
	if (isFiring > 0)
		return;
	static_cast<CActor*>(master)->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_GN_WALLOFTHORN(GetAccountID(), master->GetAccountID())));
	master->m_InstantVar(CInstantVar::GN_WALLOFTHORN_FIRE, 1);
}

extern CItemLog g_itemLog;


// OnProcess: the per-tick update of a ground skill (expiry and trap item drop, per-skill timers, neighbourhood scan)
// OFFSET: 0x00717BD4
// FUNCTION: fn_19892
int CSkill::OnProcess()
{
	m_master = CCharacterMgr::GetObj()->FastFindCharacter(m_creatorAID);
	if (m_master == NULL || m_master->m_mapRes != m_mapRes)
		return 0;
	if (m_master->GetState() == CHARACTER_STATE_DEAD && (m_property & 0x20))
		return 0;
	if ((m_groupFlag & GROUP_OWNER) && m_groupCells.empty())
		return 0;
	this->CheckCommandQueue();  // base: the skill object runs its own command queue (ebx = this)
	bool expired = false;
	if (m_expireTime != 9999 && timeGetTime() > m_expireTime)
	{
		int job;
		if (m_master->GetType() == PC_TYPE)
			job = CPC::GetCategorySecondJob((short)((CPC*)m_master)->m_characterInfo.job);
		else
			m_master->GetParameterValue(VAR_JOB, job);
		if (job != JT_HUNTER || (m_trapState != TRAP_NORMAL && m_trapState != TRAP_HIDDEN) || m_jobByte == 0x8c
			|| g_skillTypeInfoMgr.IsSkillCategory(m_SKID, 0) != 1)
		{
			expired = true;
		}
		else
		{
			ITEMID ITID = (ITEMID)GetInstantVar((CInstantVar::enumVAR)0x12);
			if (0 == ITID)
				ITID = 0x429;
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
			if (item.get() == NULL)
				return 0;
			item->m_isIdentified = false;
			ITEM_INFO info;
			info.IsIdentified = false;
			info.count = 1;
			info.IsDamaged = false;
			info.RefiningLevel = 0;
			info.xPos = (short)m_xPos;
			info.yPos = (short)m_yPos;
			info.mapRes = m_master->m_mapRes;
			CopyEquipItemSlotInfo(&info.slot, NULL);
			CITP* itp = g_itpMgr.GetITP(ITID);
			if (CCharacterMgr::GetObj()->CreateItem(itp, &info) != NULL)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(ITEMLOG_THROWITEM, (CPC*)m_master, NULL, item, 0, info.count, 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
			}
			expired = true;
		}
		if (expired)
		{
			OnExpired();
			return 0;
		}
	}
	switch (m_SKID)
	{
	case SKID_AB_EPICLESIS:
		OnProcess_AB_EPICLESIS();
		break;
	case SKID_MG_SAFETYWALL:
	case SKID_WZ_ICEWALL:
	case SKID_MH_STEINWAND:
		if (m_unk3b8 <= 0)
			return 0;
		break;
	case SKID_PR_SANCTUARY:
	{
		if (m_master->GetType() == NPC_MOB_TYPE)
		{
			if (!((CNpcMob*)m_master)->ChkGndSkillDurability())
				return 0;
		}
		else
		{
			if (!((CPC*)m_master)->ChkGndSkillDurability())
				return 0;
		}
		break;
	}
	case SKID_SU_CN_METEOR:
	case SKID_SU_CN_METEOR2:
		if (timeGetTime() >= m_unk3a0 && m_trapState == TRAP_NORMAL)
		{
			struct { __int64 x; __int64 y; } msg;
			msg.x = (short)m_xPos;
			msg.y = (short)m_yPos;
			CCharacterMgr::GetObj()->SendMsg(this, m_creatorAID, CM_NOTIFY_GROUNDSKILL, m_SKID, (short)m_level, (int)&msg, MSGpar::CVar());
			m_trapState = TRAP_ACTIVATE;
		}
		break;
	case 769:
	case SKID_WZ_METEOR:
		if (m_trapState == TRAP_NORMAL && timeGetTime() >= (unsigned long)((m_unk3dc - 1) * 1000) + m_unk3a8)
		{
			if (m_master->GetEffective(EFST_NOACTION, 0) == 0)
			{
				struct { __int64 x; __int64 y; } msg;
				msg.x = (short)m_xPos;
				msg.y = (short)m_yPos;
				CCharacterMgr::GetObj()->SendMsg(this, m_creatorAID, CM_NOTIFY_GROUNDSKILL, m_SKID, (short)m_level, (int)&msg , MSGpar::CVar());
			}
			m_trapState = TRAP_ACTIVATE;
		}
		break;
	case SKID_GS_DESPERADO:
		if (m_trapState == TRAP_NORMAL && timeGetTime() >= (unsigned long)((m_unk3dc - 1) * 100) + m_unk3a8)
		{
			struct { __int64 x; __int64 y; } msg;
			msg.x = (short)m_xPos;
			msg.y = (short)m_yPos;
			CCharacterMgr::GetObj()->SendMsg(this, m_creatorAID, CM_NOTIFY_GROUNDSKILL, m_SKID, (short)m_level, (int)&msg , MSGpar::CVar());
			m_trapState = TRAP_ACTIVATE;
		}
		break;
	case SKID_NPC_EARTHQUAKE_K:
	case SKID_NPC_EARTHQUAKE:
		if (timeGetTime() >= (unsigned long)((3 - m_unk3dc) * 300) + m_unk3a8)
		{
			MSG_TYPE4_FIVEDWORD d;
			d.data1 = m_AID;
			d.data2 = (short)m_level;
			d.data3 = m_SKID;
			d.data4 = (short)m_xPos;
			d.data5 = (short)m_yPos;
			GetCharSkill()->OnTouchedSkillObj(m_master, m_master, m_SKID, &d );
			m_unk3dc--;
		}
		break;
	case 2216:
		OnProcess_WL_EARTHSTRAIN();
		break;
	case 2304:
		OnProcess_SC_FEINTBOMB();
		break;
	case 2567:
		OnProcess_RL_FIRE_RAIN();
		break;
	case 5008:
		if (m_jobByte == 0x7e && m_unk3b8 <= 0)
			return 0;
		break;
	case 725:
	case 2414:
		if (m_unk3b8 <= 0)
			SetExpireTime(0);
		break;
	case 0x972:  // WM_SEVERE_RAINSTORM
		OnProcess_WM_SEVERE_RAINSTORM();
		break;
	}
	if (m_jobByte == 0x81 && timeGetTime() > m_unk3a8 + 0x7d0)
		UpdateParameterValue(VAR_JOB, 0x80);
	if (m_unk3dc <= 0)
		return 0;
	ProcessNeighborhood();
	CheckStateChange();
	return -1;
}

// command queue insert (push_back onto CCharacter::m_commandQueue)
void CPC::InsertCommand(COMMAND_QUEUE* command)
{
	m_commandQueue.push_back(*command);
}

// OFFSET: 0x0042A08C
// FUNCTION: fn_01359
void CNPC::InsertCommand(COMMAND_QUEUE* command)
{
	m_commandQueue.push_back(*command);
}


// OFFSET: 0x0071970D
// FUNCTION: fn_19905
void CSkill::SetGroupCells(std::set<unsigned long> in_Cells)
{
	m_groupCells = in_Cells;
}

// OFFSET: 0x00715F4E
// FUNCTION: fn_19871
PARAMVALUE CSkill::GetParameterValue64(unsigned short id)
{
	switch (id)
	{
	case VAR_CURXPOS: return m_xPos;
	case VAR_CURYPOS: return m_yPos;
	}
	int value = 0;
	GetParameterValue(id, value);
	return value;
}
