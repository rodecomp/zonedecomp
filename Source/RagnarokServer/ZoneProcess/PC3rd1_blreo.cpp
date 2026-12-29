// PC3rd1_blreo.obj: the Archbishop's Ancilla, Oratio and Duple Light and the Warlock's Recognized Spell and summoned
// elemental spheres (base build PDB). OnThirdJobSkillOperateToCharacter (PCThirdJob.obj) calls them.
// The cpSK_ pointers the base build keeps as named globals (SkillTypeInfo3rd1_Archbishop and _Warlock read two of
// them) are globals here, set once by a guarded static the way the base sets them; the Duple Light attack ones are
// function-local statics in the base too.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_AB_DUPLELIGHT.h"
#include "Skills/SK_AB_DUPLELIGHT_MELEE.h"
#include "Skills/SK_AB_DUPLELIGHT_MAGIC.h"
#include "Skills/SK_WL_RECOGNIZEDSPELL.h"
#include "Skills/SK_WL_SUMMONFB.h"
#include "Skills/SK_WL_SUMMONBL.h"
#include "Skills/SK_WL_SUMMONWB.h"
#include "Skills/SK_WL_SUMMONSTONE.h"
#include "Skills/SK_WL_SUMMON_ATK_FIRE.h"
#include "Skills/SK_WL_SUMMON_ATK_WIND.h"
#include "Skills/SK_WL_SUMMON_ATK_WATER.h"
#include "Skills/SK_WL_SUMMON_ATK_GROUND.h"

// what a summoned ball's status keeps: its kind, the skill's level and the SP it costs
struct SUMMONED_BALL_VALUE
{
	unsigned int kind : 2;
	unsigned int level : 4;
	unsigned int lifeSupportSP : 4;
	unsigned int unused : 22;
};

union SUMMONED_BALL
{
	int value;
	SUMMONED_BALL_VALUE bits;

	// INLINED
	SUMMONED_BALL(int in_Kind, int in_Level, int in_LifeSupportSP)
	{
		bits.kind = in_Kind;
		bits.level = in_Level;
		bits.lifeSupportSP = in_LifeSupportSP;
		bits.unused = 0;
	}
	// INLINED
	int GetValue() const
	{
		return value;
	}
};

// OFFSET: 0x004BAB6F
// FUNCTION: fn_04585
CActor::SKILL_RETURN CPC::AB_ANCILLA(const MSG_TYPE_SKILLDATA& in_Data)
{
	int sp = 0;
	this->GetParameterValue(VAR_SP, sp);

	if (sp < in_Data.spCost)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	if (!this->IsExistItem(717, 1, true))  // a Blue Gemstone
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	if (this->OnAddItem(12333, 0, 1, 0, false, (2)) == NULL)  // an Ancilla
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeJamstone(717, 1, in_Data.spCost);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BAEBA
// FUNCTION: fn_04589
CActor::SKILL_RETURN CPC::AB_ORATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	m_pcBattle.ProcessRegionSkill(SKID_AB_ORATIO, 18, NULL, in_Data.skLevel, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BAC36
// FUNCTION: fn_04586
CActor::SKILL_RETURN CPC::AB_DUPLELIGHT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_DUPLELIGHT* cpSK_AB_DUPLELIGHT = (SK_AB_DUPLELIGHT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT);

	this->ReduceSPByUseSkill(in_Data.spCost);
	int magicImmune = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, magicImmune);
	if (magicImmune == 0)
		in_cpTarget->SetEffective(EFST_DUPLELIGHT, cpSK_AB_DUPLELIGHT->GetLifeTime(in_Data.skLevel), in_Data.skLevel,
			0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BADDC
// FUNCTION: fn_04588
CActor::SKILL_RETURN CPC::AB_DUPLELIGHT_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_AB_DUPLELIGHT_MELEE* cpSK_AB_DUPLELIGHT_MELEE =
		(SK_AB_DUPLELIGHT_MELEE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MELEE);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	return this->SkillAttack(&msg, cpSK_AB_DUPLELIGHT_MELEE->GetATKPercent(in_Msg.skLevel), 100, false)
		? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BACFE
// FUNCTION: fn_04587
CActor::SKILL_RETURN CPC::AB_DUPLELIGHT_MAGIC(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_AB_DUPLELIGHT_MAGIC* cpSK_AB_DUPLELIGHT_MAGIC =
		(SK_AB_DUPLELIGHT_MAGIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MAGIC);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	return this->SkillAttack(&msg, cpSK_AB_DUPLELIGHT_MAGIC->GetATKPercent(in_Msg.skLevel), 100, false)
		? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BAEF1
// FUNCTION: fn_04590
CActor::SKILL_RETURN CPC::WL_RECOGNIZEDSPELL(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_RECOGNIZEDSPELL* cpSK_WL_RECOGNIZEDSPELL = (SK_WL_RECOGNIZEDSPELL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_RECOGNIZEDSPELL);

	this->ReduceSPByUseSkill(in_Data.spCost);
	const int liveTime = cpSK_WL_RECOGNIZEDSPELL->GetLiveTime(in_Data.skLevel);
	this->SetEffective(EFST_RECOGNIZEDSPELL, liveTime, in_Data.skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BB0A1
// FUNCTION: fn_04592
CActor::SKILL_RETURN CPC::WL_SUMMONFB(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_SUMMONFB* cpSK_WL_SUMMONFB = (SK_WL_SUMMONFB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMONFB);

	int efst = SK_WL_SUMMON::GetEmptyEFST(this, in_Data.skLevel);
	if (efst <= 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SUMMON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	const SUMMONED_BALL ball(0, in_Data.skLevel, cpSK_WL_SUMMONFB->GetLifeSupportSPCost(in_Data.skLevel));
	this->SetEffective(efst, cpSK_WL_SUMMONFB->GetLifeTM(in_Data.skLevel), ball.GetValue(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BAF98
// FUNCTION: fn_04591
CActor::SKILL_RETURN CPC::WL_SUMMONBL(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_SUMMONBL* cpSK_WL_SUMMONBL = (SK_WL_SUMMONBL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMONBL);

	int efst = SK_WL_SUMMON::GetEmptyEFST(this, in_Data.skLevel);
	if (efst <= 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SUMMON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	const SUMMONED_BALL ball(1, in_Data.skLevel, cpSK_WL_SUMMONBL->GetLifeSupportSPCost(in_Data.skLevel));
	this->SetEffective(efst, cpSK_WL_SUMMONBL->GetLifeTM(in_Data.skLevel), ball.GetValue(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BB2B0
// FUNCTION: fn_04594
CActor::SKILL_RETURN CPC::WL_SUMMONWB(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_SUMMONWB* cpSK_WL_SUMMONWB = (SK_WL_SUMMONWB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMONWB);

	int efst = SK_WL_SUMMON::GetEmptyEFST(this, in_Data.skLevel);
	if (efst <= 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SUMMON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	const SUMMONED_BALL ball(2, in_Data.skLevel, cpSK_WL_SUMMONWB->GetLifeSupportSPCost(in_Data.skLevel));
	this->SetEffective(efst, cpSK_WL_SUMMONWB->GetLifeTM(in_Data.skLevel), ball.GetValue(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BB1A7
// FUNCTION: fn_04593
CActor::SKILL_RETURN CPC::WL_SUMMONSTONE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_SUMMONSTONE* cpSK_WL_SUMMONSTONE = (SK_WL_SUMMONSTONE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMONSTONE);

	int efst = SK_WL_SUMMON::GetEmptyEFST(this, in_Data.skLevel);
	if (efst <= 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SUMMON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	const SUMMONED_BALL ball(3, in_Data.skLevel, cpSK_WL_SUMMONSTONE->GetLifeSupportSPCost(in_Data.skLevel));
	this->SetEffective(efst, cpSK_WL_SUMMONSTONE->GetLifeTM(in_Data.skLevel), ball.GetValue(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BB3B9
// FUNCTION: fn_04595
CActor::SKILL_RETURN CPC::WL_SUMMON_ATK_FIRE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SUMMON_ATK_FIRE* cpSK_WL_SUMMON_ATK_FIRE = (SK_WL_SUMMON_ATK_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMON_ATK_FIRE);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	const double insignia = (3 == GetEffective(EFST_FIRE_INSIGNIA, 0)) ? 25 : 0;
	int percent = (int)((m_characterInfo.joblevel + m_characterInfo.clevel) * ((in_Msg.skLevel + 1) / 2) * (m_characterInfo.clevel / 100.0) + insignia);
	return this->SkillAttack(&msg, percent, 100, true) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BB735
// FUNCTION: fn_04598
CActor::SKILL_RETURN CPC::WL_SUMMON_ATK_WIND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SUMMON_ATK_WIND* cpSK_WL_SUMMON_ATK_WIND = (SK_WL_SUMMON_ATK_WIND*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMON_ATK_WIND);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	const double insignia = (3 == GetEffective(EFST_WIND_INSIGNIA, 0)) ? 25 : 0;
	int percent = (int)((m_characterInfo.joblevel + m_characterInfo.clevel) * ((in_Msg.skLevel + 1) / 2) * (m_characterInfo.clevel / 100.0) + insignia);
	return this->SkillAttack(&msg, percent, 100, true) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BB5FE
// FUNCTION: fn_04597
CActor::SKILL_RETURN CPC::WL_SUMMON_ATK_WATER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SUMMON_ATK_WATER* cpSK_WL_SUMMON_ATK_WATER = (SK_WL_SUMMON_ATK_WATER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMON_ATK_WATER);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	const double insignia = (3 == GetEffective(EFST_WATER_INSIGNIA, 0)) ? 25 : 0;
	int percent = (int)((m_characterInfo.joblevel + m_characterInfo.clevel) * ((in_Msg.skLevel + 1) / 2) * (m_characterInfo.clevel / 100.0) + insignia);
	return this->SkillAttack(&msg, percent, 100, true) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BB4F0
// FUNCTION: fn_04596
CActor::SKILL_RETURN CPC::WL_SUMMON_ATK_GROUND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SUMMON_ATK_GROUND* cpSK_WL_SUMMON_ATK_GROUND = (SK_WL_SUMMON_ATK_GROUND*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SUMMON_ATK_GROUND);

	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	int percent = (int)((m_characterInfo.joblevel + m_characterInfo.clevel) * ((in_Msg.skLevel + 1) / 2) * (m_characterInfo.clevel / 100.0));
	return this->SkillAttack(&msg, percent, 100, true) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}
