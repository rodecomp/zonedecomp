// PC3rd2_WandererMinstrel.obj: the Wanderer and Minstrel skills of CPC (base build PDB) and the PAR_ helpers that pack
// two shorts into an effect state value. The skill-type-info pointers are function-local statics that write a global
// (defined in the skill type info stand-ins).
#include "AegisChanges.h"
#include "ScriptFunc.h"
#include "GameNames.h"
#include <vector>
#include "PC.h"
#include "NPC.h"
#include "Skill.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PCStuff.h"
#include "SKILLATTACK_MSG.h"
#include "PC3rd2_WandererMinstrel.h"
#include "Skills/SK_WM_CHORUS.h"
#include "Skills/SK_WM_DANCE_WITH_WUG.h"
#include "Skills/SK_WM_RANDOMIZESPELL.h"
#include "ITZMsg.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "Skills/SK_WM_POEMOFNETHERWORLD.h"
#include "Skills/SK_WM_REVERBERATION.h"
#include "Skills/SK_WM_DOMINION_IMPULSE.h"
#include "Skills/SK_WM_GLOOMYDAY.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM.h"
#include "Skills/SK_WM_VOICEOFSIREN.h"
#include "SectionMgr.h"
#include "Skills/SK_WM_SIRCLEOFNATURE.h"
#include "Skills/SK_WA_MOONLIT_SERENADE.h"
#include "Skills/SK_MI_ECHOSONG.h"
#include "Skills/SK_WM_LULLABY_DEEPSLEEP.h"
#include "Skills/SK_WA_SWING_DANCE.h"
#include "Skills/SK_WA_SYMPHONY_OF_LOVER.h"
#include "Skills/SK_MI_RUSH_WINDMILL.h"
#include "Skills/SK_WM_METALICSOUND.h"
#include "Skills/SK_WM_DEADHILLHERE.h"
#include "Skills/SK_WM_LERADS_DEW.h"
#include "Skills/SK_WM_SONG_OF_MANA.h"
#include "Skills/SK_WM_SATURDAY_NIGHT_FEVER.h"
#include "Skills/SK_MI_HARMONIZE.h"
#include "Skills/SK_WM_SOUND_OF_DESTRUCTION.h"
#include "Skills/SK_WM_MELODYOFSINK.h"
#include "Skills/SK_WM_BEYOND_OF_WARCRY.h"
#include "Skills/SK_WM_GREAT_ECHO.h"
#include <stdlib.h>

#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif
#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif



namespace SkillStuff
{
struct Operation_BT
{
public:
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
void PartyOperation(CPC* in_cpPC, int in_Range, Operation_BT& in_Op, bool in_IncludeSelf);
}

// OFFSET: 0x004D6585
// FUNCTION: fn_04982
int PAR_COMBINE_INT(short in_High, short in_Low)
{
	return (in_High << 16) + in_Low;
}

// OFFSET: 0x004D6597
// FUNCTION: fn_04983
int PAR_SEGREATE_INT_HIGH(int in_Value)
{
	return (short)(in_Value >> 16);
}

// OFFSET: 0x004D65A3
// FUNCTION: fn_04984
int PAR_SEGREATE_INT_LOW(int in_Value)
{
	return (short)in_Value;
}

namespace
{
struct WM_DANCE_WITH_WUGoperation : public SkillStuff::Operation_BT
{
	int m_level;
	int m_lifeTM;
	int m_value1;
	int m_value2;
	int m_count;
	// OFFSET: 0x004D6043
	// FUNCTION: fn_04972
	virtual void operator()(CActor* in_cpActor) const
	{
		in_cpActor->SetEffective(EFST_DANCE_WITH_WUG, m_lifeTM, m_level, PAR_COMBINE_INT((short)m_count, (short)m_value1), m_value2, 0);
	}
	WM_DANCE_WITH_WUGoperation(int in_level, int in_lifeTM, int in_value1, int in_value2, int in_count)
		: m_level(in_level), m_lifeTM(in_lifeTM), m_value1(in_value1), m_value2(in_value2), m_count(in_count) {}
};
}

// OFFSET: 0x004D6B06
// FUNCTION: fn_04989
CActor::SKILL_RETURN CPC::WM_DANCE_WITH_WUG(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_DANCE_WITH_WUG* cpSK_WM_DANCE_WITH_WUG = (SK_WM_DANCE_WITH_WUG*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_DANCE_WITH_WUG);
	std::vector<CPC*> members;
	int count = cpSK_WM_DANCE_WITH_WUG->GetChorusMember(this, members);
	cpSK_WM_DANCE_WITH_WUG->ReduceSPamount(in_Data.spCost, members);
	int value1 = 20;
	if (count >= 7)
		value1 = 70;
	else if (count >= 6)
		value1 = 60;
	else if (count >= 5)
		value1 = 50;
	else if (count >= 4)
		value1 = 40;
	else if (count >= 3)
		value1 = 30;

	int value2 = 5;
	if (count >= 7)
		value2 = 30;
	else if (count >= 6)
		value2 = 25;
	else if (count >= 5)
		value2 = 20;
	else if (count >= 4)
		value2 = 15;
	else if (count >= 3)
		value2 = 10;
	int range = cpSK_WM_DANCE_WITH_WUG->GetApplyRadiusRange(in_Data.skLevel);
	WM_DANCE_WITH_WUGoperation op(in_Data.skLevel, cpSK_WM_DANCE_WITH_WUG->GetEFSTLifeTM(in_Data.skLevel), value1, value2, count);
	SkillStuff::PartyOperation(this, range, op, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D7BE7
// FUNCTION: fn_05000
CActor::SKILL_RETURN CPC::WM_RANDOMIZESPELL(const MSG_TYPE_SKILLDATA& in_Data, CCharacter* in_cpTarget)
{
	static SK_WM_RANDOMIZESPELL* cpSK_WM_RANDOMIZESPELL = (SK_WM_RANDOMIZESPELL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_RANDOMIZESPELL);
	this->ReduceSPByUseSkill(in_Data.spCost);
	CMapRes* mapRes = m_mapRes;
	int skid = cpSK_WM_RANDOMIZESPELL->GetRandomSKID(mapRes, GetType());
	int level = cpSK_WM_RANDOMIZESPELL->GetRandomSKspellLevel(in_Data.skLevel);
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skid);
	if (!info)
		return SKILL_RETURN_FAIL;
	if (level > info->GetMaxLevel())
		level = info->GetMaxLevel();
	CITZMsg msg;
	msg.m_command = SF_Skill;
	msg.m_pad0 = skid;
	msg.m_statusID = level;
	this->OnMsgFromItemServer(this->GetAccountID(), &msg);
	if (skid == SKID_WZ_WATERBALL)
		m_InstantVar((CInstantVar::enumVAR)0x28, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D78BB
// FUNCTION: fn_04998
CActor::SKILL_RETURN CPC::WM_POEMOFNETHERWORLD(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_POEMOFNETHERWORLD* cpSK_WM_POEMOFNETHERWORLD = (SK_WM_POEMOFNETHERWORLD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_POEMOFNETHERWORLD);
	if (!m_mapRes->IsEmptyPos(0, in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
		return SKILL_RETURN_FAIL;
	}
	if (CCharacterMgr::GetObj()->IsSkillInRadius(GetMapRes(), SKID_WM_POEMOFNETHERWORLD, in_Data.xPos, in_Data.yPos,
			cpSK_WM_POEMOFNETHERWORLD->GetGNDRange(in_Data.skLevel)))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
		return SKILL_RETURN_FAIL;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x2cf9, 1, false);
	if (!CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xde, GetAccountID(),
		cpSK_WM_POEMOFNETHERWORLD->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_WM_POEMOFNETHERWORLD, 1, 0, 0, -1))
		return SKILL_RETURN_FAIL;
	m_InstantVar((CInstantVar::enumVAR)0x19, (int)m_InstantVar((CInstantVar::enumVAR)0x19) + 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D7A83
// FUNCTION: fn_04999
void CPC::WM_POEMOFNETHERWORLD_OnTouched(CCharacter* in_cpOther, int in_Level, int in_c)
{
	static SK_WM_POEMOFNETHERWORLD* cpSK_WM_POEMOFNETHERWORLD = (SK_WM_POEMOFNETHERWORLD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_POEMOFNETHERWORLD);
	if (in_cpOther->GetType() != PC_TYPE && in_cpOther->GetType() != NPC_MOB_TYPE)
		return;
	if (this->IsMyPartyMember(in_cpOther->GetAccountID()))
		return;
	if (in_cpOther->GetEffective(EFST_NETHERWORLD, 0))
		return;
	int v = 0;
	in_cpOther->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return;
	if (in_cpOther->SetEffective(EFST_NETHERWORLD, ESTATE_NETHERWORLD::ModifyTime(cpSK_WM_POEMOFNETHERWORLD->GetEFSTLifeTime(in_Level), in_cpOther), in_Level, 0, 0, 0))
	{
		int a = 0, b = 0;
		in_cpOther->GetParameterValue(VAR_CURXPOS, a);
		in_cpOther->GetParameterValue(VAR_CURYPOS, b);
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpOther, CM_MOVE_STOP_FORCE, a, b, 9, MSGpar::CVar());
	}
	CCharacterMgr::GetObj()->SendMsg(this, (unsigned long)in_c, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004D7D18
// FUNCTION: fn_05001
CActor::SKILL_RETURN CPC::WM_REVERBERATION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_REVERBERATION* cpSK_WM_REVERBERATION = (SK_WM_REVERBERATION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_REVERBERATION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const int count = in_Data.skLevel + 1;
	return CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xda, GetAccountID(), cpSK_WM_REVERBERATION->GetLifeTime(in_Data.skLevel) + timeGetTime(), (unsigned short)in_Data.skLevel, SKID_WM_REVERBERATION, count, 0, 0, -1) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D7EA0
// FUNCTION: fn_05003
void CPC::WM_REVERBERATION_OnTouched(CCharacter* in_cpOther, int in_Level, int in_c)
{
	SK_WM_REVERBERATION::OperationWM_REVERBERATION(this, in_c);
}

// OFFSET: 0x004D6D84
// FUNCTION: fn_04991
CActor::SKILL_RETURN CPC::WM_DOMINION_IMPULSE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_DOMINION_IMPULSE* cpSK_WM_DOMINION_IMPULSE = (SK_WM_DOMINION_IMPULSE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_DOMINION_IMPULSE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	int range = cpSK_WM_DOMINION_IMPULSE->GetApplyRange(in_Data.skLevel);
	int x = in_Data.xPos, y = in_Data.yPos;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* v = sections.section[i];
		if (!v)
			continue;
		for (std::vector<CCharacter*>::iterator it = v->begin(); it != v->end(); ++it)
		{
			CCharacter* ch = *it;
			if (!ch || ch->GetType() != SKILL_TYPE)
				continue;
			int objType = 0;
			ch->GetParameterValue(VAR_JOB, objType);
			if (objType != 0xda)
				continue;
			int px = 0, py = 0;
			ch->GetParameterValue(VAR_CURXPOS, px);
			ch->GetParameterValue(VAR_CURYPOS, py);
			if (abs(x - px) > range || abs(y - py) > range)
				continue;
			((CSkill*)ch)->SetExpireTime(0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D6F1E
// FUNCTION: fn_04992
CActor::SKILL_RETURN CPC::WM_GLOOMYDAY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_GLOOMYDAY* cpSK_WM_GLOOMYDAY = (SK_WM_GLOOMYDAY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_GLOOMYDAY);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	const unsigned short rnd = GetServerRandom(15, ((short)lesson + 2 * in_Data.skLevel) * 5);
	int ok = in_cpTarget->SetEffective(EFST_GLOOMYDAY, cpSK_WM_GLOOMYDAY->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel,
		PAR_COMBINE_INT((short)cpSK_WM_GLOOMYDAY->GetReduceAvoidanceAmount(in_Data.skLevel), (short)rnd),
		cpSK_WM_GLOOMYDAY->GetReduceASPDpercent(in_Data.skLevel), 0);
	NotifyUseSkill(SKID_WM_GLOOMYDAY, in_cpTarget->GetAccountID(), GetAccountID(), in_Data.skLevel, ok != 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D8053
// FUNCTION: fn_05005
CActor::SKILL_RETURN CPC::WM_SEVERE_RAINSTORM(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_SEVERE_RAINSTORM* cpSK_WM_SEVERE_RAINSTORM = (SK_WM_SEVERE_RAINSTORM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SEVERE_RAINSTORM);
	this->ReduceSPByUseSkill(in_Data.spCost);
	m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(0x14));
	CSkill* obj = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos,
		m_mapRes, 0xdb, GetAccountID(), timeGetTime() + 10000, (short)in_Data.skLevel, SKID_WM_SEVERE_RAINSTORM, 1, 0, 0, -1);
	if (!obj)
		return SKILL_RETURN_FAIL;
	m_fvarb_WearTakeOff_Forbid.Set(SKID_WM_SEVERE_RAINSTORM);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D88EB
// FUNCTION: fn_05010
CActor::SKILL_RETURN CPC::WM_VOICEOFSIREN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_VOICEOFSIREN* cpSK_WM_VOICEOFSIREN = (SK_WM_VOICEOFSIREN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_VOICEOFSIREN);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int range = cpSK_WM_VOICEOFSIREN->GetApplyEFSTRadiusRange(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos, y = m_pathInfo.m_moveInfo.yPos;
	int efstLife = cpSK_WM_VOICEOFSIREN->GetEFSTLifeTM(in_Data.skLevel);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int chance = m_characterInfo.joblevel / 2 + 2 * ((short)lesson + in_Data.skLevel * 3);
	unsigned long myAID = GetAccountID();
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* v = sections.section[i];
		if (!v)
			continue;
		for (std::vector<CCharacter*>::iterator it = v->begin(); it != v->end(); ++it)
		{
			CCharacter* ch = *it;
			if (!ch)
				continue;
			int px = 0, py = 0;
			ch->GetParameterValue(VAR_CURXPOS, px);
			ch->GetParameterValue(VAR_CURYPOS, py);
			if (abs(x - px) > range || abs(y - py) > range || ch == this)
				continue;
			if (GetServerRandom(0, 20000) % 100 < chance && ch->GetEffective(EFST_ONAIR, 0) == 0)  // 0x4d88eb
				ch->SetEffective(EFST_SIREN, ESTATE_SIREN::ModifyTime(efstLife, ch), in_Data.skLevel, myAID, 0, 0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_SIRCLEOFNATUREoperation : public SkillStuff::Operation_BT
{
	CPC* m_owner;
	int m_level;
	int m_efstLife;
	int m_reduceSP;
	int m_recoverHP;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_owner || m_owner->IsMyPartyMember(in_cpActor->GetAccountID()))
			in_cpActor->SetEffective(EFST_SIRCLEOFNATURE, m_efstLife, m_level, m_reduceSP, m_recoverHP, 0);
	}
	WM_SIRCLEOFNATUREoperation(CPC* in_owner, int in_level, int in_efstLife, int in_reduceSP, int in_recoverHP)
		: m_owner(in_owner), m_level(in_level), m_efstLife(in_efstLife), m_reduceSP(in_reduceSP), m_recoverHP(in_recoverHP)
	{
	}
};

struct WA_MOONLIT_SERENADEoperation : public SkillStuff::Operation_BT
{
	int m_level;
	int m_efstLife;
	int m_value;
	// OFFSET: 0x004D5FD8
	// FUNCTION: fn_04970
	virtual void operator()(CActor* in_cpActor) const
	{
		in_cpActor->SetEffective(EFST_MOONLIT_SERENADE, m_efstLife, m_level, m_value, 0, 0);
	}
	WA_MOONLIT_SERENADEoperation(int in_level, int in_efstLife, int in_value)
		: m_level(in_level), m_efstLife(in_efstLife), m_value(in_value)
	{
	}
};

struct MI_ECHOSONGoperation : public SkillStuff::Operation_BT
{
	int m_level;
	int m_efstLife;
	int m_value;
	// OFFSET: 0x004D5F84
	// FUNCTION: fn_04968
	virtual void operator()(CActor* in_cpActor) const
	{
		in_cpActor->SetEffective(EFST_ECHOSONG, m_efstLife, m_level, m_value, 0, 0);
	}
	MI_ECHOSONGoperation(int in_level, int in_efstLife, int in_value)
		: m_level(in_level), m_efstLife(in_efstLife), m_value(in_value)
	{
	}
};

struct WM_LULLABY_DEEPSLEEPoperation : public SkillStuff::Operation_BT
{
	CPC* m_owner;
	int m_value;
	int m_level;
	int m_efstLife;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != PC_TYPE && in_cpActor->GetType() != NPC_MOB_TYPE)
			return;
		if (m_owner == in_cpActor)
			return;
		if (in_cpActor->GetEffectState() & EFFECTSTATE_SPECIALHIDING)
			return;
		if (in_cpActor->GetEffective(EFST_ONAIR, 0) != 0)  // 0x4d60b2
			return;
		int v = 0;
		in_cpActor->GetParameterValue(VAR_CLASS, v);
		if (v == 1)
			return;
		int a = 0, b = 0;
		in_cpActor->GetParameterValue(VAR_CLEVEL, a);
		in_cpActor->GetParameterValue(VAR_STANDARD_INT, b);
		in_cpActor->SetHandicapState(HANDICAPSTATE_DEEPSLEEP, in_cpActor, m_value * 10, 0, (int)max(100.0, m_efstLife - (b / 20.0 + a / 20.0) * 1000.0), 0, 0);
	}
	WM_LULLABY_DEEPSLEEPoperation(CPC* in_owner, int in_value, int in_level, int in_efstLife)
		: m_owner(in_owner), m_value(in_value), m_level(in_level), m_efstLife(in_efstLife)
	{
	}
};
}

// OFFSET: 0x004D81ED
// FUNCTION: fn_05007
CActor::SKILL_RETURN CPC::WM_SIRCLEOFNATURE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_SIRCLEOFNATURE* cpSK_WM_SIRCLEOFNATURE = (SK_WM_SIRCLEOFNATURE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SIRCLEOFNATURE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	CMapRes* map = m_mapRes;
	SkillStuff::ForEachActor(
		SkillStuff::GetNeighborActorList(map, x, y, cpSK_WM_SIRCLEOFNATURE->GetApplyRadiusRange(in_Data.skLevel)),
		WM_SIRCLEOFNATUREoperation(this, in_Data.skLevel, cpSK_WM_SIRCLEOFNATURE->GetEFSTLifeTM(in_Data.skLevel),
			cpSK_WM_SIRCLEOFNATURE->GetReduceSPamountPerSecond(in_Data.skLevel),
			cpSK_WM_SIRCLEOFNATURE->GetRecoveryHPamountPerSecond(in_Data.skLevel)));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D65AC
// FUNCTION: fn_04985
CActor::SKILL_RETURN CPC::WA_MOONLIT_SERENADE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WA_MOONLIT_SERENADE* cpSK_WA_MOONLIT_SERENADE = (SK_WA_MOONLIT_SERENADE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WA_MOONLIT_SERENADE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	WA_MOONLIT_SERENADEoperation op(in_Data.skLevel, cpSK_WA_MOONLIT_SERENADE->GetEFSTLifeTM(in_Data.skLevel), m_characterInfo.joblevel / 4 + 5 * in_Data.skLevel + (short)lesson);
	SkillStuff::PartyOperation(this, cpSK_WA_MOONLIT_SERENADE->GetApplyRadiusRange(in_Data.skLevel), op, true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D6287
// FUNCTION: fn_04979
CActor::SKILL_RETURN CPC::MI_ECHOSONG(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_MI_ECHOSONG* cpSK_MI_ECHOSONG = (SK_MI_ECHOSONG*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MI_ECHOSONG);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int range = cpSK_MI_ECHOSONG->GetApplyRadiusRange(in_Data.skLevel);
	int efstLife = cpSK_MI_ECHOSONG->GetEFSTLifeTM(in_Data.skLevel);
	const short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	SkillStuff::PartyOperation(this, range, MI_ECHOSONGoperation(in_Data.skLevel, efstLife, lesson + m_characterInfo.joblevel / 4 + 6 * in_Data.skLevel), true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D740D
// FUNCTION: fn_04995
CActor::SKILL_RETURN CPC::WM_LULLABY_DEEPSLEEP(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_LULLABY_DEEPSLEEP* cpSK_WM_LULLABY_DEEPSLEEP = (SK_WM_LULLABY_DEEPSLEEP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_LULLABY_DEEPSLEEP);
	this->ReduceSPByUseSkill(in_Data.spCost);
	NotifyUseSkill((unsigned short)in_Data.SKID, GetAccountID(), GetAccountID(), in_Data.skLevel, true);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int value = (int)(((short)lesson + 2 * in_Data.skLevel) * 2 + (double)m_characterInfo.clevel / 15.0 + (double)m_characterInfo.joblevel / 5.0);
	CMapRes* map = m_mapRes;
	SkillStuff::ForEachActor(
		SkillStuff::GetNeighborActorList(map, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, cpSK_WM_LULLABY_DEEPSLEEP->GetApplyEFSTRadiusRange(in_Data.skLevel)),
		WM_LULLABY_DEEPSLEEPoperation(this, value, in_Data.skLevel, cpSK_WM_LULLABY_DEEPSLEEP->GetEFSTLifeTM(in_Data.skLevel)));
	return SKILL_RETURN_SUCCESS;
}

// FOLDED: fn_05002
CActor::SKILL_RETURN CPC::WM_REVERBERATION_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent)
{
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	if (static_cast<CActor*>(this)->SkillAttack(&msg, in_Percent, 100, true))
		return SKILL_RETURN_SUCCESS;
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D7E35
// FUNCTION: fn_05002
CActor::SKILL_RETURN CPC::WM_REVERBERATION_MAGIC(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent)
{
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	if (static_cast<CActor*>(this)->SkillAttack(&msg, in_Percent, 100, true))
		return SKILL_RETURN_SUCCESS;
	return SKILL_RETURN_FAIL;
}

// 0x4d8182, called for skill 2516 at 0x5293d0 (the name is ours): as above, but a physical attack (type 5, 0x4d819a)
// OFFSET: 0x004D8182
// FUNCTION: fn_05006
CActor::SKILL_RETURN CPC::WM_SEVERE_RAINSTORM_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent)
{
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SPLASH;
	if (static_cast<CActor*>(this)->SkillAttack(&msg, in_Percent, 100, true))
		return SKILL_RETURN_SUCCESS;
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D66A8
// FUNCTION: fn_04986
CActor::SKILL_RETURN CPC::WA_SWING_DANCE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WA_SWING_DANCE* cpSK_WA_SWING_DANCE = (SK_WA_SWING_DANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WA_SWING_DANCE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int skLevel = in_Data.skLevel;
	int range = cpSK_WA_SWING_DANCE->GetApplyRadiusRange(skLevel);
	int life = cpSK_WA_SWING_DANCE->GetLifeTM(skLevel);
	int value = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0) + 5 * skLevel;
	if (m_groupMember.empty())
	{
		this->SetEffective(EFST_SWING, life, in_Data.skLevel, value, 0, 0);
	}
	else
	{
		for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
		{
			CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
			if (ch != NULL && IsMyArea(ch, range))
				ch->SetEffective(EFST_SWING, life, in_Data.skLevel, value, 0, 0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D67F6
// FUNCTION: fn_04987
CActor::SKILL_RETURN CPC::WA_SYMPHONY_OF_LOVER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WA_SYMPHONY_OF_LOVER* cpSK_WA_SYMPHONY_OF_LOVER = (SK_WA_SYMPHONY_OF_LOVER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WA_SYMPHONY_OF_LOVER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int skLevel = in_Data.skLevel;
	int life = cpSK_WA_SYMPHONY_OF_LOVER->GetLifeTM(skLevel);
	int range = cpSK_WA_SYMPHONY_OF_LOVER->GetApplyRadiusRange(skLevel);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int value = m_characterInfo.joblevel / 4 + 12 * skLevel + (short)lesson;
	if (m_groupMember.empty())
	{
		this->SetEffective(EFST_SYMPHONY_LOVE, life, in_Data.skLevel, value, 0, 0);
	}
	else
	{
		for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
		{
			CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
			if (ch != NULL && IsMyArea(ch, range))
				ch->SetEffective(EFST_SYMPHONY_LOVE, life, in_Data.skLevel, value, 0, 0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct MI_RUSH_WINDMILLoperation : public SkillStuff::Operation_BT
{
	int m_level;
	int m_efstLife;
	int m_value;
	// OFFSET: 0x004D5FAE
	// FUNCTION: fn_04969
	virtual void operator()(CActor* in_cpActor) const
	{
		in_cpActor->SetEffective(EFST_RUSH_WINDMILL, m_efstLife, m_level, m_value, 0, 0);
	}
	MI_RUSH_WINDMILLoperation(int in_level, int in_efstLife, int in_value)
		: m_level(in_level), m_efstLife(in_efstLife), m_value(in_value)
	{
	}
};
}

// OFFSET: 0x004D6487
// FUNCTION: fn_04981
CActor::SKILL_RETURN CPC::MI_RUSH_WINDMILL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_MI_RUSH_WINDMILL* cpSK_MI_RUSH_WINDMILL = (SK_MI_RUSH_WINDMILL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MI_RUSH_WINDMILL);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const unsigned short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	MI_RUSH_WINDMILLoperation op(in_Data.skLevel, cpSK_MI_RUSH_WINDMILL->GetEFSTLifeTM(in_Data.skLevel), m_characterInfo.joblevel / 5 + 6 * in_Data.skLevel + (short)lesson);
	SkillStuff::PartyOperation(this, cpSK_MI_RUSH_WINDMILL->GetApplyRadiusRange(in_Data.skLevel), op, true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D7742
// FUNCTION: fn_04997
CActor::SKILL_RETURN CPC::WM_METALICSOUND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WM_METALICSOUND* cpSK_WM_METALICSOUND = (SK_WM_METALICSOUND*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_METALICSOUND);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = cpSK_WM_METALICSOUND->GetATKCnt(in_Msg.skLevel);
	msg.m_Flag = (msg.m_HitCount != 0);
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	int lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int dmg = (lesson + 2 * in_Msg.skLevel) * 60;
	int v = (int)(dmg * (m_characterInfo.clevel / 100.0));
	CActor* tgt = static_cast<CActor*>(in_cpTarget);
	if (in_cpTarget->IsActor() && (tgt->IsHandicapState(BODY_SLEEP) || tgt->IsHandicapState(HANDICAPSTATE_DEEPSLEEP)))
		v = (int)(v * 1.5);
	static_cast<CActor*>(this)->SkillAttack(&msg, v, 100, false);  // 0x4d7742: the target's SP stays
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D6C8D
// FUNCTION: fn_04990
CActor::SKILL_RETURN CPC::WM_DEADHILLHERE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_DEADHILLHERE* cpSK_WM_DEADHILLHERE = (SK_WM_DEADHILLHERE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_DEADHILLHERE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1800, 1, false);
	if (GetServerRandom(0, 20000) % 100 > cpSK_WM_DEADHILLHERE->GetSuccessPercent(in_Data.skLevel))
		return SKILL_RETURN_FAIL;
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)this, in_cpTarget, CM_RESURRECTION, cpSK_WM_DEADHILLHERE->GetTargetReduceSPpercent(in_Data.skLevel), SKID_WM_DEADHILLHERE, 0, MSGpar::CVar());
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_LERADS_DEWoperation : public SkillStuff::Operation_BT
{
public:
	mutable std::vector<CPC*> m_targets;
	// OFFSET: 0x004D6085
	// FUNCTION: fn_04973
	virtual void operator()(CActor* in_cpActor) const
	{
		CPC* cpMemberPlayer = (CPC*)in_cpActor;
		if (!cpMemberPlayer->GetEffective(EFST_BERSERK, 0))
			m_targets.push_back(cpMemberPlayer);
	}
};
}

// OFFSET: 0x004D7286
// FUNCTION: fn_04994
CActor::SKILL_RETURN CPC::WM_LERADS_DEW(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_LERADS_DEW* cpSK_WM_LERADS_DEW = (SK_WM_LERADS_DEW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_LERADS_DEW);
	std::vector<CPC*> members;
	int count = cpSK_WM_LERADS_DEW->GetChorusMember(this, members);
	cpSK_WM_LERADS_DEW->ReduceSPamount(in_Data.spCost, members);
	int life = cpSK_WM_LERADS_DEW->GetLifeTM(in_Data.skLevel);
	int range = cpSK_WM_LERADS_DEW->GetApplyRadiusRange(in_Data.skLevel);
	int plus = cpSK_WM_LERADS_DEW->GetPlusMHPamount(in_Data.skLevel);
	int bonus = (count >= 3) ? (count - 2) * 300 : 0;
	if (bonus > 1500)
		bonus = 1500;
	WM_LERADS_DEWoperation op;
	SkillStuff::PartyOperation(this, range, op, false);
	const int skLevel = in_Data.skLevel;
	for (std::vector<CPC*>::iterator it = op.m_targets.begin(); it != op.m_targets.end(); ++it)
		(*it)->SetEffective(EFST_LERADS_DEW, life, skLevel, bonus + plus, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_SONG_OF_MANAoperation : public SkillStuff::Operation_BT
{
public:
	mutable std::vector<CCharacter*> m_targets;
	virtual void operator()(CActor* in_cpActor) const
	{
		m_targets.push_back(in_cpActor);
	}
};
}

// OFFSET: 0x004D8321
// FUNCTION: fn_05008
CActor::SKILL_RETURN CPC::WM_SONG_OF_MANA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_SONG_OF_MANA* cpSK_WM_SONG_OF_MANA = (SK_WM_SONG_OF_MANA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SONG_OF_MANA);
	std::vector<CPC*> members;
	int count = cpSK_WM_SONG_OF_MANA->GetChorusMember(this, members);
	cpSK_WM_SONG_OF_MANA->ReduceSPamount(in_Data.spCost, members);
	int value = 10;
	if (count >= 7) value = 35;
	else if (count >= 6) value = 30;
	else if (count >= 5) value = 25;
	else if (count >= 4) value = 20;
	else if (count >= 3) value = 15;
	int range = cpSK_WM_SONG_OF_MANA->GetApplyRadiusRange(in_Data.skLevel);
	WM_SONG_OF_MANAoperation op;
	SkillStuff::PartyOperation(this, range, op, false);
	int life = cpSK_WM_SONG_OF_MANA->GetEFSTLifeTM(in_Data.skLevel);
	const int skLevel = in_Data.skLevel;
	for (std::vector<CCharacter*>::iterator it = op.m_targets.begin(); it != op.m_targets.end(); ++it)
		((CActor*)*it)->SetEffective(EFST_SONG_OF_MANA, life, skLevel, value, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_SATURDAY_NIGHT_FEVERoperation : public SkillStuff::Operation_BT
{
	int m_efstLife;
	int m_level;
	mutable std::vector<CActor*> m_hit;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->SetEffective(EFST_SATURDAY_NIGHT_FEVER, m_efstLife, m_level, 0, 0, 0))
			m_hit.push_back(in_cpActor);
	}
	WM_SATURDAY_NIGHT_FEVERoperation(int in_efstLife, int in_level) : m_efstLife(in_efstLife), m_level(in_level) {}
	__declspec(noinline) void final(CPC* in_cpPC)
	{
		if (m_hit.size() >= 7)
		{
			for (std::vector<CActor*>::iterator it = m_hit.begin(); it != m_hit.end(); ++it)
				in_cpPC->m_pcBattle.ReflectDamage(*it, GetServerRandom(0, 20000) % 9001 + 999);
		}
	}
};
}

// OFFSET: 0x004D7EB2
// FUNCTION: fn_05004
CActor::SKILL_RETURN CPC::WM_SATURDAY_NIGHT_FEVER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_SATURDAY_NIGHT_FEVER* cpSK_WM_SATURDAY_NIGHT_FEVER = (SK_WM_SATURDAY_NIGHT_FEVER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SATURDAY_NIGHT_FEVER);
	std::vector<CPC*> members;
	cpSK_WM_SATURDAY_NIGHT_FEVER->GetChorusMember(this, members);
	cpSK_WM_SATURDAY_NIGHT_FEVER->ReduceSPamount(in_Data.spCost, members);
	int chance = GetIntValue() / 6 + m_characterInfo.joblevel / 5 + 4 * in_Data.skLevel;
	if (GetServerRandom(0, 20000) % 100 >= chance)
		return SKILL_RETURN_FAILED_POSTDEALY;
	int range = cpSK_WM_SATURDAY_NIGHT_FEVER->GetApplyRadiusRange(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	WM_SATURDAY_NIGHT_FEVERoperation op(cpSK_WM_SATURDAY_NIGHT_FEVER->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, range), op);
	op.final(this);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D638B
// FUNCTION: fn_04980
CActor::SKILL_RETURN CPC::MI_HARMONIZE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_MI_HARMONIZE* cpSK_MI_HARMONIZE = (SK_MI_HARMONIZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MI_HARMONIZE);
	static_cast<CActor*>(this)->ReduceSPByUseSkill(in_Data.spCost);
	int stat = cpSK_MI_HARMONIZE->GetAllStatReduceAmount(in_Data.skLevel);
	if ((static_cast<CActor*>(in_cpTarget))->SetEffective(EFST_HARMONIZE, cpSK_MI_HARMONIZE->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel, stat, 0, 0))
		static_cast<CActor*>(this)->SetEffective(EFST_HARMONIZE, cpSK_MI_HARMONIZE->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel, stat, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_GREAT_ECHOoperation : public SkillStuff::Operation_BT
{
	CPC* m_pc;
	mutable std::vector<CCharacter*> m_hit;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_pc && in_cpActor->IsTarget((CCharacter*)m_pc, 0))  // 0x4541c4
			m_hit.push_back(in_cpActor);
	}
	WM_GREAT_ECHOoperation(CPC* in_pc) : m_pc(in_pc) {}
	void final(int in_percent, int in_level, int in_x, int in_y)
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_WM_GREAT_ECHO;
		msg.actionType = 5;
		msg.m_SKLevel = in_level;
		msg.skLevel = in_level;
		msg.m_Cell1 = in_x;
		msg.m_Cell2 = in_y;
		msg.m_HitCount = 1;
		msg.srcAID = m_pc->GetAccountID();
		for (std::vector<CCharacter*>::iterator it = m_hit.begin(); it != m_hit.end(); ++it)
		{
			msg.targetAID = (*it)->GetAccountID();
			static_cast<CActor*>(m_pc)->SkillAttack(&msg, in_percent, 100, false);
		}
	}
};
}

// OFFSET: 0x004D705E
// FUNCTION: fn_04993
CActor::SKILL_RETURN CPC::WM_GREAT_ECHO(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_GREAT_ECHO* cpSK_WM_GREAT_ECHO = (SK_WM_GREAT_ECHO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_GREAT_ECHO);
	std::vector<CPC*> members;
	cpSK_WM_GREAT_ECHO->GetChorusMember(this, members);
	cpSK_WM_GREAT_ECHO->ReduceSPamount(in_Data.spCost, members);
	static_cast<CActor*>(this)->ConsumeItemByUseSkill(0x2cf9, 1, false);
	int percent = (int)((m_characterInfo.clevel / 100.0) * ((in_Data.skLevel + 2) * 200));
	int count = (int)members.size();
	if (count >= 7)
		percent += 1600;
	else if (count >= 6)
		percent += 800;
	else if (count >= 5)
		percent += 400;
	else if (count >= 4)
		percent += 200;
	else if (count >= 3)
		percent += 100;
	WM_GREAT_ECHOoperation op(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_Data.xPos, in_Data.yPos, cpSK_WM_GREAT_ECHO->GetApplyRadiusRange(in_Data.skLevel)), op);
	op.final(percent, in_Data.skLevel, in_Data.xPos, in_Data.yPos);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
__forceinline bool WM_SOD_IsTrapSkill(int skid)
{
	switch (skid)
	{
	case SKID_BD_LULLABY:
	case SKID_BD_RICHMANKIM:
	case SKID_BD_ETERNALCHAOS:
	case SKID_BD_DRUMBATTLEFIELD:
	case SKID_BD_RINGNIBELUNGEN:
	case SKID_BD_ROKISWEIL:
	case SKID_BD_INTOABYSS:
	case SKID_BD_SIEGFRIED:
	case SKID_BA_DISSONANCE:
	case SKID_BA_WHISTLE:
	case SKID_BA_ASSASSINCROSS:
	case SKID_BA_POEMBRAGI:
	case SKID_BA_APPLEIDUN:
	case SKID_DC_UGLYDANCE:
	case SKID_DC_HUMMING:
	case SKID_DC_DONTFORGETME:
	case SKID_DC_FORTUNEKISS:
	case SKID_DC_SERVICEFORYOU:
	case SKID_CG_MOONLIT:
		return true;
	}
	return false;
}
}

// OFFSET: 0x004D8499
// FUNCTION: fn_05009
CActor::SKILL_RETURN CPC::WM_SOUND_OF_DESTRUCTION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_SOUND_OF_DESTRUCTION* cpSK_WM_SOUND_OF_DESTRUCTION = (SK_WM_SOUND_OF_DESTRUCTION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_SOUND_OF_DESTRUCTION);
	std::vector<CPC*> members;
	int count = cpSK_WM_SOUND_OF_DESTRUCTION->GetChorusMember(this, members);
	cpSK_WM_SOUND_OF_DESTRUCTION->ReduceSPamount(in_Data.spCost, members);
	int num = count;
	if (num > 7)
		num = 7;
	if (num < 2)
		num = 2;
	const int n = num - 2;
	const short lessonLevel = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int chance = (n * 5 + 2 * in_Data.skLevel + lessonLevel) * 2;
	if (GetServerRandom(0, 20000) % 100 >= chance)
		return SKILL_RETURN_SUCCESS;
	const short lesson = m_pcSkill.GetSkillLevel(SKID_WM_LESSON, 0);
	int percent = (int)((double)(lesson * GetIntValue() + in_Data.skLevel * 1000) * ((double)((n + 10) * 10) / 100.0));
	int range = cpSK_WM_SOUND_OF_DESTRUCTION->GetApplyRadiusRange(in_Data.skLevel);
	int x = in_Data.xPos, y = in_Data.yPos;
	std::vector<CCharacter*> hits;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(x, y, range, &sections);
	for (unsigned int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* v = sections.section[i];
		if (!v)
			continue;
		for (std::vector<CCharacter*>::iterator it = v->begin(); it != v->end(); ++it)
		{
			CCharacter* ch = *it;
			if (!ch)
				continue;
			if (ch->GetType() == SKILL_TYPE)
			{
				// 0x4d863f: a cell that nothing touches ends the whole section, as in the original
				if (((CSkill*)ch)->m_groupFlag & CSkill::GROUP_NO_TOUCH)
					break;
				if (((CSkill*)ch)->GetSKID() != SKID_CG_MOONLIT)
					continue;
				CCharacter* creator = CCharacterMgr::GetObj()->FastFindCharacter(((CSkill*)ch)->GetCreatorAID());
				if (creator)
				{
					if ((CCharacter*)this == creator)
						continue;
					if (!((CActor*)creator)->IsTarget((CCharacter*)this, 0))
						continue;
				}
				hits.push_back(ch);
			}
			else
			{
				int px = 0, py = 0;
				ch->GetParameterValue(VAR_CURXPOS, px);
				ch->GetParameterValue(VAR_CURYPOS, py);
				if (abs(x - px) > range || abs(y - py) > range)
					continue;
				hits.push_back(ch);
			}
		}
	}
	for (std::vector<CCharacter*>::iterator it = hits.begin(); it != hits.end(); ++it)
	{
		CCharacter* ch = *it;
		if ((CCharacter*)this == ch)
			continue;
		if (ch->GetType() == SKILL_TYPE)
		{
			CCharacter* creator = CCharacterMgr::GetObj()->FastFindCharacter(((CSkill*)ch)->GetCreatorAID());
			if (creator)
			{
			int px = 0, py = 0;

			creator->GetParameterValue(VAR_CURXPOS, px);
			creator->GetParameterValue(VAR_CURYPOS, py);
			if (abs(x - px) <= range && abs(y - py) <= range)
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)this, ch, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			}
			continue;
		}
		if (!ch->IsActor())  // 0x4d87ab
			continue;
		CActor* actor = (CActor*)ch;
		if (!actor->IsTarget((CCharacter*)this, 0))
			continue;
		static const int s_efst[28] = { 0x1ad, 0x1ae, 0x1bf, 0x1ba, 0x1bb, 0x1bc, 0x1b2, 0x1b4, 0x1b6, 0x1c0, 0x1c4, 0x1c5, 0x1b7, 0x1b9,
			0x46, 0x47, 0x48, 0x4a, 0x4c, 0x4d, 0x4b, 0x52, 0x54, 0x50, 0x53, 0x4f, 0x4e, 0x51 };
		for (unsigned int i = 0; i < sizeof(s_efst) / sizeof(s_efst[0]); ++i)
			actor->ResetEffective(s_efst[i], 0);
		this->ResetHandicapState(actor, HANDICAPSTATE_DEEPSLEEP);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_WM_SOUND_OF_DESTRUCTION;
		msg.targetAID = ((CCharacter*)actor)->GetAccountID();
		msg.m_SKLevel = in_Data.skLevel;
		msg.skLevel = in_Data.skLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = x;
		msg.m_Cell2 = y;
		msg.actionType = ACTION_SKILL;
		msg.par1 = percent;
		msg.msgtype = 1;
		static_cast<CActor*>(this)->SkillAttack(&msg, 100, 100, false);
		SetHandicapState(BODY_STUN, actor, 0x3e8, 0, 0, 0, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_MELODYOFSINKoperation : public SkillStuff::Operation_BT
{
	CCharacter* m_owner;
	int m_level;
	int m_lifeTM;
	int m_value2;
	int m_value3;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_owner, 0))
			in_cpActor->SetEffective(EFST_MELODYOFSINK, m_lifeTM, m_level, m_value2, m_value3, 0);
	}
	WM_MELODYOFSINKoperation(CCharacter* in_owner, int in_level, int in_lifeTM, int in_value2, int in_value3)
		: m_owner(in_owner), m_level(in_level), m_lifeTM(in_lifeTM), m_value2(in_value2), m_value3(in_value3) {}
};
}

// OFFSET: 0x004D758E
// FUNCTION: fn_04996
CActor::SKILL_RETURN CPC::WM_MELODYOFSINK(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_MELODYOFSINK* cpSK_WM_MELODYOFSINK = (SK_WM_MELODYOFSINK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_MELODYOFSINK);
	std::vector<CPC*> members;
	int count = cpSK_WM_MELODYOFSINK->GetChorusMember(this, members);
	cpSK_WM_MELODYOFSINK->ReduceSPamount(in_Data.spCost, members);
	int n = max(2, min(7, count));
	int chance = cpSK_WM_MELODYOFSINK->GetSuccessPercent(in_Data.skLevel) + (n - 2) * 5;
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		int range = cpSK_WM_MELODYOFSINK->GetApplyRadiusRange(in_Data.skLevel);
		int x = m_pathInfo.m_moveInfo.xPos;
		int y = m_pathInfo.m_moveInfo.yPos;
		int life = cpSK_WM_MELODYOFSINK->GetLifeTM(in_Data.skLevel);
		int value2 = (max(2, min(7, count)) + in_Data.skLevel) * 2 - 4;
		int value3 = in_Data.skLevel * count;
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, range),
			WM_MELODYOFSINKoperation(this, in_Data.skLevel, life, value2, value3));
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
struct WM_BEYOND_OF_WARCRYoperation : public SkillStuff::Operation_BT
{
	CCharacter* m_owner;
	int m_level;
	int m_lifeTM;
	int m_value2;
	int m_value3;
	// OFFSET: 0x004D6002
	// FUNCTION: fn_04971
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_owner, 0))
			in_cpActor->SetEffective(EFST_BEYOND_OF_WARCRY, m_lifeTM, m_level, m_value2, m_value3, 0);
	}
	WM_BEYOND_OF_WARCRYoperation(CCharacter* in_owner, int in_level, int in_lifeTM, int in_value2, int in_value3)
		: m_owner(in_owner), m_level(in_level), m_lifeTM(in_lifeTM), m_value2(in_value2), m_value3(in_value3) {}
};
}

// OFFSET: 0x004D695B
// FUNCTION: fn_04988
CActor::SKILL_RETURN CPC::WM_BEYOND_OF_WARCRY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_BEYOND_OF_WARCRY* cpSK_WM_BEYOND_OF_WARCRY = (SK_WM_BEYOND_OF_WARCRY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_BEYOND_OF_WARCRY);
	std::vector<CPC*> members;
	int count = cpSK_WM_BEYOND_OF_WARCRY->GetChorusMember(this, members);
	cpSK_WM_BEYOND_OF_WARCRY->ReduceSPamount(in_Data.spCost, members);
	int n = max(2, min(7, count));
	int chance = cpSK_WM_BEYOND_OF_WARCRY->GetSuccessPercent(in_Data.skLevel) + (n - 2) * 5;
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		int range = cpSK_WM_BEYOND_OF_WARCRY->GetApplyRadiusRange(in_Data.skLevel);
		int x = m_pathInfo.m_moveInfo.xPos;
		int y = m_pathInfo.m_moveInfo.yPos;
		int life = cpSK_WM_BEYOND_OF_WARCRY->GetLifeTM(in_Data.skLevel);
		int value = 4 * (in_Data.skLevel + max(2, min(7, count))) - 8;
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, range),
			WM_BEYOND_OF_WARCRYoperation(this, in_Data.skLevel, life, value, count));
	}
	return SKILL_RETURN_SUCCESS;
}
